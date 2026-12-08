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
#include "Walrus.h"

#include "Memory.h"
#include "Store.h"
#include "runtime/Trap.h"
#include "runtime/Instance.h"
#include "runtime/Module.h"

#if defined(OS_POSIX)
#define WALRUS_USE_MMAP
#include <sys/mman.h>
#elif defined(OS_WINDOWS)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

namespace Walrus {

DEFINE_GLOBAL_TYPE_INFO(memoryTypeInfo, MemoryKind);

Memory* Memory::createMemory(Store* store, uint64_t initialSizeInByte, uint64_t maximumSizeInByte, bool isShared, bool is64)
{
    Memory* mem = new Memory(initialSizeInByte, maximumSizeInByte, isShared, is64);
    store->appendExtern(mem);
    return mem;
}

Memory::Memory(uint64_t initialSizeInByte, uint64_t maximumSizeInByte, bool isShared, bool is64)
    : Extern(GET_GLOBAL_TYPE_INFO(memoryTypeInfo))
    , m_sizeInByte(initialSizeInByte)
    , m_reservedSizeInByte(0)
    , m_maximumSizeInByte(maximumSizeInByte)
    , m_buffer(nullptr)
    , m_targetBuffers(nullptr)
    , m_isShared(isShared)
    , m_is64(is64)
{
    RELEASE_ASSERT(initialSizeInByte <= std::numeric_limits<size_t>::max());
#if defined(WALRUS_USE_MMAP)
    if (m_maximumSizeInByte) {
#ifndef WALRUS_32_MEMORY_INITIAL_MMAP_RESERVED_ADDRESS_SIZE
#define WALRUS_32_MEMORY_INITIAL_MMAP_RESERVED_ADDRESS_SIZE (1024 * 1024 * 64)
#endif
#ifndef WALRUS_64_MEMORY_INITIAL_MMAP_RESERVED_ADDRESS_SIZE
#define WALRUS_64_MEMORY_INITIAL_MMAP_RESERVED_ADDRESS_SIZE (1024 * 1024 * 512)
#endif
        uint64_t initialReservedSize =
#if defined(WALRUS_32)
            WALRUS_32_MEMORY_INITIAL_MMAP_RESERVED_ADDRESS_SIZE;
#else
            WALRUS_64_MEMORY_INITIAL_MMAP_RESERVED_ADDRESS_SIZE;
#endif
        m_reservedSizeInByte = std::min(std::max(initialReservedSize, initialSizeInByte), m_maximumSizeInByte);
        m_buffer = reinterpret_cast<uint8_t*>(MAP_FAILED);
        // Other threads keep using the buffer address, so a shared memory never moves.
        // If the whole range cannot be reserved, growing beyond the reservation fails instead.
        if (m_isShared && m_maximumSizeInByte > m_reservedSizeInByte && m_maximumSizeInByte <= std::numeric_limits<size_t>::max()) {
            m_buffer = reinterpret_cast<uint8_t*>(mmap(NULL, m_maximumSizeInByte, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
            if (m_buffer != MAP_FAILED) {
                m_reservedSizeInByte = m_maximumSizeInByte;
            }
        }
        if (m_buffer == MAP_FAILED) {
            m_buffer = reinterpret_cast<uint8_t*>(mmap(NULL, m_reservedSizeInByte, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
        }
        if (UNLIKELY(m_buffer == MAP_FAILED)) {
            Trap::throwException("memory allocation failed");
        }
        if (UNLIKELY(mprotect(m_buffer, initialSizeInByte, (PROT_READ | PROT_WRITE)) != 0)) {
            munmap(m_buffer, m_reservedSizeInByte);
            m_buffer = nullptr;
            Trap::throwException("memory allocation failed");
        }
    } else {
        m_reservedSizeInByte = 0;
        m_buffer = nullptr;
    }
#else
    if (m_isShared) {
        if (m_maximumSizeInByte) {
            // Other threads keep using the buffer address, so a shared memory reserves its address range once and never moves.
            // If the maximum size cannot be reserved, try half of it, and growing beyond the reservation fails instead.
            uint64_t reserveSize = std::min<uint64_t>(m_maximumSizeInByte, std::numeric_limits<size_t>::max() / s_memoryPageSize * s_memoryPageSize);
            while (reserveSize >= initialSizeInByte && reserveSize > 0) {
                m_buffer = reinterpret_cast<uint8_t*>(VirtualAlloc(nullptr, static_cast<size_t>(reserveSize), MEM_RESERVE, PAGE_NOACCESS));
                if (m_buffer) {
                    break;
                }
                reserveSize = reserveSize / 2 / s_memoryPageSize * s_memoryPageSize;
            }

            if (UNLIKELY(m_buffer == nullptr)) {
                Trap::throwException("memory allocation failed");
            }
            m_reservedSizeInByte = reserveSize;

            // Committed pages are zero-filled.
            if (initialSizeInByte > 0 && UNLIKELY(VirtualAlloc(m_buffer, static_cast<size_t>(initialSizeInByte), MEM_COMMIT, PAGE_READWRITE) == nullptr)) {
                VirtualFree(m_buffer, 0, MEM_RELEASE);
                m_buffer = nullptr;
                Trap::throwException("memory allocation failed");
            }
        }
    } else {
        m_buffer = reinterpret_cast<uint8_t*>(calloc(1, initialSizeInByte));
        m_reservedSizeInByte = initialSizeInByte;
        if (UNLIKELY(m_buffer == nullptr)) {
            Trap::throwException("memory allocation failed");
        }
    }
#endif
}

Memory::~Memory()
{
#if defined(WALRUS_USE_MMAP)
    if (m_buffer) {
        munmap(m_buffer, m_reservedSizeInByte);
    }
#else
    if (m_isShared) {
        if (m_buffer) {
            VirtualFree(m_buffer, 0, MEM_RELEASE);
        }
        return;
    }

    ASSERT(!!m_buffer);
    free(m_buffer);
#endif
}

bool Memory::grow(uint64_t growSizeInByte, uint64_t* oldSizeInByte)
{
    std::unique_lock<std::mutex> lock(m_sharedLock, std::defer_lock);
    if (m_isShared) {
        lock.lock();
    }

    if (oldSizeInByte) {
        *oldSizeInByte = m_sizeInByte;
    }

    uint64_t newSizeInByte = growSizeInByte + m_sizeInByte;
    if (newSizeInByte > m_sizeInByte && newSizeInByte <= m_maximumSizeInByte) {
#if defined(WALRUS_USE_MMAP)
        if (newSizeInByte <= m_reservedSizeInByte) {
            if (UNLIKELY(mprotect(m_buffer + m_sizeInByte, growSizeInByte, (PROT_READ | PROT_WRITE)) != 0)) {
                return false;
            }
            m_sizeInByte = newSizeInByte;
        } else if (m_isShared) {
            return false;
        } else {
            auto newReservedSizeInByte = std::min(newSizeInByte * 2, m_maximumSizeInByte);
            auto newBuffer = reinterpret_cast<uint8_t*>(mmap(NULL, newReservedSizeInByte, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
            if (MAP_FAILED == newBuffer) {
                return false;
            }
            if (UNLIKELY(mprotect(newBuffer, newSizeInByte, (PROT_READ | PROT_WRITE)) != 0)) {
                munmap(newBuffer, newReservedSizeInByte);
                return false;
            }

            // Slower copy than memcpy, but reduces the memory peak increase.
            uint64_t* bufferEnd = reinterpret_cast<uint64_t*>(m_buffer + m_sizeInByte);
            uint64_t* src = reinterpret_cast<uint64_t*>(m_buffer);
            uint64_t* dst = reinterpret_cast<uint64_t*>(newBuffer);

            while (true) {
                // Copy 1MByte segments.
                uint64_t* end = src + ((1024 * 1024) / sizeof(uint64_t));

                if (end >= bufferEnd) {
                    break;
                }

                uint64_t* start = src;
                do {
                    // Avoid writing zero pages, which forces allocating memory.
                    if (*src != 0)
                        *dst = *src;
                    src++;
                    dst++;
                } while (src < end);

                // Unmap the segment.
                munmap(start, 1024 * 1024);
            }

            uint8_t* start = reinterpret_cast<uint8_t*>(src);
            while (src < bufferEnd) {
                if (*src != 0)
                    *dst = *src;
                src++;
                dst++;
            }
            munmap(start, reinterpret_cast<uint8_t*>(bufferEnd) - start);

            m_buffer = newBuffer;
            m_sizeInByte = newSizeInByte;
            m_reservedSizeInByte = newReservedSizeInByte;
        }
#else
        if (m_isShared) {
            if (newSizeInByte > m_reservedSizeInByte) {
                return false;
            }

            if (UNLIKELY(VirtualAlloc(m_buffer + m_sizeInByte, static_cast<size_t>(growSizeInByte), MEM_COMMIT, PAGE_READWRITE) == nullptr)) {
                return false;
            }
            m_sizeInByte = newSizeInByte;
        } else {
            uint8_t* newBuffer = reinterpret_cast<uint8_t*>(calloc(1, newSizeInByte));
            if (newBuffer == nullptr || newSizeInByte >= std::numeric_limits<size_t>::max()) {
                return false;
            }
            m_reservedSizeInByte = newSizeInByte;
            memcpy(newBuffer, m_buffer, m_sizeInByte);
            free(m_buffer);
            m_buffer = newBuffer;
            m_sizeInByte = newSizeInByte;
        }
#endif

        TargetBuffer* targetBuffer = m_targetBuffers;
        size_t sizeInByteM1 = sizeInByte() > 0 ? sizeInByte() - 1 : 0;
        size_t sizeInByteM3 = sizeInByte() > 0 ? sizeInByte() - 3 : 0;
        size_t sizeInByteM7 = sizeInByte() > 0 ? sizeInByte() - 7 : 0;
        size_t sizeInByteM15 = sizeInByte() > 0 ? sizeInByte() - 15 : 0;

        while (targetBuffer != nullptr) {
            targetBuffer->sizeInByte = sizeInByte();
            targetBuffer->sizeInByteM1 = sizeInByteM1;
            targetBuffer->sizeInByteM3 = sizeInByteM3;
            targetBuffer->sizeInByteM7 = sizeInByteM7;
            targetBuffer->sizeInByteM15 = sizeInByteM15;
            targetBuffer->buffer = buffer();
            targetBuffer = targetBuffer->next;
        }
        return true;
    } else if (newSizeInByte == m_sizeInByte) {
        return true;
    }
    return false;
}

void Memory::throwRangeException(ExecutionState& state, uint32_t offset, uint32_t addend, uint32_t size) const
{
    std::string str = "out of bounds memory access: access at ";
    str += std::to_string(offset + addend);
    str += "+";
    str += std::to_string(size);
    Trap::throwException(str);
}

template <class T>
class ReverseArrayIterator {
public:
    ReverseArrayIterator(T* ptr)
        : _ptr(ptr)
    {
    }
    operator T*()
    {
        return _ptr;
    }
    void operator++()
    {
        --_ptr;
    }
    T operator*()
    {
        return *_ptr;
    }
    bool operator!=(ReverseArrayIterator& rhs)
    {
        return _ptr != rhs._ptr;
    }

private:
    T* _ptr;
};

void Memory::init(ExecutionState& state, DataSegment* source, uint64_t dstStart, uint32_t srcStart, uint32_t srcSize)
{
    if (!is64()) {
        checkAccess(state, dstStart, srcSize);
    } else {
        checkAccessM64(state, dstStart, srcSize);
    }

    if (srcStart > source->sizeInByte() || srcSize > source->sizeInByte() - srcStart) {
        throwRangeException(state, srcStart, srcStart + srcSize, srcSize);
    }

    this->initMemory(source, dstStart, srcStart, srcSize);
}

void Memory::copy(ExecutionState& state, uint64_t dstStart, uint64_t srcStart, uint64_t size, Memory* dstMem)
{
    if (!is64()) {
        checkAccess(state, srcStart, size);
    } else {
        checkAccessM64(state, srcStart, size);
    }

    if (dstMem == nullptr) {
        if (!is64()) {
            checkAccess(state, dstStart, size);
        } else {
            checkAccessM64(state, dstStart, size);
        }
    } else if (!dstMem->is64()) {
        dstMem->checkAccess(state, dstStart, size);
    } else {
        dstMem->checkAccessM64(state, dstStart, size);
    }

    this->copyMemory(dstMem, dstStart, srcStart, size);
}

void Memory::fill(ExecutionState& state, uint64_t start, uint8_t value, uint64_t size)
{
    if (!is64()) {
        checkAccess(state, start, size);
    } else {
        checkAccessM64(state, start, size);
    }

    this->fillMemory(start, value, size);
}

void Memory::initMemory(DataSegment* source, size_t dstStart, uint32_t srcStart, uint32_t srcSize)
{
    auto data = source->data();
    std::copy(data + srcStart, data + srcStart + srcSize,
#if defined(WALRUS_BIG_ENDIAN)
        ReverseArrayIterator(m_buffer + m_sizeInByte - 1)
#else
              m_buffer + dstStart);
#endif
}

void Memory::copyMemory(Memory* dstMemory, size_t dstStart, size_t srcStart, size_t size)
{
#if defined(WALRUS_BIG_ENDIAN)
    auto srcBegin = m_buffer + m_sizeInByte + srcStart - size;
    auto dstBegin = dstMemory->m_buffer + dstMemory->m_sizeInByte + dstStart - size;
#else
    auto srcBegin = this->m_buffer + srcStart;
    auto dstBegin = dstMemory->m_buffer + dstStart;
#endif
    auto srcEnd = srcBegin + size;
    auto dstEnd = dstBegin + size;
    if (srcBegin < dstBegin) {
        std::move_backward(srcBegin, srcEnd, dstEnd);
    } else {
        std::move(srcBegin, srcEnd, dstBegin);
    }
}

void Memory::fillMemory(size_t start, uint8_t value, size_t size)
{
#if defined(WALRUS_BIG_ENDIAN)
    std::fill(m_buffer + m_sizeInByte - start - size, m_buffer + m_sizeInByte - start, value);
#else
    std::fill(m_buffer + start, m_buffer + start + size, value);
#endif
}

void Memory::TargetBuffer::enque(Memory* memory)
{
    std::unique_lock<std::mutex> lock(memory->m_sharedLock, std::defer_lock);
    if (memory->isShared()) {
        lock.lock();
    }

    next = memory->m_targetBuffers;
    buffer = memory->buffer();
    sizeInByte = memory->sizeInByte();
    sizeInByteM1 = sizeInByte > 0 ? sizeInByte - 1 : 0;
    sizeInByteM3 = sizeInByte > 0 ? sizeInByte - 3 : 0;
    sizeInByteM7 = sizeInByte > 0 ? sizeInByte - 7 : 0;
    sizeInByteM15 = sizeInByte > 0 ? sizeInByte - 15 : 0;

    memory->m_targetBuffers = this;
}

void Memory::TargetBuffer::deque(Memory* memory)
{
    // Cache is not initialized.
    if (sizeInByte == ~(size_t)0) {
        return;
    }

    std::unique_lock<std::mutex> lock(memory->m_sharedLock, std::defer_lock);
    if (memory->isShared()) {
        lock.lock();
    }

    TargetBuffer* current = memory->m_targetBuffers;

    if (current == this) {
        memory->m_targetBuffers = next;
        return;
    }

    while (true) {
        ASSERT(current != nullptr && current->next != nullptr);

        if (current->next == this) {
            current->next = next;
            return;
        }

        current = current->next;
    }
}

void Memory::checkAtomicAccess(ExecutionState& state, uint32_t offset, uint32_t size, uint32_t addend) const
{
    checkAccess(state, offset, size, addend);
    if (UNLIKELY((offset + addend) % size != 0)) {
        Trap::throwException("unaligned atomic");
    }
}

void Memory::checkAtomicAccessM64(ExecutionState& state, uint64_t offset, uint64_t size, uint64_t addend) const
{
    checkAccessM64(state, offset, size, addend);
    if (UNLIKELY((offset + addend) % size != 0)) {
        Trap::throwException("unaligned atomic");
    }
}

void Memory::throwUnsharedMemoryException(ExecutionState& state) const
{
    Trap::throwException("expected shared memory");
}
} // namespace Walrus
