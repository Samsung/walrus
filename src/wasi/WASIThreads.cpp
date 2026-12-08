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

#ifdef ENABLE_WASI

#include "Walrus.h"
#include "wasi/WASIThreads.h"
#include "runtime/Exception.h"
#include "runtime/Function.h"
#include "runtime/Global.h"
#include "runtime/Instance.h"
#include "runtime/Memory.h"
#include "runtime/Module.h"
#include "runtime/Store.h"
#include "runtime/Table.h"
#include "runtime/Tag.h"
#include "runtime/Trap.h"
#include "runtime/Value.h"

#if defined(OS_POSIX)
#include <pthread.h>
#include <unistd.h>
#elif defined(OS_WINDOWS)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <process.h>
#endif

#if defined(ENABLE_GC) && defined(GC_THREADS)
#include "GCUtil.h"
#define WALRUS_REGISTER_GC_THREADS
#endif

// Threads share the GC heap, so a GC that does not support threads cannot run them.
#if !defined(ENABLE_GC) || defined(WALRUS_REGISTER_GC_THREADS)
#define WALRUS_SPAWN_THREADS
#endif

namespace Walrus {

std::atomic<bool> WASIThreads::s_spawned{ false };
std::atomic<size_t> WASIThreads::s_liveThreads{ 0 };

static constexpr int32_t s_maxThreadId = 0x1FFFFFFF;
static constexpr size_t s_threadStackSize = 8 * 1024 * 1024;

struct ThreadStartData {
    WASIThreads* threads;
    Instance* instance;
    Function* startFunction;
    int32_t threadId;
    int32_t startArg;
};

WASIThreads::WASIThreads(Store* store, Module* module)
    : m_store(store)
    , m_module(module)
    , m_mainInstance(nullptr)
    , m_nextThreadId(1)
{
    m_spawnFunction = ImportedFunction::createImportedFunction(
        store,
        store->getDefinedFunctionType(Store::I32_RI32),
        [](ExecutionState& state, Value* argv, Value* result, void* data) {
            result[0] = Value(reinterpret_cast<WASIThreads*>(data)->spawn(argv[0].asI32()));
        },
        this);
}

void WASIThreads::setMainInstance(Instance* instance, const ExternVector& imports)
{
    m_mainInstance = instance;
    m_imports = imports;
}

void WASIThreads::exitProcess(int code)
{
    fflush(stdout);
    fflush(stderr);
    _exit(code);
}

int32_t WASIThreads::spawn(int32_t startArg)
{
#if defined(WALRUS_SPAWN_THREADS)
    std::lock_guard<std::mutex> guard(m_spawnLock);

    if (!m_mainInstance || m_nextThreadId > s_maxThreadId) {
        return -1;
    }

    ExternVector imports;
    imports.reserve(m_imports.size());
    for (size_t i = 0; i < m_imports.size(); i++) {
        Extern* ext = m_imports[i];
        // Each thread needs its own WASI function, because instantiation sets the function's running instance.
        if (ext->kind() == Object::FunctionKind && ext->asFunction()->kind() == Function::WasiFunctionKind) {
            ext = ext->asFunction()->asWasiFunction()->clone(m_store);
        }
        imports.push_back(ext);
    }

    struct InstantiateData {
        Module* module;
        ExternVector& imports;
        Instance* source;
        Instance* result;
    } data = { m_module, imports, m_mainInstance, nullptr };

    Trap trap;
    auto trapResult = trap.run([](ExecutionState& state, void* d) {
        InstantiateData* data = reinterpret_cast<InstantiateData*>(d);
        data->result = data->module->instantiate(state, data->imports, data->source);
    },
                               &data);
    if (trapResult.exception || !data.result) {
        return -1;
    }

    std::string startName("wasi_thread_start");
    Function* startFunction = data.result->resolveExportFunction(startName);
    if (!startFunction) {
        freeThreadInstance(data.result);
        return -1;
    }

    const FunctionType* type = startFunction->functionType();
    const auto& params = type->param().types();
    if (params.size() != 2 || params[0] != Value::I32 || params[1] != Value::I32 || type->result().size() != 0) {
        freeThreadInstance(data.result);
        return -1;
    }

    int32_t threadId = m_nextThreadId;
    ThreadStartData* startData = new ThreadStartData{ this, data.result, startFunction, threadId, startArg };

#ifdef WALRUS_REGISTER_GC_THREADS
    // The GC must suspend and scan every thread that executes Wasm.
    if (!s_spawned) {
        GC_allow_register_threads();
    }
#endif
    s_spawned = true;
    s_liveThreads++;

#if defined(OS_WINDOWS)
    // The stack size is only reserved, not committed. Closing the handle detaches the thread.
    HANDLE thread = reinterpret_cast<HANDLE>(_beginthreadex(nullptr, s_threadStackSize, threadMain, startData, STACK_SIZE_PARAM_IS_A_RESERVATION, nullptr));
    bool started = thread != nullptr;
    if (started) {
        CloseHandle(thread);
    }
#else
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, s_threadStackSize);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);

    pthread_t thread;
    bool started = pthread_create(&thread, &attr, threadMain, startData) == 0;
    pthread_attr_destroy(&attr);
