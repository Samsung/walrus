/*
 * Copyright (c) 2022-present Samsung Electronics Co., Ltd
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

#ifndef __WalrusJITExec__
#define __WalrusJITExec__

#include "interpreter/ByteCode.h"
#include "runtime/Instance.h"
#include "runtime/Memory.h"

#include <algorithm>

namespace Walrus {

class Exception;
class Memory;
class InstanceConstData;

struct ExecutionContext {
    enum ErrorCodes : uint32_t {
        NoError,
        CapturedException,
        OutOfStackError,
        DivideByZeroError,
        IntegerOverflowError,
        TypeMismatchError,
        // These two must follow each other.
        AllocationError,
        OutOfBoundsArrayAccessError,
        OutOfBoundsMemAccessError,
        OutOfBoundsTableAccessError,
        NullReferenceError,
        NullFunctionReferenceError,
        NullI31ReferenceError,
        NullArrayReferenceError,
        NullStructReferenceError,
        UndefinedElementError,
        UninitializedElementError,
        IndirectCallTypeMismatchError,
        CallRefTypeMismatchError,
        CastFailureError,
        InvalidConversionToIntegerError,
        UnreachableError,
        UnalignedAtomicError,
        ExpectedSharedMemError,
#if defined(WALRUS_PROFILER)
        ProfileSwitch,
#endif

        // These three in this order must be the last items of the list.
        GenericTrap, // Error code received in SLJIT_R0.
        ReturnToLabel, // Used for returning with an exception.
        ErrorCodesEnd,
    };

    ExecutionContext(InstanceConstData* currentInstanceConstData, ExecutionState& state, Instance* instance)
        : currentInstanceConstData(currentInstanceConstData)
        , state(state)
        , instance(instance)
        , capturedException(nullptr)
        , error(NoError)
        , tailCallEntry(nullptr)
        , frameStart(nullptr)
#if defined(WALRUS_PROFILER)
        , profileSwitchSite(nullptr)
        , profileCode(false)
#endif
    {
    }

    void clearException()
    {
        ASSERT(capturedException != nullptr);
        capturedException->releaseRef();
        capturedException = nullptr;
    }

    InstanceConstData* currentInstanceConstData;
    ExecutionState& state;
    Instance* instance;
    Exception* capturedException;
    ErrorCodes error;
    void* tailCallEntry;
    uint8_t* frameStart;
#if defined(WALRUS_PROFILER)
    const void* profileSwitchSite;
    bool profileCode;
#endif
};

class JITModule {
    friend class JITCompiler;

public:
    // Update JITCompiler::compile() after this definition is modified.
    typedef ByteCodeStackOffset* (*ExportCall)(ExecutionContext* context, void* alignedStart, void* exportEntry);

    JITModule(InstanceConstData* instanceConstData, void* moduleStart)
        : m_instanceConstData(instanceConstData)
        , m_moduleStart(moduleStart)
#if defined(WALRUS_PROFILER)
        , m_codeSize(0)
#endif
    {
    }

    ~JITModule();

    ExportCall exportCall()
    {
        return reinterpret_cast<ExportCall>(m_moduleStart);
    }

    InstanceConstData* instanceConstData() { return m_instanceConstData; }
#if defined(WALRUS_PROFILER)
    size_t codeSize() const { return m_codeSize; }
#endif

private:
    InstanceConstData* m_instanceConstData;
    void* m_moduleStart;
    // Does not include m_moduleStart code block
    std::vector<void*> m_codeBlocks;
#if defined(WALRUS_PROFILER)
    size_t m_codeSize;
#endif
};

#if defined(WALRUS_PROFILER)
struct ProfileCallResume {
    const void* site;
    uintptr_t address;
};
#endif

class JITFunction {
    friend class JITCompiler;

public:
    JITFunction()
        : m_exportEntry(nullptr)
        , m_constData(nullptr)
        , m_module(nullptr)
    {
    }

    ~JITFunction()
    {
        if (m_constData != nullptr) {
            free(m_constData);
        }
#if defined(WALRUS_PROFILER)
        if (m_callResumes != nullptr) {
            free(m_callResumes);
        }
#endif
    }

    bool isCompiled() const { return m_exportEntry != nullptr; }
    void* exportEntry() const { return m_exportEntry; }
    InstanceConstData* instanceConstData() const { return m_module->instanceConstData(); }
    JITModule* module() const { return m_module; }
    ByteCodeStackOffset* call(ExecutionContext& context, uint8_t* bp) const;

#if defined(WALRUS_PROFILER)
    uintptr_t callResume(const void* site) const
    {
        const ProfileCallResume* begin = m_callResumes;
        const ProfileCallResume* end = begin + m_callResumeCount;
        const ProfileCallResume* it = std::lower_bound(begin, end, site,
                                                       [](const ProfileCallResume& resume, const void* site) { return resume.site < site; });
        ASSERT(it != end && it->site == site);
        return it->address;
    }
#endif

private:
    void* m_exportEntry;
    void* m_constData;
    JITModule* m_module;
#if defined(WALRUS_PROFILER)
    ProfileCallResume* m_callResumes = nullptr;
    size_t m_callResumeCount = 0;
#endif
};

} // namespace Walrus

#endif // __WalrusJITExec__
