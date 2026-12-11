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

#ifndef __WalrusWASIThreads__
#define __WalrusWASIThreads__

#ifdef ENABLE_WASI

#include "Walrus.h"
#include "runtime/Object.h"
#include <atomic>
#include <mutex>

namespace Walrus {

class Store;
class Module;
class Instance;
class ImportedFunction;

// wasi-threads: https://github.com/WebAssembly/wasi-threads
class WASIThreads {
public:
    WASIThreads(Store* store, Module* module);

    // The "wasi" "thread-spawn" import.
    ImportedFunction* spawnFunction() const { return m_spawnFunction; }

    // Must be called once the main instance exists, before any thread is spawned.
    void setMainInstance(Instance* instance, const ExternVector& imports);

    static bool hasSpawnedThreads() { return s_spawned.load(); }
    static size_t liveThreadCount() { return s_liveThreads.load(); }

    // Terminates every thread. Used by proc_exit and uncaught traps once threads exist.
    [[noreturn]] static void exitProcess(int code);

private:
    int32_t spawn(int32_t startArg);
    void freeThreadInstance(Instance* instance);
#if defined(OS_WINDOWS)
    static unsigned __stdcall threadMain(void* data);
#else
    static void* threadMain(void* data);
#endif

    Store* m_store;
    Module* m_module;
    Instance* m_mainInstance;
    ExternVector m_imports;
    ImportedFunction* m_spawnFunction;
    std::mutex m_spawnLock;
    int32_t m_nextThreadId;
    // Reused by freeThreadInstance(), so exiting threads do not each allocate a list.
    std::vector<Extern*> m_ownedExterns;

    static std::atomic<bool> s_spawned;
    static std::atomic<size_t> s_liveThreads;
};

} // namespace Walrus

#endif // ENABLE_WASI

#endif // __WalrusWASIThreads__