#endif

    if (!started) {
        s_liveThreads--;
        delete startData;
        freeThreadInstance(data.result);
        return -1;
    }

    m_nextThreadId++;
    return threadId;
#else
    return -1;
#endif
}

void WASIThreads::freeThreadInstance(Instance* instance)
{
    size_t importedFunctions = 0;
    size_t importedTables = 0;
    size_t importedMemories = 0;
    size_t importedGlobals = 0;
    size_t importedTags = 0;

    for (ImportType* import : m_module->imports()) {
        switch (import->importType()) {
        case ImportType::Function:
            importedFunctions++;
            break;
        case ImportType::Table:
            importedTables++;
            break;
        case ImportType::Memory:
            importedMemories++;
            break;
        case ImportType::Global:
            importedGlobals++;
            break;
        case ImportType::Tag:
            importedTags++;
            break;
        default:
            break;
        }
    }

    m_ownedExterns.clear();

    // Only the WASI functions are cloned by spawn(), the other imports are shared.
    for (size_t i = 0; i < importedFunctions; i++) {
        if (instance->function(i)->kind() == Function::WasiFunctionKind) {
            m_ownedExterns.push_back(instance->function(i));
        }
    }

    for (size_t i = importedFunctions; i < m_module->numberOfFunctions(); i++) {
        m_ownedExterns.push_back(instance->function(i));
    }

    for (size_t i = importedTables; i < m_module->numberOfTableTypes(); i++) {
        m_ownedExterns.push_back(instance->table(i));
    }

    // Shared memories come from the main instance.
    for (size_t i = importedMemories; i < m_module->numberOfMemoryTypes(); i++) {
        if (!instance->memory(i)->isShared()) {
            m_ownedExterns.push_back(instance->memory(i));
        }
    }

    for (size_t i = importedGlobals; i < m_module->numberOfGlobalTypes(); i++) {
        m_ownedExterns.push_back(instance->global(i));
    }

    for (size_t i = importedTags; i < m_module->numberOfTagTypes(); i++) {
        m_ownedExterns.push_back(instance->tag(i));
    }

    m_store->removeInstance(instance, m_ownedExterns);
}

#if defined(OS_WINDOWS)
unsigned __stdcall WASIThreads::threadMain(void* data)
#else
void* WASIThreads::threadMain(void* data)
#endif
{
    ThreadStartData* startData = reinterpret_cast<ThreadStartData*>(data);

#ifdef WALRUS_REGISTER_GC_THREADS
    struct GC_stack_base stackBase;
    if (GC_get_stack_base(&stackBase) != GC_SUCCESS || GC_register_my_thread(&stackBase) != GC_SUCCESS) {
        fprintf(stderr, "Error: cannot register thread %d to the GC\n", startData->threadId);
        exitProcess(-1);
    }
#endif

    {
        Trap trap;
        auto trapResult = trap.run([](ExecutionState& state, void* d) {
            ThreadStartData* startData = reinterpret_cast<ThreadStartData*>(d);
            Value argv[2] = { Value(startData->threadId), Value(startData->startArg) };
            startData->startFunction->call(state, argv, nullptr);
        },
                                   startData);

        // A trap in any thread terminates the whole program.
        if (trapResult.exception) {
            fprintf(stderr, "Uncaught Exception in thread %d: %s\n", startData->threadId, trapResult.exception->message().data());
            exitProcess(-1);
        }
    }

    {
        std::lock_guard<std::mutex> guard(startData->threads->m_spawnLock);
        startData->threads->freeThreadInstance(startData->instance);
    }

    delete startData;
#ifdef WALRUS_REGISTER_GC_THREADS
    GC_unregister_my_thread();
#endif
    s_liveThreads--;
    return 0;
}

} // namespace Walrus

#endif // ENABLE_WASI
