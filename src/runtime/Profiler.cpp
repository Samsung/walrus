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
#include "interpreter/ByteCode.h"

#include <algorithm>
#include <cinttypes>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <new>

namespace Walrus {

Profiler* Profiler::s_instance = nullptr;

constexpr char kProfileMagic[4] = { 'W', 'P', 'R', 'F' };
constexpr uint32_t kProfileFormatVersion = 1;
constexpr uint8_t kProfileHeaderRecord = 'H';
constexpr uint8_t kProfileSampleRecord = 'S';
constexpr uint8_t kProfileLayoutRecord = 'L';
constexpr uint32_t kProfileSamplesPerRecord = 1024;

static uint64_t environmentValue(const char* name, uint64_t defaultValue)
{
    const char* value = getenv(name);
    if (value == nullptr || *value == '\0') {
        return defaultValue;
    }
    uint64_t result = strtoull(value, nullptr, 10);
    return result != 0 ? result : defaultValue;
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
    , m_budgetStart(0)
    , m_interval(0)
    , m_periodLeft(0)
    , m_random(0x9E3779B97F4A7C15ull)
    , m_lastSlot(NoSlot)
    , m_blockCount(0)
    , m_sampleCount(0)
    , m_committedFunctions(0)
    , m_committedBlocks(0)
    , m_output(nullptr)
{
    const uint64_t limit = std::min<uint64_t>(std::numeric_limits<uint32_t>::max(), std::numeric_limits<intptr_t>::max());
    uint64_t interval = environmentValue("WALRUS_PROFILE_INTERVAL", 100000);

    if (interval > limit) {
        fprintf(stderr, "walrus profiler: WALRUS_PROFILE_INTERVAL must be in [1, %" PRIu64 "]\n", limit);
        abort();
    }

    m_interval = static_cast<intptr_t>(interval);

    const char* path = getenv("WALRUS_PROFILE");
    if (path == nullptr || *path == '\0') {
        return;
    }

    m_output = fopen(path, "wb");
    RELEASE_ASSERT(m_output != nullptr);

    fwrite(kProfileMagic, 1, sizeof(kProfileMagic), m_output);
    writeVarint(kProfileFormatVersion);
    writeVarint(m_interval);
    writeRecord(kProfileHeaderRecord);

    m_periodLeft = sampleLength();
    setBudget(m_periodLeft);
}

void Profiler::instrument(ModuleFunction* function, uint32_t functionIndex, Vector<uint8_t, std::allocator<uint8_t>>& byteCode,
                          Vector<ModuleFunction::CatchInfo, std::allocator<ModuleFunction::CatchInfo>>& catchInfo)
{
    if (m_output == nullptr) {
        return;
    }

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

    uint32_t firstSlot = m_blockCount;
    m_functions.push_back({ functionIndex, firstSlot, static_cast<uint32_t>(starts.size()) });
    m_lengths.insert(m_lengths.end(), lengths.begin(), lengths.end());
    m_blockCount += starts.size();
    function->setProfileSlot(firstSlot);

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

        new (result.data() + destination) ProfileBlock(firstSlot + static_cast<uint32_t>(i), lengths[i]);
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
    m_committedFunctions = m_functions.size();
    m_committedBlocks = m_blockCount;
}

void Profiler::discardModule()
{
    m_functions.resize(m_committedFunctions);
    m_lengths.resize(m_committedBlocks);
    m_blockCount = m_committedBlocks;
}

uint64_t Profiler::nextRandom()
{
    m_random ^= m_random << 13;
    m_random ^= m_random >> 7;
    m_random ^= m_random << 17;
    return m_random;
}

int64_t Profiler::sampleLength()
{
    if (m_interval < 2) {
        return m_interval;
    }
    return static_cast<int64_t>(static_cast<uint64_t>(m_interval) / 2 + nextRandom() % static_cast<uint64_t>(m_interval));
}

void Profiler::setBudget(int64_t budget)
{
    if (budget < 1) {
        budget = 1;
    }
    if (budget > std::numeric_limits<intptr_t>::max()) {
        budget = std::numeric_limits<intptr_t>::max();
    }
    m_budget = m_budgetStart = static_cast<intptr_t>(budget);
}

void Profiler::completeSample()
{
    if (++m_sampleCount == kProfileSamplesPerRecord) {
        writeRecord(kProfileSampleRecord);
        m_sampleCount = 0;
    }
}

void Profiler::tickFromJIT()
{
    instance().tick();
}

void Profiler::tick()
{
    m_periodLeft -= m_budgetStart - m_budget;
    m_periodLeft += sampleLength();

    writeVarint(m_lastSlot == NoSlot ? 0 : static_cast<uint64_t>(m_lastSlot) + 1);
    m_lastSlot = NoSlot;

    completeSample();
    setBudget(m_periodLeft);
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

void Profiler::finish()
{
    if (m_output == nullptr) {
        return;
    }

    if (m_sampleCount != 0) {
        writeRecord(kProfileSampleRecord);
        m_sampleCount = 0;
    }

    writeVarint(m_functions.size());
    writeVarint(m_blockCount);
    for (const ProfileFunctionInfo& function : m_functions) {
        writeVarint(function.m_functionIndex);
        writeVarint(function.m_firstSlot);
        writeVarint(function.m_blockCount);
    }
    for (uint32_t length : m_lengths) {
        writeVarint(length);
    }
    writeRecord(kProfileLayoutRecord);
    fclose(m_output);
    m_output = nullptr;
}

} // namespace Walrus

#endif
