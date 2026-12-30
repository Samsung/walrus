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


#ifndef __WalrusProfiler__
#define __WalrusProfiler__

#if defined(WALRUS_PROFILER)

#include "runtime/Module.h"

#include <cstdio>
#include <vector>

namespace Walrus {

class Memory;
class ExecutionState;
struct ExecutionContext;

struct ProfileFunctionInfo {
    uint32_t m_functionIndex;
    uint32_t m_firstSlot;
    uint32_t m_blockCount;
};

class Profiler {
public:
    enum Feature : uint32_t {
        MemoryFeature = 1 << 0,
        StackFeature = 1 << 1,
        AllFeatures = MemoryFeature | StackFeature,
    };

    static const uint32_t NoSlot = UINT32_MAX;

    static Profiler& instance()
    {
        return s_instance != nullptr ? *s_instance : create();
    }

    ALWAYS_INLINE void countBlock(ExecutionState& state, uint32_t slot, uint32_t length)
    {
        m_budget -= length;
        if (UNLIKELY(m_budget <= 0)) {
            m_lastSlot = slot;
            tick(&state);
        }
    }

    static uint64_t nextCallSequence() { return ++s_callSequence; }

    bool hasFeature(Feature feature) const { return (m_features & feature) != 0; }
    intptr_t* budgetAddress() { return &m_budget; }
    uint32_t* lastSlotAddress() { return &m_lastSlot; }
    static void tickFromJIT(ExecutionContext* context);

    void instrument(ModuleFunction* function, uint32_t functionIndex, Vector<uint8_t, std::allocator<uint8_t>>& byteCode,
                    Vector<ModuleFunction::CatchInfo, std::allocator<ModuleFunction::CatchInfo>>& catchInfo);
    void finishModule();
    void discardModule();
    uint32_t addMemory(Memory* memory);
    void retireMemory(Memory* memory);
    void finish();

private:
    Profiler();

    static Profiler& create();
    NEVER_INLINE void tick(ExecutionState* state);
    void sampleStack(ExecutionState* state);
    uint64_t nextRandom();
    int64_t sampleLength();
    void setBudget(int64_t budget);
    void completeSample();
    void openWindow(uint32_t slot);
    void takeWindow();
    void finishMemorySample();
    void closeWindow();
    void writeVarint(uint64_t value);
    void writeRecord(uint8_t tag);

    static Profiler* s_instance;
    static uint64_t s_callSequence;

    enum Phase : uint8_t {
        IdlePhase,
        WindowPhase,
        GapPhase,
    };

    intptr_t m_budget;
    intptr_t m_budgetStart;
    intptr_t m_interval;
    int64_t m_periodLeft;
    Phase m_phase;
    uint64_t m_random;
    uint32_t m_memoryWindows;
    uint32_t m_windowsLeft;
    uint32_t m_lastSlot;
    uint32_t m_pageShift;
    uint32_t m_features;
    uint32_t m_memoryCount;
    uint32_t m_blockCount;
    uint32_t m_sampleCount;
    size_t m_committedFunctions;
    size_t m_committedBlocks;
    std::vector<ProfileFunctionInfo> m_functions;
    std::vector<uint32_t> m_lengths;
    std::vector<Memory*> m_memories;
    std::vector<uint64_t> m_stackSequences;
    std::vector<uint64_t> m_currentSequences;
    std::vector<uint32_t> m_currentSlots;
    std::vector<uint64_t> m_memorySample;
    std::vector<uint8_t> m_record;
    FILE* m_output;
};

} // namespace Walrus

#endif

#endif // __WalrusProfiler__
