/*
 * Copyright (c) 2026-present Samsung Electronics Co., Ltd
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#if defined(WALRUS_PROFILER)

#include "Walrus.h"
#include "runtime/Profiler.h"
#include "runtime/ExecutionState.h"
#include "runtime/Function.h"
#include "runtime/JITExec.h"
#include "runtime/Memory.h"
#include "runtime/Instance.h"
#include "interpreter/ByteCode.h"

#include <algorithm>
#include <cinttypes>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <new>

namespace Walrus {

Profiler* Profiler::s_instance = nullptr;
uint64_t Profiler::s_callSequence = 0;
bool Profiler::s_windowOpen = false;

constexpr char kProfileMagic[4] = { 'W', 'P', 'R', 'F' };
constexpr uint32_t kProfileFormatVersion = 8;
constexpr uint8_t kProfileHeaderRecord = 'H';
constexpr uint8_t kProfileKeyframeRecord = 'K';
constexpr uint8_t kProfileLayoutRecord = 'L';
constexpr size_t kProfileMinimumCodeCapacity = 1 << 20;

enum ProfileEntryTag : uint64_t {
    ProfileEntryNextCount = 0,
    ProfileEntryJumpCount = 1,
    ProfileEntryNextRun = 2,
    ProfileEntryJumpSame = 3,
};

static uint64_t environmentValue(const char* name, uint64_t defaultValue)
{
    const char* value = getenv(name);
    if (value == nullptr || *value == '\0') {
        return defaultValue;
    }
    uint64_t result = strtoull(value, nullptr, 10);
    return result != 0 ? result : defaultValue;
}

static uint32_t environmentFeatures(const char* name)
{
    const char* value = getenv(name);
    if (value == nullptr || *value == '\0') {
        return Profiler::AllFeatures;
    }

    static const struct {
        const char* m_name;
        uint32_t m_feature;
    } names[] = {
        { "block", 0 },
        { "memory", Profiler::MemoryFeature },
        { "exit", Profiler::ExitFeature },
        { "stack", Profiler::StackFeature },
    };

    uint32_t features = 0;
    while (*value != '\0') {
        size_t length = strcspn(value, ",");
        size_t i = 0;
        while (i < sizeof(names) / sizeof(names[0]) && (strlen(names[i].m_name) != length || strncmp(names[i].m_name, value, length) != 0)) {
            i++;
        }

        if (i == sizeof(names) / sizeof(names[0])) {
            fprintf(stderr, "walrus profiler: %s must be a comma separated list of block, memory, exit, stack\n", name);
            abort();
        }

        features |= names[i].m_feature;
        value += length;
        if (*value == ',') {
            value++;
        }
    }
    return features;
}

template <typename F>
static void forEachJumpOffset(ByteCode* byteCode, F f)
{
    switch (byteCode->opcode()) {
    case ByteCode::JumpOpcode: {
        Jump* jump = reinterpret_cast<Jump*>(byteCode);
        jump->setOffset(f(jump->offset()));
        break;
    }
    case ByteCode::JumpIfTrueOpcode:
    case ByteCode::JumpIfFalseOpcode:
    case ByteCode::JumpIfNullOpcode:
    case ByteCode::JumpIfNonNullOpcode:
    case ByteCode::JumpIfCastGenericOpcode:
    case ByteCode::JumpIfCastDefinedOpcode: {
        ByteCodeOffsetValue* jump = reinterpret_cast<ByteCodeOffsetValue*>(byteCode);
        jump->setInt32Value(f(jump->int32Value()));
        break;
    }
    case ByteCode::BrTableOpcode: {
        BrTable* brTable = reinterpret_cast<BrTable*>(byteCode);
        brTable->setDefaultOffset(f(brTable->defaultOffset()));

        int32_t* jumpOffsets = brTable->jumpOffsets();
        int32_t* jumpOffsetsEnd = jumpOffsets + brTable->tableSize();

        while (jumpOffsets < jumpOffsetsEnd) {
            *jumpOffsets = f(*jumpOffsets);
            jumpOffsets++;
        }
        break;
    }
    default:
        break;
    }
}

Profiler& Profiler::create()
{
    s_instance = new Profiler();
    atexit([] { Profiler::instance().finish(); });
    return *s_instance;
}

Profiler::Profiler()
    : m_budget(0)
    , m_interval(0)
    , m_keyframeInterval(environmentValue("WALRUS_PROFILE_KEYFRAME", 16))
    , m_pageShift(environmentValue("WALRUS_PROFILE_PAGE_SHIFT", 12))
    , m_features(environmentFeatures("WALRUS_PROFILE_FEATURES"))
    , m_memoryCount(0)
    , m_blockCount(0)
    , m_snapshotCount(0)
    , m_codeBytes(0)
    , m_codeCapacity(environmentValue("WALRUS_PROFILE_CODE_CACHE", 16 << 20))
    , m_pendingExit(0)
    , m_output(nullptr)
{
    const uint64_t limit = std::min<uint64_t>(std::numeric_limits<uint32_t>::max(), std::numeric_limits<intptr_t>::max());
    uint64_t interval = environmentValue("WALRUS_PROFILE_INTERVAL", 10000000);

    if (interval > limit) {
        fprintf(stderr, "walrus profiler: WALRUS_PROFILE_INTERVAL must be in [1, %" PRIu64 "]\n", limit);
        abort();
    }

    m_budget = m_interval = static_cast<intptr_t>(interval);

    if (m_codeCapacity < kProfileMinimumCodeCapacity) {
        fprintf(stderr, "walrus profiler: WALRUS_PROFILE_CODE_CACHE must be at least %zu\n", kProfileMinimumCodeCapacity);
        abort();
    }

    if (m_pageShift > 24) {
        fprintf(stderr, "walrus profiler: WALRUS_PROFILE_PAGE_SHIFT must be in [1, 24]\n");
        abort();
    }

    const char* path = getenv("WALRUS_PROFILE");
    if (path == nullptr || *path == '\0') {
        return;
    }

    m_output = fopen(path, "wb");
    RELEASE_ASSERT(m_output != nullptr);

    fwrite(kProfileMagic, 1, sizeof(kProfileMagic), m_output);
    writeVarint(kProfileFormatVersion);
    writeVarint(m_interval);
    writeVarint(m_keyframeInterval);
    writeVarint(m_pageShift);
    writeVarint(m_features);
    writeRecord(kProfileHeaderRecord);
    start();
}

void Profiler::instrument(ModuleFunction* function, uint32_t functionIndex, Vector<uint8_t, std::allocator<uint8_t>>& byteCode,
                          Vector<ModuleFunction::CatchInfo, std::allocator<ModuleFunction::CatchInfo>>& catchInfo)
{
    const uint8_t* code = byteCode.data();
    size_t size = byteCode.size();

    std::vector<size_t> starts(1, 0);
    forEachBasicBlockStart(code, size, catchInfo, [&](size_t position) {
        starts.push_back(position);
    });
    std::sort(starts.begin(), starts.end());
    starts.erase(std::unique(starts.begin(), starts.end()), starts.end());
    ASSERT(starts.back() < size);

    std::vector<uint32_t> lengths(starts.size(), 0);
    size_t block = 0;
    for (size_t position = 0; position < size;) {
        while (block + 1 < starts.size() && starts[block + 1] <= position) {
            block++;
        }
        ASSERT(starts[block] <= position);
        lengths[block]++;
        position += reinterpret_cast<const ByteCode*>(code + position)->getSize();
    }

    m_functions.push_back({ functionIndex, m_blockCount, static_cast<uint32_t>(starts.size()), nullptr, 0 });
    m_pendingFunctions.push_back(function);
    m_pendingLengths.insert(m_pendingLengths.end(), lengths.begin(), lengths.end());
    m_blockCount += starts.size();

    auto before = [&](size_t position) {
        return position + sizeof(ProfileBlock) * (std::lower_bound(starts.begin(), starts.end(), position) - starts.begin());
    };
    auto after = [&](size_t position) {
        return position + sizeof(ProfileBlock) * (std::upper_bound(starts.begin(), starts.end(), position) - starts.begin());
    };

    std::vector<uint8_t> result(size + sizeof(ProfileBlock) * starts.size());
    for (size_t i = 0; i < starts.size(); i++) {
        size_t from = starts[i];
        size_t to = i + 1 < starts.size() ? starts[i + 1] : size;
        size_t destination = before(from);

        new (result.data() + destination) ProfileBlock(nullptr);
        memcpy(result.data() + destination + sizeof(ProfileBlock), code + from, to - from);
    }

    for (size_t position = 0; position < size;) {
        size_t moved = after(position);
        ByteCode* byteCode = reinterpret_cast<ByteCode*>(result.data() + moved);
        forEachJumpOffset(byteCode, [&](int32_t offset) {
            return static_cast<int32_t>(before(position + offset) - moved);
        });
        position += byteCode->getSize();
    }

    for (auto& item : catchInfo) {
        item.m_tryStart = before(item.m_tryStart);
        item.m_tryEnd = before(item.m_tryEnd);
        item.m_catchStartPosition = before(item.m_catchStartPosition);
    }

    byteCode.assign(result.data(), result.data() + result.size());
}

void Profiler::finishModule()
{
    if (m_pendingFunctions.empty()) {
        return;
    }

    uint32_t blockCount = m_pendingLengths.size();
    uint32_t firstSlot = m_blockCount - blockCount;
    ProfileCounter* counters = new ProfileCounter[blockCount];

    for (uint32_t i = 0; i < blockCount; i++) {
        counters[i] = { 0, m_pendingLengths[i] };
    }
    m_modules.push_back({ firstSlot, blockCount, counters });

    ProfileFunctionInfo* info = m_functions.data() + m_functions.size() - m_pendingFunctions.size();
    for (ModuleFunction* function : m_pendingFunctions) {
        ProfileCounter* counter = counters + (info->m_firstSlot - firstSlot);
        info->m_counters = counter;
        function->setProfileEntry(counter);

        for (size_t position = 0; position < function->byteCodeSize();) {
            ByteCode* byteCode = function->getByteCode<ByteCode>(position);
            if (byteCode->opcode() == ByteCode::ProfileBlockOpcode) {
                reinterpret_cast<ProfileBlock*>(byteCode)->setCounter(counter++);
            }
            position += byteCode->getSize();
        }
        ASSERT(counter == info->m_counters + info->m_blockCount);
        info++;
    }

    m_pendingFunctions.clear();
    m_pendingLengths.clear();
}

void Profiler::discardModule()
{
    m_functions.resize(m_functions.size() - m_pendingFunctions.size());
    m_blockCount -= m_pendingLengths.size();
    m_pendingFunctions.clear();
    m_pendingLengths.clear();
}

uint32_t Profiler::addMemory(Memory* memory)
{
    m_memories.push_back(memory);
    return m_memoryCount++;
}

void Profiler::retireMemory(Memory* memory)
{
    auto it = std::find(m_memories.begin(), m_memories.end(), memory);
    ASSERT(it != m_memories.end());
    m_memories.erase(it);

    if (m_output == nullptr) {
        return;
    }

    collectPages(memory);
    m_memoryLayouts.push_back({ memory->profileId(), memory->profilePageCount() });
}

void Profiler::collectPages(Memory* memory)
{
    uint32_t* reads = memory->readCounters();
    uint32_t* writes = memory->writeCounters();
    uint64_t pageCount = reads != nullptr ? memory->profilePageCount() : 0;

    for (uint64_t page = 0; page < pageCount; page++) {
        if ((reads[page] | writes[page]) != 0) {
            m_pageEntries.push_back({ page, memory->profileId(), reads[page], writes[page] });
            reads[page] = 0;
            writes[page] = 0;
        }
    }
}

uint32_t Profiler::slotOf(const ProfileCounter* counter) const
{
    for (const ProfileModuleInfo& module : m_modules) {
        if (counter >= module.m_counters && counter < module.m_counters + module.m_blockCount) {
            return module.m_firstSlot + static_cast<uint32_t>(counter - module.m_counters);
        }
    }
    RELEASE_ASSERT_NOT_REACHED();
}

void Profiler::recordExit(ModuleFunction* function, size_t position, bool isUserException)
{
    if (m_output == nullptr || !s_windowOpen || !hasFeature(ExitFeature)) {
        return;
    }

    const uint8_t* code = function->byteCode();
    const ProfileCounter* counter = nullptr;
    uint32_t executed = 0;

    for (size_t current = 0; current <= position;) {
        const ByteCode* byteCode = reinterpret_cast<const ByteCode*>(code + current);
        if (byteCode->opcode() == ByteCode::ProfileBlockOpcode) {
            counter = reinterpret_cast<const ProfileBlock*>(byteCode)->counter();
            executed = 0;
        } else {
            executed++;
        }
        current += byteCode->getSize();
    }

    if (counter == nullptr) {
        return;
    }
    m_exits.push_back({ m_snapshotCount, slotOf(counter), counter->m_length - executed, isUserException });
}

uintptr_t Profiler::addExitSite(const ProfileCounter* counter, uint32_t executed)
{
    m_exitSites.push_back({ slotOf(counter), counter->m_length - executed });
    return m_exitSites.size();
}

void Profiler::recordPendingExit(bool isUserException)
{
    if (m_pendingExit == 0) {
        return;
    }

    const ProfileExitSite& site = m_exitSites[m_pendingExit - 1];
    m_pendingExit = 0;

    if (m_output != nullptr && s_windowOpen) {
        m_exits.push_back({ m_snapshotCount, site.m_slot, site.m_skipped, isUserException });
    }
}

size_t Profiler::collectStack(ExecutionState* state)
{
    m_currentSequences.clear();
    m_currentSlots.clear();

    for (; state != nullptr; state = state->parent()) {
        Function* function = state->currentFunction();
        if (function == nullptr || function->kind() != Function::DefinedFunctionKind) {
            continue;
        }

        const ProfileCounter* entry = function->asDefinedFunction()->moduleFunction()->profileEntry();
        if (entry != nullptr) {
            m_currentSequences.push_back(state->profileSequence());
            m_currentSlots.push_back(slotOf(entry));
        }
    }

    std::reverse(m_currentSequences.begin(), m_currentSequences.end());
    std::reverse(m_currentSlots.begin(), m_currentSlots.end());

    size_t keepDepth = 0;
    while (keepDepth < m_currentSequences.size() && keepDepth < m_stackSequences.size()
           && m_currentSequences[keepDepth] == m_stackSequences[keepDepth]) {
        keepDepth++;
    }

    m_stackEntries.insert(m_stackEntries.end(), m_currentSlots.begin() + keepDepth, m_currentSlots.end());
    m_stackSequences.swap(m_currentSequences);
    return keepDepth;
}

void Profiler::snapshotFromJIT(ExecutionContext* context)
{
    instance().snapshot(&context->state);
}

#if defined(WALRUS_ENABLE_JIT)
const JITFunction* Profiler::profileJITFunction(ExecutionState& state, Module* module, ModuleFunction* function)
{
    if (function->profileEntry() == nullptr) {
        return nullptr;
    }

    if (function->profileJITFunction() == nullptr) {
        if (m_codeBytes > m_codeCapacity * 2) {
            evictProfileCode(&state, m_codeCapacity * 2);
        }

        module->jitCompile(&function, 1, module->jitFlags() | JITFlagValue::profileCode);

        const JITFunction* compiled = function->profileJITFunction();
        if (compiled != nullptr && compiled->isCompiled()) {
            uint32_t slot = slotOf(function->profileEntry());
            auto info = std::upper_bound(m_functions.begin(), m_functions.end(), slot,
                                         [](uint32_t slot, const ProfileFunctionInfo& info) { return slot < info.m_firstSlot; });

            m_codeEntries.push_back({ function, static_cast<uint32_t>(info - m_functions.begin() - 1) });
            m_codeBytes += compiled->module()->codeSize();
        }
    }

    const JITFunction* profileFunction = function->profileJITFunction();
    if (profileFunction == nullptr || !profileFunction->isCompiled()) {
        return nullptr;
    }
    return profileFunction;
}

void Profiler::evictProfileCode(ExecutionState* state, size_t limit)
{
    m_activeFunctions.clear();
    for (ExecutionState* frame = state; frame != nullptr; frame = frame->parent()) {
        Function* function = frame->currentFunction();
        if (function != nullptr && function->kind() == Function::DefinedFunctionKind) {
            m_activeFunctions.push_back(function->asDefinedFunction()->moduleFunction());
        }
    }

    // Code of functions on the stack is left out because it cannot be freed while they are still running.
    size_t activeBytes = 0;
    for (const ProfileCodeEntry& entry : m_codeEntries) {
        if (isActiveFunction(entry.m_function)) {
            activeBytes += entry.m_function->profileJITFunction()->module()->codeSize();
        }
    }

    if (m_codeBytes - activeBytes <= limit) {
        return;
    }

    while (m_codeBytes - activeBytes > m_codeCapacity) {
        size_t victim = m_codeEntries.size();
        for (size_t i = 0; i < m_codeEntries.size(); i++) {
            if (isActiveFunction(m_codeEntries[i].m_function)) {
                continue;
            }
            if (victim == m_codeEntries.size() || m_functions[m_codeEntries[i].m_info].m_score < m_functions[m_codeEntries[victim].m_info].m_score) {
                victim = i;
            }
        }

        if (victim == m_codeEntries.size()) {
            return;
        }

        ModuleFunction* function = m_codeEntries[victim].m_function;
        removeProfileCode(victim);
        function->releaseProfileJITFunction();
    }
}

bool Profiler::isActiveFunction(ModuleFunction* function) const
{
    return std::find(m_activeFunctions.begin(), m_activeFunctions.end(), function) != m_activeFunctions.end();
}
#endif

void Profiler::forgetProfileCode(ModuleFunction* function)
{
    for (size_t i = 0; i < m_codeEntries.size(); i++) {
        if (m_codeEntries[i].m_function == function) {
            removeProfileCode(i);
            return;
        }
    }
}

void Profiler::removeProfileCode(size_t index)
{
    m_codeBytes -= m_codeEntries[index].m_function->profileJITFunction()->module()->codeSize();
    m_codeEntries[index] = m_codeEntries.back();
    m_codeEntries.pop_back();
}

uintptr_t Profiler::switchTargetFromJIT(ExecutionContext* context)
{
#if defined(WALRUS_ENABLE_JIT)
    const void* site = context->profileSwitchSite;

    if (site == nullptr) {
        return 0;
    }

    context->profileSwitchSite = nullptr;
    instance().m_pendingExit = 0;

    ModuleFunction* function = context->state.currentFunction()->asDefinedFunction()->moduleFunction();
    const JITFunction* target = nullptr;

    if (s_windowOpen) {
        target = instance().profileJITFunction(context->state, context->instance->module(), function);
    }

    context->profileCode = target != nullptr;
    if (target == nullptr) {
        target = function->jitFunction();
    }
    context->currentInstanceConstData = target->instanceConstData();
    return target->callResume(site);
#else
    UNUSED_PARAMETER(context);
    return 0;
#endif
}

void Profiler::start()
{
    if (m_output == nullptr || s_windowOpen) {
        return;
    }

    for (const ProfileModuleInfo& module : m_modules) {
        for (uint32_t i = 0; i < module.m_blockCount; i++) {
            module.m_counters[i].m_count = 0;
        }
    }

    for (Memory* memory : m_memories) {
        if (memory->readCounters() != nullptr) {
            memset(memory->readCounters(), 0, memory->profilePageCount() * sizeof(uint32_t));
            memset(memory->writeCounters(), 0, memory->profilePageCount() * sizeof(uint32_t));
        }
    }

    m_budget = m_interval;
    m_stackSequences.clear();
    s_windowOpen = true;
}

void Profiler::stop(ExecutionState* state)
{
    if (!s_windowOpen) {
        return;
    }

    snapshot(state);
    s_windowOpen = false;
}

void Profiler::snapshot(ExecutionState* state)
{
    intptr_t instructions = m_interval - m_budget;
    m_budget = m_interval;

    if (m_output == nullptr || !s_windowOpen) {
        return;
    }

    for (ProfileFunctionInfo& function : m_functions) {
        function.m_score /= 2;
        for (uint32_t i = 0; i < function.m_blockCount; i++) {
            ProfileCounter& counter = function.m_counters[i];
            if (counter.m_count != 0) {
                m_snapshotEntries.push_back({ function.m_firstSlot + i, counter.m_count });
                function.m_score += static_cast<uint64_t>(counter.m_count) * counter.m_length;
                counter.m_count = 0;
            }
        }
    }

#if defined(WALRUS_ENABLE_JIT)
    if (m_codeBytes > m_codeCapacity) {
        evictProfileCode(state, m_codeCapacity);
    }
#endif

    size_t pageStart = m_snapshots.empty() ? 0 : m_snapshots.back().m_pageEntryEnd;
    for (Memory* memory : m_memories) {
        collectPages(memory);
    }
    std::sort(m_pageEntries.begin() + pageStart, m_pageEntries.end(), [](const ProfilePageEntry& a, const ProfilePageEntry& b) {
        return a.m_memory != b.m_memory ? a.m_memory < b.m_memory : a.m_page < b.m_page;
    });

    size_t keepDepth = hasFeature(StackFeature) ? collectStack(state) : 0;
    m_snapshots.push_back({ static_cast<uint64_t>(instructions), m_snapshotEntries.size(), m_pageEntries.size(),
                            keepDepth, m_stackEntries.size() });

    if (++m_snapshotCount % m_keyframeInterval == 0) {
        commitKeyframe();
    }
}

void Profiler::writeVarint(uint64_t value)
{
    while (value >= 0x80) {
        m_record.push_back(static_cast<uint8_t>(value | 0x80));
        value >>= 7;
    }
    m_record.push_back(static_cast<uint8_t>(value));
}

void Profiler::writeRecord(uint8_t tag)
{
    uint8_t header[1 + 10];
    size_t headerSize = 0;
    uint64_t length = m_record.size();

    header[headerSize++] = tag;
    while (length >= 0x80) {
        header[headerSize++] = static_cast<uint8_t>(length | 0x80);
        length >>= 7;
    }
    header[headerSize++] = static_cast<uint8_t>(length);

    fwrite(header, 1, headerSize, m_output);
    fwrite(m_record.data(), 1, m_record.size(), m_output);
    m_record.clear();
}

void Profiler::commitKeyframe()
{
    writeVarint(m_snapshotCount - m_snapshots.size());
    writeVarint(m_snapshots.size());

    size_t entry = 0;
    size_t pageEntry = 0;
    size_t stackEntry = 0;
    for (const ProfileSnapshot& snapshot : m_snapshots) {
        writeVarint(snapshot.m_instructions);

        writeVarint(snapshot.m_entryEnd - entry);
        uint32_t nextSlot = 0;
        uint32_t lastCount = 0;
        uint64_t run = 0;
        for (; entry < snapshot.m_entryEnd; entry++) {
            uint64_t jump = m_snapshotEntries[entry].m_slot - nextSlot;
            uint32_t count = m_snapshotEntries[entry].m_count;
            nextSlot = m_snapshotEntries[entry].m_slot + 1;

            if (jump == 0 && count == lastCount) {
                run++;
                continue;
            }

            if (run != 0) {
                writeVarint(run << 2 | ProfileEntryNextRun);
                run = 0;
            }

            if (count == lastCount) {
                writeVarint(jump << 2 | ProfileEntryJumpSame);
            } else if (jump == 0) {
                writeVarint(static_cast<uint64_t>(count) << 2 | ProfileEntryNextCount);
            } else {
                writeVarint(static_cast<uint64_t>(count) << 2 | ProfileEntryJumpCount);
                writeVarint(jump);
            }
            lastCount = count;
        }

        if (run != 0) {
            writeVarint(run << 2 | ProfileEntryNextRun);
        }

        size_t memoryCount = 0;
        for (size_t i = pageEntry; i < snapshot.m_pageEntryEnd; i++) {
            if (i == pageEntry || m_pageEntries[i].m_memory != m_pageEntries[i - 1].m_memory) {
                memoryCount++;
            }
        }

        writeVarint(memoryCount);
        while (pageEntry < snapshot.m_pageEntryEnd) {
            uint32_t memory = m_pageEntries[pageEntry].m_memory;
            size_t end = pageEntry;

            while (end < snapshot.m_pageEntryEnd && m_pageEntries[end].m_memory == memory) {
                end++;
            }

            writeVarint(memory);
            writeVarint(end - pageEntry);
            uint64_t nextPage = 0;
            for (; pageEntry < end; pageEntry++) {
                const ProfilePageEntry& page = m_pageEntries[pageEntry];
                writeVarint(page.m_page - nextPage);
                writeVarint(page.m_reads);
                writeVarint(page.m_writes);
                nextPage = page.m_page + 1;
            }
        }

        if (!hasFeature(StackFeature)) {
            continue;
        }

        writeVarint(snapshot.m_keepDepth);
        writeVarint(snapshot.m_stackEntryEnd - stackEntry);
        for (; stackEntry < snapshot.m_stackEntryEnd; stackEntry++) {
            writeVarint(m_stackEntries[stackEntry]);
        }
    }

    writeVarint(m_exits.size());
    for (const ProfileExit& exit : m_exits) {
        writeVarint(exit.m_snapshotId);
        writeVarint(exit.m_isUserException ? 1 : 0);
        writeVarint(exit.m_slot);
        writeVarint(exit.m_skipped);
    }

    writeRecord(kProfileKeyframeRecord);

    m_snapshots.clear();
    m_snapshotEntries.clear();
    m_pageEntries.clear();
    m_stackEntries.clear();
    m_exits.clear();
    fflush(m_output);
}

void Profiler::finish()
{
    if (m_output == nullptr) {
        return;
    }

    stop(nullptr);
    if (!m_snapshots.empty()) {
        commitKeyframe();
    }

    for (Memory* memory : m_memories) {
        m_memoryLayouts.push_back({ memory->profileId(), memory->profilePageCount() });
    }
    std::sort(m_memoryLayouts.begin(), m_memoryLayouts.end(), [](const ProfileMemoryLayout& a, const ProfileMemoryLayout& b) {
        return a.m_memory < b.m_memory;
    });

    writeVarint(m_functions.size());
    writeVarint(m_blockCount);
    writeVarint(m_memoryLayouts.size());
    for (const ProfileFunctionInfo& function : m_functions) {
        writeVarint(function.m_functionIndex);
        writeVarint(function.m_firstSlot);
        writeVarint(function.m_blockCount);
    }
    for (const ProfileModuleInfo& module : m_modules) {
        for (uint32_t i = 0; i < module.m_blockCount; i++) {
            writeVarint(module.m_counters[i].m_length);
        }
    }
    for (const ProfileMemoryLayout& memory : m_memoryLayouts) {
        writeVarint(memory.m_memory);
        writeVarint(memory.m_pageCount);
    }
    writeRecord(kProfileLayoutRecord);
    fclose(m_output);
    m_output = nullptr;
}

} // namespace Walrus

#endif
