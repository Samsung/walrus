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

#ifndef __WalrusByteCode__
#define __WalrusByteCode__

#include "runtime/Module.h"

#if !defined(NDEBUG)
#include <cinttypes>

#define DUMP_BYTECODE_OFFSET(name) \
    printf(#name ": %" PRIu32 " ", (uint32_t)m_##name);
#endif

namespace Walrus {

class FunctionType;

#if defined(NDEBUG)
#define F_NOP(F)
#define IF_DEBUG_ENABLED(x)
#else /* !NDEBUG */
#define F_NOP(F) F(Nop)
#define IF_DEBUG_ENABLED(x) x
#endif /* NDEBUG */

#if defined(WALRUS_PROFILER)
#define F_PROFILE(F) F(ProfileBlock)
#else
#define F_PROFILE(F)
#endif

#define FOR_EACH_BYTECODE_OP(F) \
    F_NOP(F)                    \
    F_PROFILE(F)                \
    F(Unreachable)              \
    F(Throw)                    \
    F(ThrowRef)                 \
    F(End)                      \
    F(BrTable)                  \
    F(Call)                     \
    F(CallIndirect)             \
    F(CallIndirectM64)          \
    F(CallRef)                  \
    F(ReturnCall)               \
    F(ReturnCallIndirect)       \
    F(ReturnCallIndirectM64)    \
    F(ReturnCallRef)            \
    F(Select)                   \
    F(MemorySize)               \
    F(MemorySizeM64)            \
    F(MemoryGrow)               \
    F(MemoryGrowM64)            \
    F(MemoryInit)               \
    F(MemoryInitM64)            \
    F(DataDrop)                 \
    F(MemoryCopy)               \
    F(MemoryCopyM64)            \
    F(MemoryCopyM64M32)         \
    F(MemoryCopyM32M64)         \
    F(MemoryFill)               \
    F(MemoryFillM64)            \
    F(TableInit)                \
    F(TableInitM64)             \
    F(ElemDrop)                 \
    F(TableCopy)                \
    F(TableCopyM64)             \
    F(TableCopyM64M32)          \
    F(TableCopyM32M64)          \
    F(TableGet)                 \
    F(TableGetM64)              \
    F(TableSet)                 \
    F(TableSetM64)              \
    F(TableGrow)                \
    F(TableGrowM64)             \
    F(TableSize)                \
    F(TableSizeM64)             \
    F(TableFill)                \
    F(TableFillM64)             \
    F(RefFunc)                  \
    F(MoveI32)                  \
    F(MoveF32)                  \
    F(MoveI64)                  \
    F(MoveF64)                  \
    F(MoveV128)                 \
    F(Jump)                     \
    F(JumpIfTrue)               \
    F(JumpIfFalse)              \
    F(JumpIfNull)               \
    F(JumpIfNonNull)            \
    F(JumpIfCastGeneric)        \
    F(JumpIfCastDefined)        \
    F(GlobalGet32)              \
    F(GlobalGet64)              \
    F(GlobalGet128)             \
    F(GlobalSet32)              \
    F(GlobalSet64)              \
    F(GlobalSet128)             \
    F(Const32)                  \
    F(Const64)                  \
    F(Const128)                 \
    F(Load32)                   \
    F(Load32M64)                \
    F(Load64)                   \
    F(Load64M64)                \
    F(Store32)                  \
    F(Store32M64)               \
    F(Store64)                  \
    F(Store64M64)               \
    F(RefAsNonNull)             \
    F(RefCastGeneric)           \
    F(RefCastDefined)           \
    F(RefTestGeneric)           \
    F(RefTestDefined)           \
    F(RefI31)                   \
    F(I31GetS)                  \
    F(I31GetU)                  \
    F(ArrayNew)                 \
    F(ArrayNewDefault)          \
    F(ArrayNewFixed)            \
    F(ArrayNewData)             \
    F(ArrayNewElem)             \
    F(ArrayFill)                \
    F(ArrayCopy)                \
    F(ArrayInitData)            \
    F(ArrayInitElem)            \
    F(ArrayGet)                 \
    F(ArraySet)                 \
    F(ArrayLen)                 \
    F(StructNew)                \
    F(StructNewDefault)         \
    F(StructGet)                \
    F(StructSet)                \
    F(FillOpcodeTable)

#define FOR_EACH_BYTECODE_MEMIDX_OP(F) \
    F(I32LoadMemIdx)                   \
    F(I64LoadMemIdx)                   \
    F(F32LoadMemIdx)                   \
    F(F64LoadMemIdx)                   \
    F(I32Load8SMemIdx)                 \
    F(I32Load8UMemIdx)                 \
    F(I32Load16SMemIdx)                \
    F(I32Load16UMemIdx)                \
    F(I64Load8SMemIdx)                 \
    F(I64Load8UMemIdx)                 \
    F(I64Load16UMemIdx)                \
    F(I64Load16SMemIdx)                \
    F(I64Load32SMemIdx)                \
    F(I64Load32UMemIdx)                \
    F(V128LoadMemIdx)                  \
    F(V128Load8X8SMemIdx)              \
    F(V128Load8X8UMemIdx)              \
    F(V128Load16X4SMemIdx)             \
    F(V128Load16X4UMemIdx)             \
    F(V128Load32X2SMemIdx)             \
    F(V128Load32X2UMemIdx)             \
    F(V128Load8SplatMemIdx)            \
    F(V128Load16SplatMemIdx)           \
    F(V128Load32SplatMemIdx)           \
    F(V128Load64SplatMemIdx)           \
    F(V128Load64LaneMemIdx)            \
    F(V128Load32LaneMemIdx)            \
    F(V128Load16LaneMemIdx)            \
    F(V128Load8LaneMemIdx)             \
    F(V128Store8LaneMemIdx)            \
    F(V128Store16LaneMemIdx)           \
    F(V128Store32LaneMemIdx)           \
    F(V128Store64LaneMemIdx)           \
    F(V128Load32ZeroMemIdx)            \
    F(V128Load64ZeroMemIdx)            \
    F(I32StoreMemIdx)                  \
    F(I64StoreMemIdx)                  \
    F(I32Store8MemIdx)                 \
    F(I32Store16MemIdx)                \
    F(I64Store8MemIdx)                 \
    F(I64Store16MemIdx)                \
    F(I64Store32MemIdx)                \
    F(V128StoreMemIdx)                 \
    F(MemoryAtomicNotifyMemIdx)        \
    F(MemoryAtomicWait32MemIdx)        \
    F(MemoryAtomicWait64MemIdx)        \
    F(I32AtomicLoadMemIdx)             \
    F(I64AtomicLoadMemIdx)             \
    F(I32AtomicLoad8UMemIdx)           \
    F(I32AtomicLoad16UMemIdx)          \
    F(I64AtomicLoad8UMemIdx)           \
    F(I64AtomicLoad16UMemIdx)          \
    F(I64AtomicLoad32UMemIdx)          \
    F(I32AtomicStoreMemIdx)            \
    F(I64AtomicStoreMemIdx)            \
    F(I32AtomicStore8MemIdx)           \
    F(I32AtomicStore16MemIdx)          \
    F(I64AtomicStore8MemIdx)           \
    F(I64AtomicStore16MemIdx)          \
    F(I64AtomicStore32MemIdx)          \
    F(I32AtomicRmwAddMemIdx)           \
    F(I64AtomicRmwAddMemIdx)           \
    F(I32AtomicRmw8AddUMemIdx)         \
    F(I32AtomicRmw16AddUMemIdx)        \
    F(I64AtomicRmw8AddUMemIdx)         \
    F(I64AtomicRmw16AddUMemIdx)        \
    F(I64AtomicRmw32AddUMemIdx)        \
    F(I32AtomicRmwSubMemIdx)           \
    F(I64AtomicRmwSubMemIdx)           \
    F(I32AtomicRmw8SubUMemIdx)         \
    F(I32AtomicRmw16SubUMemIdx)        \
    F(I64AtomicRmw8SubUMemIdx)         \
    F(I64AtomicRmw16SubUMemIdx)        \
    F(I64AtomicRmw32SubUMemIdx)        \
    F(I32AtomicRmwAndMemIdx)           \
    F(I64AtomicRmwAndMemIdx)           \
    F(I32AtomicRmw8AndUMemIdx)         \
    F(I32AtomicRmw16AndUMemIdx)        \
    F(I64AtomicRmw8AndUMemIdx)         \
    F(I64AtomicRmw16AndUMemIdx)        \
    F(I64AtomicRmw32AndUMemIdx)        \
    F(I32AtomicRmwOrMemIdx)            \
    F(I64AtomicRmwOrMemIdx)            \
    F(I32AtomicRmw8OrUMemIdx)          \
    F(I32AtomicRmw16OrUMemIdx)         \
    F(I64AtomicRmw8OrUMemIdx)          \
    F(I64AtomicRmw16OrUMemIdx)         \
    F(I64AtomicRmw32OrUMemIdx)         \
    F(I32AtomicRmwXorMemIdx)           \
    F(I64AtomicRmwXorMemIdx)           \
    F(I32AtomicRmw8XorUMemIdx)         \
    F(I32AtomicRmw16XorUMemIdx)        \
    F(I64AtomicRmw8XorUMemIdx)         \
    F(I64AtomicRmw16XorUMemIdx)        \
    F(I64AtomicRmw32XorUMemIdx)        \
    F(I32AtomicRmwXchgMemIdx)          \
    F(I64AtomicRmwXchgMemIdx)          \
    F(I32AtomicRmw8XchgUMemIdx)        \
    F(I32AtomicRmw16XchgUMemIdx)       \
    F(I64AtomicRmw8XchgUMemIdx)        \
    F(I64AtomicRmw16XchgUMemIdx)       \
    F(I64AtomicRmw32XchgUMemIdx)       \
    F(I32AtomicRmwCmpxchgMemIdx)       \
    F(I64AtomicRmwCmpxchgMemIdx)       \
    F(I32AtomicRmw8CmpxchgUMemIdx)     \
    F(I32AtomicRmw16CmpxchgUMemIdx)    \
    F(I64AtomicRmw8CmpxchgUMemIdx)     \
    F(I64AtomicRmw16CmpxchgUMemIdx)    \
    F(I64AtomicRmw32CmpxchgUMemIdx)

#define FOR_EACH_BYTECODE_MEMIDX_M64_OP(F) \
    F(I32LoadMemIdxM64)                    \
    F(I64LoadMemIdxM64)                    \
    F(F32LoadMemIdxM64)                    \
    F(F64LoadMemIdxM64)                    \
    F(I32Load8SMemIdxM64)                  \
    F(I32Load8UMemIdxM64)                  \
    F(I32Load16SMemIdxM64)                 \
    F(I32Load16UMemIdxM64)                 \
    F(I64Load8SMemIdxM64)                  \
    F(I64Load8UMemIdxM64)                  \
    F(I64Load16UMemIdxM64)                 \
    F(I64Load16SMemIdxM64)                 \
    F(I64Load32SMemIdxM64)                 \
    F(I64Load32UMemIdxM64)                 \
    F(I32StoreMemIdxM64)                   \
    F(I64StoreMemIdxM64)                   \
    F(I32Store8MemIdxM64)                  \
    F(I32Store16MemIdxM64)                 \
    F(I64Store8MemIdxM64)                  \
    F(I64Store16MemIdxM64)                 \
    F(I64Store32MemIdxM64)                 \
    F(V128LoadMemIdxM64)                   \
    F(V128StoreMemIdxM64)                  \
    F(V128Load8X8SMemIdxM64)               \
    F(V128Load8X8UMemIdxM64)               \
    F(V128Load16X4SMemIdxM64)              \
    F(V128Load16X4UMemIdxM64)              \
    F(V128Load32X2SMemIdxM64)              \
    F(V128Load32X2UMemIdxM64)              \
    F(V128Load8SplatMemIdxM64)             \
    F(V128Load16SplatMemIdxM64)            \
    F(V128Load32SplatMemIdxM64)            \
    F(V128Load64SplatMemIdxM64)            \
    F(V128Load64LaneMemIdxM64)             \
    F(V128Load32LaneMemIdxM64)             \
    F(V128Load16LaneMemIdxM64)             \
    F(V128Load8LaneMemIdxM64)              \
    F(V128Store8LaneMemIdxM64)             \
    F(V128Store16LaneMemIdxM64)            \
    F(V128Store32LaneMemIdxM64)            \
    F(V128Store64LaneMemIdxM64)            \
    F(V128Load32ZeroMemIdxM64)             \
    F(V128Load64ZeroMemIdxM64)             \
    F(MemoryAtomicNotifyMemIdxM64)         \
    F(MemoryAtomicWait32MemIdxM64)         \
    F(MemoryAtomicWait64MemIdxM64)         \
    F(I32AtomicLoadMemIdxM64)              \
    F(I64AtomicLoadMemIdxM64)              \
    F(I32AtomicLoad8UMemIdxM64)            \
    F(I32AtomicLoad16UMemIdxM64)           \
    F(I64AtomicLoad8UMemIdxM64)            \
    F(I64AtomicLoad16UMemIdxM64)           \
    F(I64AtomicLoad32UMemIdxM64)           \
    F(I32AtomicStoreMemIdxM64)             \
    F(I64AtomicStoreMemIdxM64)             \
    F(I32AtomicStore8MemIdxM64)            \
    F(I32AtomicStore16MemIdxM64)           \
    F(I64AtomicStore8MemIdxM64)            \
    F(I64AtomicStore16MemIdxM64)           \
    F(I64AtomicStore32MemIdxM64)           \
    F(I32AtomicRmwAddMemIdxM64)            \
    F(I64AtomicRmwAddMemIdxM64)            \
    F(I32AtomicRmw8AddUMemIdxM64)          \
    F(I32AtomicRmw16AddUMemIdxM64)         \
    F(I64AtomicRmw8AddUMemIdxM64)          \
    F(I64AtomicRmw16AddUMemIdxM64)         \
    F(I64AtomicRmw32AddUMemIdxM64)         \
    F(I32AtomicRmwSubMemIdxM64)            \
    F(I64AtomicRmwSubMemIdxM64)            \
    F(I32AtomicRmw8SubUMemIdxM64)          \
    F(I32AtomicRmw16SubUMemIdxM64)         \
    F(I64AtomicRmw8SubUMemIdxM64)          \
    F(I64AtomicRmw16SubUMemIdxM64)         \
    F(I64AtomicRmw32SubUMemIdxM64)         \
    F(I32AtomicRmwAndMemIdxM64)            \
    F(I64AtomicRmwAndMemIdxM64)            \
    F(I32AtomicRmw8AndUMemIdxM64)          \
    F(I32AtomicRmw16AndUMemIdxM64)         \
    F(I64AtomicRmw8AndUMemIdxM64)          \
    F(I64AtomicRmw16AndUMemIdxM64)         \
    F(I64AtomicRmw32AndUMemIdxM64)         \
    F(I32AtomicRmwOrMemIdxM64)             \
    F(I64AtomicRmwOrMemIdxM64)             \
    F(I32AtomicRmw8OrUMemIdxM64)           \
    F(I32AtomicRmw16OrUMemIdxM64)          \
    F(I64AtomicRmw8OrUMemIdxM64)           \
    F(I64AtomicRmw16OrUMemIdxM64)          \
    F(I64AtomicRmw32OrUMemIdxM64)          \
    F(I32AtomicRmwXorMemIdxM64)            \
    F(I64AtomicRmwXorMemIdxM64)            \
    F(I32AtomicRmw8XorUMemIdxM64)          \
    F(I32AtomicRmw16XorUMemIdxM64)         \
    F(I64AtomicRmw8XorUMemIdxM64)          \
    F(I64AtomicRmw16XorUMemIdxM64)         \
    F(I64AtomicRmw32XorUMemIdxM64)         \
    F(I32AtomicRmwXchgMemIdxM64)           \
    F(I64AtomicRmwXchgMemIdxM64)           \
    F(I32AtomicRmw8XchgUMemIdxM64)         \
    F(I32AtomicRmw16XchgUMemIdxM64)        \
    F(I64AtomicRmw8XchgUMemIdxM64)         \
    F(I64AtomicRmw16XchgUMemIdxM64)        \
    F(I64AtomicRmw32XchgUMemIdxM64)        \
    F(I32AtomicRmwCmpxchgMemIdxM64)        \
    F(I64AtomicRmwCmpxchgMemIdxM64)        \
    F(I32AtomicRmw8CmpxchgUMemIdxM64)      \
    F(I32AtomicRmw16CmpxchgUMemIdxM64)     \
    F(I64AtomicRmw8CmpxchgUMemIdxM64)      \
    F(I64AtomicRmw16CmpxchgUMemIdxM64)     \
    F(I64AtomicRmw32CmpxchgUMemIdxM64)

#define FOR_EACH_BYTECODE_BINARY_OP(F)            \
    F(I32Add, add, int32_t, int32_t)              \
    F(I32Sub, sub, int32_t, int32_t)              \
    F(I32Mul, mul, int32_t, int32_t)              \
    F(I32DivS, intDiv, int32_t, int32_t)          \
    F(I32DivU, intDiv, uint32_t, uint32_t)        \
    F(I32RemS, intRem, int32_t, int32_t)          \
    F(I32RemU, intRem, uint32_t, uint32_t)        \
    F(I32And, intAnd, int32_t, int32_t)           \
    F(I32Or, intOr, int32_t, int32_t)             \
    F(I32Xor, intXor, int32_t, int32_t)           \
    F(I32Shl, intShl, int32_t, int32_t)           \
    F(I32ShrS, intShr, int32_t, int32_t)          \
    F(I32ShrU, intShr, uint32_t, uint32_t)        \
    F(I32Rotl, intRotl, uint32_t, uint32_t)       \
    F(I32Rotr, intRotr, uint32_t, uint32_t)       \
    F(I32Eq, eq, int32_t, int32_t)                \
    F(I32Ne, ne, int32_t, int32_t)                \
    F(I32LtS, lt, int32_t, int32_t)               \
    F(I32LtU, lt, uint32_t, uint32_t)             \
    F(I32LeS, le, int32_t, int32_t)               \
    F(I32LeU, le, uint32_t, uint32_t)             \
    F(I32GtS, gt, int32_t, int32_t)               \
    F(I32GtU, gt, uint32_t, uint32_t)             \
    F(I32GeS, ge, int32_t, int32_t)               \
    F(I32GeU, ge, uint32_t, uint32_t)             \
    F(F32Add, add, float, float)                  \
    F(F32Sub, sub, float, float)                  \
    F(F32Mul, mul, float, float)                  \
    F(F32Div, floatDiv, float, float)             \
    F(F32Max, floatMax, float, float)             \
    F(F32Min, floatMin, float, float)             \
    F(F32Copysign, floatCopysign, float, float)   \
    F(F32Eq, eq, float, int32_t)                  \
    F(F32Ne, ne, float, int32_t)                  \
    F(F32Lt, lt, float, int32_t)                  \
    F(F32Le, le, float, int32_t)                  \
    F(F32Gt, gt, float, int32_t)                  \
    F(F32Ge, ge, float, int32_t)                  \
    F(I64Add, add, int64_t, int64_t)              \
    F(I64Sub, sub, int64_t, int64_t)              \
    F(I64Mul, mul, int64_t, int64_t)              \
    F(I64DivS, intDiv, int64_t, int64_t)          \
    F(I64DivU, intDiv, uint64_t, uint64_t)        \
    F(I64RemS, intRem, int64_t, int64_t)          \
    F(I64RemU, intRem, uint64_t, uint64_t)        \
    F(I64And, intAnd, int64_t, int64_t)           \
    F(I64Or, intOr, int64_t, int64_t)             \
    F(I64Xor, intXor, int64_t, int64_t)           \
    F(I64Shl, intShl, int64_t, int64_t)           \
    F(I64ShrS, intShr, int64_t, int64_t)          \
    F(I64ShrU, intShr, uint64_t, uint64_t)        \
    F(I64Rotl, intRotl, uint64_t, uint64_t)       \
    F(I64Rotr, intRotr, uint64_t, uint64_t)       \
    F(I64Eq, eq, int64_t, int32_t)                \
    F(I64Ne, ne, int64_t, int32_t)                \
    F(I64LtS, lt, int64_t, int32_t)               \
    F(I64LtU, lt, uint64_t, uint32_t)             \
    F(I64LeS, le, int64_t, int32_t)               \
    F(I64LeU, le, uint64_t, uint32_t)             \
    F(I64GtS, gt, int64_t, int32_t)               \
    F(I64GtU, gt, uint64_t, uint32_t)             \
    F(I64GeS, ge, int64_t, int32_t)               \
    F(I64GeU, ge, uint64_t, uint32_t)             \
    F(F64Add, add, double, double)                \
    F(F64Sub, sub, double, double)                \
    F(F64Mul, mul, double, double)                \
    F(F64Div, floatDiv, double, double)           \
    F(F64Max, floatMax, double, double)           \
    F(F64Min, floatMin, double, double)           \
    F(F64Copysign, floatCopysign, double, double) \
    F(F64Eq, eq, double, int32_t)                 \
    F(F64Ne, ne, double, int32_t)                 \
    F(F64Lt, lt, double, int32_t)                 \
    F(F64Le, le, double, int32_t)                 \
    F(F64Gt, gt, double, int32_t)                 \
    F(F64Ge, ge, double, int32_t)

#define FOR_EACH_BYTECODE_UNARY_OP(F)   \
    F(I32Clz, clz, uint32_t)            \
    F(I32Ctz, ctz, uint32_t)            \
    F(I32Popcnt, popCount, uint32_t)    \
    F(I32Eqz, intEqz, uint32_t)         \
    F(F32Sqrt, floatSqrt, float)        \
    F(F32Ceil, floatCeil, float)        \
    F(F32Floor, floatFloor, float)      \
    F(F32Trunc, floatTrunc, float)      \
    F(F32Nearest, floatNearest, float)  \
    F(F32Abs, floatAbs, float)          \
    F(F32Neg, floatNeg, float)          \
    F(I64Clz, clz, uint64_t)            \
    F(I64Ctz, ctz, uint64_t)            \
    F(I64Popcnt, popCount, uint64_t)    \
    F(I64Eqz, intEqz, uint64_t)         \
    F(F64Sqrt, floatSqrt, double)       \
    F(F64Ceil, floatCeil, double)       \
    F(F64Floor, floatFloor, double)     \
    F(F64Trunc, floatTrunc, double)     \
    F(F64Nearest, floatNearest, double) \
    F(F64Abs, floatAbs, double)         \
    F(F64Neg, floatNeg, double)

#define FOR_EACH_BYTECODE_UNARY_OP_2(F)                                 \
    F(I64Extend8S, intExtend, uint64_t, uint64_t, uint64_t, 7)          \
    F(I64Extend16S, intExtend, uint64_t, uint64_t, uint64_t, 15)        \
    F(I64Extend32S, intExtend, uint64_t, uint64_t, uint64_t, 31)        \
    F(I32Extend8S, intExtend, uint32_t, uint32_t, uint32_t, 7)          \
    F(I32Extend16S, intExtend, uint32_t, uint32_t, uint32_t, 15)        \
    F(I32WrapI64, doConvert, uint64_t, uint32_t, uint32_t, uint64_t)    \
    F(I32TruncF32S, doConvert, float, int32_t, int32_t, float)          \
    F(I32TruncF32U, doConvert, float, uint32_t, uint32_t, float)        \
    F(I32TruncF64S, doConvert, double, int32_t, int32_t, double)        \
    F(I32TruncF64U, doConvert, double, uint32_t, uint32_t, double)      \
    F(I64TruncF32S, doConvert, float, int64_t, int64_t, float)          \
    F(I64TruncF32U, doConvert, float, uint64_t, uint64_t, float)        \
    F(I64TruncF64S, doConvert, double, int64_t, int64_t, double)        \
    F(I64TruncF64U, doConvert, double, uint64_t, uint64_t, double)      \
    F(F32ConvertI32S, doConvert, int32_t, float, float, int32_t)        \
    F(F32ConvertI32U, doConvert, uint32_t, float, float, uint32_t)      \
    F(F32ConvertI64S, doConvert, int64_t, float, float, int64_t)        \
    F(F32ConvertI64U, doConvert, uint64_t, float, float, uint64_t)      \
    F(F64ConvertI32S, doConvert, int32_t, double, double, int32_t)      \
    F(F64ConvertI32U, doConvert, uint32_t, double, double, uint32_t)    \
    F(F64ConvertI64S, doConvert, int64_t, double, double, int64_t)      \
    F(F64ConvertI64U, doConvert, uint64_t, double, double, uint64_t)    \
    F(I32TruncSatF32S, intTruncSat, float, int32_t, int32_t, float)     \
    F(I32TruncSatF32U, intTruncSat, float, uint32_t, uint32_t, float)   \
    F(I32TruncSatF64S, intTruncSat, double, int32_t, int32_t, double)   \
    F(I32TruncSatF64U, intTruncSat, double, uint32_t, uint32_t, double) \
    F(I64TruncSatF32S, intTruncSat, float, int64_t, int64_t, float)     \
    F(I64TruncSatF32U, intTruncSat, float, uint64_t, uint64_t, float)   \
    F(I64TruncSatF64S, intTruncSat, double, int64_t, int64_t, double)   \
    F(I64TruncSatF64U, intTruncSat, double, uint64_t, uint64_t, double) \
    F(F64PromoteF32, doConvert, float, double, double, float)           \
    F(F32DemoteF64, doConvert, double, float, float, double)            \
    F(I64ExtendI32S, doConvert, int32_t, int64_t, int64_t, int32_t)     \
    F(I64ExtendI32U, doConvert, uint32_t, uint64_t, uint64_t, uint32_t)


#define FOR_EACH_BYTECODE_LOAD_INT_OP(F) \
    F(I32Load, int32_t, int32_t)         \
    F(I32Load8S, int8_t, int32_t)        \
    F(I32Load8U, uint8_t, int32_t)       \
    F(I32Load16S, int16_t, int32_t)      \
    F(I32Load16U, uint16_t, int32_t)     \
    F(I64Load, int64_t, int64_t)         \
    F(I64Load8S, int8_t, int64_t)        \
    F(I64Load8U, uint8_t, int64_t)       \
    F(I64Load16S, int16_t, int64_t)      \
    F(I64Load16U, uint16_t, int64_t)     \
    F(I64Load32S, int32_t, int64_t)      \
    F(I64Load32U, uint32_t, int64_t)     \
    F(V128Load, Vec128, Vec128)

#define FOR_EACH_BYTECODE_LOAD_INT_M64_OP(F) \
    F(I32LoadM64, int32_t, int32_t)          \
    F(I32Load8SM64, int8_t, int32_t)         \
    F(I32Load8UM64, uint8_t, int32_t)        \
    F(I32Load16SM64, int16_t, int32_t)       \
    F(I32Load16UM64, uint16_t, int32_t)      \
    F(I64LoadM64, int64_t, int64_t)          \
    F(I64Load8SM64, int8_t, int64_t)         \
    F(I64Load8UM64, uint8_t, int64_t)        \
    F(I64Load16SM64, int16_t, int64_t)       \
    F(I64Load16UM64, uint16_t, int64_t)      \
    F(I64Load32SM64, int32_t, int64_t)       \
    F(I64Load32UM64, uint32_t, int64_t)      \
    F(V128LoadM64, Vec128, Vec128)

#define FOR_EACH_BYTECODE_LOAD_FLOAT_OP(F) \
    F(F32Load, float, float)               \
    F(F64Load, double, double)

#define FOR_EACH_BYTECODE_LOAD_FLOAT_M64_OP(F) \
    F(F32LoadM64, float, float)                \
    F(F64LoadM64, double, double)

#define FOR_EACH_BYTECODE_LOAD_OP(F) \
    FOR_EACH_BYTECODE_LOAD_INT_OP(F) \
    FOR_EACH_BYTECODE_LOAD_FLOAT_OP(F)

#define FOR_EACH_BYTECODE_LOAD_M64_OP(F) \
    FOR_EACH_BYTECODE_LOAD_INT_M64_OP(F) \
    FOR_EACH_BYTECODE_LOAD_FLOAT_M64_OP(F)

#define FOR_EACH_BYTECODE_LOAD_INT_MEMIDX_OP(F) \
    F(I32LoadMemIdx, int32_t, int32_t)          \
    F(I32Load8SMemIdx, int8_t, int32_t)         \
    F(I32Load8UMemIdx, uint8_t, int32_t)        \
    F(I32Load16SMemIdx, int16_t, int32_t)       \
    F(I32Load16UMemIdx, uint16_t, int32_t)      \
    F(I64LoadMemIdx, int64_t, int64_t)          \
    F(I64Load8SMemIdx, int8_t, int64_t)         \
    F(I64Load8UMemIdx, uint8_t, int64_t)        \
    F(I64Load16SMemIdx, int16_t, int64_t)       \
    F(I64Load16UMemIdx, uint16_t, int64_t)      \
    F(I64Load32SMemIdx, int32_t, int64_t)       \
    F(I64Load32UMemIdx, uint32_t, int64_t)      \
    F(V128LoadMemIdx, Vec128, Vec128)

#define FOR_EACH_BYTECODE_LOAD_INT_MEMIDX_M64_OP(F) \
    F(I32LoadMemIdxM64, int32_t, int32_t)           \
    F(I32Load8SMemIdxM64, int8_t, int32_t)          \
    F(I32Load8UMemIdxM64, uint8_t, int32_t)         \
    F(I32Load16SMemIdxM64, int16_t, int32_t)        \
    F(I32Load16UMemIdxM64, uint16_t, int32_t)       \
    F(I64LoadMemIdxM64, int64_t, int64_t)           \
    F(I64Load8SMemIdxM64, int8_t, int64_t)          \
    F(I64Load8UMemIdxM64, uint8_t, int64_t)         \
    F(I64Load16SMemIdxM64, int16_t, int64_t)        \
    F(I64Load16UMemIdxM64, uint16_t, int64_t)       \
    F(I64Load32SMemIdxM64, int32_t, int64_t)        \
    F(I64Load32UMemIdxM64, uint32_t, int64_t)       \
    F(V128LoadMemIdxM64, Vec128, Vec128)

#define FOR_EACH_BYTECODE_LOAD_FLOAT_MEMIDX_OP(F) \
    F(F32LoadMemIdx, float, float)                \
    F(F64LoadMemIdx, double, double)

#define FOR_EACH_BYTECODE_LOAD_FLOAT_MEMIDX_M64_OP(F) \
    F(F32LoadMemIdxM64, float, float)                 \
    F(F64LoadMemIdxM64, double, double)

#define FOR_EACH_BYTECODE_LOAD_MEMIDX_OP(F)     \
    FOR_EACH_BYTECODE_LOAD_INT_MEMIDX_OP(F)     \
    FOR_EACH_BYTECODE_LOAD_INT_MEMIDX_M64_OP(F) \
    FOR_EACH_BYTECODE_LOAD_FLOAT_MEMIDX_OP(F)   \
    FOR_EACH_BYTECODE_LOAD_FLOAT_MEMIDX_M64_OP(F)

#define FOR_EACH_BYTECODE_STORE_32_OP(F) \
    F(I32Store, int32_t, int32_t)        \
    F(I32Store16, int32_t, int16_t)      \
    F(I32Store8, int32_t, int8_t)        \
    F(V128Store, Vec128, Vec128)

#define FOR_EACH_BYTECODE_STORE_32_M64_OP(F) \
    F(I32StoreM64, int32_t, int32_t)         \
    F(I32Store16M64, int32_t, int16_t)       \
    F(I32Store8M64, int32_t, int8_t)         \
    F(V128StoreM64, Vec128, Vec128)

#define FOR_EACH_BYTECODE_STORE_64_OP(F) \
    F(I64Store, int64_t, int64_t)        \
    F(I64Store32, int64_t, int32_t)      \
    F(I64Store16, int64_t, int16_t)      \
    F(I64Store8, int64_t, int8_t)

#define FOR_EACH_BYTECODE_STORE_64_M64_OP(F) \
    F(I64StoreM64, int64_t, int64_t)         \
    F(I64Store32M64, int64_t, int32_t)       \
    F(I64Store16M64, int64_t, int16_t)       \
    F(I64Store8M64, int64_t, int8_t)

#define FOR_EACH_BYTECODE_STORE_OP(F) \
    FOR_EACH_BYTECODE_STORE_32_OP(F)  \
    FOR_EACH_BYTECODE_STORE_64_OP(F)

#define FOR_EACH_BYTECODE_STORE_M64_OP(F) \
    FOR_EACH_BYTECODE_STORE_32_M64_OP(F)  \
    FOR_EACH_BYTECODE_STORE_64_M64_OP(F)

#define FOR_EACH_BYTECODE_STORE_MEMIDX_32_OP(F) \
    F(I32StoreMemIdx, int32_t, int32_t)         \
    F(I32Store16MemIdx, int32_t, int16_t)       \
    F(I32Store8MemIdx, int32_t, int8_t)         \
    F(V128StoreMemIdx, Vec128, Vec128)

#define FOR_EACH_BYTECODE_STORE_MEMIDX_32_M64_OP(F) \
    F(I32StoreMemIdxM64, int32_t, int32_t)          \
    F(I32Store16MemIdxM64, int32_t, int16_t)        \
    F(I32Store8MemIdxM64, int32_t, int8_t)          \
    F(V128StoreMemIdxM64, Vec128, Vec128)

#define FOR_EACH_BYTECODE_STORE_MEMIDX_64_OP(F) \
    F(I64StoreMemIdx, int64_t, int64_t)         \
    F(I64Store32MemIdx, int64_t, int32_t)       \
    F(I64Store16MemIdx, int64_t, int16_t)       \
    F(I64Store8MemIdx, int64_t, int8_t)

#define FOR_EACH_BYTECODE_STORE_MEMIDX_64_M64_OP(F) \
    F(I64StoreMemIdxM64, int64_t, int64_t)          \
    F(I64Store32MemIdxM64, int64_t, int32_t)        \
    F(I64Store16MemIdxM64, int64_t, int16_t)        \
    F(I64Store8MemIdxM64, int64_t, int8_t)

#define FOR_EACH_BYTECODE_STORE_MEMIDX_OP(F)    \
    FOR_EACH_BYTECODE_STORE_MEMIDX_32_OP(F)     \
    FOR_EACH_BYTECODE_STORE_MEMIDX_32_M64_OP(F) \
    FOR_EACH_BYTECODE_STORE_MEMIDX_64_OP(F)     \
    FOR_EACH_BYTECODE_STORE_MEMIDX_64_M64_OP(F)

#define FOR_EACH_BYTECODE_SIMD_BINARY_OP(F)                       \
    F(I8X16Add, add, uint8_t, uint8_t)                            \
    F(I8X16AddSatS, intAddSat, int8_t, int8_t)                    \
    F(I8X16AddSatU, intAddSat, uint8_t, uint8_t)                  \
    F(I8X16Sub, sub, uint8_t, uint8_t)                            \
    F(I8X16SubSatS, intSubSat, int8_t, int8_t)                    \
    F(I8X16SubSatU, intSubSat, uint8_t, uint8_t)                  \
    F(I16X8Add, add, uint16_t, uint16_t)                          \
    F(I16X8AddSatS, intAddSat, int16_t, int16_t)                  \
    F(I16X8AddSatU, intAddSat, uint16_t, uint16_t)                \
    F(I16X8Sub, sub, uint16_t, uint16_t)                          \
    F(I16X8SubSatS, intSubSat, int16_t, int16_t)                  \
    F(I16X8SubSatU, intSubSat, uint16_t, uint16_t)                \
    F(I16X8Mul, mul, uint16_t, uint16_t)                          \
    F(I32X4Add, add, uint32_t, uint32_t)                          \
    F(I32X4Sub, sub, uint32_t, uint32_t)                          \
    F(I32X4Mul, mul, uint32_t, uint32_t)                          \
    F(I64X2Add, add, uint64_t, uint64_t)                          \
    F(I64X2Sub, sub, uint64_t, uint64_t)                          \
    F(I64X2Mul, mul, uint64_t, uint64_t)                          \
    F(F32X4Add, add, float, float)                                \
    F(F32X4Sub, sub, float, float)                                \
    F(F32X4Mul, mul, float, float)                                \
    F(F32X4Div, floatDiv, float, float)                           \
    F(F64X2Add, add, double, double)                              \
    F(F64X2Sub, sub, double, double)                              \
    F(F64X2Mul, mul, double, double)                              \
    F(F64X2Div, floatDiv, double, double)                         \
    F(I8X16Eq, eqMask, uint8_t, uint8_t)                          \
    F(I8X16Ne, neMask, uint8_t, uint8_t)                          \
    F(I8X16LtS, ltMask, int8_t, int8_t)                           \
    F(I8X16LtU, ltMask, uint8_t, uint8_t)                         \
    F(I8X16GtS, gtMask, int8_t, int8_t)                           \
    F(I8X16GtU, gtMask, uint8_t, uint8_t)                         \
    F(I8X16LeS, leMask, int8_t, int8_t)                           \
    F(I8X16LeU, leMask, uint8_t, uint8_t)                         \
    F(I8X16GeS, geMask, int8_t, int8_t)                           \
    F(I8X16GeU, geMask, uint8_t, uint8_t)                         \
    F(I8X16MinS, intMin, int8_t, int8_t)                          \
    F(I8X16MinU, intMin, uint8_t, uint8_t)                        \
    F(I8X16MaxS, intMax, int8_t, int8_t)                          \
    F(I8X16MaxU, intMax, uint8_t, uint8_t)                        \
    F(I8X16AvgrU, intAvgr, uint8_t, uint8_t)                      \
    F(I16X8Eq, eqMask, uint16_t, uint16_t)                        \
    F(I16X8Ne, neMask, uint16_t, uint16_t)                        \
    F(I16X8LtS, ltMask, int16_t, int16_t)                         \
    F(I16X8LtU, ltMask, uint16_t, uint16_t)                       \
    F(I16X8GtS, gtMask, int16_t, int16_t)                         \
    F(I16X8GtU, gtMask, uint16_t, uint16_t)                       \
    F(I16X8LeS, leMask, int16_t, int16_t)                         \
    F(I16X8LeU, leMask, uint16_t, uint16_t)                       \
    F(I16X8GeS, geMask, int16_t, int16_t)                         \
    F(I16X8GeU, geMask, uint16_t, uint16_t)                       \
    F(I16X8MinS, intMin, int16_t, int16_t)                        \
    F(I16X8MinU, intMin, uint16_t, uint16_t)                      \
    F(I16X8MaxS, intMax, int16_t, int16_t)                        \
    F(I16X8MaxU, intMax, uint16_t, uint16_t)                      \
    F(I16X8AvgrU, intAvgr, uint16_t, uint16_t)                    \
    F(I32X4Eq, eqMask, uint32_t, uint32_t)                        \
    F(I32X4Ne, neMask, uint32_t, uint32_t)                        \
    F(I32X4LtS, ltMask, int32_t, int32_t)                         \
    F(I32X4LtU, ltMask, uint32_t, uint32_t)                       \
    F(I32X4GtS, gtMask, int32_t, int32_t)                         \
    F(I32X4GtU, gtMask, uint32_t, uint32_t)                       \
    F(I32X4LeS, leMask, int32_t, int32_t)                         \
    F(I32X4LeU, leMask, uint32_t, uint32_t)                       \
    F(I32X4GeS, geMask, int32_t, int32_t)                         \
    F(I32X4GeU, geMask, uint32_t, uint32_t)                       \
    F(I32X4MinS, intMin, int32_t, int32_t)                        \
    F(I32X4MinU, intMin, uint32_t, uint32_t)                      \
    F(I32X4MaxS, intMax, int32_t, int32_t)                        \
    F(I32X4MaxU, intMax, uint32_t, uint32_t)                      \
    F(I64X2Eq, eqMask, uint64_t, uint64_t)                        \
    F(I64X2Ne, neMask, uint64_t, uint64_t)                        \
    F(I64X2LtS, ltMask, int64_t, int64_t)                         \
    F(I64X2GtS, gtMask, int64_t, int64_t)                         \
    F(I64X2LeS, leMask, int64_t, int64_t)                         \
    F(I64X2GeS, geMask, int64_t, int64_t)                         \
    F(F32X4Eq, eqMask, float, uint32_t)                           \
    F(F32X4Ne, neMask, float, uint32_t)                           \
    F(F32X4Lt, ltMask, float, uint32_t)                           \
    F(F32X4Gt, gtMask, float, uint32_t)                           \
    F(F32X4Le, leMask, float, uint32_t)                           \
    F(F32X4Ge, geMask, float, uint32_t)                           \
    F(F32X4Min, floatMin, float, float)                           \
    F(F32X4Max, floatMax, float, float)                           \
    F(F32X4PMin, floatPMin, float, float)                         \
    F(F32X4PMax, floatPMax, float, float)                         \
    F(F64X2Eq, eqMask, double, uint64_t)                          \
    F(F64X2Ne, neMask, double, uint64_t)                          \
    F(F64X2Lt, ltMask, double, uint64_t)                          \
    F(F64X2Gt, gtMask, double, uint64_t)                          \
    F(F64X2Le, leMask, double, uint64_t)                          \
    F(F64X2Ge, geMask, double, uint64_t)                          \
    F(F64X2Min, floatMin, double, double)                         \
    F(F64X2Max, floatMax, double, double)                         \
    F(F64X2PMin, floatPMin, double, double)                       \
    F(F64X2PMax, floatPMax, double, double)                       \
    F(I16X8Q15mulrSatS, saturatingRoundingQMul, int16_t, int16_t) \
    F(V128And, intAnd, uint64_t, uint64_t)                        \
    F(V128Andnot, intAndNot, uint64_t, uint64_t)                  \
    F(V128Or, intOr, uint64_t, uint64_t)                          \
    F(V128Xor, intXor, uint64_t, uint64_t)

#define FOR_EACH_BYTECODE_SIMD_BINARY_SHIFT_OP(F) \
    F(I8X16Shl, intShl, uint8_t)                  \
    F(I8X16ShrS, intShr, int8_t)                  \
    F(I8X16ShrU, intShr, uint8_t)                 \
    F(I16X8Shl, intShl, uint16_t)                 \
    F(I16X8ShrS, intShr, int16_t)                 \
    F(I16X8ShrU, intShr, uint16_t)                \
    F(I32X4Shl, intShl, uint32_t)                 \
    F(I32X4ShrS, intShr, int32_t)                 \
    F(I32X4ShrU, intShr, uint32_t)                \
    F(I64X2Shl, intShl, uint64_t)                 \
    F(I64X2ShrS, intShr, int64_t)                 \
    F(I64X2ShrU, intShr, uint64_t)

#define FOR_EACH_BYTECODE_SIMD_BINARY_OTHER(F)                                 \
    F(I8X16Swizzle, (simdSwizzleOperation<uint8_t>))                           \
    F(I16X8ExtmulLowI8X16S, (simdExtmulOperation<int8_t, int16_t, true>))      \
    F(I16X8ExtmulHighI8X16S, (simdExtmulOperation<int8_t, int16_t, false>))    \
    F(I16X8ExtmulLowI8X16U, (simdExtmulOperation<uint8_t, uint16_t, true>))    \
    F(I16X8ExtmulHighI8X16U, (simdExtmulOperation<uint8_t, uint16_t, false>))  \
    F(I32X4ExtmulLowI16X8S, (simdExtmulOperation<int16_t, int32_t, true>))     \
    F(I32X4ExtmulHighI16X8S, (simdExtmulOperation<int16_t, int32_t, false>))   \
    F(I32X4ExtmulLowI16X8U, (simdExtmulOperation<uint16_t, uint32_t, true>))   \
    F(I32X4ExtmulHighI16X8U, (simdExtmulOperation<uint16_t, uint32_t, false>)) \
    F(I64X2ExtmulLowI32X4S, (simdExtmulOperation<int32_t, int64_t, true>))     \
    F(I64X2ExtmulHighI32X4S, (simdExtmulOperation<int32_t, int64_t, false>))   \
    F(I64X2ExtmulLowI32X4U, (simdExtmulOperation<uint32_t, uint64_t, true>))   \
    F(I64X2ExtmulHighI32X4U, (simdExtmulOperation<uint32_t, uint64_t, false>)) \
    F(I32X4DotI16X8S, (simdDotOperation<int16_t, uint32_t>))                   \
    F(I8X16NarrowI16X8S, (simdNarrowOperation<int16_t, int8_t>))               \
    F(I8X16NarrowI16X8U, (simdNarrowOperation<int16_t, uint8_t>))              \
    F(I16X8NarrowI32X4S, (simdNarrowOperation<int32_t, int16_t>))              \
    F(I16X8NarrowI32X4U, (simdNarrowOperation<int32_t, uint16_t>))

#define FOR_EACH_BYTECODE_SIMD_UNARY_OP(F) \
    F(I8X16Neg, intNeg, uint8_t)           \
    F(I8X16Abs, intAbs, uint8_t)           \
    F(I8X16Popcnt, intPopcnt, uint8_t)     \
    F(I16X8Neg, intNeg, uint16_t)          \
    F(I16X8Abs, intAbs, uint16_t)          \
    F(I32X4Neg, intNeg, uint32_t)          \
    F(I32X4Abs, intAbs, uint32_t)          \
    F(I64X2Neg, intNeg, uint64_t)          \
    F(I64X2Abs, intAbs, uint64_t)          \
    F(F32X4Neg, floatNeg, float)           \
    F(F32X4Abs, floatAbs, float)           \
    F(F32X4Ceil, floatCeil, float)         \
    F(F32X4Floor, floatFloor, float)       \
    F(F32X4Trunc, floatTrunc, float)       \
    F(F32X4Nearest, floatNearest, float)   \
    F(F32X4Sqrt, floatSqrt, float)         \
    F(F64X2Neg, floatNeg, double)          \
    F(F64X2Abs, floatAbs, double)          \
    F(F64X2Ceil, floatCeil, double)        \
    F(F64X2Floor, floatFloor, double)      \
    F(F64X2Trunc, floatTrunc, double)      \
    F(F64X2Nearest, floatNearest, double)  \
    F(F64X2Sqrt, floatSqrt, double)        \
    F(V128Not, intNot, uint64_t)

#define FOR_EACH_BYTECODE_SIMD_UNARY_CONVERT_OP(F)      \
    F(I16X8ExtendLowI8X16S, int8_t, int16_t, true)      \
    F(I16X8ExtendHighI8X16S, int8_t, int16_t, false)    \
    F(I16X8ExtendLowI8X16U, uint8_t, uint16_t, true)    \
    F(I16X8ExtendHighI8X16U, uint8_t, uint16_t, false)  \
    F(I32X4ExtendLowI16X8S, int16_t, int32_t, true)     \
    F(I32X4ExtendHighI16X8S, int16_t, int32_t, false)   \
    F(I32X4ExtendLowI16X8U, uint16_t, uint32_t, true)   \
    F(I32X4ExtendHighI16X8U, uint16_t, uint32_t, false) \
    F(I64X2ExtendLowI32X4S, int32_t, int64_t, true)     \
    F(I64X2ExtendHighI32X4S, int32_t, int64_t, false)   \
    F(I64X2ExtendLowI32X4U, uint32_t, uint64_t, true)   \
    F(I64X2ExtendHighI32X4U, uint32_t, uint64_t, false) \
    F(F64X2PromoteLowF32X4, float, double, true)        \
    F(F64X2ConvertLowI32X4S, int32_t, double, true)     \
    F(F64X2ConvertLowI32X4U, uint32_t, double, true)

#define FOR_EACH_BYTECODE_SIMD_UNARY_OTHER(F)                                       \
    F(V128AnyTrue, (simdAnyTrueOperation))                                          \
    F(I8X16Bitmask, (simdBitmaskOperation<int8_t>))                                 \
    F(I8X16AllTrue, (simdAllTrueOperation<uint8_t, 16>))                            \
    F(I8X16Splat, (simdSplatOperation<uint32_t, uint8_t>))                          \
    F(I16X8Bitmask, (simdBitmaskOperation<int16_t>))                                \
    F(I16X8AllTrue, (simdAllTrueOperation<uint16_t, 8>))                            \
    F(I16X8Splat, (simdSplatOperation<uint32_t, uint16_t>))                         \
    F(I32X4Bitmask, (simdBitmaskOperation<int32_t>))                                \
    F(I32X4AllTrue, (simdAllTrueOperation<uint32_t, 4>))                            \
    F(I32X4Splat, (simdSplatOperation<uint32_t, uint32_t>))                         \
    F(I64X2Bitmask, (simdBitmaskOperation<int64_t>))                                \
    F(I64X2AllTrue, (simdAllTrueOperation<uint64_t, 2>))                            \
    F(I64X2Splat, (simdSplatOperation<uint64_t, uint64_t>))                         \
    F(I16X8ExtaddPairwiseI8X16S, (simdExtaddPairwiseOperation<int8_t, int16_t>))    \
    F(I16X8ExtaddPairwiseI8X16U, (simdExtaddPairwiseOperation<uint8_t, uint16_t>))  \
    F(I32X4ExtaddPairwiseI16X8S, (simdExtaddPairwiseOperation<int16_t, int32_t>))   \
    F(I32X4ExtaddPairwiseI16X8U, (simdExtaddPairwiseOperation<uint16_t, uint32_t>)) \
    F(I32X4TruncSatF32X4S, (simdTruncSatOperation<float, int32_t>))                 \
    F(I32X4TruncSatF32X4U, (simdTruncSatOperation<float, uint32_t>))                \
    F(I32X4TruncSatF64X2SZero, (simdTruncSatZeroOperation<double, int32_t>))        \
    F(I32X4TruncSatF64X2UZero, (simdTruncSatZeroOperation<double, uint32_t>))       \
    F(F32X4ConvertI32X4S, (simdConvertOperation<int32_t, float>))                   \
    F(F32X4ConvertI32X4U, (simdConvertOperation<uint32_t, float>))                  \
    F(F32X4DemoteF64X2Zero, (simdDemoteZeroOperation))                              \
    F(F32X4Splat, (simdSplatOperation<float, float>))                               \
    F(F64X2Splat, (simdSplatOperation<double, double>))

#define FOR_EACH_BYTECODE_SIMD_LOAD_SPLAT_OP(F) \
    F(V128Load8Splat, uint8_t)                  \
    F(V128Load16Splat, uint16_t)                \
    F(V128Load32Splat, uint32_t)                \
    F(V128Load64Splat, uint64_t)

#define FOR_EACH_BYTECODE_SIMD_LOAD_SPLAT_M64_OP(F) \
    F(V128Load8SplatM64, uint8_t)                   \
    F(V128Load16SplatM64, uint16_t)                 \
    F(V128Load32SplatM64, uint32_t)                 \
    F(V128Load64SplatM64, uint64_t)

#define FOR_EACH_BYTECODE_SIMD_LOAD_SPLAT_MEMIDX_OP(F) \
    F(V128Load8SplatMemIdx, uint8_t)                   \
    F(V128Load16SplatMemIdx, uint16_t)                 \
    F(V128Load32SplatMemIdx, uint32_t)                 \
    F(V128Load64SplatMemIdx, uint64_t)

#define FOR_EACH_BYTECODE_SIMD_LOAD_SPLAT_MEMIDX_M64_OP(F) \
    F(V128Load8SplatMemIdxM64, uint8_t)                    \
    F(V128Load16SplatMemIdxM64, uint16_t)                  \
    F(V128Load32SplatMemIdxM64, uint32_t)                  \
    F(V128Load64SplatMemIdxM64, uint64_t)

#define FOR_EACH_BYTECODE_SIMD_LOAD_EXTEND_OP(F) \
    F(V128Load8X8S, S8x8, int16_t)               \
    F(V128Load8X8U, U8x8, uint16_t)              \
    F(V128Load16X4S, S16x4, int32_t)             \
    F(V128Load16X4U, U16x4, uint32_t)            \
    F(V128Load32X2S, S32x2, int64_t)             \
    F(V128Load32X2U, U32x2, uint64_t)

#define FOR_EACH_BYTECODE_SIMD_LOAD_EXTEND_M64_OP(F) \
    F(V128Load8X8SM64, S8x8, int16_t)                \
    F(V128Load8X8UM64, U8x8, uint16_t)               \
    F(V128Load16X4SM64, S16x4, int32_t)              \
    F(V128Load16X4UM64, U16x4, uint32_t)             \
    F(V128Load32X2SM64, S32x2, int64_t)              \
    F(V128Load32X2UM64, U32x2, uint64_t)

#define FOR_EACH_BYTECODE_SIMD_LOAD_EXTEND_MEMIDX_OP(F) \
    F(V128Load8X8SMemIdx, S8x8, int16_t)                \
    F(V128Load8X8UMemIdx, U8x8, uint16_t)               \
    F(V128Load16X4SMemIdx, S16x4, int32_t)              \
    F(V128Load16X4UMemIdx, U16x4, uint32_t)             \
    F(V128Load32X2SMemIdx, S32x2, int64_t)              \
    F(V128Load32X2UMemIdx, U32x2, uint64_t)

#define FOR_EACH_BYTECODE_SIMD_LOAD_EXTEND_MEMIDX_M64_OP(F) \
    F(V128Load8X8SMemIdxM64, S8x8, int16_t)                 \
    F(V128Load8X8UMemIdxM64, U8x8, uint16_t)                \
    F(V128Load16X4SMemIdxM64, S16x4, int32_t)               \
    F(V128Load16X4UMemIdxM64, U16x4, uint32_t)              \
    F(V128Load32X2SMemIdxM64, S32x2, int64_t)               \
    F(V128Load32X2UMemIdxM64, U32x2, uint64_t)

#define FOR_EACH_BYTECODE_SIMD_LOAD_LANE_OP(F) \
    F(V128Load8Lane, uint8_t)                  \
    F(V128Load16Lane, uint16_t)                \
    F(V128Load32Lane, uint32_t)                \
    F(V128Load64Lane, uint64_t)

#define FOR_EACH_BYTECODE_SIMD_LOAD_LANE_M64_OP(F) \
    F(V128Load8LaneM64, uint8_t)                   \
    F(V128Load16LaneM64, uint16_t)                 \
    F(V128Load32LaneM64, uint32_t)                 \
    F(V128Load64LaneM64, uint64_t)

#define FOR_EACH_BYTECODE_SIMD_LOAD_LANE_MEMIDX_OP(F) \
    F(V128Load8LaneMemIdx, uint8_t)                   \
    F(V128Load16LaneMemIdx, uint16_t)                 \
    F(V128Load32LaneMemIdx, uint32_t)                 \
    F(V128Load64LaneMemIdx, uint64_t)

#define FOR_EACH_BYTECODE_SIMD_LOAD_LANE_MEMIDX_M64_OP(F) \
    F(V128Load8LaneMemIdxM64, uint8_t)                    \
    F(V128Load16LaneMemIdxM64, uint16_t)                  \
    F(V128Load32LaneMemIdxM64, uint32_t)                  \
    F(V128Load64LaneMemIdxM64, uint64_t)

#define FOR_EACH_BYTECODE_SIMD_STORE_LANE_OP(F) \
    F(V128Store8Lane, uint8_t)                  \
    F(V128Store16Lane, uint16_t)                \
    F(V128Store32Lane, uint32_t)                \
    F(V128Store64Lane, uint64_t)

#define FOR_EACH_BYTECODE_SIMD_STORE_LANE_M64_OP(F) \
    F(V128Store8LaneM64, uint8_t)                   \
    F(V128Store16LaneM64, uint16_t)                 \
    F(V128Store32LaneM64, uint32_t)                 \
    F(V128Store64LaneM64, uint64_t)

#define FOR_EACH_BYTECODE_SIMD_STORE_LANE_MEMIDX_OP(F) \
    F(V128Store8LaneMemIdx, uint8_t)                   \
    F(V128Store16LaneMemIdx, uint16_t)                 \
    F(V128Store32LaneMemIdx, uint32_t)                 \
    F(V128Store64LaneMemIdx, uint64_t)

#define FOR_EACH_BYTECODE_SIMD_STORE_LANE_MEMIDX_M64_OP(F) \
    F(V128Store8LaneMemIdxM64, uint8_t)                    \
    F(V128Store16LaneMemIdxM64, uint16_t)                  \
    F(V128Store32LaneMemIdxM64, uint32_t)                  \
    F(V128Store64LaneMemIdxM64, uint64_t)

#define FOR_EACH_BYTECODE_SIMD_EXTRACT_LANE_OP(F) \
    F(I8X16ExtractLaneS, int8_t, int32_t)         \
    F(I8X16ExtractLaneU, uint8_t, uint32_t)       \
    F(I16X8ExtractLaneS, int16_t, int32_t)        \
    F(I16X8ExtractLaneU, uint16_t, uint32_t)      \
    F(I32X4ExtractLane, int32_t, uint32_t)        \
    F(I64X2ExtractLane, uint64_t, uint64_t)       \
    F(F32X4ExtractLane, float, float)             \
    F(F64X2ExtractLane, double, double)

#define FOR_EACH_BYTECODE_SIMD_REPLACE_LANE_OP(F) \
    F(I8X16ReplaceLane, uint32_t, uint8_t)        \
    F(I16X8ReplaceLane, uint32_t, uint16_t)       \
    F(I32X4ReplaceLane, uint32_t, uint32_t)       \
    F(I64X2ReplaceLane, uint64_t, uint64_t)       \
    F(F32X4ReplaceLane, float, float)             \
    F(F64X2ReplaceLane, double, double)

#define FOR_EACH_BYTECODE_SIMD_ETC_OP(F) \
    F(V128BitSelect)                     \
    F(V128Load32Zero)                    \
    F(V128Load64Zero)                    \
    F(I8X16Shuffle)

#define FOR_EACH_BYTECODE_SIMD_ETC_M64_OP(F) \
    F(V128Load32ZeroM64)                     \
    F(V128Load64ZeroM64)

#define FOR_EACH_BYTECODE_SIMD_ETC_MEMIDX_OP(F) \
    F(V128Load32ZeroMemIdx)                     \
    F(V128Load64ZeroMemIdx)

#define FOR_EACH_BYTECODE_SIMD_ETC_MEMIDX_M64_OP(F) \
    F(V128Load32ZeroMemIdxM64)                      \
    F(V128Load64ZeroMemIdxM64)

// Extended Features
#define FOR_EACH_BYTECODE_ATOMIC_LOAD_OP(F) \
    F(I32AtomicLoad, uint32_t, uint32_t)    \
    F(I64AtomicLoad, uint64_t, uint64_t)    \
    F(I32AtomicLoad8U, uint8_t, uint32_t)   \
    F(I32AtomicLoad16U, uint16_t, uint32_t) \
    F(I64AtomicLoad8U, uint8_t, uint64_t)   \
    F(I64AtomicLoad16U, uint16_t, uint64_t) \
    F(I64AtomicLoad32U, uint32_t, uint64_t)

#define FOR_EACH_BYTECODE_ATOMIC_LOAD_M64_OP(F) \
    F(I32AtomicLoadM64, uint32_t, uint32_t)     \
    F(I64AtomicLoadM64, uint64_t, uint64_t)     \
    F(I32AtomicLoad8UM64, uint8_t, uint32_t)    \
    F(I32AtomicLoad16UM64, uint16_t, uint32_t)  \
    F(I64AtomicLoad8UM64, uint8_t, uint64_t)    \
    F(I64AtomicLoad16UM64, uint16_t, uint64_t)  \
    F(I64AtomicLoad32UM64, uint32_t, uint64_t)

#define FOR_EACH_BYTECODE_ATOMIC_LOAD_MEMIDX_OP(F) \
    F(I32AtomicLoadMemIdx, uint32_t, uint32_t)     \
    F(I64AtomicLoadMemIdx, uint64_t, uint64_t)     \
    F(I32AtomicLoad8UMemIdx, uint8_t, uint32_t)    \
    F(I32AtomicLoad16UMemIdx, uint16_t, uint32_t)  \
    F(I64AtomicLoad8UMemIdx, uint8_t, uint64_t)    \
    F(I64AtomicLoad16UMemIdx, uint16_t, uint64_t)  \
    F(I64AtomicLoad32UMemIdx, uint32_t, uint64_t)

#define FOR_EACH_BYTECODE_ATOMIC_LOAD_MEMIDX_M64_OP(F) \
    F(I32AtomicLoadMemIdxM64, uint32_t, uint32_t)      \
    F(I64AtomicLoadMemIdxM64, uint64_t, uint64_t)      \
    F(I32AtomicLoad8UMemIdxM64, uint8_t, uint32_t)     \
    F(I32AtomicLoad16UMemIdxM64, uint16_t, uint32_t)   \
    F(I64AtomicLoad8UMemIdxM64, uint8_t, uint64_t)     \
    F(I64AtomicLoad16UMemIdxM64, uint16_t, uint64_t)   \
    F(I64AtomicLoad32UMemIdxM64, uint32_t, uint64_t)

#define FOR_EACH_BYTECODE_ATOMIC_STORE_32_OP(F) \
    F(I32AtomicStore, uint32_t, uint32_t)       \
    F(I32AtomicStore8, uint32_t, uint8_t)       \
    F(I32AtomicStore16, uint32_t, uint16_t)

#define FOR_EACH_BYTECODE_ATOMIC_STORE_32_M64_OP(F) \
    F(I32AtomicStoreM64, uint32_t, uint32_t)        \
    F(I32AtomicStore8M64, uint32_t, uint8_t)        \
    F(I32AtomicStore16M64, uint32_t, uint16_t)

#define FOR_EACH_BYTECODE_ATOMIC_STORE_64_OP(F) \
    F(I64AtomicStore, uint64_t, uint64_t)       \
    F(I64AtomicStore8, uint64_t, uint8_t)       \
    F(I64AtomicStore16, uint64_t, uint16_t)     \
    F(I64AtomicStore32, uint64_t, uint32_t)

#define FOR_EACH_BYTECODE_ATOMIC_STORE_64_M64_OP(F) \
    F(I64AtomicStoreM64, uint64_t, uint64_t)        \
    F(I64AtomicStore8M64, uint64_t, uint8_t)        \
    F(I64AtomicStore16M64, uint64_t, uint16_t)      \
    F(I64AtomicStore32M64, uint64_t, uint32_t)

#define FOR_EACH_BYTECODE_ATOMIC_STORE_OP(F) \
    FOR_EACH_BYTECODE_ATOMIC_STORE_32_OP(F)  \
    FOR_EACH_BYTECODE_ATOMIC_STORE_64_OP(F)

#define FOR_EACH_BYTECODE_ATOMIC_STORE_M64_OP(F) \
    FOR_EACH_BYTECODE_ATOMIC_STORE_32_M64_OP(F)  \
    FOR_EACH_BYTECODE_ATOMIC_STORE_64_M64_OP(F)

#define FOR_EACH_BYTECODE_ATOMIC_STORE_MEMIDX_32_OP(F) \
    F(I32AtomicStoreMemIdx, uint32_t, uint32_t)        \
    F(I32AtomicStore8MemIdx, uint32_t, uint8_t)        \
    F(I32AtomicStore16MemIdx, uint32_t, uint16_t)

#define FOR_EACH_BYTECODE_ATOMIC_STORE_MEMIDX_32_M64_OP(F) \
    F(I32AtomicStoreMemIdxM64, uint32_t, uint32_t)         \
    F(I32AtomicStore8MemIdxM64, uint32_t, uint8_t)         \
    F(I32AtomicStore16MemIdxM64, uint32_t, uint16_t)

#define FOR_EACH_BYTECODE_ATOMIC_STORE_MEMIDX_64_OP(F) \
    F(I64AtomicStoreMemIdx, uint64_t, uint64_t)        \
    F(I64AtomicStore8MemIdx, uint64_t, uint8_t)        \
    F(I64AtomicStore16MemIdx, uint64_t, uint16_t)      \
    F(I64AtomicStore32MemIdx, uint64_t, uint32_t)

#define FOR_EACH_BYTECODE_ATOMIC_STORE_MEMIDX_64_M64_OP(F) \
    F(I64AtomicStoreMemIdxM64, uint64_t, uint64_t)         \
    F(I64AtomicStore8MemIdxM64, uint64_t, uint8_t)         \
    F(I64AtomicStore16MemIdxM64, uint64_t, uint16_t)       \
    F(I64AtomicStore32MemIdxM64, uint64_t, uint32_t)

#define FOR_EACH_BYTECODE_ATOMIC_STORE_MEMIDX_OP(F)    \
    FOR_EACH_BYTECODE_ATOMIC_STORE_MEMIDX_32_OP(F)     \
    FOR_EACH_BYTECODE_ATOMIC_STORE_MEMIDX_32_M64_OP(F) \
    FOR_EACH_BYTECODE_ATOMIC_STORE_MEMIDX_64_OP(F)     \
    FOR_EACH_BYTECODE_ATOMIC_STORE_MEMIDX_64_M64_OP(F)

#define FOR_EACH_BYTECODE_ATOMIC_RMW_OP(F)                                \
    F(I64AtomicRmwAdd, uint64_t, uint64_t, Memory::AtomicRmwOp::Add)      \
    F(I64AtomicRmw8AddU, uint64_t, uint8_t, Memory::AtomicRmwOp::Add)     \
    F(I64AtomicRmw16AddU, uint64_t, uint16_t, Memory::AtomicRmwOp::Add)   \
    F(I64AtomicRmw32AddU, uint64_t, uint32_t, Memory::AtomicRmwOp::Add)   \
    F(I32AtomicRmwAdd, uint32_t, uint32_t, Memory::AtomicRmwOp::Add)      \
    F(I32AtomicRmw8AddU, uint32_t, uint8_t, Memory::AtomicRmwOp::Add)     \
    F(I32AtomicRmw16AddU, uint32_t, uint16_t, Memory::AtomicRmwOp::Add)   \
                                                                          \
    F(I64AtomicRmwSub, uint64_t, uint64_t, Memory::AtomicRmwOp::Sub)      \
    F(I64AtomicRmw8SubU, uint64_t, uint8_t, Memory::AtomicRmwOp::Sub)     \
    F(I64AtomicRmw16SubU, uint64_t, uint16_t, Memory::AtomicRmwOp::Sub)   \
    F(I64AtomicRmw32SubU, uint64_t, uint32_t, Memory::AtomicRmwOp::Sub)   \
    F(I32AtomicRmwSub, uint32_t, uint32_t, Memory::AtomicRmwOp::Sub)      \
    F(I32AtomicRmw8SubU, uint32_t, uint8_t, Memory::AtomicRmwOp::Sub)     \
    F(I32AtomicRmw16SubU, uint32_t, uint16_t, Memory::AtomicRmwOp::Sub)   \
                                                                          \
    F(I64AtomicRmwAnd, uint64_t, uint64_t, Memory::AtomicRmwOp::And)      \
    F(I64AtomicRmw8AndU, uint64_t, uint8_t, Memory::AtomicRmwOp::And)     \
    F(I64AtomicRmw16AndU, uint64_t, uint16_t, Memory::AtomicRmwOp::And)   \
    F(I64AtomicRmw32AndU, uint64_t, uint32_t, Memory::AtomicRmwOp::And)   \
    F(I32AtomicRmwAnd, uint32_t, uint32_t, Memory::AtomicRmwOp::And)      \
    F(I32AtomicRmw8AndU, uint32_t, uint8_t, Memory::AtomicRmwOp::And)     \
    F(I32AtomicRmw16AndU, uint32_t, uint16_t, Memory::AtomicRmwOp::And)   \
                                                                          \
    F(I64AtomicRmwOr, uint64_t, uint64_t, Memory::AtomicRmwOp::Or)        \
    F(I64AtomicRmw8OrU, uint64_t, uint8_t, Memory::AtomicRmwOp::Or)       \
    F(I64AtomicRmw16OrU, uint64_t, uint16_t, Memory::AtomicRmwOp::Or)     \
    F(I64AtomicRmw32OrU, uint64_t, uint32_t, Memory::AtomicRmwOp::Or)     \
    F(I32AtomicRmwOr, uint32_t, uint32_t, Memory::AtomicRmwOp::Or)        \
    F(I32AtomicRmw8OrU, uint32_t, uint8_t, Memory::AtomicRmwOp::Or)       \
    F(I32AtomicRmw16OrU, uint32_t, uint16_t, Memory::AtomicRmwOp::Or)     \
                                                                          \
    F(I64AtomicRmwXor, uint64_t, uint64_t, Memory::AtomicRmwOp::Xor)      \
    F(I64AtomicRmw8XorU, uint64_t, uint8_t, Memory::AtomicRmwOp::Xor)     \
    F(I64AtomicRmw16XorU, uint64_t, uint16_t, Memory::AtomicRmwOp::Xor)   \
    F(I64AtomicRmw32XorU, uint64_t, uint32_t, Memory::AtomicRmwOp::Xor)   \
    F(I32AtomicRmwXor, uint32_t, uint32_t, Memory::AtomicRmwOp::Xor)      \
    F(I32AtomicRmw8XorU, uint32_t, uint8_t, Memory::AtomicRmwOp::Xor)     \
    F(I32AtomicRmw16XorU, uint32_t, uint16_t, Memory::AtomicRmwOp::Xor)   \
                                                                          \
    F(I64AtomicRmwXchg, uint64_t, uint64_t, Memory::AtomicRmwOp::Xchg)    \
    F(I64AtomicRmw8XchgU, uint64_t, uint8_t, Memory::AtomicRmwOp::Xchg)   \
    F(I64AtomicRmw16XchgU, uint64_t, uint16_t, Memory::AtomicRmwOp::Xchg) \
    F(I64AtomicRmw32XchgU, uint64_t, uint32_t, Memory::AtomicRmwOp::Xchg) \
    F(I32AtomicRmwXchg, uint32_t, uint32_t, Memory::AtomicRmwOp::Xchg)    \
    F(I32AtomicRmw8XchgU, uint32_t, uint8_t, Memory::AtomicRmwOp::Xchg)   \
    F(I32AtomicRmw16XchgU, uint32_t, uint16_t, Memory::AtomicRmwOp::Xchg)

#define FOR_EACH_BYTECODE_ATOMIC_RMW_M64_OP(F)                               \
    F(I64AtomicRmwAddM64, uint64_t, uint64_t, Memory::AtomicRmwOp::Add)      \
    F(I64AtomicRmw8AddUM64, uint64_t, uint8_t, Memory::AtomicRmwOp::Add)     \
    F(I64AtomicRmw16AddUM64, uint64_t, uint16_t, Memory::AtomicRmwOp::Add)   \
    F(I64AtomicRmw32AddUM64, uint64_t, uint32_t, Memory::AtomicRmwOp::Add)   \
    F(I32AtomicRmwAddM64, uint32_t, uint32_t, Memory::AtomicRmwOp::Add)      \
    F(I32AtomicRmw8AddUM64, uint32_t, uint8_t, Memory::AtomicRmwOp::Add)     \
    F(I32AtomicRmw16AddUM64, uint32_t, uint16_t, Memory::AtomicRmwOp::Add)   \
                                                                             \
    F(I64AtomicRmwSubM64, uint64_t, uint64_t, Memory::AtomicRmwOp::Sub)      \
    F(I64AtomicRmw8SubUM64, uint64_t, uint8_t, Memory::AtomicRmwOp::Sub)     \
    F(I64AtomicRmw16SubUM64, uint64_t, uint16_t, Memory::AtomicRmwOp::Sub)   \
    F(I64AtomicRmw32SubUM64, uint64_t, uint32_t, Memory::AtomicRmwOp::Sub)   \
    F(I32AtomicRmwSubM64, uint32_t, uint32_t, Memory::AtomicRmwOp::Sub)      \
    F(I32AtomicRmw8SubUM64, uint32_t, uint8_t, Memory::AtomicRmwOp::Sub)     \
    F(I32AtomicRmw16SubUM64, uint32_t, uint16_t, Memory::AtomicRmwOp::Sub)   \
                                                                             \
    F(I64AtomicRmwAndM64, uint64_t, uint64_t, Memory::AtomicRmwOp::And)      \
    F(I64AtomicRmw8AndUM64, uint64_t, uint8_t, Memory::AtomicRmwOp::And)     \
    F(I64AtomicRmw16AndUM64, uint64_t, uint16_t, Memory::AtomicRmwOp::And)   \
    F(I64AtomicRmw32AndUM64, uint64_t, uint32_t, Memory::AtomicRmwOp::And)   \
    F(I32AtomicRmwAndM64, uint32_t, uint32_t, Memory::AtomicRmwOp::And)      \
    F(I32AtomicRmw8AndUM64, uint32_t, uint8_t, Memory::AtomicRmwOp::And)     \
    F(I32AtomicRmw16AndUM64, uint32_t, uint16_t, Memory::AtomicRmwOp::And)   \
                                                                             \
    F(I64AtomicRmwOrM64, uint64_t, uint64_t, Memory::AtomicRmwOp::Or)        \
    F(I64AtomicRmw8OrUM64, uint64_t, uint8_t, Memory::AtomicRmwOp::Or)       \
    F(I64AtomicRmw16OrUM64, uint64_t, uint16_t, Memory::AtomicRmwOp::Or)     \
    F(I64AtomicRmw32OrUM64, uint64_t, uint32_t, Memory::AtomicRmwOp::Or)     \
    F(I32AtomicRmwOrM64, uint32_t, uint32_t, Memory::AtomicRmwOp::Or)        \
    F(I32AtomicRmw8OrUM64, uint32_t, uint8_t, Memory::AtomicRmwOp::Or)       \
    F(I32AtomicRmw16OrUM64, uint32_t, uint16_t, Memory::AtomicRmwOp::Or)     \
                                                                             \
    F(I64AtomicRmwXorM64, uint64_t, uint64_t, Memory::AtomicRmwOp::Xor)      \
    F(I64AtomicRmw8XorUM64, uint64_t, uint8_t, Memory::AtomicRmwOp::Xor)     \
    F(I64AtomicRmw16XorUM64, uint64_t, uint16_t, Memory::AtomicRmwOp::Xor)   \
    F(I64AtomicRmw32XorUM64, uint64_t, uint32_t, Memory::AtomicRmwOp::Xor)   \
    F(I32AtomicRmwXorM64, uint32_t, uint32_t, Memory::AtomicRmwOp::Xor)      \
    F(I32AtomicRmw8XorUM64, uint32_t, uint8_t, Memory::AtomicRmwOp::Xor)     \
    F(I32AtomicRmw16XorUM64, uint32_t, uint16_t, Memory::AtomicRmwOp::Xor)   \
                                                                             \
    F(I64AtomicRmwXchgM64, uint64_t, uint64_t, Memory::AtomicRmwOp::Xchg)    \
    F(I64AtomicRmw8XchgUM64, uint64_t, uint8_t, Memory::AtomicRmwOp::Xchg)   \
    F(I64AtomicRmw16XchgUM64, uint64_t, uint16_t, Memory::AtomicRmwOp::Xchg) \
    F(I64AtomicRmw32XchgUM64, uint64_t, uint32_t, Memory::AtomicRmwOp::Xchg) \
    F(I32AtomicRmwXchgM64, uint32_t, uint32_t, Memory::AtomicRmwOp::Xchg)    \
    F(I32AtomicRmw8XchgUM64, uint32_t, uint8_t, Memory::AtomicRmwOp::Xchg)   \
    F(I32AtomicRmw16XchgUM64, uint32_t, uint16_t, Memory::AtomicRmwOp::Xchg)

#define FOR_EACH_BYTECODE_ATOMIC_RMW_MEMIDX_OP(F)                               \
    F(I64AtomicRmwAddMemIdx, uint64_t, uint64_t, Memory::AtomicRmwOp::Add)      \
    F(I64AtomicRmw8AddUMemIdx, uint64_t, uint8_t, Memory::AtomicRmwOp::Add)     \
    F(I64AtomicRmw16AddUMemIdx, uint64_t, uint16_t, Memory::AtomicRmwOp::Add)   \
    F(I64AtomicRmw32AddUMemIdx, uint64_t, uint32_t, Memory::AtomicRmwOp::Add)   \
    F(I32AtomicRmwAddMemIdx, uint32_t, uint32_t, Memory::AtomicRmwOp::Add)      \
    F(I32AtomicRmw8AddUMemIdx, uint32_t, uint8_t, Memory::AtomicRmwOp::Add)     \
    F(I32AtomicRmw16AddUMemIdx, uint32_t, uint16_t, Memory::AtomicRmwOp::Add)   \
                                                                                \
    F(I64AtomicRmwSubMemIdx, uint64_t, uint64_t, Memory::AtomicRmwOp::Sub)      \
    F(I64AtomicRmw8SubUMemIdx, uint64_t, uint8_t, Memory::AtomicRmwOp::Sub)     \
    F(I64AtomicRmw16SubUMemIdx, uint64_t, uint16_t, Memory::AtomicRmwOp::Sub)   \
    F(I64AtomicRmw32SubUMemIdx, uint64_t, uint32_t, Memory::AtomicRmwOp::Sub)   \
    F(I32AtomicRmwSubMemIdx, uint32_t, uint32_t, Memory::AtomicRmwOp::Sub)      \
    F(I32AtomicRmw8SubUMemIdx, uint32_t, uint8_t, Memory::AtomicRmwOp::Sub)     \
    F(I32AtomicRmw16SubUMemIdx, uint32_t, uint16_t, Memory::AtomicRmwOp::Sub)   \
                                                                                \
    F(I64AtomicRmwAndMemIdx, uint64_t, uint64_t, Memory::AtomicRmwOp::And)      \
    F(I64AtomicRmw8AndUMemIdx, uint64_t, uint8_t, Memory::AtomicRmwOp::And)     \
    F(I64AtomicRmw16AndUMemIdx, uint64_t, uint16_t, Memory::AtomicRmwOp::And)   \
    F(I64AtomicRmw32AndUMemIdx, uint64_t, uint32_t, Memory::AtomicRmwOp::And)   \
    F(I32AtomicRmwAndMemIdx, uint32_t, uint32_t, Memory::AtomicRmwOp::And)      \
    F(I32AtomicRmw8AndUMemIdx, uint32_t, uint8_t, Memory::AtomicRmwOp::And)     \
    F(I32AtomicRmw16AndUMemIdx, uint32_t, uint16_t, Memory::AtomicRmwOp::And)   \
                                                                                \
    F(I64AtomicRmwOrMemIdx, uint64_t, uint64_t, Memory::AtomicRmwOp::Or)        \
    F(I64AtomicRmw8OrUMemIdx, uint64_t, uint8_t, Memory::AtomicRmwOp::Or)       \
    F(I64AtomicRmw16OrUMemIdx, uint64_t, uint16_t, Memory::AtomicRmwOp::Or)     \
    F(I64AtomicRmw32OrUMemIdx, uint64_t, uint32_t, Memory::AtomicRmwOp::Or)     \
    F(I32AtomicRmwOrMemIdx, uint32_t, uint32_t, Memory::AtomicRmwOp::Or)        \
    F(I32AtomicRmw8OrUMemIdx, uint32_t, uint8_t, Memory::AtomicRmwOp::Or)       \
    F(I32AtomicRmw16OrUMemIdx, uint32_t, uint16_t, Memory::AtomicRmwOp::Or)     \
                                                                                \
    F(I64AtomicRmwXorMemIdx, uint64_t, uint64_t, Memory::AtomicRmwOp::Xor)      \
    F(I64AtomicRmw8XorUMemIdx, uint64_t, uint8_t, Memory::AtomicRmwOp::Xor)     \
    F(I64AtomicRmw16XorUMemIdx, uint64_t, uint16_t, Memory::AtomicRmwOp::Xor)   \
    F(I64AtomicRmw32XorUMemIdx, uint64_t, uint32_t, Memory::AtomicRmwOp::Xor)   \
    F(I32AtomicRmwXorMemIdx, uint32_t, uint32_t, Memory::AtomicRmwOp::Xor)      \
    F(I32AtomicRmw8XorUMemIdx, uint32_t, uint8_t, Memory::AtomicRmwOp::Xor)     \
    F(I32AtomicRmw16XorUMemIdx, uint32_t, uint16_t, Memory::AtomicRmwOp::Xor)   \
                                                                                \
    F(I64AtomicRmwXchgMemIdx, uint64_t, uint64_t, Memory::AtomicRmwOp::Xchg)    \
    F(I64AtomicRmw8XchgUMemIdx, uint64_t, uint8_t, Memory::AtomicRmwOp::Xchg)   \
    F(I64AtomicRmw16XchgUMemIdx, uint64_t, uint16_t, Memory::AtomicRmwOp::Xchg) \
    F(I64AtomicRmw32XchgUMemIdx, uint64_t, uint32_t, Memory::AtomicRmwOp::Xchg) \
    F(I32AtomicRmwXchgMemIdx, uint32_t, uint32_t, Memory::AtomicRmwOp::Xchg)    \
    F(I32AtomicRmw8XchgUMemIdx, uint32_t, uint8_t, Memory::AtomicRmwOp::Xchg)   \
    F(I32AtomicRmw16XchgUMemIdx, uint32_t, uint16_t, Memory::AtomicRmwOp::Xchg)

#define FOR_EACH_BYTECODE_ATOMIC_RMW_MEMIDX_M64_OP(F)                              \
    F(I64AtomicRmwAddMemIdxM64, uint64_t, uint64_t, Memory::AtomicRmwOp::Add)      \
    F(I64AtomicRmw8AddUMemIdxM64, uint64_t, uint8_t, Memory::AtomicRmwOp::Add)     \
    F(I64AtomicRmw16AddUMemIdxM64, uint64_t, uint16_t, Memory::AtomicRmwOp::Add)   \
    F(I64AtomicRmw32AddUMemIdxM64, uint64_t, uint32_t, Memory::AtomicRmwOp::Add)   \
    F(I32AtomicRmwAddMemIdxM64, uint32_t, uint32_t, Memory::AtomicRmwOp::Add)      \
    F(I32AtomicRmw8AddUMemIdxM64, uint32_t, uint8_t, Memory::AtomicRmwOp::Add)     \
    F(I32AtomicRmw16AddUMemIdxM64, uint32_t, uint16_t, Memory::AtomicRmwOp::Add)   \
                                                                                   \
    F(I64AtomicRmwSubMemIdxM64, uint64_t, uint64_t, Memory::AtomicRmwOp::Sub)      \
    F(I64AtomicRmw8SubUMemIdxM64, uint64_t, uint8_t, Memory::AtomicRmwOp::Sub)     \
    F(I64AtomicRmw16SubUMemIdxM64, uint64_t, uint16_t, Memory::AtomicRmwOp::Sub)   \
    F(I64AtomicRmw32SubUMemIdxM64, uint64_t, uint32_t, Memory::AtomicRmwOp::Sub)   \
    F(I32AtomicRmwSubMemIdxM64, uint32_t, uint32_t, Memory::AtomicRmwOp::Sub)      \
    F(I32AtomicRmw8SubUMemIdxM64, uint32_t, uint8_t, Memory::AtomicRmwOp::Sub)     \
    F(I32AtomicRmw16SubUMemIdxM64, uint32_t, uint16_t, Memory::AtomicRmwOp::Sub)   \
                                                                                   \
    F(I64AtomicRmwAndMemIdxM64, uint64_t, uint64_t, Memory::AtomicRmwOp::And)      \
    F(I64AtomicRmw8AndUMemIdxM64, uint64_t, uint8_t, Memory::AtomicRmwOp::And)     \
    F(I64AtomicRmw16AndUMemIdxM64, uint64_t, uint16_t, Memory::AtomicRmwOp::And)   \
    F(I64AtomicRmw32AndUMemIdxM64, uint64_t, uint32_t, Memory::AtomicRmwOp::And)   \
    F(I32AtomicRmwAndMemIdxM64, uint32_t, uint32_t, Memory::AtomicRmwOp::And)      \
    F(I32AtomicRmw8AndUMemIdxM64, uint32_t, uint8_t, Memory::AtomicRmwOp::And)     \
    F(I32AtomicRmw16AndUMemIdxM64, uint32_t, uint16_t, Memory::AtomicRmwOp::And)   \
                                                                                   \
    F(I64AtomicRmwOrMemIdxM64, uint64_t, uint64_t, Memory::AtomicRmwOp::Or)        \
    F(I64AtomicRmw8OrUMemIdxM64, uint64_t, uint8_t, Memory::AtomicRmwOp::Or)       \
    F(I64AtomicRmw16OrUMemIdxM64, uint64_t, uint16_t, Memory::AtomicRmwOp::Or)     \
    F(I64AtomicRmw32OrUMemIdxM64, uint64_t, uint32_t, Memory::AtomicRmwOp::Or)     \
    F(I32AtomicRmwOrMemIdxM64, uint32_t, uint32_t, Memory::AtomicRmwOp::Or)        \
    F(I32AtomicRmw8OrUMemIdxM64, uint32_t, uint8_t, Memory::AtomicRmwOp::Or)       \
    F(I32AtomicRmw16OrUMemIdxM64, uint32_t, uint16_t, Memory::AtomicRmwOp::Or)     \
                                                                                   \
    F(I64AtomicRmwXorMemIdxM64, uint64_t, uint64_t, Memory::AtomicRmwOp::Xor)      \
    F(I64AtomicRmw8XorUMemIdxM64, uint64_t, uint8_t, Memory::AtomicRmwOp::Xor)     \
    F(I64AtomicRmw16XorUMemIdxM64, uint64_t, uint16_t, Memory::AtomicRmwOp::Xor)   \
    F(I64AtomicRmw32XorUMemIdxM64, uint64_t, uint32_t, Memory::AtomicRmwOp::Xor)   \
    F(I32AtomicRmwXorMemIdxM64, uint32_t, uint32_t, Memory::AtomicRmwOp::Xor)      \
    F(I32AtomicRmw8XorUMemIdxM64, uint32_t, uint8_t, Memory::AtomicRmwOp::Xor)     \
    F(I32AtomicRmw16XorUMemIdxM64, uint32_t, uint16_t, Memory::AtomicRmwOp::Xor)   \
                                                                                   \
    F(I64AtomicRmwXchgMemIdxM64, uint64_t, uint64_t, Memory::AtomicRmwOp::Xchg)    \
    F(I64AtomicRmw8XchgUMemIdxM64, uint64_t, uint8_t, Memory::AtomicRmwOp::Xchg)   \
    F(I64AtomicRmw16XchgUMemIdxM64, uint64_t, uint16_t, Memory::AtomicRmwOp::Xchg) \
    F(I64AtomicRmw32XchgUMemIdxM64, uint64_t, uint32_t, Memory::AtomicRmwOp::Xchg) \
    F(I32AtomicRmwXchgMemIdxM64, uint32_t, uint32_t, Memory::AtomicRmwOp::Xchg)    \
    F(I32AtomicRmw8XchgUMemIdxM64, uint32_t, uint8_t, Memory::AtomicRmwOp::Xchg)   \
    F(I32AtomicRmw16XchgUMemIdxM64, uint32_t, uint16_t, Memory::AtomicRmwOp::Xchg)

#define FOR_EACH_BYTECODE_ATOMIC_RMW_CMPXCHG_OP(F) \
    F(I32AtomicRmwCmpxchg, uint32_t, uint32_t)     \
    F(I64AtomicRmwCmpxchg, uint64_t, uint64_t)     \
    F(I32AtomicRmw8CmpxchgU, uint32_t, uint8_t)    \
    F(I32AtomicRmw16CmpxchgU, uint32_t, uint16_t)  \
    F(I64AtomicRmw8CmpxchgU, uint64_t, uint8_t)    \
    F(I64AtomicRmw16CmpxchgU, uint64_t, uint16_t)  \
    F(I64AtomicRmw32CmpxchgU, uint64_t, uint32_t)

#define FOR_EACH_BYTECODE_ATOMIC_RMW_CMPXCHG_M64_OP(F) \
    F(I32AtomicRmwCmpxchgM64, uint32_t, uint32_t)      \
    F(I64AtomicRmwCmpxchgM64, uint64_t, uint64_t)      \
    F(I32AtomicRmw8CmpxchgUM64, uint32_t, uint8_t)     \
    F(I32AtomicRmw16CmpxchgUM64, uint32_t, uint16_t)   \
    F(I64AtomicRmw8CmpxchgUM64, uint64_t, uint8_t)     \
    F(I64AtomicRmw16CmpxchgUM64, uint64_t, uint16_t)   \
    F(I64AtomicRmw32CmpxchgUM64, uint64_t, uint32_t)

#define FOR_EACH_BYTECODE_ATOMIC_RMW_CMPXCHG_MEMIDX_OP(F) \
    F(I32AtomicRmwCmpxchgMemIdx, uint32_t, uint32_t)      \
    F(I64AtomicRmwCmpxchgMemIdx, uint64_t, uint64_t)      \
    F(I32AtomicRmw8CmpxchgUMemIdx, uint32_t, uint8_t)     \
    F(I32AtomicRmw16CmpxchgUMemIdx, uint32_t, uint16_t)   \
    F(I64AtomicRmw8CmpxchgUMemIdx, uint64_t, uint8_t)     \
    F(I64AtomicRmw16CmpxchgUMemIdx, uint64_t, uint16_t)   \
    F(I64AtomicRmw32CmpxchgUMemIdx, uint64_t, uint32_t)

#define FOR_EACH_BYTECODE_ATOMIC_RMW_CMPXCHG_MEMIDX_M64_OP(F) \
    F(I32AtomicRmwCmpxchgMemIdxM64, uint32_t, uint32_t)       \
    F(I64AtomicRmwCmpxchgMemIdxM64, uint64_t, uint64_t)       \
    F(I32AtomicRmw8CmpxchgUMemIdxM64, uint32_t, uint8_t)      \
    F(I32AtomicRmw16CmpxchgUMemIdxM64, uint32_t, uint16_t)    \
    F(I64AtomicRmw8CmpxchgUMemIdxM64, uint64_t, uint8_t)      \
    F(I64AtomicRmw16CmpxchgUMemIdxM64, uint64_t, uint16_t)    \
    F(I64AtomicRmw32CmpxchgUMemIdxM64, uint64_t, uint32_t)

#define FOR_EACH_BYTECODE_ATOMIC_OTHER(F) \
    F(MemoryAtomicNotify)                 \
    F(MemoryAtomicWait32)                 \
    F(MemoryAtomicWait64)                 \
    F(AtomicFence)

#define FOR_EACH_BYTECODE_ATOMIC_OTHER_M64(F) \
    F(MemoryAtomicNotifyM64)                  \
    F(MemoryAtomicWait32M64)                  \
    F(MemoryAtomicWait64M64)

#define FOR_EACH_BYTECODE_ATOMIC_OTHER_MEMIDX(F) \
    F(MemoryAtomicNotifyMemIdx)                  \
    F(MemoryAtomicWait32MemIdx)                  \
    F(MemoryAtomicWait64MemIdx)

#define FOR_EACH_BYTECODE_ATOMIC_OTHER_MEMIDX_M64(F) \
    F(MemoryAtomicNotifyMemIdxM64)                   \
    F(MemoryAtomicWait32MemIdxM64)                   \
    F(MemoryAtomicWait64MemIdxM64)

#define FOR_EACH_BYTECODE_RELAXED_SIMD_UNARY_OTHER(F)                            \
    F(I32X4RelaxedTruncF32X4S, (simdTruncSatOperation<float, int32_t>))          \
    F(I32X4RelaxedTruncF32X4U, (simdTruncSatOperation<float, uint32_t>))         \
    F(I32X4RelaxedTruncF64X2SZero, (simdTruncSatZeroOperation<double, int32_t>)) \
    F(I32X4RelaxedTruncF64X2UZero, (simdTruncSatZeroOperation<double, uint32_t>))

#define FOR_EACH_BYTECODE_RELAXED_SIMD_BINARY_OP(F) \
    F(F32X4RelaxedMin, floatMin, float, float)      \
    F(F32X4RelaxedMax, floatMax, float, float)      \
    F(F64X2RelaxedMin, floatMin, double, double)    \
    F(F64X2RelaxedMax, floatMax, double, double)    \
    F(I16X8RelaxedQ15mulrS, saturatingRoundingQMul, int16_t, int16_t)

#define FOR_EACH_BYTECODE_RELAXED_SIMD_BINARY_OTHER(F)      \
    F(I8X16RelaxedSwizzle, (simdSwizzleOperation<uint8_t>)) \
    F(I16X8DotI8X16I7X16S, (simdDotOperation<int8_t, uint16_t>))

#define FOR_EACH_BYTECODE_RELAXED_SIMD_TERNARY_OP(F)   \
    F(F32X4RelaxedMadd, floatMulAdd, float, float)     \
    F(F32X4RelaxedNmadd, floatNegMulAdd, float, float) \
    F(F64X2RelaxedMadd, floatMulAdd, double, double)   \
    F(F64X2RelaxedNmadd, floatNegMulAdd, double, double)

#define FOR_EACH_BYTECODE_RELAXED_SIMD_TERNARY_OTHER(F) \
    F(I32X4DotI8X16I7X16AddS, (simdDotAddOperation))    \
    F(I8X16RelaxedLaneSelect, (simdBitSelectOperation)) \
    F(I16X8RelaxedLaneSelect, (simdBitSelectOperation)) \
    F(I32X4RelaxedLaneSelect, (simdBitSelectOperation)) \
    F(I64X2RelaxedLaneSelect, (simdBitSelectOperation))

#define FOR_EACH_BYTECODE(F)                        \
    FOR_EACH_BYTECODE_OP(F)                         \
    FOR_EACH_BYTECODE_BINARY_OP(F)                  \
    FOR_EACH_BYTECODE_UNARY_OP(F)                   \
    FOR_EACH_BYTECODE_UNARY_OP_2(F)                 \
    FOR_EACH_BYTECODE_MEMIDX_OP(F)                  \
    FOR_EACH_BYTECODE_MEMIDX_M64_OP(F)              \
    FOR_EACH_BYTECODE_LOAD_OP(F)                    \
    FOR_EACH_BYTECODE_LOAD_M64_OP(F)                \
    FOR_EACH_BYTECODE_STORE_OP(F)                   \
    FOR_EACH_BYTECODE_STORE_M64_OP(F)               \
    FOR_EACH_BYTECODE_SIMD_BINARY_OP(F)             \
    FOR_EACH_BYTECODE_SIMD_BINARY_SHIFT_OP(F)       \
    FOR_EACH_BYTECODE_SIMD_BINARY_OTHER(F)          \
    FOR_EACH_BYTECODE_RELAXED_SIMD_BINARY_OP(F)     \
    FOR_EACH_BYTECODE_RELAXED_SIMD_BINARY_OTHER(F)  \
    FOR_EACH_BYTECODE_SIMD_UNARY_OP(F)              \
    FOR_EACH_BYTECODE_SIMD_UNARY_CONVERT_OP(F)      \
    FOR_EACH_BYTECODE_RELAXED_SIMD_UNARY_OTHER(F)   \
    FOR_EACH_BYTECODE_RELAXED_SIMD_TERNARY_OP(F)    \
    FOR_EACH_BYTECODE_RELAXED_SIMD_TERNARY_OTHER(F) \
    FOR_EACH_BYTECODE_SIMD_UNARY_OTHER(F)           \
    FOR_EACH_BYTECODE_SIMD_LOAD_SPLAT_OP(F)         \
    FOR_EACH_BYTECODE_SIMD_LOAD_SPLAT_M64_OP(F)     \
    FOR_EACH_BYTECODE_SIMD_LOAD_EXTEND_OP(F)        \
    FOR_EACH_BYTECODE_SIMD_LOAD_EXTEND_M64_OP(F)    \
    FOR_EACH_BYTECODE_SIMD_LOAD_LANE_OP(F)          \
    FOR_EACH_BYTECODE_SIMD_LOAD_LANE_M64_OP(F)      \
    FOR_EACH_BYTECODE_SIMD_STORE_LANE_OP(F)         \
    FOR_EACH_BYTECODE_SIMD_STORE_LANE_M64_OP(F)     \
    FOR_EACH_BYTECODE_SIMD_EXTRACT_LANE_OP(F)       \
    FOR_EACH_BYTECODE_SIMD_REPLACE_LANE_OP(F)       \
    FOR_EACH_BYTECODE_SIMD_ETC_OP(F)                \
    FOR_EACH_BYTECODE_SIMD_ETC_M64_OP(F)            \
    FOR_EACH_BYTECODE_ATOMIC_LOAD_OP(F)             \
    FOR_EACH_BYTECODE_ATOMIC_LOAD_M64_OP(F)         \
    FOR_EACH_BYTECODE_ATOMIC_STORE_OP(F)            \
    FOR_EACH_BYTECODE_ATOMIC_STORE_M64_OP(F)        \
    FOR_EACH_BYTECODE_ATOMIC_RMW_OP(F)              \
    FOR_EACH_BYTECODE_ATOMIC_RMW_M64_OP(F)          \
    FOR_EACH_BYTECODE_ATOMIC_RMW_CMPXCHG_OP(F)      \
    FOR_EACH_BYTECODE_ATOMIC_RMW_CMPXCHG_M64_OP(F)  \
    FOR_EACH_BYTECODE_ATOMIC_OTHER(F)               \
    FOR_EACH_BYTECODE_ATOMIC_OTHER_M64(F)

template <typename T>
class UnalignedValue {
public:
    UnalignedValue() = default;
    UnalignedValue(T value)
    {
        memcpy(m_storage, &value, sizeof(T));
    }

    UnalignedValue& operator=(T value)
    {
        memcpy(m_storage, &value, sizeof(T));
        return *this;
    }

    operator T() const
    {
        T value;
        memcpy(&value, m_storage, sizeof(T));
        return value;
    }

private:
    COMPILE_ASSERT(sizeof(T) % sizeof(uint32_t) == 0, "");
    uint32_t m_storage[sizeof(T) / sizeof(uint32_t)];
};

#if defined(WALRUS_ENABLE_COMPUTED_GOTO)
#if defined(WALRUS_64)
typedef int32_t OpcodeHandler;
#else
typedef void* OpcodeHandler;
#endif
#endif

class ByteCode {
public:
    // clang-format off
    enum Opcode : uint32_t {
#define DECLARE_BYTECODE(name, ...) name##Opcode,
        FOR_EACH_BYTECODE(DECLARE_BYTECODE)
#undef DECLARE_BYTECODE
        OpcodeKindEnd,
    };
    // clang-format on

    static size_t alignedSize(const size_t originalSize)
    {
        return (originalSize + (alignof(ByteCode) - 1)) & ~(alignof(ByteCode) - 1);
    }

    Opcode opcode() const;
    size_t getSize() const;

protected:
    friend class Interpreter;
    friend class ByteCodeTable;
    ByteCode(Opcode opcode);

    ByteCode()
#if defined(WALRUS_ENABLE_COMPUTED_GOTO)
        : m_opcodeHandler(0)
#else
        : m_opcode(Opcode::OpcodeKindEnd)
#endif
    {
    }

    union {
        Opcode m_opcode;
#if defined(WALRUS_ENABLE_COMPUTED_GOTO)
        OpcodeHandler m_opcodeHandler;
#endif
    };
};

class ByteCodeOffset2 : public ByteCode {
public:
    ByteCodeOffset2(Opcode opcode, ByteCodeStackOffset stackOffset1, ByteCodeStackOffset stackOffset2)
        : ByteCode(opcode)
        , m_stackOffset1(stackOffset1)
        , m_stackOffset2(stackOffset2)
    {
    }

    ByteCodeStackOffset stackOffset1() const { return m_stackOffset1; }
    ByteCodeStackOffset stackOffset2() const { return m_stackOffset2; }

protected:
    ByteCodeStackOffset m_stackOffset1;
    ByteCodeStackOffset m_stackOffset2;
};

class ByteCodeOffset3 : public ByteCode {
public:
    ByteCodeOffset3(Opcode opcode, ByteCodeStackOffset stackOffset1, ByteCodeStackOffset stackOffset2, ByteCodeStackOffset stackOffset3)
        : ByteCode(opcode)
        , m_stackOffsets{ stackOffset1, stackOffset2, stackOffset3 }
    {
    }

    const ByteCodeStackOffset* stackOffsets() const { return m_stackOffsets; }
    ByteCodeStackOffset stackOffset1() const { return m_stackOffsets[0]; }
    ByteCodeStackOffset stackOffset2() const { return m_stackOffsets[1]; }
    ByteCodeStackOffset stackOffset3() const { return m_stackOffsets[2]; }

protected:
    ByteCodeStackOffset m_stackOffsets[3];
};

class ByteCodeOffsetValue : public ByteCode {
public:
    enum class BranchHint : uint8_t {
        None,
        NotTaken,
        Taken,
    };

    ByteCodeOffsetValue(Opcode opcode, ByteCodeStackOffset stackOffset, uint32_t value)
        : ByteCode(opcode)
        , m_stackOffset(stackOffset)
        , m_branchHint(BranchHint::None)
        , m_value(value)
    {
    }

    ByteCodeStackOffset stackOffset() const { return m_stackOffset; }
    uint32_t uint32Value() const { return m_value; }
    int32_t int32Value() const { return static_cast<int32_t>(m_value); }
#if defined(WALRUS_PROFILER)
    void setInt32Value(int32_t value)
    {
        m_value = static_cast<uint32_t>(value);
    }
#endif
    BranchHint branchHint() const
    {
        return m_branchHint;
    }
    void setBranchHint(BranchHint hint) { m_branchHint = hint; }

#if !defined(NDEBUG)
    void dumpBranchHint()
    {
        if (m_branchHint != BranchHint::None) {
            printf(" hint: %s", m_branchHint == BranchHint::Taken ? "taken" : "not taken");
        }
    }
#endif

protected:
    ByteCodeStackOffset m_stackOffset;
    BranchHint m_branchHint;
    uint32_t m_value;
};

class ByteCodeOffset2ValueBase : public ByteCode {
public:
    ByteCodeOffset2ValueBase(Opcode opcode, ByteCodeStackOffset stackOffset1, ByteCodeStackOffset stackOffset2)
        : ByteCode(opcode)
        , m_stackOffset1(stackOffset1)
        , m_stackOffset2(stackOffset2)
    {
    }

    ByteCodeStackOffset stackOffset1() const { return m_stackOffset1; }
    ByteCodeStackOffset stackOffset2() const { return m_stackOffset2; }

protected:
    ByteCodeStackOffset m_stackOffset1;
    ByteCodeStackOffset m_stackOffset2;
};

#define BYTE_CODE_OFFSET_2_VALUE(className, valueType, signedValueType)                                               \
    class className : public ByteCodeOffset2ValueBase {                                                               \
    public:                                                                                                           \
        className(Opcode opcode, ByteCodeStackOffset stackOffset1, ByteCodeStackOffset stackOffset2, valueType value) \
            : ByteCodeOffset2ValueBase(opcode, stackOffset1, stackOffset2)                                            \
            , m_value(value)                                                                                          \
        {                                                                                                             \
        }                                                                                                             \
        valueType uintValue() const { return m_value; }                                                               \
        signedValueType intValue() const { return static_cast<signedValueType>(m_value); }                            \
                                                                                                                      \
    protected:                                                                                                        \
        UnalignedValue<valueType> m_value;                                                                            \
    };

BYTE_CODE_OFFSET_2_VALUE(ByteCodeOffset2Value, uint32_t, int32_t);
BYTE_CODE_OFFSET_2_VALUE(ByteCodeOffset2Value64, uint64_t, int64_t);

#define BYTE_CODE_OFFSET_2_VALUE_MEM_IDX(className, valueType, signedValueType)                                                                           \
    class className : public ByteCodeOffset2ValueBase {                                                                                                   \
    public:                                                                                                                                               \
        className(uint32_t index, uint32_t alignment, Opcode opcode, ByteCodeStackOffset stackOffset1, ByteCodeStackOffset stackOffset2, valueType value) \
            : ByteCodeOffset2ValueBase(opcode, stackOffset1, stackOffset2)                                                                                \
            , m_value(value)                                                                                                                              \
            , m_memIndex(index)                                                                                                                           \
            , m_alignment(alignment)                                                                                                                      \
        {                                                                                                                                                 \
        }                                                                                                                                                 \
        uint16_t memIndex() const { return m_memIndex; }                                                                                                  \
        uint16_t alignment() const { return m_alignment; }                                                                                                \
        valueType uintValue() const { return m_value; }                                                                                                   \
        signedValueType intValue() const { return static_cast<signedValueType>(m_value); }                                                                \
                                                                                                                                                          \
    protected:                                                                                                                                            \
        UnalignedValue<valueType> m_value;                                                                                                                \
        uint16_t m_memIndex;                                                                                                                              \
        uint16_t m_alignment;                                                                                                                             \
    };

BYTE_CODE_OFFSET_2_VALUE_MEM_IDX(ByteCodeOffset2ValueMemIdx, uint32_t, int32_t);
BYTE_CODE_OFFSET_2_VALUE_MEM_IDX(ByteCodeOffset2Value64MemIdx, uint64_t, int64_t);

class ByteCodeOffset4 : public ByteCode {
public:
    ByteCodeOffset4(Opcode opcode, ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset, ByteCodeStackOffset src2Offset, ByteCodeStackOffset dstOffset)
        : ByteCode(opcode)
        , m_stackOffsets{ src0Offset, src1Offset, src2Offset, dstOffset }
    {
    }

    const ByteCodeStackOffset* srcOffsets() const { return m_stackOffsets; }
    ByteCodeStackOffset src0Offset() const { return m_stackOffsets[0]; }
    ByteCodeStackOffset src1Offset() const { return m_stackOffsets[1]; }
    ByteCodeStackOffset src2Offset() const { return m_stackOffsets[2]; }
    ByteCodeStackOffset dstOffset() const { return m_stackOffsets[3]; }

protected:
    ByteCodeStackOffset m_stackOffsets[4];
};

class ByteCodeOffset4ValueBase : public ByteCode {
public:
    ByteCodeOffset4ValueBase(Opcode opcode, ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset, ByteCodeStackOffset src2Offset, ByteCodeStackOffset dstOffset)
        : ByteCode(opcode)
        , m_stackOffset1(src0Offset)
        , m_stackOffset2(src1Offset)
        , m_stackOffset3(src2Offset)
        , m_stackOffset4(dstOffset)
    {
    }

    ByteCodeStackOffset src0Offset() const { return m_stackOffset1; }
    ByteCodeStackOffset src1Offset() const { return m_stackOffset2; }
    ByteCodeStackOffset src2Offset() const { return m_stackOffset3; }
    ByteCodeStackOffset dstOffset() const { return m_stackOffset4; }

protected:
    ByteCodeStackOffset m_stackOffset1;
    ByteCodeStackOffset m_stackOffset2;
    ByteCodeStackOffset m_stackOffset3;
    ByteCodeStackOffset m_stackOffset4;
};

#define BYTE_CODE_OFFSET_4_VALUE(className, valueType)                                                                                                                           \
    class className : public ByteCodeOffset4ValueBase {                                                                                                                          \
    public:                                                                                                                                                                      \
        className(Opcode opcode, ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset, ByteCodeStackOffset src2Offset, ByteCodeStackOffset dstOffset, valueType value) \
            : ByteCodeOffset4ValueBase(opcode, src0Offset, src1Offset, src2Offset, dstOffset)                                                                                    \
            , m_value(value)                                                                                                                                                     \
        {                                                                                                                                                                        \
        }                                                                                                                                                                        \
        valueType offset() const { return m_value; }                                                                                                                             \
                                                                                                                                                                                 \
    protected:                                                                                                                                                                   \
        UnalignedValue<valueType> m_value;                                                                                                                                       \
    };

BYTE_CODE_OFFSET_4_VALUE(ByteCodeOffset4Value, uint32_t);
BYTE_CODE_OFFSET_4_VALUE(ByteCodeOffset4Value64, uint64_t);

#define BYTE_CODE_OFFSET_4_VALUE_MEM_IDX(className, valueType)                                                                                                                                                       \
    class className : public ByteCodeOffset4ValueBase {                                                                                                                                                              \
    public:                                                                                                                                                                                                          \
        className(uint32_t index, uint32_t alignment, Opcode opcode, ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset, ByteCodeStackOffset src2Offset, ByteCodeStackOffset dstOffset, valueType value) \
            : ByteCodeOffset4ValueBase(opcode, src0Offset, src1Offset, src2Offset, dstOffset)                                                                                                                        \
            , m_memIndex(index)                                                                                                                                                                                      \
            , m_alignment(alignment)                                                                                                                                                                                 \
            , m_value(value)                                                                                                                                                                                         \
        {                                                                                                                                                                                                            \
        }                                                                                                                                                                                                            \
        valueType offset() const { return m_value; }                                                                                                                                                                 \
        uint16_t memIndex() const { return m_memIndex; }                                                                                                                                                             \
        uint16_t alignment() const { return m_alignment; }                                                                                                                                                           \
                                                                                                                                                                                                                     \
    protected:                                                                                                                                                                                                       \
        uint16_t m_memIndex;                                                                                                                                                                                         \
        uint16_t m_alignment;                                                                                                                                                                                        \
        UnalignedValue<valueType> m_value;                                                                                                                                                                           \
    };

BYTE_CODE_OFFSET_4_VALUE_MEM_IDX(ByteCodeOffset4ValueMemIdx, uint32_t);
BYTE_CODE_OFFSET_4_VALUE_MEM_IDX(ByteCodeOffset4Value64MemIdx, uint64_t);

class ByteCodeTable {
public:
    ByteCodeTable();
#if defined(WALRUS_ENABLE_COMPUTED_GOTO)
    OpcodeHandler m_handlerTable[ByteCode::OpcodeKindEnd];
    std::unordered_map<OpcodeHandler, int> m_handlerToOpcodeTable;
#endif
};

extern ByteCodeTable g_byteCodeTable;

class Const32 : public ByteCode {
public:
    Const32(ByteCodeStackOffset dstOffset, uint32_t value)
        : ByteCode(Opcode::Const32Opcode)
        , m_dstOffset(dstOffset)
        , m_value(value)
    {
    }

    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }
    void setDstOffset(ByteCodeStackOffset o) { m_dstOffset = o; }
    uint32_t value() const { return m_value; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("const32 ");
        DUMP_BYTECODE_OFFSET(dstOffset);
        printf("value: %" PRId32, m_value);
    }
#endif

protected:
    ByteCodeStackOffset m_dstOffset;
    uint32_t m_value;
};


class Const64 : public ByteCode {
public:
    Const64(ByteCodeStackOffset dstOffset, uint64_t value)
        : ByteCode(Opcode::Const64Opcode)
        , m_dstOffset(dstOffset)
        , m_value(value)
    {
    }

    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }
    void setDstOffset(ByteCodeStackOffset o) { m_dstOffset = o; }
    uint64_t value() const { return m_value; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("const64 ");
        DUMP_BYTECODE_OFFSET(dstOffset);
        printf("value: %" PRIu64, value());
    }
#endif

protected:
    ByteCodeStackOffset m_dstOffset;
    UnalignedValue<uint64_t> m_value;
};

class Const128 : public ByteCode {
public:
    Const128(ByteCodeStackOffset dstOffset, uint8_t* value)
        : ByteCode(Opcode::Const128Opcode)
        , m_dstOffset(dstOffset)
    {
        ASSERT(!!value);
        memcpy(m_value, value, 16);
    }

    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }
    void setDstOffset(ByteCodeStackOffset o) { m_dstOffset = o; }
    const uint8_t* value() const { return reinterpret_cast<const uint8_t*>(m_value); }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("const128 ");
        DUMP_BYTECODE_OFFSET(dstOffset);
    }
#endif

protected:
    ByteCodeStackOffset m_dstOffset;
    // Maintains 32 bit alignment.
    uint32_t m_value[4];
};

// dummy ByteCode for binary operation
class BinaryOperation : public ByteCodeOffset3 {
public:
    BinaryOperation(Opcode code, ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset, ByteCodeStackOffset dstOffset)
        : ByteCodeOffset3(code, src0Offset, src1Offset, dstOffset)
    {
    }

    const ByteCodeStackOffset* srcOffset() const { return stackOffsets(); }
    ByteCodeStackOffset dstOffset() const { return stackOffset3(); }
    void setDstOffset(ByteCodeStackOffset o) { m_stackOffsets[2] = o; }
#if !defined(NDEBUG)
    void dump(size_t pos)
    {
    }
#endif
};

#if !defined(NDEBUG)
#define DEFINE_BINARY_BYTECODE_DUMP(name)                                                                                                                          \
    void dump(size_t pos)                                                                                                                                          \
    {                                                                                                                                                              \
        printf(#name " src1: %" PRIu32 " src2: %" PRIu32 " dst: %" PRIu32, (uint32_t)m_stackOffsets[0], (uint32_t)m_stackOffsets[1], (uint32_t)m_stackOffsets[2]); \
    }
#else
#define DEFINE_BINARY_BYTECODE_DUMP(name)
#endif

#define DEFINE_BINARY_BYTECODE(name, ...)                                                                   \
    class name : public BinaryOperation {                                                                   \
    public:                                                                                                 \
        name(ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset, ByteCodeStackOffset dstOffset) \
            : BinaryOperation(Opcode::name##Opcode, src0Offset, src1Offset, dstOffset)                      \
        {                                                                                                   \
        }                                                                                                   \
        DEFINE_BINARY_BYTECODE_DUMP(name)                                                                   \
    };

// dummy ByteCode for unary operation
class UnaryOperation : public ByteCodeOffset2 {
public:
    UnaryOperation(Opcode code, ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset)
        : ByteCodeOffset2(code, srcOffset, dstOffset)
    {
    }

    ByteCodeStackOffset srcOffset() const { return stackOffset1(); }
    ByteCodeStackOffset dstOffset() const { return stackOffset2(); }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
    }
#endif
};

#if !defined(NDEBUG)

#define DEFINE_UNARY_BYTECODE_DUMP(name)                                                               \
    void dump(size_t pos)                                                                              \
    {                                                                                                  \
        printf(#name " src: %" PRIu32 " dst: %" PRIu32, (uint32_t)srcOffset(), (uint32_t)dstOffset()); \
    }
#else
#define DEFINE_UNARY_BYTECODE_DUMP(name)
#endif

#define DEFINE_UNARY_BYTECODE(name, ...)                                   \
    class name : public UnaryOperation {                                   \
    public:                                                                \
        name(ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset) \
            : UnaryOperation(Opcode::name##Opcode, srcOffset, dstOffset)   \
        {                                                                  \
        }                                                                  \
        DEFINE_UNARY_BYTECODE_DUMP(name)                                   \
    };

// dummy ByteCode for ternary operation
class TernaryOperation : public ByteCodeOffset4 {
public:
    TernaryOperation(Opcode code, ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset, ByteCodeStackOffset src2Offset, ByteCodeStackOffset dstOffset)
        : ByteCodeOffset4(code, src0Offset, src1Offset, src2Offset, dstOffset)
    {
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
    }
#endif
};

#if !defined(NDEBUG)
#define DEFINE_TERNARY_BYTECODE_DUMP(name)                                                                                                                                                                        \
    void dump(size_t pos)                                                                                                                                                                                         \
    {                                                                                                                                                                                                             \
        printf(#name " src1: %" PRIu32 " src2: %" PRIu32 " src3: %" PRIu32 " dst: %" PRIu32, (uint32_t)m_stackOffsets[0], (uint32_t)m_stackOffsets[1], (uint32_t)m_stackOffsets[2], (uint32_t)m_stackOffsets[3]); \
    }
#else
#define DEFINE_TERNARY_BYTECODE_DUMP(name)
#endif

#define DEFINE_TERNARY_BYTECODE(name, ...)                                                                                                  \
    class name : public TernaryOperation {                                                                                                  \
    public:                                                                                                                                 \
        name(ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset, ByteCodeStackOffset src2Offset, ByteCodeStackOffset dstOffset) \
            : TernaryOperation(Opcode::name##Opcode, src0Offset, src1Offset, src2Offset, dstOffset)                                         \
        {                                                                                                                                   \
        }                                                                                                                                   \
        DEFINE_TERNARY_BYTECODE_DUMP(name)                                                                                                  \
    };


FOR_EACH_BYTECODE_BINARY_OP(DEFINE_BINARY_BYTECODE)
FOR_EACH_BYTECODE_UNARY_OP(DEFINE_UNARY_BYTECODE)
FOR_EACH_BYTECODE_UNARY_OP_2(DEFINE_UNARY_BYTECODE)
FOR_EACH_BYTECODE_SIMD_BINARY_OP(DEFINE_BINARY_BYTECODE)
FOR_EACH_BYTECODE_SIMD_BINARY_SHIFT_OP(DEFINE_BINARY_BYTECODE)
FOR_EACH_BYTECODE_SIMD_BINARY_OTHER(DEFINE_BINARY_BYTECODE)
FOR_EACH_BYTECODE_RELAXED_SIMD_BINARY_OP(DEFINE_BINARY_BYTECODE)
FOR_EACH_BYTECODE_RELAXED_SIMD_BINARY_OTHER(DEFINE_BINARY_BYTECODE)
FOR_EACH_BYTECODE_SIMD_UNARY_OP(DEFINE_UNARY_BYTECODE)
FOR_EACH_BYTECODE_SIMD_UNARY_CONVERT_OP(DEFINE_UNARY_BYTECODE)
FOR_EACH_BYTECODE_SIMD_UNARY_OTHER(DEFINE_UNARY_BYTECODE)
FOR_EACH_BYTECODE_RELAXED_SIMD_UNARY_OTHER(DEFINE_UNARY_BYTECODE)
FOR_EACH_BYTECODE_RELAXED_SIMD_TERNARY_OP(DEFINE_TERNARY_BYTECODE)
FOR_EACH_BYTECODE_RELAXED_SIMD_TERNARY_OTHER(DEFINE_TERNARY_BYTECODE)

DEFINE_UNARY_BYTECODE(RefI31)

#define DEFINE_MOVE_BYTECODE(name)                                         \
    class name : public ByteCodeOffset2 {                                  \
    public:                                                                \
        name(ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset) \
            : ByteCodeOffset2(Opcode::name##Opcode, srcOffset, dstOffset)  \
        {                                                                  \
        }                                                                  \
        ByteCodeStackOffset srcOffset() const { return stackOffset1(); }   \
        ByteCodeStackOffset dstOffset() const { return stackOffset2(); }   \
        DEFINE_UNARY_BYTECODE_DUMP(name)                                   \
    };

DEFINE_MOVE_BYTECODE(MoveI32)
DEFINE_MOVE_BYTECODE(MoveI64)
DEFINE_MOVE_BYTECODE(MoveV128)

class MoveFloat : public ByteCode {
public:
    MoveFloat(Opcode code, ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset)
        : ByteCode(code)
        , m_srcOffset(srcOffset)
        , m_dstOffset(dstOffset)
    {
    }

    ByteCodeStackOffset srcOffset() const { return m_srcOffset; }
    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }

protected:
    ByteCodeStackOffset m_srcOffset;
    ByteCodeStackOffset m_dstOffset;
};

#if !defined(NDEBUG)
#define DEFINE_MOVE_FLOAT_DUMP(name)                                                                   \
    void dump(size_t pos)                                                                              \
    {                                                                                                  \
        printf(#name " src: %" PRIu32 " dst: %" PRIu32, (uint32_t)m_srcOffset, (uint32_t)m_dstOffset); \
    }
#else
#define DEFINE_MOVE_FLOAT_DUMP(name)
#endif

#define DEFINE_MOVE_FLOAT_BYTECODE(name)                                   \
    class name : public MoveFloat {                                        \
    public:                                                                \
        name(ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset) \
            : MoveFloat(Opcode::name##Opcode, srcOffset, dstOffset)        \
        {                                                                  \
        }                                                                  \
        DEFINE_MOVE_FLOAT_DUMP(name)                                       \
    };

DEFINE_MOVE_FLOAT_BYTECODE(MoveF32)
DEFINE_MOVE_FLOAT_BYTECODE(MoveF64)

#undef DEFINE_BINARY_BYTECODE_DUMP
#undef DEFINE_BINARY_BYTECODE
#undef DEFINE_UNARY_BYTECODE_DUMP
#undef DEFINE_UNARY_BYTECODE

class Call : public ByteCode {
public:
    Call(uint32_t index, uint16_t parameterOffsetsSize, uint16_t resultOffsetsSize)
        : ByteCode(Opcode::CallOpcode)
        , m_index(index)
        , m_parameterOffsetsSize(parameterOffsetsSize)
        , m_resultOffsetsSize(resultOffsetsSize)
    {
    }

    uint32_t index() const { return m_index; }
    ByteCodeStackOffset* stackOffsets() const
    {
        return reinterpret_cast<ByteCodeStackOffset*>(reinterpret_cast<size_t>(this) + sizeof(Call));
    }

    uint16_t parameterOffsetsSize() const
    {
        return m_parameterOffsetsSize;
    }

    uint16_t resultOffsetsSize() const
    {
        return m_resultOffsetsSize;
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("call ");
        printf("index: %" PRId32 " ", m_index);
        size_t c = 0;
        auto arr = stackOffsets();
        printf("paramOffsets: ");
        for (size_t i = 0; i < m_parameterOffsetsSize; i++) {
            printf("%" PRIu32 " ", (uint32_t)arr[c++]);
        }
        printf(" ");

        printf("resultOffsets: ");
        for (size_t i = 0; i < m_resultOffsetsSize; i++) {
            printf("%" PRIu32 " ", (uint32_t)arr[c++]);
        }
    }
#endif

protected:
    uint32_t m_index;
    uint16_t m_parameterOffsetsSize;
    uint16_t m_resultOffsetsSize;
};

class CallTable : public ByteCode {
public:
    CallTable(Opcode opcode, ByteCodeStackOffset calleeOffset, uint32_t tableIndex,
              FunctionType* functionType, uint16_t parameterOffsetsSize, uint16_t resultOffsetsSize)
        : ByteCode(opcode)
        , m_calleeOffset(calleeOffset)
        , m_tableIndex(tableIndex)
        , m_functionType(functionType)
        , m_parameterOffsetsSize(parameterOffsetsSize)
        , m_resultOffsetsSize(resultOffsetsSize)
    {
    }

    ByteCodeStackOffset calleeOffset() const { return m_calleeOffset; }
    uint32_t tableIndex() const { return m_tableIndex; }
    FunctionType* functionType() const { return m_functionType; }
    uint16_t parameterOffsetsSize() const { return m_parameterOffsetsSize; }
    uint16_t resultOffsetsSize() const { return m_resultOffsetsSize; }

    ByteCodeStackOffset* stackOffsets() const
    {
        return reinterpret_cast<ByteCodeStackOffset*>(reinterpret_cast<size_t>(this) + sizeof(CallTable));
    }

protected:
    ByteCodeStackOffset m_calleeOffset;
    uint32_t m_tableIndex;
    UnalignedValue<FunctionType*> m_functionType;
    uint16_t m_parameterOffsetsSize;
    uint16_t m_resultOffsetsSize;
};

#define DEFINE_CALL_INDIRECT(className, opStr)                                                                                      \
    class className : public CallTable {                                                                                            \
    public:                                                                                                                         \
        className(ByteCodeStackOffset calleeOffset, uint32_t tableIndex, FunctionType* functionType,                                \
                  uint16_t parameterOffsetsSize, uint16_t resultOffsetsSize)                                                        \
            : CallTable(Opcode::className##Opcode, calleeOffset, tableIndex, functionType, parameterOffsetsSize, resultOffsetsSize) \
        {                                                                                                                           \
        }                                                                                                                           \
                                                                                                                                    \
        IF_DEBUG_ENABLED(                                                                                                           \
            void dump(size_t pos) {                                                                                                 \
                printf("%s tableIndex: %" PRId32 " ", opStr, m_tableIndex);                                                         \
                DUMP_BYTECODE_OFFSET(calleeOffset);                                                                                 \
                                                                                                                                    \
                size_t c = 0;                                                                                                       \
                auto arr = stackOffsets();                                                                                          \
                printf("paramOffsets: ");                                                                                           \
                for (size_t i = 0; i < parameterOffsetsSize(); i++) {                                                               \
                    printf("%" PRIu32 " ", (uint32_t)arr[c++]);                                                                     \
                }                                                                                                                   \
                printf(" ");                                                                                                        \
                                                                                                                                    \
                printf("resultOffsets: ");                                                                                          \
                for (size_t i = 0; i < resultOffsetsSize(); i++) {                                                                  \
                    printf("%" PRIu32 " ", (uint32_t)arr[c++]);                                                                     \
                }                                                                                                                   \
            })                                                                                                                      \
    };

DEFINE_CALL_INDIRECT(CallIndirect, "CallIndirect")
DEFINE_CALL_INDIRECT(CallIndirectM64, "CallIndirectM64")

class CallRef : public ByteCode {
public:
    CallRef(ByteCodeStackOffset stackOffset, FunctionType* functionType,
            uint16_t parameterOffsetsSize, uint16_t resultOffsetsSize)
        : ByteCode(Opcode::CallRefOpcode)
        , m_calleeOffset(stackOffset)
        , m_functionType(functionType)
        , m_parameterOffsetsSize(parameterOffsetsSize)
        , m_resultOffsetsSize(resultOffsetsSize)
    {
    }

    ByteCodeStackOffset calleeOffset() const { return m_calleeOffset; }
    FunctionType* functionType() const { return m_functionType; }
    ByteCodeStackOffset* stackOffsets() const
    {
        return reinterpret_cast<ByteCodeStackOffset*>(reinterpret_cast<size_t>(this) + sizeof(CallRef));
    }

    uint16_t parameterOffsetsSize() const
    {
        return m_parameterOffsetsSize;
    }

    uint16_t resultOffsetsSize() const
    {
        return m_resultOffsetsSize;
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("call_ref ");
        size_t c = 0;
        auto arr = stackOffsets();
        printf("paramOffsets: ");
        for (size_t i = 0; i < m_parameterOffsetsSize; i++) {
            printf("%" PRIu32 " ", (uint32_t)arr[c++]);
        }
        printf(" ");

        printf("resultOffsets: ");
        for (size_t i = 0; i < m_resultOffsetsSize; i++) {
            printf("%" PRIu32 " ", (uint32_t)arr[c++]);
        }
    }
#endif

protected:
    ByteCodeStackOffset m_calleeOffset;
    UnalignedValue<FunctionType*> m_functionType;
    uint16_t m_parameterOffsetsSize;
    uint16_t m_resultOffsetsSize;
};

class ReturnCall : public ByteCode {
public:
    ReturnCall(uint32_t index, uint16_t parameterOffsetsSize, uint16_t resultOffsetsSize,
               FunctionType* functionType)
        : ByteCode(Opcode::ReturnCallOpcode)
        , m_index(index)
        , m_parameterOffsetsSize(parameterOffsetsSize)
        , m_resultOffsetsSize(resultOffsetsSize)
    {
    }

    uint32_t index() const { return m_index; }
    ByteCodeStackOffset* stackOffsets() const
    {
        return reinterpret_cast<ByteCodeStackOffset*>(reinterpret_cast<size_t>(this) + sizeof(ReturnCall));
    }

    uint16_t parameterOffsetsSize() const
    {
        return m_parameterOffsetsSize;
    }

    uint16_t resultOffsetsSize() const
    {
        return m_resultOffsetsSize;
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("return_call ");
        printf("index: %" PRId32 " ", m_index);
        size_t c = 0;
        auto arr = stackOffsets();
        printf("paramOffsets: ");
        for (size_t i = 0; i < m_parameterOffsetsSize; i++) {
            printf("%" PRIu32 " ", (uint32_t)arr[c++]);
        }
        printf(" ");

        printf("resultOffsets: ");
        for (size_t i = 0; i < m_resultOffsetsSize; i++) {
            printf("%" PRIu32 " ", (uint32_t)arr[c++]);
        }
    }
#endif

protected:
    uint32_t m_index;
    uint16_t m_parameterOffsetsSize;
    uint16_t m_resultOffsetsSize;
};

DEFINE_CALL_INDIRECT(ReturnCallIndirect, "ReturnCallIndirect")
DEFINE_CALL_INDIRECT(ReturnCallIndirectM64, "ReturnCallIndirectM64")

class ReturnCallRef : public ByteCode {
public:
    ReturnCallRef(ByteCodeStackOffset stackOffset, FunctionType* functionType,
                  uint16_t parameterOffsetsSize, uint16_t resultOffsetsSize)
        : ByteCode(Opcode::ReturnCallRefOpcode)
        , m_calleeOffset(stackOffset)
        , m_functionType(functionType)
        , m_parameterOffsetsSize(parameterOffsetsSize)
        , m_resultOffsetsSize(resultOffsetsSize)
    {
    }

    ByteCodeStackOffset calleeOffset() const { return m_calleeOffset; }
    FunctionType* functionType() const { return m_functionType; }
    ByteCodeStackOffset* stackOffsets() const
    {
        return reinterpret_cast<ByteCodeStackOffset*>(reinterpret_cast<size_t>(this) + sizeof(ReturnCallRef));
    }

    uint16_t parameterOffsetsSize() const
    {
        return m_parameterOffsetsSize;
    }

    uint16_t resultOffsetsSize() const
    {
        return m_resultOffsetsSize;
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("return_call_ref ");
        size_t c = 0;
        auto arr = stackOffsets();
        printf("paramOffsets: ");
        for (size_t i = 0; i < m_parameterOffsetsSize; i++) {
            printf("%" PRIu32 " ", (uint32_t)arr[c++]);
        }
        printf(" ");

        printf("resultOffsets: ");
        for (size_t i = 0; i < m_resultOffsetsSize; i++) {
            printf("%" PRIu32 " ", (uint32_t)arr[c++]);
        }
    }
#endif

protected:
    ByteCodeStackOffset m_calleeOffset;
    UnalignedValue<FunctionType*> m_functionType;
    uint16_t m_parameterOffsetsSize;
    uint16_t m_resultOffsetsSize;
};

#define DEFINE_LOAD_OP(className, opcodeType, opStr)                            \
    class className : public ByteCodeOffset2 {                                  \
    public:                                                                     \
        className(ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset) \
            : ByteCodeOffset2(opcodeType, srcOffset, dstOffset)                 \
        {                                                                       \
        }                                                                       \
        ByteCodeStackOffset srcOffset() const { return stackOffset1(); }        \
        ByteCodeStackOffset dstOffset() const { return stackOffset2(); }        \
        IF_DEBUG_ENABLED(                                                       \
            void dump(size_t pos) {                                             \
                printf("load%s ", opStr);                                       \
                DUMP_BYTECODE_OFFSET(stackOffset1);                             \
                DUMP_BYTECODE_OFFSET(stackOffset2);                             \
            });                                                                 \
    };

DEFINE_LOAD_OP(Load32, Load32Opcode, "32");
DEFINE_LOAD_OP(Load32M64, Load32M64Opcode, "32M64");
DEFINE_LOAD_OP(Load64, Load64Opcode, "64");
DEFINE_LOAD_OP(Load64M64, Load64M64Opcode, "64M64");

#define DEFINE_STORE_OP(className, opcodeType, opStr)                             \
    class className : public ByteCodeOffset2 {                                    \
    public:                                                                       \
        className(ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset) \
            : ByteCodeOffset2(opcodeType, src0Offset, src1Offset)                 \
        {                                                                         \
        }                                                                         \
        ByteCodeStackOffset src0Offset() const { return stackOffset1(); }         \
        ByteCodeStackOffset src1Offset() const { return stackOffset2(); }         \
        IF_DEBUG_ENABLED(                                                         \
            void dump(size_t pos) {                                               \
                printf("store%s ", opStr);                                        \
                DUMP_BYTECODE_OFFSET(stackOffset1);                               \
                DUMP_BYTECODE_OFFSET(stackOffset2);                               \
            });                                                                   \
    };

DEFINE_STORE_OP(Store32, Store32Opcode, "32");
DEFINE_STORE_OP(Store32M64, Store32M64Opcode, "32M64");
DEFINE_STORE_OP(Store64, Store64Opcode, "64");
DEFINE_STORE_OP(Store64M64, Store64M64Opcode, "64M64");

class Jump : public ByteCode {
public:
    Jump(int32_t offset = 0)
        : ByteCode(Opcode::JumpOpcode)
        , m_offset(offset)
    {
    }

    int32_t offset() const { return m_offset; }
    void setOffset(int32_t offset)
    {
        m_offset = offset;
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("jump dst: %" PRId32, (int32_t)pos + m_offset);
    }
#endif

protected:
    uint32_t m_offset;
};

class JumpIfTrue : public ByteCodeOffsetValue {
public:
    JumpIfTrue(ByteCodeStackOffset srcOffset, int32_t offset = 0)
        : ByteCodeOffsetValue(Opcode::JumpIfTrueOpcode, srcOffset, static_cast<uint32_t>(offset))
    {
    }

    ByteCodeStackOffset srcOffset() const { return stackOffset(); }
    int32_t offset() const { return int32Value(); }
    void setOffset(int32_t offset)
    {
        m_value = static_cast<uint32_t>(offset);
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("jump_if_true ");
        DUMP_BYTECODE_OFFSET(stackOffset);
        printf("dst: %" PRId32, (int32_t)pos + offset());
        dumpBranchHint();
    }
#endif
};

class JumpIfFalse : public ByteCodeOffsetValue {
public:
    JumpIfFalse(ByteCodeStackOffset srcOffset, int32_t offset = 0)
        : ByteCodeOffsetValue(Opcode::JumpIfFalseOpcode, srcOffset, static_cast<uint32_t>(offset))
    {
    }

    ByteCodeStackOffset srcOffset() const { return stackOffset(); }
    int32_t offset() const { return int32Value(); }
    void setOffset(int32_t offset)
    {
        m_value = static_cast<uint32_t>(offset);
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("jump_if_false ");
        DUMP_BYTECODE_OFFSET(stackOffset);
        printf("dst: %" PRId32, (int32_t)pos + offset());
        dumpBranchHint();
    }
#endif
};

class JumpIfNull : public ByteCodeOffsetValue {
public:
    JumpIfNull(ByteCodeStackOffset srcOffset, int32_t offset = 0)
        : ByteCodeOffsetValue(Opcode::JumpIfNullOpcode, srcOffset, static_cast<uint32_t>(offset))
    {
    }

    ByteCodeStackOffset srcOffset() const { return stackOffset(); }
    int32_t offset() const { return int32Value(); }
    void setOffset(int32_t offset)
    {
        m_value = static_cast<uint32_t>(offset);
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("br_on_null ");
        DUMP_BYTECODE_OFFSET(stackOffset);
        printf("dst: %" PRId32, (int32_t)pos + offset());
    }
#endif
};

class JumpIfNonNull : public ByteCodeOffsetValue {
public:
    JumpIfNonNull(ByteCodeStackOffset srcOffset, int32_t offset = 0)
        : ByteCodeOffsetValue(Opcode::JumpIfNonNullOpcode, srcOffset, static_cast<uint32_t>(offset))
    {
    }

    ByteCodeStackOffset srcOffset() const { return stackOffset(); }
    int32_t offset() const { return int32Value(); }
    void setOffset(int32_t offset)
    {
        m_value = static_cast<uint32_t>(offset);
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("br_on_non_null ");
        DUMP_BYTECODE_OFFSET(stackOffset);
        printf("dst: %" PRId32, (int32_t)pos + offset());
    }
#endif
};

// The parser requires that conditional jumps must be derieved from ByteCodeOffsetValue.
class JumpIfCastGeneric : public ByteCodeOffsetValue {
public:
    static constexpr uint8_t IsNullable = 0x1;
    static constexpr uint8_t IsSrcNullable = 0x2;
    static constexpr uint8_t IsSrcTagged = 0x4;
    static constexpr uint8_t IsCastFail = 0x8;

    JumpIfCastGeneric(ByteCodeStackOffset srcOffset, int32_t offset = 0)
        : ByteCodeOffsetValue(Opcode::JumpIfCastGenericOpcode, srcOffset, static_cast<uint32_t>(offset))
        , m_typeInfo(Value::Void)
        , m_srcInfo(0)
    {
    }

    ByteCodeStackOffset srcOffset() const { return stackOffset(); }
    int32_t offset() const { return int32Value(); }
    Value::Type typeInfo() const { return m_typeInfo; }
    uint8_t srcInfo() const { return m_srcInfo; }

    void setOffset(int32_t offset)
    {
        m_value = static_cast<uint32_t>(offset);
    }

    void init(Value::Type typeInfo, uint8_t srcInfo)
    {
        m_typeInfo = typeInfo;
        // Invert bits.
        m_srcInfo ^= srcInfo;
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("br_on_cast%s ", (m_srcInfo & JumpIfCastGeneric::IsCastFail) != 0 ? "_fail" : "");
        DUMP_BYTECODE_OFFSET(stackOffset);
        printf("dst: %" PRId32 " type: %d srcInfo: 0x%x",
               (int32_t)pos + offset(), static_cast<int>(m_typeInfo), static_cast<int>(m_srcInfo));
    }
#endif

private:
    Value::Type m_typeInfo;
    uint8_t m_srcInfo;
};

// The parser requires that conditional jumps must be derieved from ByteCodeOffsetValue.
class JumpIfCastDefined : public ByteCodeOffsetValue {
public:
    JumpIfCastDefined(ByteCodeStackOffset srcOffset, int32_t offset = 0)
        : ByteCodeOffsetValue(Opcode::JumpIfCastDefinedOpcode, srcOffset, static_cast<uint32_t>(offset))
        , m_typeInfo(nullptr)
        , m_srcInfo(0)
    {
    }

    ByteCodeStackOffset srcOffset() const { return stackOffset(); }
    int32_t offset() const { return int32Value(); }
    const CompositeType** typeInfo() const { return m_typeInfo; }
    uint8_t srcInfo() const { return m_srcInfo; }

    void setOffset(int32_t offset)
    {
        m_value = static_cast<uint32_t>(offset);
    }

    void init(const CompositeType** typeInfo, uint8_t srcInfo)
    {
        m_typeInfo = typeInfo;
        // Invert bits.
        m_srcInfo ^= srcInfo;
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("br_on_cast%s ", (m_srcInfo & JumpIfCastGeneric::IsCastFail) != 0 ? "_fail" : "");
        DUMP_BYTECODE_OFFSET(stackOffset);
        printf("dst: %" PRId32 " type: %d srcInfo: 0x%x",
               (int32_t)pos + offset(), static_cast<int>(reinterpret_cast<intptr_t>(m_typeInfo[-1])), static_cast<int>(m_srcInfo));
    }
#endif

private:
    UnalignedValue<const CompositeType**> m_typeInfo;
    uint8_t m_srcInfo;
};

class Select : public ByteCode {
public:
    Select(ByteCodeStackOffset condOffset, uint16_t size, bool isFloat, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset dst)
        : ByteCode(Opcode::SelectOpcode)
        , m_condOffset(condOffset)
        , m_valueSize(size)
        , m_isFloat(isFloat)
        , m_src0Offset(src0)
        , m_src1Offset(src1)
        , m_dstOffset(dst)
    {
    }

    ByteCodeStackOffset condOffset() const { return m_condOffset; }
    uint16_t valueSize() const { return m_valueSize; }
    bool isFloat() const { return m_isFloat != 0; }
    ByteCodeStackOffset src0Offset() const { return m_src0Offset; }
    ByteCodeStackOffset src1Offset() const { return m_src1Offset; }
    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("select ");
        DUMP_BYTECODE_OFFSET(condOffset);
        DUMP_BYTECODE_OFFSET(src0Offset);
        DUMP_BYTECODE_OFFSET(src1Offset);
        DUMP_BYTECODE_OFFSET(dstOffset);
    }
#endif

protected:
    ByteCodeStackOffset m_condOffset;
    uint8_t m_valueSize;
    uint8_t m_isFloat;
    ByteCodeStackOffset m_src0Offset;
    ByteCodeStackOffset m_src1Offset;
    ByteCodeStackOffset m_dstOffset;
};

class BrTable : public ByteCode {
public:
    BrTable(ByteCodeStackOffset condOffset, uint32_t tableSize)
        : ByteCode(Opcode::BrTableOpcode)
        , m_condOffset(condOffset)
        , m_defaultOffset(0)
        , m_tableSize(tableSize)
    {
    }

    ByteCodeStackOffset condOffset() const { return m_condOffset; }
    int32_t defaultOffset() const { return m_defaultOffset; }
#if defined(WALRUS_PROFILER)
    void setDefaultOffset(int32_t offset)
    {
        m_defaultOffset = offset;
    }
#endif
    static inline size_t offsetOfDefault()
    {
        return offsetof(BrTable, m_defaultOffset);
    }

    uint32_t tableSize() const { return m_tableSize; }
    int32_t* jumpOffsets() const
    {
        return reinterpret_cast<int32_t*>(reinterpret_cast<size_t>(this) + sizeof(BrTable));
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("br_table ");
        DUMP_BYTECODE_OFFSET(condOffset);
        printf("tableSize: %" PRIu32 ", defaultOffset: %" PRId32, m_tableSize, m_defaultOffset);
        printf(" table contents: ");
        for (size_t i = 0; i < m_tableSize; i++) {
            printf("%zu->%" PRId32 " ", i, jumpOffsets()[i]);
        }
    }
#endif

protected:
    ByteCodeStackOffset m_condOffset;
    int32_t m_defaultOffset;
    uint32_t m_tableSize;
};

class ByteCodeOffsetMemIndex : public ByteCode {
public:
    ByteCodeOffsetMemIndex(Opcode opcode, uint32_t index, ByteCodeStackOffset dstOffset)
        : ByteCode(opcode)
        , m_stackOffset(dstOffset)
        , m_memIndex(index)
    {
    }

    ByteCodeStackOffset stackOffset1() const { return m_stackOffset; }
    uint16_t memIndex() const { return m_memIndex; }


protected:
    ByteCodeStackOffset m_stackOffset;
    uint16_t m_memIndex;
};

#define DEFINE_MEMORY_SIZE(className, opcodeType, opStr)                   \
    class className : public ByteCodeOffsetMemIndex {                      \
    public:                                                                \
        className(uint32_t index, ByteCodeStackOffset dstOffset)           \
            : ByteCodeOffsetMemIndex(Opcode::opcodeType, index, dstOffset) \
        {                                                                  \
        }                                                                  \
        ByteCodeStackOffset dstOffset() const { return stackOffset1(); }   \
        IF_DEBUG_ENABLED(                                                  \
            void dump(size_t pos) {                                        \
                printf("MemorySize%s ", opStr);                            \
                DUMP_BYTECODE_OFFSET(stackOffset);                         \
                printf("memIndex: %" PRIu16, memIndex());                  \
            });                                                            \
    };

DEFINE_MEMORY_SIZE(MemorySize, MemorySizeOpcode, "");
DEFINE_MEMORY_SIZE(MemorySizeM64, MemorySizeM64Opcode, "M64");

class ByteCodeOffset3MemIndexSegmentIndex : public ByteCode {
public:
    ByteCodeOffset3MemIndexSegmentIndex(Opcode opcode, uint32_t index, uint32_t segmentIndex, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset src2)
        : ByteCode(opcode)
        , m_segmentIndex(segmentIndex)
        , m_memIndex(index)
        , m_srcOffsets{ src0, src1, src2 }
    {
    }

    uint32_t segmentIndex() const
    {
        return m_segmentIndex;
    }

    const ByteCodeStackOffset* srcOffsets() const
    {
        return m_srcOffsets;
    }

    uint16_t memIndex() const { return m_memIndex; }

protected:
    uint32_t m_segmentIndex;
    uint16_t m_memIndex;
    ByteCodeStackOffset m_srcOffsets[3];
};

#define DEFINE_MEMORY_INIT(className, opcodeType, opStr)                                                                               \
    class className : public ByteCodeOffset3MemIndexSegmentIndex {                                                                     \
    public:                                                                                                                            \
        className(uint32_t index, uint32_t segmentIndex, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset src2) \
            : ByteCodeOffset3MemIndexSegmentIndex(Opcode::opcodeType, index, segmentIndex, src0, src1, src2)                           \
        {                                                                                                                              \
        }                                                                                                                              \
        IF_DEBUG_ENABLED(                                                                                                              \
            void dump(size_t pos) {                                                                                                    \
                printf("MemoryInit%s ", opStr);                                                                                        \
                DUMP_BYTECODE_OFFSET(srcOffsets[0]);                                                                                   \
                DUMP_BYTECODE_OFFSET(srcOffsets[1]);                                                                                   \
                DUMP_BYTECODE_OFFSET(srcOffsets[2]);                                                                                   \
                printf("segmentIndex: %" PRIu32, segmentIndex());                                                                      \
                printf("memIndex: %" PRIu16, memIndex());                                                                              \
            });                                                                                                                        \
    };

DEFINE_MEMORY_INIT(MemoryInit, MemoryInitOpcode, "");
DEFINE_MEMORY_INIT(MemoryInitM64, MemoryInitM64Opcode, "M64");

class ByteCodeOffset3MemIndex2 : public ByteCode {
public:
    ByteCodeOffset3MemIndex2(Opcode opcode, uint32_t memIndex1, uint32_t memIndex2, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset src2)
        : ByteCode(opcode)
        , m_memIndex1(memIndex1)
        , m_memIndex2(memIndex2)
        , m_srcOffsets{ src0, src1, src2 }
    {
    }

    const ByteCodeStackOffset* srcOffsets() const
    {
        return m_srcOffsets;
    }

    uint16_t memIndex1() const { return m_memIndex1; }
    uint16_t memIndex2() const { return m_memIndex2; }

protected:
    uint16_t m_memIndex1;
    uint16_t m_memIndex2;
    ByteCodeStackOffset m_srcOffsets[3];
};

#define DEFINE_MEMORY_COPY(className, opcodeType, opStr)                                                                              \
    class className : public ByteCodeOffset3MemIndex2 {                                                                               \
    public:                                                                                                                           \
        className(uint32_t srcIndex, uint32_t dstIndex, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset src2) \
            : ByteCodeOffset3MemIndex2(Opcode::opcodeType, srcIndex, dstIndex, src0, src1, src2)                                      \
        {                                                                                                                             \
        }                                                                                                                             \
        uint16_t srcMemIndex() const { return memIndex1(); }                                                                          \
        uint16_t dstMemIndex() const { return memIndex2(); }                                                                          \
        IF_DEBUG_ENABLED(                                                                                                             \
            void dump(size_t pos) {                                                                                                   \
                printf("MemoryCopy%s ", opStr);                                                                                       \
                DUMP_BYTECODE_OFFSET(srcOffsets[0]);                                                                                  \
                DUMP_BYTECODE_OFFSET(srcOffsets[1]);                                                                                  \
                DUMP_BYTECODE_OFFSET(srcOffsets[2]);                                                                                  \
                printf("srcMemIndex: %" PRIu16, srcMemIndex());                                                                       \
                printf("dstMemIndex: %" PRIu16, dstMemIndex());                                                                       \
            });                                                                                                                       \
    };

DEFINE_MEMORY_COPY(MemoryCopy, MemoryCopyOpcode, "");
DEFINE_MEMORY_COPY(MemoryCopyM64, MemoryCopyM64Opcode, "M64");
DEFINE_MEMORY_COPY(MemoryCopyM32M64, MemoryCopyM32M64Opcode, "M32M64");
DEFINE_MEMORY_COPY(MemoryCopyM64M32, MemoryCopyM64M32Opcode, "M64M32");

class ByteCodeOffset3MemIndex : public ByteCode {
public:
    ByteCodeOffset3MemIndex(Opcode opcode, uint32_t memIndex, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset src2)
        : ByteCode(opcode)
        , m_memIndex(memIndex)
        , m_srcOffsets{ src0, src1, src2 }
    {
    }

    const ByteCodeStackOffset* srcOffsets() const
    {
        return m_srcOffsets;
    }

    uint16_t memIndex() const { return m_memIndex; }

protected:
    uint16_t m_memIndex;
    ByteCodeStackOffset m_srcOffsets[3];
};

#define DEFINE_MEMORY_FILL(className, opcodeType, opStr)                                                           \
    class className : public ByteCodeOffset3MemIndex {                                                             \
    public:                                                                                                        \
        className(uint32_t memIndex, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset src2) \
            : ByteCodeOffset3MemIndex(Opcode::opcodeType, memIndex, src0, src1, src2)                              \
        {                                                                                                          \
        }                                                                                                          \
        IF_DEBUG_ENABLED(                                                                                          \
            void dump(size_t pos) {                                                                                \
                printf("MemoryFill%s ", opStr);                                                                    \
                DUMP_BYTECODE_OFFSET(srcOffsets[0]);                                                               \
                DUMP_BYTECODE_OFFSET(srcOffsets[1]);                                                               \
                DUMP_BYTECODE_OFFSET(srcOffsets[2]);                                                               \
                printf("memIndex: %" PRIu16, m_memIndex);                                                          \
            });                                                                                                    \
    };

DEFINE_MEMORY_FILL(MemoryFill, MemoryFillOpcode, "");
DEFINE_MEMORY_FILL(MemoryFillM64, MemoryFillM64Opcode, "M64");

class ByteCodeOffset2MemIndex : public ByteCode {
public:
    ByteCodeOffset2MemIndex(Opcode opcode, uint32_t memIndex, ByteCodeStackOffset stackOffset1, ByteCodeStackOffset stackOffset2)
        : ByteCode(opcode)
        , m_memIndex(memIndex)
        , m_stackOffset1(stackOffset1)
        , m_stackOffset2(stackOffset2)
    {
    }

    ByteCodeStackOffset stackOffset1() const { return m_stackOffset1; }
    ByteCodeStackOffset stackOffset2() const { return m_stackOffset2; }
    uint16_t memIndex() const { return m_memIndex; }

protected:
    uint16_t m_memIndex;
    ByteCodeStackOffset m_stackOffset1;
    ByteCodeStackOffset m_stackOffset2;
};

#define DEFINE_MEMORY_GROW(className, opcodeType, opStr)                                           \
    class className : public ByteCodeOffset2MemIndex {                                             \
    public:                                                                                        \
        className(uint32_t memIndex, ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset) \
            : ByteCodeOffset2MemIndex(Opcode::opcodeType, memIndex, srcOffset, dstOffset)          \
        {                                                                                          \
        }                                                                                          \
        ByteCodeStackOffset srcOffset() const { return stackOffset1(); }                           \
        ByteCodeStackOffset dstOffset() const { return stackOffset2(); }                           \
        IF_DEBUG_ENABLED(                                                                          \
            void dump(size_t pos) {                                                                \
                printf("MemoryGrow%s ", opStr);                                                    \
                DUMP_BYTECODE_OFFSET(stackOffset1);                                                \
                DUMP_BYTECODE_OFFSET(stackOffset2);                                                \
                printf("memIndex: %" PRIu16, memIndex());                                          \
            });                                                                                    \
    };

DEFINE_MEMORY_GROW(MemoryGrow, MemoryGrowOpcode, "");
DEFINE_MEMORY_GROW(MemoryGrowM64, MemoryGrowM64Opcode, "M64");

class DataDrop : public ByteCode {
public:
    DataDrop(uint32_t segmentIndex)
        : ByteCode(Opcode::DataDropOpcode)
        , m_segmentIndex(segmentIndex)
    {
    }

    uint32_t segmentIndex() const
    {
        return m_segmentIndex;
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("data.drop ");
        printf("segmentIndex: %" PRIu32, m_segmentIndex);
    }
#endif

protected:
    uint32_t m_segmentIndex;
};

// dummy ByteCode for memory load operation
#define DEFINE_MEMORY_LOAD(className, parentClassName, valueType)                                              \
    class className : public parentClassName {                                                                 \
    public:                                                                                                    \
        className(Opcode code, valueType offset, ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset) \
            : parentClassName(code, srcOffset, dstOffset, offset)                                              \
        {                                                                                                      \
        }                                                                                                      \
        valueType offset() const { return uintValue(); }                                                       \
        ByteCodeStackOffset srcOffset() const { return stackOffset1(); }                                       \
        ByteCodeStackOffset dstOffset() const { return stackOffset2(); }                                       \
        IF_DEBUG_ENABLED(                                                                                      \
            void dump(size_t pos){});                                                                          \
    };

DEFINE_MEMORY_LOAD(MemoryLoad, ByteCodeOffset2Value, uint32_t);
DEFINE_MEMORY_LOAD(MemoryLoadM64, ByteCodeOffset2Value64, uint64_t);

#define DEFINE_MEMORY_LOAD_FLOAT(className, parentClassName, valueType)                                        \
    class className : public parentClassName {                                                                 \
    public:                                                                                                    \
        className(Opcode code, valueType offset, ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset) \
            : parentClassName(code, srcOffset, dstOffset, offset)                                              \
        {                                                                                                      \
        }                                                                                                      \
        valueType offset() const { return uintValue(); }                                                       \
        ByteCodeStackOffset srcOffset() const { return stackOffset1(); }                                       \
        ByteCodeStackOffset dstOffset() const { return stackOffset2(); }                                       \
        IF_DEBUG_ENABLED(                                                                                      \
            void dump(size_t pos){});                                                                          \
    };

DEFINE_MEMORY_LOAD_FLOAT(MemoryLoadFloat, ByteCodeOffset2Value, uint32_t);
DEFINE_MEMORY_LOAD_FLOAT(MemoryLoadFloatM64, ByteCodeOffset2Value64, uint64_t);

// dummy ByteCode for multi memory load operation
#define DEFINE_MEMORY_LOAD_MEM_IDX(className, parentClassName, valueType)                                                                          \
    class className : public parentClassName {                                                                                                     \
    public:                                                                                                                                        \
        className(uint32_t index, uint32_t alignment, Opcode code, valueType offset, ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset) \
            : parentClassName(index, alignment, code, srcOffset, dstOffset, offset)                                                                \
        {                                                                                                                                          \
        }                                                                                                                                          \
        valueType offset() const { return uintValue(); }                                                                                           \
        ByteCodeStackOffset srcOffset() const { return stackOffset1(); }                                                                           \
        ByteCodeStackOffset dstOffset() const { return stackOffset2(); }                                                                           \
        IF_DEBUG_ENABLED(                                                                                                                          \
            void dump(size_t pos){});                                                                                                              \
    };

DEFINE_MEMORY_LOAD_MEM_IDX(MemoryLoadMemIdx, ByteCodeOffset2ValueMemIdx, uint32_t);
DEFINE_MEMORY_LOAD_MEM_IDX(MemoryLoadMemIdxM64, ByteCodeOffset2Value64MemIdx, uint64_t);

#define DEFINE_MEMORY_LOAD_MEM_IDX_FLOAT(className, parentClassName, valueType)                                                                    \
    class className : public parentClassName {                                                                                                     \
    public:                                                                                                                                        \
        className(uint32_t index, uint32_t alignment, Opcode code, valueType offset, ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset) \
            : parentClassName(index, alignment, code, srcOffset, dstOffset, offset)                                                                \
        {                                                                                                                                          \
        }                                                                                                                                          \
        valueType offset() const { return uintValue(); }                                                                                           \
        ByteCodeStackOffset srcOffset() const { return stackOffset1(); }                                                                           \
        ByteCodeStackOffset dstOffset() const { return stackOffset2(); }                                                                           \
        IF_DEBUG_ENABLED(                                                                                                                          \
            void dump(size_t pos){});                                                                                                              \
    };

DEFINE_MEMORY_LOAD_MEM_IDX_FLOAT(MemoryLoadFloatMemIdx, ByteCodeOffset2ValueMemIdx, uint32_t);
DEFINE_MEMORY_LOAD_MEM_IDX_FLOAT(MemoryLoadFloatMemIdxM64, ByteCodeOffset2Value64MemIdx, uint64_t);

// dummy ByteCode for simd memory load operation
class SIMDMemoryLoadBase : public ByteCode {
public:
    SIMDMemoryLoadBase(Opcode code, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset index, ByteCodeStackOffset dst)
        : ByteCode(code)
        , m_src0Offset(src0)
        , m_src1Offset(src1)
        , m_index(index)
        , m_dstOffset(dst)
    {
    }

    ByteCodeStackOffset index() const { return m_index; }
    ByteCodeStackOffset src0Offset() const { return m_src0Offset; }
    ByteCodeStackOffset src1Offset() const { return m_src1Offset; }
    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }

protected:
    ByteCodeStackOffset m_src0Offset;
    ByteCodeStackOffset m_src1Offset;
    ByteCodeStackOffset m_index;
    ByteCodeStackOffset m_dstOffset;
};

#define DEFINE_SIMD_MEMORY_LOAD(className, valueType)                                                                                                    \
    class className : public SIMDMemoryLoadBase {                                                                                                        \
    public:                                                                                                                                              \
        className(Opcode code, valueType offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset index, ByteCodeStackOffset dst) \
            : SIMDMemoryLoadBase(code, src0, src1, index, dst)                                                                                           \
            , m_offset(offset)                                                                                                                           \
        {                                                                                                                                                \
        }                                                                                                                                                \
        valueType offset() const { return m_offset; }                                                                                                    \
        IF_DEBUG_ENABLED(                                                                                                                                \
            void dump(size_t pos){});                                                                                                                    \
                                                                                                                                                         \
    protected:                                                                                                                                           \
        UnalignedValue<valueType> m_offset;                                                                                                              \
    };

DEFINE_SIMD_MEMORY_LOAD(SIMDMemoryLoad, uint32_t);
DEFINE_SIMD_MEMORY_LOAD(SIMDMemoryLoadM64, uint64_t);

// dummy ByteCode for simd multi memory load operation
#define DEFINE_SIMD_MEMORY_LOAD_MEM_IDX(className, valueType)                                                                                                                                   \
    class className : public SIMDMemoryLoadBase {                                                                                                                                               \
    public:                                                                                                                                                                                     \
        className(uint32_t memIndex, uint32_t alignment, Opcode code, valueType offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset index, ByteCodeStackOffset dst) \
            : SIMDMemoryLoadBase(code, src0, src1, index, dst)                                                                                                                                  \
            , m_offset(offset)                                                                                                                                                                  \
            , m_memIndex(memIndex)                                                                                                                                                              \
            , m_alignment(alignment)                                                                                                                                                            \
        {                                                                                                                                                                                       \
        }                                                                                                                                                                                       \
        valueType offset() const { return m_offset; }                                                                                                                                           \
        uint16_t memIndex() const { return m_memIndex; }                                                                                                                                        \
        uint16_t alignment() const { return m_alignment; }                                                                                                                                      \
        IF_DEBUG_ENABLED(                                                                                                                                                                       \
            void dump(size_t pos){});                                                                                                                                                           \
                                                                                                                                                                                                \
    protected:                                                                                                                                                                                  \
        UnalignedValue<valueType> m_offset;                                                                                                                                                     \
        uint16_t m_memIndex;                                                                                                                                                                    \
        uint16_t m_alignment;                                                                                                                                                                   \
    };

DEFINE_SIMD_MEMORY_LOAD_MEM_IDX(SIMDMemoryLoadMemIdx, uint32_t);
DEFINE_SIMD_MEMORY_LOAD_MEM_IDX(SIMDMemoryLoadMemIdxM64, uint64_t);

#if !defined(NDEBUG)
#define DEFINE_LOAD_BYTECODE_DUMP(name)                                                                                              \
    void dump(size_t pos)                                                                                                            \
    {                                                                                                                                \
        printf(#name " src: %" PRIu32 " dst: %" PRIu32 " offset: %" PRIu32, (uint32_t)srcOffset(), (uint32_t)dstOffset(), offset()); \
    }
#else
#define DEFINE_LOAD_BYTECODE_DUMP(name)
#endif

#define DEFINE_LOAD_BYTECODE(name, ...)                                                     \
    class name : public MemoryLoad {                                                        \
    public:                                                                                 \
        name(uint32_t offset, ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset) \
            : MemoryLoad(Opcode::name##Opcode, offset, srcOffset, dstOffset)                \
        {                                                                                   \
        }                                                                                   \
        DEFINE_LOAD_BYTECODE_DUMP(name)                                                     \
    };

#define DEFINE_LOAD_FLOAT_BYTECODE(name, ...)                                               \
    class name : public MemoryLoadFloat {                                                   \
    public:                                                                                 \
        name(uint32_t offset, ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset) \
            : MemoryLoadFloat(Opcode::name##Opcode, offset, srcOffset, dstOffset)           \
        {                                                                                   \
        }                                                                                   \
        DEFINE_LOAD_BYTECODE_DUMP(name)                                                     \
    };

#if !defined(NDEBUG)
#define DEFINE_LOAD_BYTECODE_M64_DUMP(name)                                                                                          \
    void dump(size_t pos)                                                                                                            \
    {                                                                                                                                \
        printf(#name " src: %" PRIu32 " dst: %" PRIu32 " offset: %" PRIu64, (uint32_t)srcOffset(), (uint32_t)dstOffset(), offset()); \
    }
#else
#define DEFINE_LOAD_BYTECODE_M64_DUMP(name)
#endif

#define DEFINE_LOAD_M64_BYTECODE(name, ...)                                                 \
    class name : public MemoryLoadM64 {                                                     \
    public:                                                                                 \
        name(uint64_t offset, ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset) \
            : MemoryLoadM64(Opcode::name##Opcode, offset, srcOffset, dstOffset)             \
        {                                                                                   \
        }                                                                                   \
        DEFINE_LOAD_BYTECODE_M64_DUMP(name)                                                 \
    };

#define DEFINE_LOAD_FLOAT_M64_BYTECODE(name, ...)                                           \
    class name : public MemoryLoadFloatM64 {                                                \
    public:                                                                                 \
        name(uint64_t offset, ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset) \
            : MemoryLoadFloatM64(Opcode::name##Opcode, offset, srcOffset, dstOffset)        \
        {                                                                                   \
        }                                                                                   \
        DEFINE_LOAD_BYTECODE_M64_DUMP(name)                                                 \
    };

#if !defined(NDEBUG)
#define DEFINE_LOAD_MEMIDX_BYTECODE_DUMP(name)                                                                           \
    void dump(size_t pos)                                                                                                \
    {                                                                                                                    \
        printf(#name " src: %" PRIu32 " dst: %" PRIu32 " offset: %" PRIu32 " memIndex: %" PRIu16 " alignment: %" PRIu16, \
               (uint32_t)srcOffset(), (uint32_t)dstOffset(), offset(), (uint16_t)m_memIndex, (uint16_t)m_alignment);     \
    }
#else
#define DEFINE_LOAD_MEMIDX_BYTECODE_DUMP(name)
#endif

#define DEFINE_LOAD_MEMIDX_BYTECODE(name, ...)                                                                                  \
    class name : public MemoryLoadMemIdx {                                                                                      \
    public:                                                                                                                     \
        name(uint32_t index, uint32_t alignment, uint32_t offset, ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset) \
            : MemoryLoadMemIdx(index, alignment, Opcode::name##Opcode, offset, srcOffset, dstOffset)                            \
        {                                                                                                                       \
        }                                                                                                                       \
        DEFINE_LOAD_MEMIDX_BYTECODE_DUMP(name)                                                                                  \
    };

#define DEFINE_LOAD_FLOAT_MEMIDX_BYTECODE(name, ...)                                                                            \
    class name : public MemoryLoadFloatMemIdx {                                                                                 \
    public:                                                                                                                     \
        name(uint32_t index, uint32_t alignment, uint32_t offset, ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset) \
            : MemoryLoadFloatMemIdx(index, alignment, Opcode::name##Opcode, offset, srcOffset, dstOffset)                       \
        {                                                                                                                       \
        }                                                                                                                       \
        DEFINE_LOAD_MEMIDX_BYTECODE_DUMP(name)                                                                                  \
    };

#if !defined(NDEBUG)
#define DEFINE_LOAD_MEMIDX_M64_BYTECODE_DUMP(name)                                                                       \
    void dump(size_t pos)                                                                                                \
    {                                                                                                                    \
        printf(#name " src: %" PRIu32 " dst: %" PRIu32 " offset: %" PRIu64 " memIndex: %" PRIu16 " alignment: %" PRIu16, \
               (uint32_t)srcOffset(), (uint32_t)dstOffset(), offset(), (uint16_t)m_memIndex, (uint16_t)m_alignment);     \
    }
#else
#define DEFINE_LOAD_MEMIDX_M64_BYTECODE_DUMP(name)
#endif

#define DEFINE_LOAD_MEMIDX_M64_BYTECODE(name, ...)                                                                              \
    class name : public MemoryLoadMemIdxM64 {                                                                                   \
    public:                                                                                                                     \
        name(uint32_t index, uint32_t alignment, uint64_t offset, ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset) \
            : MemoryLoadMemIdxM64(index, alignment, Opcode::name##Opcode, offset, srcOffset, dstOffset)                         \
        {                                                                                                                       \
        }                                                                                                                       \
        DEFINE_LOAD_MEMIDX_M64_BYTECODE_DUMP(name)                                                                              \
    };

#define DEFINE_LOAD_FLOAT_MEMIDX_M64_BYTECODE(name, ...)                                                                        \
    class name : public MemoryLoadFloatMemIdxM64 {                                                                              \
    public:                                                                                                                     \
        name(uint32_t index, uint32_t alignment, uint64_t offset, ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset) \
            : MemoryLoadFloatMemIdxM64(index, alignment, Opcode::name##Opcode, offset, srcOffset, dstOffset)                    \
        {                                                                                                                       \
        }                                                                                                                       \
        DEFINE_LOAD_MEMIDX_M64_BYTECODE_DUMP(name)                                                                              \
    };

#if !defined(NDEBUG)
#define DEFINE_SIMD_LOAD_LANE_BYTECODE_DUMP(name)                                                                                                                                                                              \
    void dump(size_t pos)                                                                                                                                                                                                      \
    {                                                                                                                                                                                                                          \
        printf(#name " idx: %" PRIu32 " src0: %" PRIu32 " src1: %" PRIu32 " dst: %" PRIu32 " offset: %" PRIu32, (uint32_t)m_index, (uint32_t)m_src0Offset, (uint32_t)m_src1Offset, (uint32_t)m_dstOffset, (uint32_t)m_offset); \
    }
#else
#define DEFINE_SIMD_LOAD_LANE_BYTECODE_DUMP(name)
#endif

#define DEFINE_SIMD_LOAD_LANE_BYTECODE(name, opType)                                                                                  \
    class name : public SIMDMemoryLoad {                                                                                              \
    public:                                                                                                                           \
        name(uint32_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset index, ByteCodeStackOffset dst) \
            : SIMDMemoryLoad(Opcode::name##Opcode, offset, src0, src1, index, dst)                                                    \
        {                                                                                                                             \
        }                                                                                                                             \
        DEFINE_SIMD_LOAD_LANE_BYTECODE_DUMP(name)                                                                                     \
    };

#if !defined(NDEBUG)
#define DEFINE_SIMD_LOAD_LANE_M64_BYTECODE_DUMP(name)                                                                                                                                                                          \
    void dump(size_t pos)                                                                                                                                                                                                      \
    {                                                                                                                                                                                                                          \
        printf(#name " idx: %" PRIu32 " src0: %" PRIu32 " src1: %" PRIu32 " dst: %" PRIu32 " offset: %" PRIu64, (uint32_t)m_index, (uint32_t)m_src0Offset, (uint32_t)m_src1Offset, (uint32_t)m_dstOffset, (uint64_t)m_offset); \
    }
#else
#define DEFINE_SIMD_LOAD_LANE_M64_BYTECODE_DUMP(name)
#endif

#define DEFINE_SIMD_LOAD_LANE_M64_BYTECODE(name, opType)                                                                              \
    class name : public SIMDMemoryLoadM64 {                                                                                           \
    public:                                                                                                                           \
        name(uint64_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset index, ByteCodeStackOffset dst) \
            : SIMDMemoryLoadM64(Opcode::name##Opcode, offset, src0, src1, index, dst)                                                 \
        {                                                                                                                             \
        }                                                                                                                             \
        DEFINE_SIMD_LOAD_LANE_M64_BYTECODE_DUMP(name)                                                                                 \
    };

#if !defined(NDEBUG)
#define DEFINE_SIMD_LOAD_LANE_MEMIDX_BYTECODE_DUMP(name)                                                                                                                   \
    void dump(size_t pos)                                                                                                                                                  \
    {                                                                                                                                                                      \
        printf(#name " idx: %" PRIu32 " src0: %" PRIu32 " src1: %" PRIu32 " dst: %" PRIu32 " offset: %" PRIu32 " memIndex: %" PRIu16 " alignment: %" PRIu16,               \
               (uint32_t)m_index, (uint32_t)m_src0Offset, (uint32_t)m_src1Offset, (uint32_t)m_dstOffset, (uint32_t)m_offset, (uint16_t)m_memIndex, (uint16_t)m_alignment); \
    }
#else
#define DEFINE_SIMD_LOAD_LANE_MEMIDX_BYTECODE_DUMP(name)
#endif

#define DEFINE_SIMD_LOAD_LANE_MEMIDX_BYTECODE(name, opType)                                                                                                                  \
    class name : public SIMDMemoryLoadMemIdx {                                                                                                                               \
    public:                                                                                                                                                                  \
        name(uint32_t memIndex, uint32_t alignment, uint32_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset index, ByteCodeStackOffset dst) \
            : SIMDMemoryLoadMemIdx(memIndex, alignment, Opcode::name##Opcode, offset, src0, src1, index, dst)                                                                \
        {                                                                                                                                                                    \
        }                                                                                                                                                                    \
        DEFINE_SIMD_LOAD_LANE_BYTECODE_DUMP(name)                                                                                                                            \
    };

#if !defined(NDEBUG)
#define DEFINE_SIMD_LOAD_LANE_MEMIDX_M64_BYTECODE_DUMP(name)                                                                                                               \
    void dump(size_t pos)                                                                                                                                                  \
    {                                                                                                                                                                      \
        printf(#name " idx: %" PRIu32 " src0: %" PRIu32 " src1: %" PRIu32 " dst: %" PRIu32 " offset: %" PRIu64 " memIndex: %" PRIu16 " alignment: %" PRIu16,               \
               (uint32_t)m_index, (uint32_t)m_src0Offset, (uint32_t)m_src1Offset, (uint32_t)m_dstOffset, (uint64_t)m_offset, (uint16_t)m_memIndex, (uint16_t)m_alignment); \
    }
#else
#define DEFINE_SIMD_LOAD_LANE_MEMIDX_M64_BYTECODE_DUMP(name)
#endif

#define DEFINE_SIMD_LOAD_LANE_MEMIDX_M64_BYTECODE(name, opType)                                                                                                              \
    class name : public SIMDMemoryLoadMemIdxM64 {                                                                                                                            \
    public:                                                                                                                                                                  \
        name(uint32_t memIndex, uint32_t alignment, uint64_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset index, ByteCodeStackOffset dst) \
            : SIMDMemoryLoadMemIdxM64(memIndex, alignment, Opcode::name##Opcode, offset, src0, src1, index, dst)                                                             \
        {                                                                                                                                                                    \
        }                                                                                                                                                                    \
        DEFINE_SIMD_LOAD_LANE_M64_BYTECODE_DUMP(name)                                                                                                                        \
    };

// dummy ByteCode for memory store operations
#define DEFINE_MEMORY_STORE(className, parentClassName, valueType)                                     \
    class className : public parentClassName {                                                         \
    public:                                                                                            \
        className(Opcode opcode, valueType offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1) \
            : parentClassName(opcode, src0, src1, offset)                                              \
        {                                                                                              \
        }                                                                                              \
        valueType offset() const { return uintValue(); }                                               \
        ByteCodeStackOffset dstOffset() const { return stackOffset1(); }                               \
        ByteCodeStackOffset valueOffset() const { return stackOffset2(); }                             \
        IF_DEBUG_ENABLED(                                                                              \
            void dump(size_t pos){});                                                                  \
    };

DEFINE_MEMORY_STORE(MemoryStore32, ByteCodeOffset2Value, uint32_t);
DEFINE_MEMORY_STORE(MemoryStore32M64, ByteCodeOffset2Value64, uint64_t);

#define DEFINE_MEMORY_STORE_64(className, parentClassName, valueType)                                  \
    class className : public parentClassName {                                                         \
    public:                                                                                            \
        className(Opcode opcode, valueType offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1) \
            : parentClassName(opcode, src0, src1, offset)                                              \
        {                                                                                              \
        }                                                                                              \
        valueType offset() const { return uintValue(); }                                               \
        ByteCodeStackOffset dstOffset() const { return stackOffset1(); }                               \
        ByteCodeStackOffset valueOffset() const { return stackOffset2(); }                             \
        IF_DEBUG_ENABLED(                                                                              \
            void dump(size_t pos){});                                                                  \
    };

DEFINE_MEMORY_STORE_64(MemoryStore64, ByteCodeOffset2Value, uint32_t);
DEFINE_MEMORY_STORE_64(MemoryStore64M64, ByteCodeOffset2Value64, uint64_t);

// dummy ByteCode for multi memory store operations
#define DEFINE_MEMORY_STORE_MEM_IDX(className, parentClassName, valueType)                                                                    \
    class className : public parentClassName {                                                                                                \
    public:                                                                                                                                   \
        className(uint32_t memIndex, uint32_t alignment, Opcode opcode, valueType offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1) \
            : parentClassName(memIndex, alignment, opcode, src0, src1, offset)                                                                \
        {                                                                                                                                     \
        }                                                                                                                                     \
        valueType offset() const { return uintValue(); }                                                                                      \
        ByteCodeStackOffset dstOffset() const { return stackOffset1(); }                                                                      \
        ByteCodeStackOffset valueOffset() const { return stackOffset2(); }                                                                    \
        IF_DEBUG_ENABLED(                                                                                                                     \
            void dump(size_t pos){});                                                                                                         \
    };

DEFINE_MEMORY_STORE_MEM_IDX(MemoryStoreMemIdx32, ByteCodeOffset2ValueMemIdx, uint32_t);
DEFINE_MEMORY_STORE_MEM_IDX(MemoryStoreMemIdx32M64, ByteCodeOffset2Value64MemIdx, uint64_t);

#define DEFINE_MEMORY_STORE_MEM_IDX_64(className, parentClassName, valueType)                                                                 \
    class className : public parentClassName {                                                                                                \
    public:                                                                                                                                   \
        className(uint32_t memIndex, uint32_t alignment, Opcode opcode, valueType offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1) \
            : parentClassName(memIndex, alignment, opcode, src0, src1, offset)                                                                \
        {                                                                                                                                     \
        }                                                                                                                                     \
        valueType offset() const { return uintValue(); }                                                                                      \
        ByteCodeStackOffset dstOffset() const { return stackOffset1(); }                                                                      \
        ByteCodeStackOffset valueOffset() const { return stackOffset2(); }                                                                    \
        IF_DEBUG_ENABLED(                                                                                                                     \
            void dump(size_t pos){});                                                                                                         \
    };

DEFINE_MEMORY_STORE_MEM_IDX_64(MemoryStoreMemIdx64, ByteCodeOffset2ValueMemIdx, uint32_t);
DEFINE_MEMORY_STORE_MEM_IDX_64(MemoryStoreMemIdx64M64, ByteCodeOffset2Value64MemIdx, uint64_t);

class SIMDMemoryStoreBase : public ByteCode {
public:
    SIMDMemoryStoreBase(Opcode opcode, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset index)
        : ByteCode(opcode)
        , m_src0Offset(src0)
        , m_src1Offset(src1)
        , m_index(index)
    {
    }

    ByteCodeStackOffset index() const { return m_index; }
    ByteCodeStackOffset src0Offset() const { return m_src0Offset; }
    ByteCodeStackOffset src1Offset() const { return m_src1Offset; }

protected:
    ByteCodeStackOffset m_src0Offset;
    ByteCodeStackOffset m_src1Offset;
    ByteCodeStackOffset m_index;
};

// dummy ByteCode for simd memory store operation
#define DEFINE_SIMD_MEMORY_STORE(className, valueType)                                                                            \
    class className : public SIMDMemoryStoreBase {                                                                                \
    public:                                                                                                                       \
        className(Opcode opcode, valueType offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset index) \
            : SIMDMemoryStoreBase(opcode, src0, src1, index)                                                                      \
            , m_offset(offset)                                                                                                    \
        {                                                                                                                         \
        }                                                                                                                         \
        valueType offset() const { return m_offset; }                                                                             \
        IF_DEBUG_ENABLED(                                                                                                         \
            void dump(size_t pos){});                                                                                             \
                                                                                                                                  \
    protected:                                                                                                                    \
        UnalignedValue<valueType> m_offset;                                                                                       \
    };

DEFINE_SIMD_MEMORY_STORE(SIMDMemoryStore, uint32_t);
DEFINE_SIMD_MEMORY_STORE(SIMDMemoryStoreM64, uint64_t);

// dummy ByteCode for simd multi memory store operation
#define DEFINE_SIMD_MEMORY_STORE_MEM_IDX(classname, valueType)                                                                                                           \
    class classname : public SIMDMemoryStoreBase {                                                                                                                       \
    public:                                                                                                                                                              \
        classname(uint32_t memIndex, uint32_t alignment, Opcode opcode, valueType offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset index) \
            : SIMDMemoryStoreBase(opcode, src0, src1, index)                                                                                                             \
            , m_offset(offset)                                                                                                                                           \
            , m_memIndex(memIndex)                                                                                                                                       \
            , m_alignment(alignment)                                                                                                                                     \
        {                                                                                                                                                                \
        }                                                                                                                                                                \
        valueType offset() const { return m_offset; }                                                                                                                    \
        uint16_t memIndex() const { return m_memIndex; }                                                                                                                 \
        uint16_t alignment() const { return m_alignment; }                                                                                                               \
        IF_DEBUG_ENABLED(                                                                                                                                                \
            void dump(size_t pos){});                                                                                                                                    \
                                                                                                                                                                         \
    protected:                                                                                                                                                           \
        UnalignedValue<valueType> m_offset;                                                                                                                              \
        uint16_t m_memIndex;                                                                                                                                             \
        uint16_t m_alignment;                                                                                                                                            \
    };

DEFINE_SIMD_MEMORY_STORE_MEM_IDX(SIMDMemoryStoreMemIdx, uint32_t);
DEFINE_SIMD_MEMORY_STORE_MEM_IDX(SIMDMemoryStoreMemIdxM64, uint64_t);

// dummy ByteCode for simd extract lane operation
class SIMDExtractLane : public ByteCode {
public:
    SIMDExtractLane(Opcode opcode, ByteCodeStackOffset index, ByteCodeStackOffset src, ByteCodeStackOffset dst)
        : ByteCode(opcode)
        , m_srcOffset(src)
        , m_dstOffset(dst)
        , m_index(index)
    {
    }

    ByteCodeStackOffset index() const { return m_index; }
    ByteCodeStackOffset srcOffset() const { return m_srcOffset; }
    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
    }
#endif
protected:
    ByteCodeStackOffset m_srcOffset;
    ByteCodeStackOffset m_dstOffset;
    ByteCodeStackOffset m_index;
};

// dummy ByteCode for simd extract lane operation
class SIMDReplaceLane : public ByteCode {
public:
    SIMDReplaceLane(Opcode opcode, ByteCodeStackOffset index, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset dst)
        : ByteCode(opcode)
        , m_srcOffsets{ src0, src1 }
        , m_dstOffset(dst)
        , m_index(index)
    {
    }

    uint32_t index() const { return m_index; }
    const ByteCodeStackOffset* srcOffsets() const { return m_srcOffsets; }
    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
    }
#endif
protected:
    ByteCodeStackOffset m_srcOffsets[2];
    ByteCodeStackOffset m_dstOffset;
    ByteCodeStackOffset m_index;
};

#if !defined(NDEBUG)
#define DEFINE_STORE_BYTECODE_DUMP(name)                                                                                                 \
    void dump(size_t pos)                                                                                                                \
    {                                                                                                                                    \
        printf(#name " dst: %" PRIu32 " value: %" PRIu32 " offset: %" PRIu32, (uint32_t)dstOffset(), (uint32_t)valueOffset(), offset()); \
    }
#else
#define DEFINE_STORE_BYTECODE_DUMP(name)
#endif

#define DEFINE_STORE_32_BYTECODE(name, readType, writeType)                       \
    class name : public MemoryStore32 {                                           \
    public:                                                                       \
        name(uint32_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1) \
            : MemoryStore32(Opcode::name##Opcode, offset, src0, src1)             \
        {                                                                         \
        }                                                                         \
        DEFINE_STORE_BYTECODE_DUMP(name)                                          \
    };

#define DEFINE_STORE_64_BYTECODE(name, readType, writeType)                       \
    class name : public MemoryStore64 {                                           \
    public:                                                                       \
        name(uint32_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1) \
            : MemoryStore64(Opcode::name##Opcode, offset, src0, src1)             \
        {                                                                         \
        }                                                                         \
        DEFINE_STORE_BYTECODE_DUMP(name)                                          \
    };

#if !defined(NDEBUG)
#define DEFINE_STORE_M64_BYTECODE_DUMP(name)                                                                                             \
    void dump(size_t pos)                                                                                                                \
    {                                                                                                                                    \
        printf(#name " dst: %" PRIu32 " value: %" PRIu32 " offset: %" PRIu64, (uint32_t)dstOffset(), (uint32_t)valueOffset(), offset()); \
    }
#else
#define DEFINE_STORE_M64_BYTECODE_DUMP(name)
#endif

#define DEFINE_STORE_32_M64_BYTECODE(name, readType, writeType)                   \
    class name : public MemoryStore32M64 {                                        \
    public:                                                                       \
        name(uint64_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1) \
            : MemoryStore32M64(Opcode::name##Opcode, offset, src0, src1)          \
        {                                                                         \
        }                                                                         \
        DEFINE_STORE_M64_BYTECODE_DUMP(name)                                      \
    };

#define DEFINE_STORE_64_M64_BYTECODE(name, readType, writeType)                   \
    class name : public MemoryStore64M64 {                                        \
    public:                                                                       \
        name(uint64_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1) \
            : MemoryStore64M64(Opcode::name##Opcode, offset, src0, src1)          \
        {                                                                         \
        }                                                                         \
        DEFINE_STORE_M64_BYTECODE_DUMP(name)                                      \
    };

#if !defined(NDEBUG)
#define DEFINE_STORE_MEMIDX_BYTECODE_DUMP(name)                                                                            \
    void dump(size_t pos)                                                                                                  \
    {                                                                                                                      \
        printf(#name " dst: %" PRIu32 " value: %" PRIu32 " offset: %" PRIu32 " memIndex: %" PRIu16 " alignment: %" PRIu16, \
               (uint32_t)dstOffset(), (uint32_t)valueOffset(), offset(), (uint16_t)m_memIndex, (uint16_t)m_alignment);     \
    }
#else
#define DEFINE_STORE_MEMIDX_BYTECODE_DUMP(name)
#endif

#define DEFINE_STORE_MEMIDX_32_BYTECODE(name, readType, writeType)                                                    \
    class name : public MemoryStoreMemIdx32 {                                                                         \
    public:                                                                                                           \
        name(uint32_t index, uint32_t alignment, uint32_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1) \
            : MemoryStoreMemIdx32(index, alignment, Opcode::name##Opcode, offset, src0, src1)                         \
        {                                                                                                             \
        }                                                                                                             \
        DEFINE_STORE_MEMIDX_BYTECODE_DUMP(name)                                                                       \
    };

#define DEFINE_STORE_MEMIDX_64_BYTECODE(name, readType, writeType)                                                    \
    class name : public MemoryStoreMemIdx64 {                                                                         \
    public:                                                                                                           \
        name(uint32_t index, uint32_t alignment, uint32_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1) \
            : MemoryStoreMemIdx64(index, alignment, Opcode::name##Opcode, offset, src0, src1)                         \
        {                                                                                                             \
        }                                                                                                             \
        DEFINE_STORE_MEMIDX_BYTECODE_DUMP(name)                                                                       \
    };

#if !defined(NDEBUG)
#define DEFINE_STORE_MEMIDX_M64_BYTECODE_DUMP(name)                                                                        \
    void dump(size_t pos)                                                                                                  \
    {                                                                                                                      \
        printf(#name " dst: %" PRIu32 " value: %" PRIu32 " offset: %" PRIu64 " memIndex: %" PRIu16 " alignment: %" PRIu16, \
               (uint32_t)dstOffset(), (uint32_t)valueOffset(), offset(), (uint16_t)m_memIndex, (uint16_t)m_alignment);     \
    }
#else
#define DEFINE_STORE_MEMIDX_M64_BYTECODE_DUMP(name)
#endif

#define DEFINE_STORE_MEMIDX_32_M64_BYTECODE(name, readType, writeType)                                                \
    class name : public MemoryStoreMemIdx32M64 {                                                                      \
    public:                                                                                                           \
        name(uint32_t index, uint32_t alignment, uint64_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1) \
            : MemoryStoreMemIdx32M64(index, alignment, Opcode::name##Opcode, offset, src0, src1)                      \
        {                                                                                                             \
        }                                                                                                             \
        DEFINE_STORE_MEMIDX_M64_BYTECODE_DUMP(name)                                                                   \
    };

#define DEFINE_STORE_MEMIDX_64_M64_BYTECODE(name, readType, writeType)                                                \
    class name : public MemoryStoreMemIdx64M64 {                                                                      \
    public:                                                                                                           \
        name(uint32_t index, uint32_t alignment, uint64_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1) \
            : MemoryStoreMemIdx64M64(index, alignment, Opcode::name##Opcode, offset, src0, src1)                      \
        {                                                                                                             \
        }                                                                                                             \
        DEFINE_STORE_MEMIDX_M64_BYTECODE_DUMP(name)                                                                   \
    };

#if !defined(NDEBUG)
#define DEFINE_SIMD_STORE_LANE_BYTECODE_DUMP(name)                                                                                                                                     \
    void dump(size_t pos)                                                                                                                                                              \
    {                                                                                                                                                                                  \
        printf(#name " idx: %" PRIu32 " src0: %" PRIu32 " src1: %" PRIu32 " offset: %" PRIu32, (uint32_t)m_index, (uint32_t)m_src0Offset, (uint32_t)m_src1Offset, (uint32_t)m_offset); \
    }
#else
#define DEFINE_SIMD_STORE_LANE_BYTECODE_DUMP(name)
#endif

#define DEFINE_SIMD_STORE_LANE_BYTECODE(name, opType)                                                        \
    class name : public SIMDMemoryStore {                                                                    \
    public:                                                                                                  \
        name(uint32_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset index) \
            : SIMDMemoryStore(Opcode::name##Opcode, offset, src0, src1, index)                               \
        {                                                                                                    \
        }                                                                                                    \
        DEFINE_SIMD_STORE_LANE_BYTECODE_DUMP(name)                                                           \
    };

#if !defined(NDEBUG)
#define DEFINE_SIMD_STORE_LANE_M64_BYTECODE_DUMP(name)                                                                                                                                 \
    void dump(size_t pos)                                                                                                                                                              \
    {                                                                                                                                                                                  \
        printf(#name " idx: %" PRIu32 " src0: %" PRIu32 " src1: %" PRIu32 " offset: %" PRIu64, (uint32_t)m_index, (uint32_t)m_src0Offset, (uint32_t)m_src1Offset, (uint64_t)m_offset); \
    }
#else
#define DEFINE_SIMD_STORE_LANE_M64_BYTECODE_DUMP(name)
#endif

#define DEFINE_SIMD_STORE_LANE_M64_BYTECODE(name, opType)                                                    \
    class name : public SIMDMemoryStoreM64 {                                                                 \
    public:                                                                                                  \
        name(uint64_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset index) \
            : SIMDMemoryStoreM64(Opcode::name##Opcode, offset, src0, src1, index)                            \
        {                                                                                                    \
        }                                                                                                    \
        DEFINE_SIMD_STORE_LANE_M64_BYTECODE_DUMP(name)                                                       \
    };

#if !defined(NDEBUG)
#define DEFINE_SIMD_STORE_LANE_MEMIDX_BYTECODE_DUMP(name)                                                                                   \
    void dump(size_t pos)                                                                                                                   \
    {                                                                                                                                       \
        printf(#name " idx: %" PRIu32 " src0: %" PRIu32 " src1: %" PRIu32 " offset: %" PRIu32 " memIndex: %" PRIu16 " alignment: %" PRIu16, \
               (uint32_t)m_index,                                                                                                           \
               (uint32_t)m_src0Offset, (uint32_t)m_src1Offset, (uint32_t)m_offset, (uint16_t)m_memIndex, (uint16_t)m_alignment);            \
    }
#else
#define DEFINE_SIMD_STORE_LANE_MEMIDX_BYTECODE_DUMP(name)
#endif

#define DEFINE_SIMD_STORE_LANE_MEMIDX_BYTECODE(name, opType)                                                                                        \
    class name : public SIMDMemoryStoreMemIdx {                                                                                                     \
    public:                                                                                                                                         \
        name(uint32_t memIndex, uint32_t alignment, uint32_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset index) \
            : SIMDMemoryStoreMemIdx(memIndex, alignment, Opcode::name##Opcode, offset, src0, src1, index)                                           \
        {                                                                                                                                           \
        }                                                                                                                                           \
        DEFINE_SIMD_STORE_LANE_BYTECODE_DUMP(name)                                                                                                  \
    };

#if !defined(NDEBUG)
#define DEFINE_SIMD_STORE_LANE_MEMIDX_M64_BYTECODE_DUMP(name)                                                                               \
    void dump(size_t pos)                                                                                                                   \
    {                                                                                                                                       \
        printf(#name " idx: %" PRIu32 " src0: %" PRIu32 " src1: %" PRIu32 " offset: %" PRIu64 " memIndex: %" PRIu16 " alignment: %" PRIu16, \
               (uint32_t)m_index,                                                                                                           \
               (uint32_t)m_src0Offset, (uint32_t)m_src1Offset, (uint64_t)m_offset, (uint16_t)m_memIndex, (uint16_t)m_alignment);            \
    }
#else
#define DEFINE_SIMD_STORE_LANE_MEMIDX_M64_BYTECODE_DUMP(name)
#endif

#define DEFINE_SIMD_STORE_LANE_MEMIDX_M64_BYTECODE(name, opType)                                                                                    \
    class name : public SIMDMemoryStoreMemIdxM64 {                                                                                                  \
    public:                                                                                                                                         \
        name(uint32_t memIndex, uint32_t alignment, uint64_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset index) \
            : SIMDMemoryStoreMemIdxM64(memIndex, alignment, Opcode::name##Opcode, offset, src0, src1, index)                                        \
        {                                                                                                                                           \
        }                                                                                                                                           \
        DEFINE_SIMD_STORE_LANE_M64_BYTECODE_DUMP(name)                                                                                              \
    };

#if !defined(NDEBUG)
#define DEFINE_SIMD_EXTRACT_LANE_BYTECODE_DUMP(name)                                                                                       \
    void dump(size_t pos)                                                                                                                  \
    {                                                                                                                                      \
        printf(#name " idx: %" PRIu32 " src: %" PRIu32 " dst: %" PRIu32, (uint32_t)m_index, (uint32_t)m_srcOffset, (uint32_t)m_dstOffset); \
    }
#else
#define DEFINE_SIMD_EXTRACT_LANE_BYTECODE_DUMP(name)
#endif

#define DEFINE_SIMD_EXTRACT_LANE_BYTECODE(name, ...)                          \
    class name : public SIMDExtractLane {                                     \
    public:                                                                   \
        name(uint8_t index, ByteCodeStackOffset src, ByteCodeStackOffset dst) \
            : SIMDExtractLane(Opcode::name##Opcode, index, src, dst)          \
        {                                                                     \
        }                                                                     \
        DEFINE_SIMD_EXTRACT_LANE_BYTECODE_DUMP(name)                          \
    };

#if !defined(NDEBUG)
#define DEFINE_SIMD_REPLACE_LANE_BYTECODE_DUMP(name)                                                                                                                                         \
    void dump(size_t pos)                                                                                                                                                                    \
    {                                                                                                                                                                                        \
        printf(#name " idx: %" PRIu32 " src0: %" PRIu32 " src1: %" PRIu32 " dst: %" PRIu32, (uint32_t)m_index, (uint32_t)m_srcOffsets[0], (uint32_t)m_srcOffsets[1], (uint32_t)m_dstOffset); \
    }
#else
#define DEFINE_SIMD_REPLACE_LANE_BYTECODE_DUMP(name)
#endif

#define DEFINE_SIMD_REPLACE_LANE_BYTECODE(name, ...)                                                     \
    class name : public SIMDReplaceLane {                                                                \
    public:                                                                                              \
        name(uint8_t index, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset dst) \
            : SIMDReplaceLane(Opcode::name##Opcode, index, src0, src1, dst)                              \
        {                                                                                                \
        }                                                                                                \
        DEFINE_SIMD_REPLACE_LANE_BYTECODE_DUMP(name)                                                     \
    };

class AtomicRmwBase : public ByteCode {
public:
    AtomicRmwBase(Opcode opcode, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset dst)
        : ByteCode(opcode)
        , m_src0Offset(src0)
        , m_src1Offset(src1)
        , m_dstOffset(dst)
    {
    }
    ByteCodeStackOffset src0Offset() const { return m_src0Offset; }
    ByteCodeStackOffset src1Offset() const { return m_src1Offset; }
    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }

protected:
    ByteCodeStackOffset m_src0Offset;
    ByteCodeStackOffset m_src1Offset;
    ByteCodeStackOffset m_dstOffset;
};

#define DEFINE_ATOMIC_RMW(className, valueType)                                                                                 \
    class className : public AtomicRmwBase {                                                                                    \
    public:                                                                                                                     \
        className(Opcode opcode, valueType offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset dst) \
            : AtomicRmwBase(opcode, src0, src1, dst)                                                                            \
            , m_offset(offset)                                                                                                  \
        {                                                                                                                       \
        }                                                                                                                       \
        valueType offset() const { return m_offset; }                                                                           \
        IF_DEBUG_ENABLED(                                                                                                       \
            void dump(size_t pos){});                                                                                           \
                                                                                                                                \
    protected:                                                                                                                  \
        UnalignedValue<valueType> m_offset;                                                                                     \
    };

DEFINE_ATOMIC_RMW(AtomicRmw, uint32_t);
DEFINE_ATOMIC_RMW(AtomicRmwM64, uint64_t);

#define DEFINE_ATOMIC_RMW_MEM_IDX(className, valueType)                                                                                                                \
    class className : public AtomicRmwBase {                                                                                                                           \
    public:                                                                                                                                                            \
        className(uint32_t memIndex, uint32_t alignment, Opcode opcode, valueType offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset dst) \
            : AtomicRmwBase(opcode, src0, src1, dst)                                                                                                                   \
            , m_offset(offset)                                                                                                                                         \
            , m_memIndex(memIndex)                                                                                                                                     \
            , m_alignment(alignment)                                                                                                                                   \
        {                                                                                                                                                              \
        }                                                                                                                                                              \
        valueType offset() const { return m_offset; }                                                                                                                  \
        uint16_t memIndex() const { return m_memIndex; }                                                                                                               \
        uint16_t alignment() const { return m_alignment; }                                                                                                             \
        IF_DEBUG_ENABLED(                                                                                                                                              \
            void dump(size_t pos){});                                                                                                                                  \
                                                                                                                                                                       \
    protected:                                                                                                                                                         \
        UnalignedValue<valueType> m_offset;                                                                                                                            \
        uint16_t m_memIndex;                                                                                                                                           \
        uint16_t m_alignment;                                                                                                                                          \
    };

DEFINE_ATOMIC_RMW_MEM_IDX(AtomicRmwMemIdx, uint32_t);
DEFINE_ATOMIC_RMW_MEM_IDX(AtomicRmwMemIdxM64, uint64_t);

#define DEFINE_ATOMIC_RMW_CMPXCHG(className, parentClassName, valueType)                                                                                  \
    class className : public parentClassName {                                                                                                            \
    public:                                                                                                                                               \
        className(Opcode opcode, valueType offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset src2, ByteCodeStackOffset dst) \
            : parentClassName(opcode, src0, src1, src2, dst, offset)                                                                                      \
        {                                                                                                                                                 \
        }                                                                                                                                                 \
        IF_DEBUG_ENABLED(                                                                                                                                 \
            void dump(size_t pos){});                                                                                                                     \
    };

DEFINE_ATOMIC_RMW_CMPXCHG(AtomicRmwCmpxchg, ByteCodeOffset4Value, uint32_t);
DEFINE_ATOMIC_RMW_CMPXCHG(AtomicRmwCmpxchgM64, ByteCodeOffset4Value64, uint64_t);

#define DEFINE_ATOMIC_RMW_CMPXCHG_MEM_IDX(className, parentClassName, valueType)                                                                                                                 \
    class className : public parentClassName {                                                                                                                                                   \
    public:                                                                                                                                                                                      \
        className(uint32_t memIndex, uint32_t alignment, Opcode opcode, valueType offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset src2, ByteCodeStackOffset dst) \
            : parentClassName(opcode, src0, src1, src2, dst, offset)                                                                                                                             \
            , m_memIndex(memIndex)                                                                                                                                                               \
            , m_alignment(alignment)                                                                                                                                                             \
        {                                                                                                                                                                                        \
        }                                                                                                                                                                                        \
        uint16_t memIndex() const { return m_memIndex; }                                                                                                                                         \
        uint16_t alignment() const { return m_alignment; }                                                                                                                                       \
        IF_DEBUG_ENABLED(                                                                                                                                                                        \
            void dump(size_t pos){});                                                                                                                                                            \
                                                                                                                                                                                                 \
    protected:                                                                                                                                                                                   \
        uint16_t m_memIndex;                                                                                                                                                                     \
        uint16_t m_alignment;                                                                                                                                                                    \
    };

DEFINE_ATOMIC_RMW_CMPXCHG_MEM_IDX(AtomicRmwCmpxchgMemIdx, ByteCodeOffset4Value, uint32_t);
DEFINE_ATOMIC_RMW_CMPXCHG_MEM_IDX(AtomicRmwCmpxchgMemIdxM64, ByteCodeOffset4Value64, uint64_t);

#define DEFINE_MEMORY_ATOMIC_WAIT(className, parentClassName, opcodeType, valueType, format)                                                                                                                                                               \
    class className : public parentClassName {                                                                                                                                                                                                             \
    public:                                                                                                                                                                                                                                                \
        className(valueType offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset src2, ByteCodeStackOffset dst)                                                                                                                 \
            : parentClassName(Opcode::opcodeType, src0, src1, src2, dst, offset)                                                                                                                                                                           \
        {                                                                                                                                                                                                                                                  \
        }                                                                                                                                                                                                                                                  \
        IF_DEBUG_ENABLED(                                                                                                                                                                                                                                  \
            void dump(size_t pos) {                                                                                                                                                                                                                        \
                printf(#className " src0: %" PRIu32 " src1: %" PRIu32 " src2: %" PRIu32 " dst: %" PRIu32 " offset: %" format, (uint32_t)m_stackOffset1, (uint32_t)m_stackOffset2, (uint32_t)m_stackOffset3, (uint32_t)m_stackOffset4, (valueType)m_value); \
            });                                                                                                                                                                                                                                            \
    };

DEFINE_MEMORY_ATOMIC_WAIT(MemoryAtomicWait32, ByteCodeOffset4Value, MemoryAtomicWait32Opcode, uint32_t, PRIu32);
DEFINE_MEMORY_ATOMIC_WAIT(MemoryAtomicWait32M64, ByteCodeOffset4Value64, MemoryAtomicWait32M64Opcode, uint64_t, PRIu64);
DEFINE_MEMORY_ATOMIC_WAIT(MemoryAtomicWait64, ByteCodeOffset4Value, MemoryAtomicWait64Opcode, uint32_t, PRIu32);
DEFINE_MEMORY_ATOMIC_WAIT(MemoryAtomicWait64M64, ByteCodeOffset4Value64, MemoryAtomicWait64M64Opcode, uint64_t, PRIu64);

#define DEFINE_MEMORY_ATOMIC_WAIT_MEM_IDX(className, parentClassName, opcodeType, valueType, format)                                                                                             \
    class className : public parentClassName {                                                                                                                                                   \
    public:                                                                                                                                                                                      \
        className(uint32_t index, uint32_t alignment, valueType offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset src2, ByteCodeStackOffset dst)                   \
            : parentClassName(index, alignment, Opcode::opcodeType, src0, src1, src2, dst, offset)                                                                                               \
            , m_memIndex(index)                                                                                                                                                                  \
            , m_alignment(alignment)                                                                                                                                                             \
        {                                                                                                                                                                                        \
        }                                                                                                                                                                                        \
        IF_DEBUG_ENABLED(                                                                                                                                                                        \
            void dump(size_t pos) {                                                                                                                                                              \
                printf(#className " src0: %" PRIu32 " src1: %" PRIu32 " src2: %" PRIu32 " dst: %" PRIu32 " offset: %" format " memIndex: %" PRIu16 " alignment: %" PRIu16,                       \
                       (uint32_t)m_stackOffset1, (uint32_t)m_stackOffset2, (uint32_t)m_stackOffset3, (uint32_t)m_stackOffset4, (valueType)m_value, (uint16_t)m_memIndex, (uint16_t)m_alignment); \
            });                                                                                                                                                                                  \
        uint16_t memIndex() const                                                                                                                                                                \
        {                                                                                                                                                                                        \
            return m_memIndex;                                                                                                                                                                   \
        }                                                                                                                                                                                        \
        uint16_t alignment() const { return m_alignment; }                                                                                                                                       \
                                                                                                                                                                                                 \
    protected:                                                                                                                                                                                   \
        uint16_t m_memIndex;                                                                                                                                                                     \
        uint16_t m_alignment;                                                                                                                                                                    \
    };

DEFINE_MEMORY_ATOMIC_WAIT_MEM_IDX(MemoryAtomicWait32MemIdx, ByteCodeOffset4ValueMemIdx, MemoryAtomicWait32MemIdxOpcode, uint32_t, PRIu32);
DEFINE_MEMORY_ATOMIC_WAIT_MEM_IDX(MemoryAtomicWait32MemIdxM64, ByteCodeOffset4Value64MemIdx, MemoryAtomicWait32MemIdxM64Opcode, uint64_t, PRIu64);
DEFINE_MEMORY_ATOMIC_WAIT_MEM_IDX(MemoryAtomicWait64MemIdx, ByteCodeOffset4ValueMemIdx, MemoryAtomicWait64MemIdxOpcode, uint32_t, PRIu32);
DEFINE_MEMORY_ATOMIC_WAIT_MEM_IDX(MemoryAtomicWait64MemIdxM64, ByteCodeOffset4Value64MemIdx, MemoryAtomicWait64MemIdxM64Opcode, uint64_t, PRIu64);

class MemoryAtomicNotifyBase : public ByteCode {
public:
    MemoryAtomicNotifyBase(Opcode opcode, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset dst)
        : ByteCode(opcode)
        , m_src0Offset(src0)
        , m_src1Offset(src1)
        , m_dstOffset(dst)
    {
    }

    ByteCodeStackOffset src0Offset() const { return m_src0Offset; }
    ByteCodeStackOffset src1Offset() const { return m_src1Offset; }
    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }

protected:
    ByteCodeStackOffset m_src0Offset;
    ByteCodeStackOffset m_src1Offset;
    ByteCodeStackOffset m_dstOffset;
};

#define DEFINE_MEMORY_ATOMIC_NOTIFY(className, opcodeType, valueType, format)                                                                                                                            \
    class className : public MemoryAtomicNotifyBase {                                                                                                                                                    \
    public:                                                                                                                                                                                              \
        className(valueType offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset dst)                                                                                         \
            : MemoryAtomicNotifyBase(Opcode::opcodeType, src0, src1, dst)                                                                                                                                \
            , m_offset(offset)                                                                                                                                                                           \
        {                                                                                                                                                                                                \
        }                                                                                                                                                                                                \
        valueType offset() const { return m_offset; }                                                                                                                                                    \
        IF_DEBUG_ENABLED(                                                                                                                                                                                \
            void dump(size_t pos) {                                                                                                                                                                      \
                printf(#className " src0: %" PRIu32 " src1: %" PRIu32 " dst: %" PRIu32 " offset: %" format, (uint32_t)m_src0Offset, (uint32_t)m_src1Offset, (uint32_t)m_dstOffset, (valueType)m_offset); \
            });                                                                                                                                                                                          \
                                                                                                                                                                                                         \
    protected:                                                                                                                                                                                           \
        UnalignedValue<valueType> m_offset;                                                                                                                                                              \
    };

DEFINE_MEMORY_ATOMIC_NOTIFY(MemoryAtomicNotify, MemoryAtomicNotifyOpcode, uint32_t, PRIu32);
DEFINE_MEMORY_ATOMIC_NOTIFY(MemoryAtomicNotifyM64, MemoryAtomicNotifyM64Opcode, uint64_t, PRIu64);

#define DEFINE_MEMORY_ATOMIC_NOTIFY_MEM_IDX(className, opcodeType, valueType, format)                                                                            \
    class className : public MemoryAtomicNotifyBase {                                                                                                            \
    public:                                                                                                                                                      \
        className(uint32_t index, uint32_t alignment, valueType offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset dst)             \
            : MemoryAtomicNotifyBase(Opcode::opcodeType, src0, src1, dst)                                                                                        \
            , m_offset(offset)                                                                                                                                   \
            , m_memIndex(index)                                                                                                                                  \
            , m_alignment(alignment)                                                                                                                             \
        {                                                                                                                                                        \
        }                                                                                                                                                        \
        valueType offset() const { return m_offset; }                                                                                                            \
        uint16_t memIndex() const { return m_memIndex; }                                                                                                         \
        uint16_t alignment() const { return m_alignment; }                                                                                                       \
        IF_DEBUG_ENABLED(                                                                                                                                        \
            void dump(size_t pos) {                                                                                                                              \
                printf(#className " src0: %" PRIu32 " src1: %" PRIu32 " dst: %" PRIu32 " offset: %" format " memIndex: %" PRIu16 " alignment: %" PRIu16,         \
                       (uint32_t)m_src0Offset, (uint32_t)m_src1Offset, (uint32_t)m_dstOffset, (valueType)m_offset, (uint16_t)m_memIndex, (uint16_t)m_alignment); \
            });                                                                                                                                                  \
                                                                                                                                                                 \
    protected:                                                                                                                                                   \
        UnalignedValue<valueType> m_offset;                                                                                                                      \
        uint16_t m_memIndex;                                                                                                                                     \
        uint16_t m_alignment;                                                                                                                                    \
    };

DEFINE_MEMORY_ATOMIC_NOTIFY_MEM_IDX(MemoryAtomicNotifyMemIdx, MemoryAtomicNotifyMemIdxOpcode, uint32_t, PRIu32);
DEFINE_MEMORY_ATOMIC_NOTIFY_MEM_IDX(MemoryAtomicNotifyMemIdxM64, MemoryAtomicNotifyMemIdxM64Opcode, uint64_t, PRIu64);

class AtomicFence : public ByteCode {
public:
    AtomicFence()
        : ByteCode(Opcode::AtomicFenceOpcode)
    {
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
    }
#endif
protected:
    uint32_t m_offset;
};

#if !defined(NDEBUG)
#define DEFINE_RMW_BYTECODE_DUMP(name)                                                                                                                                                     \
    void dump(size_t pos)                                                                                                                                                                  \
    {                                                                                                                                                                                      \
        printf(#name " src0: %" PRIu32 " src1: %" PRIu32 " dst: %" PRIu32 " offset: %" PRIu32, (uint32_t)m_src0Offset, (uint32_t)m_src1Offset, (uint32_t)m_dstOffset, (uint32_t)m_offset); \
    }
#else
#define DEFINE_RMW_BYTECODE_DUMP(name)
#endif

#define DEFINE_RMW_BYTECODE(name, paramType, writeType, operationName)                                     \
    class name : public AtomicRmw {                                                                        \
    public:                                                                                                \
        name(uint32_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset dst) \
            : AtomicRmw(Opcode::name##Opcode, offset, src0, src1, dst)                                     \
        {                                                                                                  \
        }                                                                                                  \
        DEFINE_RMW_BYTECODE_DUMP(name)                                                                     \
    };

#if !defined(NDEBUG)
#define DEFINE_RMW_M64_BYTECODE_DUMP(name)                                                                                                                                                 \
    void dump(size_t pos)                                                                                                                                                                  \
    {                                                                                                                                                                                      \
        printf(#name " src0: %" PRIu32 " src1: %" PRIu32 " dst: %" PRIu32 " offset: %" PRIu64, (uint32_t)m_src0Offset, (uint32_t)m_src1Offset, (uint32_t)m_dstOffset, (uint64_t)m_offset); \
    }
#else
#define DEFINE_RMW_M64_BYTECODE_DUMP(name)
#endif

#define DEFINE_RMW_M64_BYTECODE(name, paramType, writeType, operationName)                                 \
    class name : public AtomicRmwM64 {                                                                     \
    public:                                                                                                \
        name(uint64_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset dst) \
            : AtomicRmwM64(Opcode::name##Opcode, offset, src0, src1, dst)                                  \
        {                                                                                                  \
        }                                                                                                  \
        DEFINE_RMW_M64_BYTECODE_DUMP(name)                                                                 \
    };

#if !defined(NDEBUG)
#define DEFINE_RMW_MEMIDX_BYTECODE_DUMP(name)                                                                                                           \
    void dump(size_t pos)                                                                                                                               \
    {                                                                                                                                                   \
        printf(#name " src0: %" PRIu32 " src1: %" PRIu32 " dst: %" PRIu32 " offset: %" PRIu32 " memIndex: %" PRIu16 " alignment: %" PRIu16,             \
               (uint32_t)m_src0Offset, (uint32_t)m_src1Offset, (uint32_t)m_dstOffset, (uint32_t)m_offset, (uint16_t)m_memIndex, (uint16_t)m_alignment); \
    }
#else
#define DEFINE_RMW_MEMIDX_BYTECODE_DUMP(name)
#endif

#define DEFINE_RMW_MEMIDX_BYTECODE(name, paramType, writeType, operationName)                                                                  \
    class name : public AtomicRmwMemIdx {                                                                                                      \
    public:                                                                                                                                    \
        name(uint32_t index, uint32_t alignment, uint32_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset dst) \
            : AtomicRmwMemIdx(index, alignment, Opcode::name##Opcode, offset, src0, src1, dst)                                                 \
        {                                                                                                                                      \
        }                                                                                                                                      \
        DEFINE_RMW_MEMIDX_BYTECODE_DUMP(name)                                                                                                  \
    };

#if !defined(NDEBUG)
#define DEFINE_RMW_MEMIDX_M64_BYTECODE_DUMP(name)                                                                                                       \
    void dump(size_t pos)                                                                                                                               \
    {                                                                                                                                                   \
        printf(#name " src0: %" PRIu32 " src1: %" PRIu32 " dst: %" PRIu32 " offset: %" PRIu64 " memIndex: %" PRIu16 " alignment: %" PRIu16,             \
               (uint32_t)m_src0Offset, (uint32_t)m_src1Offset, (uint32_t)m_dstOffset, (uint64_t)m_offset, (uint16_t)m_memIndex, (uint16_t)m_alignment); \
    }
#else
#define DEFINE_RMW_MEMIDX_M64_BYTECODE_DUMP(name)
#endif

#define DEFINE_RMW_MEMIDX_M64_BYTECODE(name, paramType, writeType, operationName)                                                              \
    class name : public AtomicRmwMemIdxM64 {                                                                                                   \
    public:                                                                                                                                    \
        name(uint32_t index, uint32_t alignment, uint64_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset dst) \
            : AtomicRmwMemIdxM64(index, alignment, Opcode::name##Opcode, offset, src0, src1, dst)                                              \
        {                                                                                                                                      \
        }                                                                                                                                      \
        DEFINE_RMW_MEMIDX_M64_BYTECODE_DUMP(name)                                                                                              \
    };

#if !defined(NDEBUG)
#define DEFINE_RMW_CMPXCHG_BYTECODE_DUMP(name)                                                                                                                                                                                               \
    void dump(size_t pos)                                                                                                                                                                                                                    \
    {                                                                                                                                                                                                                                        \
        printf(#name " src0: %" PRIu32 " src1: %" PRIu32 " src2: %" PRIu32 " dst: %" PRIu32 " offset: %" PRIu32, (uint32_t)m_stackOffset1, (uint32_t)m_stackOffset2, (uint32_t)m_stackOffset3, (uint32_t)m_stackOffset4, (uint32_t)m_value); \
    }
#else
#define DEFINE_RMW_CMPXCHG_BYTECODE_DUMP(name)
#endif

#define DEFINE_RMW_CMPXCHG_BYTECODE(name, paramType, writeType)                                                                      \
    class name : public AtomicRmwCmpxchg {                                                                                           \
    public:                                                                                                                          \
        name(uint32_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset src2, ByteCodeStackOffset dst) \
            : AtomicRmwCmpxchg(Opcode::name##Opcode, offset, src0, src1, src2, dst)                                                  \
        {                                                                                                                            \
        }                                                                                                                            \
        DEFINE_RMW_CMPXCHG_BYTECODE_DUMP(name)                                                                                       \
    };

#if !defined(NDEBUG)
#define DEFINE_RMW_CMPXCHG_M64_BYTECODE_DUMP(name)                                                                                                                                                                                           \
    void dump(size_t pos)                                                                                                                                                                                                                    \
    {                                                                                                                                                                                                                                        \
        printf(#name " src0: %" PRIu32 " src1: %" PRIu32 " src2: %" PRIu32 " dst: %" PRIu32 " offset: %" PRIu64, (uint32_t)m_stackOffset1, (uint32_t)m_stackOffset2, (uint32_t)m_stackOffset3, (uint32_t)m_stackOffset4, (uint64_t)m_value); \
    }
#else
#define DEFINE_RMW_CMPXCHG_M64_BYTECODE_DUMP(name)
#endif

#define DEFINE_RMW_CMPXCHG_M64_BYTECODE(name, paramType, writeType)                                                                  \
    class name : public AtomicRmwCmpxchgM64 {                                                                                        \
    public:                                                                                                                          \
        name(uint64_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset src2, ByteCodeStackOffset dst) \
            : AtomicRmwCmpxchgM64(Opcode::name##Opcode, offset, src0, src1, src2, dst)                                               \
        {                                                                                                                            \
        }                                                                                                                            \
        DEFINE_RMW_CMPXCHG_M64_BYTECODE_DUMP(name)                                                                                   \
    };

#if !defined(NDEBUG)
#define DEFINE_RMW_CMPXCHG_MEMIDX_BYTECODE_DUMP(name)                                                                                                                                   \
    void dump(size_t pos)                                                                                                                                                               \
    {                                                                                                                                                                                   \
        printf(#name " src0: %" PRIu32 " src1: %" PRIu32 " src2: %" PRIu32 " dst: %" PRIu32 " offset: %" PRIu32 " memIndex: %" PRIu16 " alignment: %" PRIu16,                           \
               (uint32_t)m_stackOffset1, (uint32_t)m_stackOffset2, (uint32_t)m_stackOffset3, (uint32_t)m_stackOffset4, (uint32_t)m_value, (uint16_t)m_memIndex, (uint16_t)m_alignment); \
    }
#else
#define DEFINE_RMW_CMPXCHG_MEMIDX_BYTECODE_DUMP(name)
#endif

#define DEFINE_RMW_CMPXCHG_MEMIDX_BYTECODE(name, paramType, writeType)                                                                                                   \
    class name : public AtomicRmwCmpxchgMemIdx {                                                                                                                         \
    public:                                                                                                                                                              \
        name(uint32_t index, uint32_t alignment, uint32_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset src2, ByteCodeStackOffset dst) \
            : AtomicRmwCmpxchgMemIdx(index, alignment, Opcode::name##Opcode, offset, src0, src1, src2, dst)                                                              \
        {                                                                                                                                                                \
        }                                                                                                                                                                \
        DEFINE_RMW_CMPXCHG_BYTECODE_DUMP(name)                                                                                                                           \
    };

#if !defined(NDEBUG)
#define DEFINE_RMW_CMPXCHG_MEMIDX_M64_BYTECODE_DUMP(name)                                                                                                                               \
    void dump(size_t pos)                                                                                                                                                               \
    {                                                                                                                                                                                   \
        printf(#name " src0: %" PRIu32 " src1: %" PRIu32 " src2: %" PRIu32 " dst: %" PRIu32 " offset: %" PRIu64 " memIndex: %" PRIu16 " alignment: %" PRIu16,                           \
               (uint32_t)m_stackOffset1, (uint32_t)m_stackOffset2, (uint32_t)m_stackOffset3, (uint32_t)m_stackOffset4, (uint64_t)m_value, (uint16_t)m_memIndex, (uint16_t)m_alignment); \
    }
#else
#define DEFINE_RMW_CMPXCHG_MEMIDX_M64_BYTECODE_DUMP(name)
#endif

#define DEFINE_RMW_CMPXCHG_MEMIDX_M64_BYTECODE(name, paramType, writeType)                                                                                               \
    class name : public AtomicRmwCmpxchgMemIdxM64 {                                                                                                                      \
    public:                                                                                                                                                              \
        name(uint32_t index, uint32_t alignment, uint64_t offset, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset src2, ByteCodeStackOffset dst) \
            : AtomicRmwCmpxchgMemIdxM64(index, alignment, Opcode::name##Opcode, offset, src0, src1, src2, dst)                                                           \
        {                                                                                                                                                                \
        }                                                                                                                                                                \
        DEFINE_RMW_CMPXCHG_M64_BYTECODE_DUMP(name)                                                                                                                       \
    };

FOR_EACH_BYTECODE_LOAD_INT_OP(DEFINE_LOAD_BYTECODE)
FOR_EACH_BYTECODE_LOAD_INT_M64_OP(DEFINE_LOAD_M64_BYTECODE)
FOR_EACH_BYTECODE_LOAD_FLOAT_OP(DEFINE_LOAD_FLOAT_BYTECODE)
FOR_EACH_BYTECODE_LOAD_FLOAT_M64_OP(DEFINE_LOAD_FLOAT_M64_BYTECODE)
FOR_EACH_BYTECODE_LOAD_INT_MEMIDX_OP(DEFINE_LOAD_MEMIDX_BYTECODE)
FOR_EACH_BYTECODE_LOAD_INT_MEMIDX_M64_OP(DEFINE_LOAD_MEMIDX_M64_BYTECODE)
FOR_EACH_BYTECODE_LOAD_FLOAT_MEMIDX_OP(DEFINE_LOAD_FLOAT_MEMIDX_BYTECODE)
FOR_EACH_BYTECODE_LOAD_FLOAT_MEMIDX_M64_OP(DEFINE_LOAD_FLOAT_MEMIDX_M64_BYTECODE)
FOR_EACH_BYTECODE_STORE_32_OP(DEFINE_STORE_32_BYTECODE)
FOR_EACH_BYTECODE_STORE_32_M64_OP(DEFINE_STORE_32_M64_BYTECODE)
FOR_EACH_BYTECODE_STORE_64_OP(DEFINE_STORE_64_BYTECODE)
FOR_EACH_BYTECODE_STORE_64_M64_OP(DEFINE_STORE_64_M64_BYTECODE)
FOR_EACH_BYTECODE_STORE_MEMIDX_32_OP(DEFINE_STORE_MEMIDX_32_BYTECODE)
FOR_EACH_BYTECODE_STORE_MEMIDX_32_M64_OP(DEFINE_STORE_MEMIDX_32_M64_BYTECODE)
FOR_EACH_BYTECODE_STORE_MEMIDX_64_OP(DEFINE_STORE_MEMIDX_64_BYTECODE)
FOR_EACH_BYTECODE_STORE_MEMIDX_64_M64_OP(DEFINE_STORE_MEMIDX_64_M64_BYTECODE)
FOR_EACH_BYTECODE_SIMD_LOAD_SPLAT_OP(DEFINE_LOAD_BYTECODE)
FOR_EACH_BYTECODE_SIMD_LOAD_SPLAT_M64_OP(DEFINE_LOAD_M64_BYTECODE)
FOR_EACH_BYTECODE_SIMD_LOAD_SPLAT_MEMIDX_OP(DEFINE_LOAD_MEMIDX_BYTECODE)
FOR_EACH_BYTECODE_SIMD_LOAD_SPLAT_MEMIDX_M64_OP(DEFINE_LOAD_MEMIDX_M64_BYTECODE)
FOR_EACH_BYTECODE_SIMD_LOAD_EXTEND_OP(DEFINE_LOAD_BYTECODE)
FOR_EACH_BYTECODE_SIMD_LOAD_EXTEND_M64_OP(DEFINE_LOAD_M64_BYTECODE)
FOR_EACH_BYTECODE_SIMD_LOAD_EXTEND_MEMIDX_OP(DEFINE_LOAD_MEMIDX_BYTECODE)
FOR_EACH_BYTECODE_SIMD_LOAD_EXTEND_MEMIDX_M64_OP(DEFINE_LOAD_MEMIDX_M64_BYTECODE)
FOR_EACH_BYTECODE_SIMD_LOAD_LANE_OP(DEFINE_SIMD_LOAD_LANE_BYTECODE)
FOR_EACH_BYTECODE_SIMD_LOAD_LANE_M64_OP(DEFINE_SIMD_LOAD_LANE_M64_BYTECODE)
FOR_EACH_BYTECODE_SIMD_LOAD_LANE_MEMIDX_OP(DEFINE_SIMD_LOAD_LANE_MEMIDX_BYTECODE)
FOR_EACH_BYTECODE_SIMD_LOAD_LANE_MEMIDX_M64_OP(DEFINE_SIMD_LOAD_LANE_MEMIDX_M64_BYTECODE)
FOR_EACH_BYTECODE_SIMD_STORE_LANE_OP(DEFINE_SIMD_STORE_LANE_BYTECODE)
FOR_EACH_BYTECODE_SIMD_STORE_LANE_M64_OP(DEFINE_SIMD_STORE_LANE_M64_BYTECODE)
FOR_EACH_BYTECODE_SIMD_STORE_LANE_MEMIDX_OP(DEFINE_SIMD_STORE_LANE_MEMIDX_BYTECODE)
FOR_EACH_BYTECODE_SIMD_STORE_LANE_MEMIDX_M64_OP(DEFINE_SIMD_STORE_LANE_MEMIDX_M64_BYTECODE)
FOR_EACH_BYTECODE_SIMD_EXTRACT_LANE_OP(DEFINE_SIMD_EXTRACT_LANE_BYTECODE)
FOR_EACH_BYTECODE_SIMD_REPLACE_LANE_OP(DEFINE_SIMD_REPLACE_LANE_BYTECODE)
FOR_EACH_BYTECODE_ATOMIC_LOAD_OP(DEFINE_LOAD_BYTECODE)
FOR_EACH_BYTECODE_ATOMIC_LOAD_M64_OP(DEFINE_LOAD_M64_BYTECODE)
FOR_EACH_BYTECODE_ATOMIC_LOAD_MEMIDX_OP(DEFINE_LOAD_MEMIDX_BYTECODE)
FOR_EACH_BYTECODE_ATOMIC_LOAD_MEMIDX_M64_OP(DEFINE_LOAD_MEMIDX_M64_BYTECODE)
FOR_EACH_BYTECODE_ATOMIC_STORE_32_OP(DEFINE_STORE_32_BYTECODE)
FOR_EACH_BYTECODE_ATOMIC_STORE_32_M64_OP(DEFINE_STORE_32_M64_BYTECODE)
FOR_EACH_BYTECODE_ATOMIC_STORE_64_OP(DEFINE_STORE_64_BYTECODE)
FOR_EACH_BYTECODE_ATOMIC_STORE_64_M64_OP(DEFINE_STORE_64_M64_BYTECODE)
FOR_EACH_BYTECODE_ATOMIC_STORE_MEMIDX_32_OP(DEFINE_STORE_MEMIDX_32_BYTECODE)
FOR_EACH_BYTECODE_ATOMIC_STORE_MEMIDX_32_M64_OP(DEFINE_STORE_MEMIDX_32_M64_BYTECODE)
FOR_EACH_BYTECODE_ATOMIC_STORE_MEMIDX_64_OP(DEFINE_STORE_MEMIDX_64_BYTECODE)
FOR_EACH_BYTECODE_ATOMIC_STORE_MEMIDX_64_M64_OP(DEFINE_STORE_MEMIDX_64_M64_BYTECODE)
FOR_EACH_BYTECODE_ATOMIC_RMW_OP(DEFINE_RMW_BYTECODE)
FOR_EACH_BYTECODE_ATOMIC_RMW_M64_OP(DEFINE_RMW_M64_BYTECODE)
FOR_EACH_BYTECODE_ATOMIC_RMW_MEMIDX_OP(DEFINE_RMW_MEMIDX_BYTECODE)
FOR_EACH_BYTECODE_ATOMIC_RMW_MEMIDX_M64_OP(DEFINE_RMW_MEMIDX_M64_BYTECODE)
FOR_EACH_BYTECODE_ATOMIC_RMW_CMPXCHG_OP(DEFINE_RMW_CMPXCHG_BYTECODE)
FOR_EACH_BYTECODE_ATOMIC_RMW_CMPXCHG_M64_OP(DEFINE_RMW_CMPXCHG_M64_BYTECODE)
FOR_EACH_BYTECODE_ATOMIC_RMW_CMPXCHG_MEMIDX_OP(DEFINE_RMW_CMPXCHG_MEMIDX_BYTECODE)
FOR_EACH_BYTECODE_ATOMIC_RMW_CMPXCHG_MEMIDX_M64_OP(DEFINE_RMW_CMPXCHG_MEMIDX_M64_BYTECODE)
#undef DEFINE_LOAD_BYTECODE_DUMP
#undef DEFINE_LOAD_M64_BYTECODE_DUMP
#undef DEFINE_LOAD_MEMIDX_BYTECODE_DUMP
#undef DEFINE_LOAD_MEMIDX_M64_BYTECODE_DUMP
#undef DEFINE_LOAD_BYTECODE
#undef DEFINE_LOAD_M64_BYTECODE
#undef DEFINE_LOAD_MEMIDX_BYTECODE
#undef DEFINE_LOAD_MEMIDX_M64_BYTECODE
#undef DEFINE_STORE_BYTECODE_DUMP
#undef DEFINE_STORE_M64_BYTECODE_DUMP
#undef DEFINE_STORE_MEMIDX_BYTECODE_DUMP
#undef DEFINE_STORE_MEMIDX_M64_BYTECODE_DUMP
#undef DEFINE_STORE_32_BYTECODE
#undef DEFINE_STORE_64_BYTECODE
#undef DEFINE_STORE_32_M64_BYTECODE
#undef DEFINE_STORE_64_M64_BYTECODE
#undef DEFINE_STORE_MEMIDX_32_BYTECODE
#undef DEFINE_STORE_MEMIDX_64_BYTECODE
#undef DEFINE_STORE_MEMIDX_32_M64_BYTECODE
#undef DEFINE_STORE_MEMIDX_64_M64_BYTECODE
#undef DEFINE_SIMD_LOAD_LANE_BYTECODE_DUMP
#undef DEFINE_SIMD_LOAD_LANE_M64_BYTECODE_DUMP
#undef DEFINE_SIMD_LOAD_LANE_MEMIDX_BYTECODE_DUMP
#undef DEFINE_SIMD_LOAD_LANE_MEMIDX_M64_BYTECODE_DUMP
#undef DEFINE_SIMD_LOAD_LANE_BYTECODE
#undef DEFINE_SIMD_LOAD_LANE_MEMIDX_BYTECODE
#undef DEFINE_SIMD_LOAD_LANE_M64_BYTECODE
#undef DEFINE_SIMD_LOAD_LANE_MEMIDX_M64_BYTECODE
#undef DEFINE_SIMD_STORE_LANE_BYTECODE_DUMP
#undef DEFINE_SIMD_STORE_LANE_MEMIDX_BYTECODE_DUMP
#undef DEFINE_SIMD_STORE_LANE_M64_BYTECODE_DUMP
#undef DEFINE_SIMD_STORE_LANE_MEMIDX_M64_BYTECODE_DUMP
#undef DEFINE_SIMD_STORE_LANE_BYTECODE
#undef DEFINE_SIMD_STORE_LANE_M64_BYTECODE
#undef DEFINE_SIMD_STORE_LANE_MEMIDX_BYTECODE
#undef DEFINE_SIMD_STORE_LANE_MEMIDX_M64_BYTECODE
#undef DEFINE_RMW_BYTECODE_DUMP
#undef DEFINE_RMW_MEMIDX_BYTECODE_DUMP
#undef DEFINE_RMW_M64_BYTECODE_DUMP
#undef DEFINE_RMW_MEMIDX_M64_BYTECODE_DUMP
#undef DEFINE_RMW_BYTECODE
#undef DEFINE_RMW_MEMIDX_BYTECODE
#undef DEFINE_RMW_M64_BYTECODE
#undef DEFINE_RMW_MEMIDX_M64_BYTECODE
#undef DEFINE_RMW_CMPXCHG_BYTECODE_DUMP
#undef DEFINE_RMW_CMPXCHG_M64_BYTECODE_DUMP
#undef DEFINE_RMW_CMPXCHG_MEMIDX_BYTECODE_DUMP
#undef DEFINE_RMW_CMPXCHG_MEMIDX_M64_BYTECODE_DUMP
#undef DEFINE_RMW_CMPXCHG_BYTECODE
#undef DEFINE_RMW_CMPXCHG_M64_BYTECODE
#undef DEFINE_RMW_CMPXCHG_MEMIDX_BYTECODE
#undef DEFINE_RMW_CMPXCHG_MEMIDX_M64_BYTECODE

// FOR_EACH_BYTECODE_SIMD_ETC_OP
class V128BitSelect : public ByteCodeOffset4 {
public:
    V128BitSelect(ByteCodeStackOffset lhs, ByteCodeStackOffset rhs, ByteCodeStackOffset c, ByteCodeStackOffset dst)
        : ByteCodeOffset4(Opcode::V128BitSelectOpcode, lhs, rhs, c, dst)
    {
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("v128.bitselect lhs: %" PRIu32 " rhs: %" PRIu32 " c: %" PRIu32 " dst: %" PRIu32, (uint32_t)m_stackOffsets[0], (uint32_t)m_stackOffsets[1], (uint32_t)m_stackOffsets[2], (uint32_t)m_stackOffsets[3]);
    }
#endif
};

#define DEFINE_V128_LOAD_ZERO(className, parentClassName, opcodeType, valueType, format)                                                          \
    class className : public parentClassName {                                                                                                    \
    public:                                                                                                                                       \
        className(valueType offset, ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset)                                                 \
            : parentClassName(Opcode::opcodeType, offset, srcOffset, dstOffset)                                                                   \
        {                                                                                                                                         \
        }                                                                                                                                         \
        IF_DEBUG_ENABLED(                                                                                                                         \
            void dump(size_t pos) {                                                                                                               \
                printf(#className " src: %" PRIu32 " dst: %" PRIu32 " offset: %" format, (uint32_t)srcOffset(), (uint32_t)dstOffset(), offset()); \
            });                                                                                                                                   \
    };

DEFINE_V128_LOAD_ZERO(V128Load32Zero, MemoryLoad, V128Load32ZeroOpcode, uint32_t, PRIu32);
DEFINE_V128_LOAD_ZERO(V128Load32ZeroM64, MemoryLoadM64, V128Load32ZeroM64Opcode, uint64_t, PRIu64);
DEFINE_V128_LOAD_ZERO(V128Load64Zero, MemoryLoad, V128Load64ZeroOpcode, uint32_t, PRIu32);
DEFINE_V128_LOAD_ZERO(V128Load64ZeroM64, MemoryLoadM64, V128Load64ZeroM64Opcode, uint64_t, PRIu64);

#define DEFINE_V128_LOAD_ZERO_MEM_IDX(className, parentClassName, opcodeType, valueType, format)                                                                                                                                            \
    class className : public parentClassName {                                                                                                                                                                                              \
    public:                                                                                                                                                                                                                                 \
        className(uint32_t index, uint32_t alignment, valueType offset, ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset)                                                                                                       \
            : parentClassName(index, alignment, Opcode::opcodeType, offset, srcOffset, dstOffset)                                                                                                                                           \
            , m_memIndex(index)                                                                                                                                                                                                             \
            , m_alignment(alignment)                                                                                                                                                                                                        \
        {                                                                                                                                                                                                                                   \
        }                                                                                                                                                                                                                                   \
        IF_DEBUG_ENABLED(                                                                                                                                                                                                                   \
            void dump(size_t pos) {                                                                                                                                                                                                         \
                printf(#className " src: %" PRIu32 " dst: %" PRIu32 " offset: %" format " memIndex: %" PRIu16 " alignment: %" PRIu16, (uint32_t)srcOffset(), (uint32_t)dstOffset(), offset(), (uint16_t)m_memIndex, (uint16_t)m_alignment); \
            });                                                                                                                                                                                                                             \
        uint16_t memIndex() const                                                                                                                                                                                                           \
        {                                                                                                                                                                                                                                   \
            return m_memIndex;                                                                                                                                                                                                              \
        }                                                                                                                                                                                                                                   \
        uint16_t alignment() const { return m_alignment; }                                                                                                                                                                                  \
                                                                                                                                                                                                                                            \
    protected:                                                                                                                                                                                                                              \
        uint16_t m_memIndex;                                                                                                                                                                                                                \
        uint16_t m_alignment;                                                                                                                                                                                                               \
    };

DEFINE_V128_LOAD_ZERO_MEM_IDX(V128Load32ZeroMemIdx, MemoryLoadMemIdx, V128Load32ZeroMemIdxOpcode, uint32_t, PRIu32);
DEFINE_V128_LOAD_ZERO_MEM_IDX(V128Load32ZeroMemIdxM64, MemoryLoadMemIdxM64, V128Load32ZeroMemIdxM64Opcode, uint64_t, PRIu64);
DEFINE_V128_LOAD_ZERO_MEM_IDX(V128Load64ZeroMemIdx, MemoryLoadMemIdx, V128Load64ZeroMemIdxOpcode, uint32_t, PRIu32);
DEFINE_V128_LOAD_ZERO_MEM_IDX(V128Load64ZeroMemIdxM64, MemoryLoadMemIdxM64, V128Load64ZeroMemIdxM64Opcode, uint64_t, PRIu64);

class I8X16Shuffle : public ByteCode {
public:
    I8X16Shuffle(ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset dst, uint8_t* value)
        : ByteCode(Opcode::I8X16ShuffleOpcode)
        , m_srcOffsets{ src0, src1 }
        , m_dstOffset(dst)
    {
        ASSERT(!!value);
        memcpy(m_value, value, 16);
    }

    const ByteCodeStackOffset* srcOffsets() const { return m_srcOffsets; }
    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }
    const uint8_t* value() const { return m_value; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("I8X16Shuffle src0: %" PRIu32 " src1: %" PRIu32 " dst: %" PRIu32, (uint32_t)m_srcOffsets[0], (uint32_t)m_srcOffsets[1], (uint32_t)m_dstOffset);
    }
#endif
protected:
    ByteCodeStackOffset m_srcOffsets[2];
    ByteCodeStackOffset m_dstOffset;
    uint8_t m_value[16];
};

#define DEFINE_TABLE_GET(className, opStr)                                                      \
    class className : public ByteCodeOffset2Value {                                             \
    public:                                                                                     \
        className(uint32_t index, ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset) \
            : ByteCodeOffset2Value(Opcode::className##Opcode, srcOffset, dstOffset, index)      \
        {                                                                                       \
        }                                                                                       \
                                                                                                \
        ByteCodeStackOffset srcOffset() const { return stackOffset1(); }                        \
        ByteCodeStackOffset dstOffset() const { return stackOffset2(); }                        \
        uint32_t tableIndex() const { return uintValue(); }                                     \
                                                                                                \
        IF_DEBUG_ENABLED(                                                                       \
            void dump(size_t pos) {                                                             \
                printf("table.get%s ", opStr);                                                  \
                DUMP_BYTECODE_OFFSET(stackOffset1);                                             \
                DUMP_BYTECODE_OFFSET(stackOffset2);                                             \
                printf("tableIndex: %" PRIu32, tableIndex());                                   \
            })                                                                                  \
    };

DEFINE_TABLE_GET(TableGet, "")
DEFINE_TABLE_GET(TableGetM64, "M64")

#define DEFINE_TABLE_SET(className, opStr)                                            \
    class className : public ByteCodeOffset2Value {                                   \
    public:                                                                           \
        className(uint32_t index, ByteCodeStackOffset src0, ByteCodeStackOffset src1) \
            : ByteCodeOffset2Value(Opcode::className##Opcode, src0, src1, index)      \
        {                                                                             \
        }                                                                             \
                                                                                      \
        ByteCodeStackOffset src0Offset() const { return stackOffset1(); }             \
        ByteCodeStackOffset src1Offset() const { return stackOffset2(); }             \
        uint32_t tableIndex() const { return uintValue(); }                           \
                                                                                      \
        IF_DEBUG_ENABLED(                                                             \
            void dump(size_t pos) {                                                   \
                printf("table.set%s ", opStr);                                        \
                DUMP_BYTECODE_OFFSET(stackOffset1);                                   \
                DUMP_BYTECODE_OFFSET(stackOffset2);                                   \
                printf("tableIndex: %" PRIu32, tableIndex());                         \
            })                                                                        \
    };

DEFINE_TABLE_SET(TableSet, "")
DEFINE_TABLE_SET(TableSetM64, "M64")

#define DEFINE_TABLE_GROW(className, opStr)                                                                    \
    class className : public ByteCode {                                                                        \
    public:                                                                                                    \
        className(uint32_t index, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset dst) \
            : ByteCode(Opcode::className##Opcode)                                                              \
            , m_tableIndex(index)                                                                              \
            , m_src0Offset(src0)                                                                               \
            , m_src1Offset(src1)                                                                               \
            , m_dstOffset(dst)                                                                                 \
        {                                                                                                      \
        }                                                                                                      \
                                                                                                               \
        uint32_t tableIndex() const { return m_tableIndex; }                                                   \
        ByteCodeStackOffset src0Offset() const { return m_src0Offset; }                                        \
        ByteCodeStackOffset src1Offset() const { return m_src1Offset; }                                        \
        ByteCodeStackOffset dstOffset() const { return m_dstOffset; }                                          \
                                                                                                               \
        IF_DEBUG_ENABLED(                                                                                      \
            void dump(size_t pos) {                                                                            \
                printf("table.grow%s ", opStr);                                                                \
                DUMP_BYTECODE_OFFSET(src0Offset);                                                              \
                DUMP_BYTECODE_OFFSET(src1Offset);                                                              \
                DUMP_BYTECODE_OFFSET(dstOffset);                                                               \
                printf("tableIndex: %" PRIu32, m_tableIndex);                                                  \
            })                                                                                                 \
                                                                                                               \
    protected:                                                                                                 \
        uint32_t m_tableIndex;                                                                                 \
        ByteCodeStackOffset m_src0Offset;                                                                      \
        ByteCodeStackOffset m_src1Offset;                                                                      \
        ByteCodeStackOffset m_dstOffset;                                                                       \
    };

DEFINE_TABLE_GROW(TableGrow, "")
DEFINE_TABLE_GROW(TableGrowM64, "M64")

#define DEFINE_TABLE_SIZE(className, opStr)                              \
    class className : public ByteCodeOffsetValue {                       \
    public:                                                              \
        className(uint32_t index, ByteCodeStackOffset dst)               \
            : ByteCodeOffsetValue(Opcode::className##Opcode, dst, index) \
        {                                                                \
        }                                                                \
                                                                         \
        uint32_t tableIndex() const { return uint32Value(); }            \
        ByteCodeStackOffset dstOffset() const { return stackOffset(); }  \
                                                                         \
        IF_DEBUG_ENABLED(                                                \
            void dump(size_t pos) {                                      \
                printf("table.size%s ", opStr);                          \
                DUMP_BYTECODE_OFFSET(stackOffset);                       \
                printf("tableIndex: %" PRIu32, tableIndex());            \
            })                                                           \
    };

DEFINE_TABLE_SIZE(TableSize, "")
DEFINE_TABLE_SIZE(TableSizeM64, "M64")

class ByteCodeOffset3TableIndex2 : public ByteCode {
public:
    ByteCodeOffset3TableIndex2(Opcode opcode, uint32_t dstIndex, uint32_t srcIndex, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset src2)
        : ByteCode(opcode)
        , m_dstIndex(dstIndex)
        , m_srcIndex(srcIndex)
        , m_srcOffsets{ src0, src1, src2 }
    {
    }

    uint32_t dstIndex() const { return m_dstIndex; }
    uint32_t srcIndex() const { return m_srcIndex; }
    const ByteCodeStackOffset* srcOffsets() const { return m_srcOffsets; }

protected:
    uint16_t m_dstIndex;
    uint16_t m_srcIndex;
    ByteCodeStackOffset m_srcOffsets[3];
};

#define DEFINE_TABLE_COPY(className, opStr)                                                                                           \
    class className : public ByteCodeOffset3TableIndex2 {                                                                             \
    public:                                                                                                                           \
        className(uint32_t dstIndex, uint32_t srcIndex, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset src2) \
            : ByteCodeOffset3TableIndex2(Opcode::className##Opcode, dstIndex, srcIndex, src0, src1, src2)                             \
        {                                                                                                                             \
        }                                                                                                                             \
                                                                                                                                      \
        IF_DEBUG_ENABLED(                                                                                                             \
            void dump(size_t pos) {                                                                                                   \
                printf("table.copy%s ", opStr);                                                                                       \
                DUMP_BYTECODE_OFFSET(srcOffsets[0]);                                                                                  \
                DUMP_BYTECODE_OFFSET(srcOffsets[1]);                                                                                  \
                DUMP_BYTECODE_OFFSET(srcOffsets[2]);                                                                                  \
                printf("dstIndex: %" PRIu32 " srcIndex: %" PRIu32, m_dstIndex, m_srcIndex);                                           \
            })                                                                                                                        \
    };

DEFINE_TABLE_COPY(TableCopy, "")
DEFINE_TABLE_COPY(TableCopyM64, "M64")
DEFINE_TABLE_COPY(TableCopyM64M32, "M64M32")
DEFINE_TABLE_COPY(TableCopyM32M64, "M32M64")

#define DEFINE_TABLE_FILL(className, opStr)                                                                     \
    class className : public ByteCode {                                                                         \
    public:                                                                                                     \
        className(uint32_t index, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset src2) \
            : ByteCode(Opcode::className##Opcode)                                                               \
            , m_tableIndex(index)                                                                               \
            , m_srcOffsets{ src0, src1, src2 }                                                                  \
        {                                                                                                       \
        }                                                                                                       \
                                                                                                                \
        uint32_t tableIndex() const { return m_tableIndex; }                                                    \
        const ByteCodeStackOffset* srcOffsets() const { return m_srcOffsets; }                                  \
                                                                                                                \
        IF_DEBUG_ENABLED(                                                                                       \
            void dump(size_t pos) {                                                                             \
                printf("table.fill%s ", opStr);                                                                 \
                DUMP_BYTECODE_OFFSET(srcOffsets[0]);                                                            \
                DUMP_BYTECODE_OFFSET(srcOffsets[1]);                                                            \
                DUMP_BYTECODE_OFFSET(srcOffsets[2]);                                                            \
                printf("tableIndex: %" PRIu32, m_tableIndex);                                                   \
            })                                                                                                  \
                                                                                                                \
    protected:                                                                                                  \
        uint32_t m_tableIndex;                                                                                  \
        ByteCodeStackOffset m_srcOffsets[3];                                                                    \
    };

DEFINE_TABLE_FILL(TableFill, "")
DEFINE_TABLE_FILL(TableFillM64, "M64")

#define DEFINE_TABLE_INIT(className, opStr)                                                                                                 \
    class className : public ByteCode {                                                                                                     \
    public:                                                                                                                                 \
        className(uint32_t tableIndex, uint32_t segmentIndex, ByteCodeStackOffset src0, ByteCodeStackOffset src1, ByteCodeStackOffset src2) \
            : ByteCode(Opcode::className##Opcode)                                                                                           \
            , m_tableIndex(tableIndex)                                                                                                      \
            , m_segmentIndex(segmentIndex)                                                                                                  \
            , m_srcOffsets{ src0, src1, src2 }                                                                                              \
        {                                                                                                                                   \
        }                                                                                                                                   \
                                                                                                                                            \
        uint32_t tableIndex() const { return m_tableIndex; }                                                                                \
        uint32_t segmentIndex() const { return m_segmentIndex; }                                                                            \
        const ByteCodeStackOffset* srcOffsets() const { return m_srcOffsets; }                                                              \
                                                                                                                                            \
        IF_DEBUG_ENABLED(                                                                                                                   \
            void dump(size_t pos) {                                                                                                         \
                printf("table.init%s ", opStr);                                                                                             \
                DUMP_BYTECODE_OFFSET(srcOffsets[0]);                                                                                        \
                DUMP_BYTECODE_OFFSET(srcOffsets[1]);                                                                                        \
                DUMP_BYTECODE_OFFSET(srcOffsets[2]);                                                                                        \
                printf("tableIndex: %" PRIu32 " segmentIndex: %" PRIu32, m_tableIndex, m_segmentIndex);                                     \
            })                                                                                                                              \
                                                                                                                                            \
    protected:                                                                                                                              \
        uint32_t m_tableIndex;                                                                                                              \
        uint32_t m_segmentIndex;                                                                                                            \
        ByteCodeStackOffset m_srcOffsets[3];                                                                                                \
    };

DEFINE_TABLE_INIT(TableInit, "");
DEFINE_TABLE_INIT(TableInitM64, "M64");

class ElemDrop : public ByteCode {
public:
    ElemDrop(uint32_t segmentIndex)
        : ByteCode(Opcode::ElemDropOpcode)
        , m_segmentIndex(segmentIndex)
    {
    }

    uint32_t segmentIndex() const
    {
        return m_segmentIndex;
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("elem.drop segmentIndex: %" PRIu32, m_segmentIndex);
    }
#endif

protected:
    uint32_t m_segmentIndex;
};

class RefFunc : public ByteCodeOffsetValue {
public:
    RefFunc(uint32_t funcIndex, ByteCodeStackOffset dstOffset)
        : ByteCodeOffsetValue(Opcode::RefFuncOpcode, dstOffset, funcIndex)
    {
    }

    ByteCodeStackOffset dstOffset() const { return stackOffset(); }
    uint32_t funcIndex() const { return uint32Value(); }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("ref.func ");
        DUMP_BYTECODE_OFFSET(stackOffset);
        printf("funcIndex: %" PRIu32, funcIndex());
    }
#endif
};

class RefAsNonNull : public ByteCode {
public:
    RefAsNonNull(ByteCodeStackOffset stackOffset)
        : ByteCode(Opcode::RefAsNonNullOpcode)
        , m_stackOffset(stackOffset)
    {
    }

    ByteCodeStackOffset stackOffset() const { return m_stackOffset; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("ref.as_non_null ");
        DUMP_BYTECODE_OFFSET(stackOffset);
    }
#endif

private:
    ByteCodeStackOffset m_stackOffset;
};

class RefCastGeneric : public ByteCode {
public:
    RefCastGeneric(ByteCodeStackOffset srcOffset, Value::Type typeInfo, uint8_t srcInfo)
        : ByteCode(Opcode::RefCastGenericOpcode)
        , m_srcOffset(srcOffset)
        , m_typeInfo(typeInfo)
        , m_srcInfo(srcInfo)
    {
    }

    ByteCodeStackOffset srcOffset() const { return m_srcOffset; }
    Value::Type typeInfo() const { return m_typeInfo; }
    uint8_t srcInfo() const { return m_srcInfo; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("ref.cast ");
        DUMP_BYTECODE_OFFSET(srcOffset);
        printf("type: %d srcInfo: 0x%x", static_cast<int>(m_typeInfo), static_cast<int>(m_srcInfo));
    }
#endif

private:
    ByteCodeStackOffset m_srcOffset;
    Value::Type m_typeInfo;
    uint8_t m_srcInfo;
};

class CompositeType;

class RefCastDefined : public ByteCode {
public:
    RefCastDefined(ByteCodeStackOffset srcOffset, const CompositeType** typeInfo, uint8_t srcInfo)
        : ByteCode(Opcode::RefCastDefinedOpcode)
        , m_typeInfo(typeInfo)
        , m_srcOffset(srcOffset)
        , m_srcInfo(srcInfo)
    {
    }

    ByteCodeStackOffset srcOffset() const { return m_srcOffset; }
    const CompositeType** typeInfo() const { return m_typeInfo; }
    uint8_t srcInfo() const { return m_srcInfo; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("ref.cast ");
        DUMP_BYTECODE_OFFSET(srcOffset);
        printf("type: %d srcInfo: 0x%x", static_cast<int>(reinterpret_cast<intptr_t>(m_typeInfo[-1])), static_cast<int>(m_srcInfo));
    }
#endif

private:
    UnalignedValue<const CompositeType**> m_typeInfo;
    ByteCodeStackOffset m_srcOffset;
    uint8_t m_srcInfo;
};

class RefTestGeneric : public ByteCode {
public:
    RefTestGeneric(ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset, Value::Type typeInfo, uint8_t srcInfo)
        : ByteCode(Opcode::RefTestGenericOpcode)
        , m_srcOffset(srcOffset)
        , m_dstOffset(dstOffset)
        , m_typeInfo(typeInfo)
        , m_srcInfo(srcInfo)
    {
    }

    ByteCodeStackOffset srcOffset() const { return m_srcOffset; }
    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }
    Value::Type typeInfo() const { return m_typeInfo; }
    uint8_t srcInfo() const { return m_srcInfo; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("ref.cast ");
        DUMP_BYTECODE_OFFSET(srcOffset);
        DUMP_BYTECODE_OFFSET(dstOffset);
        printf("type: %d srcInfo: 0x%x", static_cast<int>(m_typeInfo), static_cast<int>(m_srcInfo));
    }
#endif

private:
    ByteCodeStackOffset m_srcOffset;
    ByteCodeStackOffset m_dstOffset;
    Value::Type m_typeInfo;
    uint8_t m_srcInfo;
};

class RefTestDefined : public ByteCode {
public:
    RefTestDefined(ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset, const CompositeType** typeInfo, uint8_t srcInfo)
        : ByteCode(Opcode::RefTestDefinedOpcode)
        , m_typeInfo(typeInfo)
        , m_srcOffset(srcOffset)
        , m_dstOffset(dstOffset)
        , m_srcInfo(srcInfo)
    {
    }

    ByteCodeStackOffset srcOffset() const { return m_srcOffset; }
    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }
    const CompositeType** typeInfo() const { return m_typeInfo; }
    uint8_t srcInfo() const { return m_srcInfo; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("ref.cast ");
        DUMP_BYTECODE_OFFSET(srcOffset);
        DUMP_BYTECODE_OFFSET(dstOffset);
        printf("type: %d srcInfo: 0x%x", static_cast<int>(reinterpret_cast<intptr_t>(m_typeInfo[-1])), static_cast<int>(m_srcInfo));
    }
#endif

private:
    UnalignedValue<const CompositeType**> m_typeInfo;
    ByteCodeStackOffset m_srcOffset;
    ByteCodeStackOffset m_dstOffset;
    uint8_t m_srcInfo;
};

class I31Get : public ByteCodeOffset2Value {
public:
    I31Get(Opcode opcode, ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset, bool isNullable)
        : ByteCodeOffset2Value(opcode, srcOffset, dstOffset, isNullable ? 1 : 0)
    {
        ASSERT(opcode == Opcode::I31GetSOpcode || opcode == Opcode::I31GetUOpcode);
    }

    ByteCodeStackOffset srcOffset() const { return stackOffset1(); }
    ByteCodeStackOffset dstOffset() const { return stackOffset2(); }
    bool isNullable() const { return uintValue() != 0; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("I31Get%s ", opcode() == Opcode::I31GetSOpcode ? "S" : "U");
        DUMP_BYTECODE_OFFSET(stackOffset1);
        DUMP_BYTECODE_OFFSET(stackOffset2);
        printf("nullable: %s", isNullable() ? "true" : "false");
    }
#endif
};

class I31GetS : public I31Get {
public:
    I31GetS(ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset, bool isNullable)
        : I31Get(Opcode::I31GetSOpcode, srcOffset, dstOffset, isNullable)
    {
    }
};

class I31GetU : public I31Get {
public:
    I31GetU(ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset, bool isNullable)
        : I31Get(Opcode::I31GetUOpcode, srcOffset, dstOffset, isNullable)
    {
    }
};

class ArrayNew : public ByteCode {
public:
    ArrayNew(const ArrayType* typeInfo, ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset, ByteCodeStackOffset dstOffset)
        : ByteCode(Opcode::ArrayNewOpcode)
        , m_typeInfo(typeInfo)
        , m_src0Offset(src0Offset)
        , m_src1Offset(src1Offset)
        , m_dstOffset(dstOffset)
    {
    }

    ByteCodeStackOffset src0Offset() const { return m_src0Offset; }
    ByteCodeStackOffset src1Offset() const { return m_src1Offset; }
    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }
    const ArrayType* typeInfo() const { return m_typeInfo; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("ArrayNew ");
        DUMP_BYTECODE_OFFSET(src0Offset);
        DUMP_BYTECODE_OFFSET(src1Offset);
        DUMP_BYTECODE_OFFSET(dstOffset);
    }
#endif

private:
    UnalignedValue<const ArrayType*> m_typeInfo;
    ByteCodeStackOffset m_src0Offset;
    ByteCodeStackOffset m_src1Offset;
    ByteCodeStackOffset m_dstOffset;
};

class ArrayNewDefault : public ByteCode {
public:
    ArrayNewDefault(const ArrayType* typeInfo, ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset)
        : ByteCode(Opcode::ArrayNewDefaultOpcode)
        , m_typeInfo(typeInfo)
        , m_srcOffset(srcOffset)
        , m_dstOffset(dstOffset)
    {
    }

    ByteCodeStackOffset srcOffset() const { return m_srcOffset; }
    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }
    const ArrayType* typeInfo() const { return m_typeInfo; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("ArrayNewDefault ");
        DUMP_BYTECODE_OFFSET(srcOffset);
        DUMP_BYTECODE_OFFSET(dstOffset);
    }
#endif

private:
    UnalignedValue<const ArrayType*> m_typeInfo;
    ByteCodeStackOffset m_srcOffset;
    ByteCodeStackOffset m_dstOffset;
};

class ArrayNewFixed : public ByteCode {
public:
    ArrayNewFixed(const ArrayType* typeInfo, uint32_t length)
        : ByteCode(Opcode::ArrayNewFixedOpcode)
        , m_typeInfo(typeInfo)
        , m_length(length)
        , m_dstOffset(0)
    {
    }

    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }
    void setDstOffset(ByteCodeStackOffset o) { m_dstOffset = o; }
    const ArrayType* typeInfo() const { return m_typeInfo; }
    uint32_t length() const { return m_length; }

    ByteCodeStackOffset* dataOffsets() const
    {
        return reinterpret_cast<ByteCodeStackOffset*>(reinterpret_cast<size_t>(this) + sizeof(ArrayNewFixed));
    }

    uint32_t offsetsSize() const
    {
        return m_length;
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("ArrayNewFixed ");
        DUMP_BYTECODE_OFFSET(dstOffset);
        printf("offsets: ");
        auto arr = dataOffsets();
        uint32_t size = offsetsSize();
        for (size_t i = 0; i < offsetsSize(); i++) {
            printf("%" PRIu32 " ", (uint32_t)arr[i]);
        }
    }
#endif

private:
    UnalignedValue<const ArrayType*> m_typeInfo;
    uint32_t m_length;
    ByteCodeStackOffset m_dstOffset;
};

class ArrayNewFrom : public ByteCode {
public:
    ArrayNewFrom(Opcode opcode, const ArrayType* typeInfo, uint32_t index,
                 ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset, ByteCodeStackOffset dstOffset)
        : ByteCode(opcode)
        , m_typeInfo(typeInfo)
        , m_index(index)
        , m_src0Offset(src0Offset)
        , m_src1Offset(src1Offset)
        , m_dstOffset(dstOffset)
    {
        ASSERT(opcode == Opcode::ArrayNewDataOpcode || opcode == Opcode::ArrayNewElemOpcode);
    }

    ByteCodeStackOffset src0Offset() const { return m_src0Offset; }
    ByteCodeStackOffset src1Offset() const { return m_src1Offset; }
    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }
    const ArrayType* typeInfo() const { return m_typeInfo; }
    uint32_t index() { return m_index; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("ArrayNew%s ", opcode() == Opcode::ArrayNewDataOpcode ? "Data" : "Elem");
        printf("index: %" PRIu32 " ", m_index);
        DUMP_BYTECODE_OFFSET(src0Offset);
        DUMP_BYTECODE_OFFSET(src1Offset);
        DUMP_BYTECODE_OFFSET(dstOffset);
    }
#endif

private:
    UnalignedValue<const ArrayType*> m_typeInfo;
    uint32_t m_index;
    ByteCodeStackOffset m_src0Offset;
    ByteCodeStackOffset m_src1Offset;
    ByteCodeStackOffset m_dstOffset;
};

class ArrayNewData : public ArrayNewFrom {
public:
    ArrayNewData(const ArrayType* typeInfo, uint32_t index,
                 ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset, ByteCodeStackOffset dstOffset)
        : ArrayNewFrom(Opcode::ArrayNewDataOpcode, typeInfo, index, src0Offset, src1Offset, dstOffset)
    {
    }
};

class ArrayNewElem : public ArrayNewFrom {
public:
    ArrayNewElem(const ArrayType* typeInfo, uint32_t index,
                 ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset, ByteCodeStackOffset dstOffset)
        : ArrayNewFrom(Opcode::ArrayNewElemOpcode, typeInfo, index, src0Offset, src1Offset, dstOffset)
    {
    }
};

class ArrayFill : public ByteCode {
public:
    ArrayFill(Value::Type type, bool isNullable,
              ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset, ByteCodeStackOffset src2Offset, ByteCodeStackOffset src3Offset)
        : ByteCode(Opcode::ArrayFillOpcode)
        , m_type(type)
        , m_isNullable(isNullable ? 1 : 0)
        , m_src0Offset(src0Offset)
        , m_src1Offset(src1Offset)
        , m_src2Offset(src2Offset)
        , m_src3Offset(src3Offset)
    {
    }

    ByteCodeStackOffset src0Offset() const { return m_src0Offset; }
    ByteCodeStackOffset src1Offset() const { return m_src1Offset; }
    ByteCodeStackOffset src2Offset() const { return m_src2Offset; }
    ByteCodeStackOffset src3Offset() const { return m_src3Offset; }
    Value::Type type() const { return m_type; }
    bool isNullable() const { return m_isNullable != 0; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("ArrayFill ");
        printf("type: %" PRIu8 " ", m_type);
        printf("isNullable: %" PRIu8 " ", m_isNullable);
        DUMP_BYTECODE_OFFSET(src0Offset);
        DUMP_BYTECODE_OFFSET(src1Offset);
        DUMP_BYTECODE_OFFSET(src2Offset);
        DUMP_BYTECODE_OFFSET(src3Offset);
    }
#endif

private:
    Value::Type m_type;
    uint8_t m_isNullable;
    ByteCodeStackOffset m_src0Offset;
    ByteCodeStackOffset m_src1Offset;
    ByteCodeStackOffset m_src2Offset;
    ByteCodeStackOffset m_src3Offset;
};

class ArrayCopy : public ByteCode {
public:
    ArrayCopy(uint8_t log2Size, bool dstIsNullable, bool srcIsNullable,
              ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset, ByteCodeStackOffset src2Offset, ByteCodeStackOffset src3Offset, ByteCodeStackOffset src4Offset)
        : ByteCode(Opcode::ArrayCopyOpcode)
        , m_log2Size(log2Size)
        , m_isNullable((dstIsNullable ? DstIsNullable : 0) | (srcIsNullable ? SrcIsNullable : 0))
        , m_src0Offset(src0Offset)
        , m_src1Offset(src1Offset)
        , m_src2Offset(src2Offset)
        , m_src3Offset(src3Offset)
        , m_src4Offset(src4Offset)
    {
    }

    ByteCodeStackOffset src0Offset() const { return m_src0Offset; }
    ByteCodeStackOffset src1Offset() const { return m_src1Offset; }
    ByteCodeStackOffset src2Offset() const { return m_src2Offset; }
    ByteCodeStackOffset src3Offset() const { return m_src3Offset; }
    ByteCodeStackOffset src4Offset() const { return m_src4Offset; }
    uint8_t log2Size() const { return m_log2Size; }
    bool dstIsNullable() const { return (m_isNullable & DstIsNullable) != 0; }
    bool srcIsNullable() const { return (m_isNullable & SrcIsNullable) != 0; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("ArrayCopy ");
        printf("log2Size: %" PRIu32 " ", m_log2Size);
        DUMP_BYTECODE_OFFSET(src0Offset);
        DUMP_BYTECODE_OFFSET(src1Offset);
        DUMP_BYTECODE_OFFSET(src2Offset);
        DUMP_BYTECODE_OFFSET(src3Offset);
        DUMP_BYTECODE_OFFSET(src4Offset);
    }
#endif

private:
    static constexpr uint8_t DstIsNullable = 0x1;
    static constexpr uint8_t SrcIsNullable = 0x2;

    uint8_t m_log2Size;
    uint8_t m_isNullable;
    ByteCodeStackOffset m_src0Offset;
    ByteCodeStackOffset m_src1Offset;
    ByteCodeStackOffset m_src2Offset;
    ByteCodeStackOffset m_src3Offset;
    ByteCodeStackOffset m_src4Offset;
};

class ArrayInitFrom : public ByteCode {
public:
    ArrayInitFrom(Opcode opcode, uint8_t log2Size, uint32_t index, bool isNullable,
                  ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset, ByteCodeStackOffset src2Offset, ByteCodeStackOffset src3Offset)
        : ByteCode(opcode)
        , m_index(index)
        , m_log2Size(log2Size)
        , m_isNullable(isNullable ? 1 : 0)
        , m_src0Offset(src0Offset)
        , m_src1Offset(src1Offset)
        , m_src2Offset(src2Offset)
        , m_src3Offset(src3Offset)
    {
        ASSERT(opcode == Opcode::ArrayInitDataOpcode || opcode == Opcode::ArrayInitElemOpcode);
    }

    ByteCodeStackOffset src0Offset() const { return m_src0Offset; }
    ByteCodeStackOffset src1Offset() const { return m_src1Offset; }
    ByteCodeStackOffset src2Offset() const { return m_src2Offset; }
    ByteCodeStackOffset src3Offset() const { return m_src3Offset; }
    uint8_t log2Size() const { return m_log2Size; }
    bool isNullable() const { return m_isNullable; }
    uint32_t index() { return m_index; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("ArrayInit%s ", opcode() == Opcode::ArrayInitDataOpcode ? "Data" : "Elem");
        printf("index: %" PRIu32 " ", m_index);
        DUMP_BYTECODE_OFFSET(src0Offset);
        DUMP_BYTECODE_OFFSET(src1Offset);
        DUMP_BYTECODE_OFFSET(src2Offset);
        DUMP_BYTECODE_OFFSET(src3Offset);
    }
#endif

private:
    uint32_t m_index;
    uint8_t m_log2Size;
    uint8_t m_isNullable;
    ByteCodeStackOffset m_src0Offset;
    ByteCodeStackOffset m_src1Offset;
    ByteCodeStackOffset m_src2Offset;
    ByteCodeStackOffset m_src3Offset;
};

class ArrayInitData : public ArrayInitFrom {
public:
    ArrayInitData(uint8_t log2Size, uint32_t index, bool isNullable,
                  ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset, ByteCodeStackOffset src2Offset, ByteCodeStackOffset src3Offset)
        : ArrayInitFrom(Opcode::ArrayInitDataOpcode, log2Size, index, isNullable,
                        src0Offset, src1Offset, src2Offset, src3Offset)
    {
    }
};

class ArrayInitElem : public ArrayInitFrom {
public:
    ArrayInitElem(uint8_t log2Size, uint32_t index, bool isNullable,
                  ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset, ByteCodeStackOffset src2Offset, ByteCodeStackOffset src3Offset)
        : ArrayInitFrom(Opcode::ArrayInitElemOpcode, log2Size, index, isNullable,
                        src0Offset, src1Offset, src2Offset, src3Offset)
    {
    }
};

class ArrayGet : public ByteCode {
public:
    static constexpr uint8_t IsSigned = 0x1;
    static constexpr uint8_t IsNullable = 0x2;

    ArrayGet(ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset, ByteCodeStackOffset dstOffset,
             Value::Type type, uint8_t info)
        : ByteCode(Opcode::ArrayGetOpcode)
        , m_src0Offset(src0Offset)
        , m_src1Offset(src1Offset)
        , m_dstOffset(dstOffset)
        , m_type(type)
        , m_info(info)
    {
    }

    ByteCodeStackOffset src0Offset() const { return m_src0Offset; }
    ByteCodeStackOffset src1Offset() const { return m_src1Offset; }
    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }
    Value::Type type() const { return m_type; }
    bool isSigned() const { return (m_info & IsSigned) != 0; }
    bool isNullable() const { return (m_info & IsNullable) != 0; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("ArrayGet%s ", Value::isPackedType(m_type) ? ((m_info & IsSigned) != 0 ? "S" : "U") : "");
        DUMP_BYTECODE_OFFSET(src0Offset);
        DUMP_BYTECODE_OFFSET(src1Offset);
        DUMP_BYTECODE_OFFSET(dstOffset);
    }
#endif

private:
    ByteCodeStackOffset m_src0Offset;
    ByteCodeStackOffset m_src1Offset;
    ByteCodeStackOffset m_dstOffset;
    Value::Type m_type;
    uint8_t m_info;
};

class ArraySet : public ByteCode {
public:
    ArraySet(ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset, ByteCodeStackOffset src2Offset,
             Value::Type type, uint8_t info)
        : ByteCode(Opcode::ArraySetOpcode)
        , m_src0Offset(src0Offset)
        , m_src1Offset(src1Offset)
        , m_src2Offset(src2Offset)
        , m_type(type)
        , m_info(info)
    {
    }

    ByteCodeStackOffset src0Offset() const { return m_src0Offset; }
    ByteCodeStackOffset src1Offset() const { return m_src1Offset; }
    ByteCodeStackOffset src2Offset() const { return m_src2Offset; }
    Value::Type type() const { return m_type; }
    bool isNullable() const { return (m_info & ArrayGet::IsNullable) != 0; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("ArraySet ");
        DUMP_BYTECODE_OFFSET(src0Offset);
        DUMP_BYTECODE_OFFSET(src1Offset);
        DUMP_BYTECODE_OFFSET(src2Offset);
    }
#endif

private:
    ByteCodeStackOffset m_src0Offset;
    ByteCodeStackOffset m_src1Offset;
    ByteCodeStackOffset m_src2Offset;
    Value::Type m_type;
    uint8_t m_info;
};

class ArrayLen : public ByteCodeOffset2Value {
public:
    ArrayLen(ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset, bool isNullable)
        : ByteCodeOffset2Value(Opcode::ArrayLenOpcode, srcOffset, dstOffset, isNullable ? 1 : 0)
    {
    }

    ByteCodeStackOffset srcOffset() const { return stackOffset1(); }
    ByteCodeStackOffset dstOffset() const { return stackOffset2(); }
    bool isNullable() const { return uintValue() != 0; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("ArrayLen ");
        DUMP_BYTECODE_OFFSET(stackOffset1);
        DUMP_BYTECODE_OFFSET(stackOffset2);
        printf("nullable: %s", isNullable() ? "true" : "false");
    }
#endif
};

class StructNew : public ByteCode {
public:
    StructNew(const StructType* typeInfo)
        : ByteCode(Opcode::StructNewOpcode)
        , m_typeInfo(typeInfo)
        , m_dstOffset(0)
    {
    }

    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }
    void setDstOffset(ByteCodeStackOffset o) { m_dstOffset = o; }
    const StructType* typeInfo() const { return m_typeInfo; }

    ByteCodeStackOffset* dataOffsets() const
    {
        return reinterpret_cast<ByteCodeStackOffset*>(reinterpret_cast<size_t>(this) + sizeof(StructNew));
    }

    uint32_t offsetsSize() const
    {
        return typeInfo()->fields().size();
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("StructNew ");
        DUMP_BYTECODE_OFFSET(dstOffset);
        printf("offsets: ");
        auto arr = dataOffsets();
        uint32_t size = offsetsSize();
        for (size_t i = 0; i < offsetsSize(); i++) {
            printf("%" PRIu32 " ", (uint32_t)arr[i]);
        }
    }
#endif

private:
    UnalignedValue<const StructType*> m_typeInfo;
    ByteCodeStackOffset m_dstOffset;
};

class StructNewDefault : public ByteCode {
public:
    StructNewDefault(const StructType* typeInfo, ByteCodeStackOffset dstOffset)
        : ByteCode(Opcode::StructNewDefaultOpcode)
        , m_typeInfo(typeInfo)
        , m_dstOffset(dstOffset)
    {
    }

    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }
    const StructType* typeInfo() const { return m_typeInfo; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("StructNewDefault ");
        DUMP_BYTECODE_OFFSET(dstOffset);
    }
#endif

private:
    UnalignedValue<const StructType*> m_typeInfo;
    ByteCodeStackOffset m_dstOffset;
};

class StructGet : public ByteCode {
public:
    static constexpr uint8_t IsSigned = 0x1;
    static constexpr uint8_t IsNullable = 0x2;

    StructGet(ByteCodeStackOffset srcOffset, ByteCodeStackOffset dstOffset,
              uint32_t memberOffset, Value::Type type, uint8_t info)
        : ByteCode(Opcode::StructGetOpcode)
        , m_memberOffset(memberOffset)
        , m_srcOffset(srcOffset)
        , m_dstOffset(dstOffset)
        , m_type(type)
        , m_info(info)
    {
    }

    ByteCodeStackOffset srcOffset() const { return m_srcOffset; }
    ByteCodeStackOffset dstOffset() const { return m_dstOffset; }
    uint32_t memberOffset() const { return m_memberOffset; }
    Value::Type type() const { return m_type; }
    bool isSigned() const { return (m_info & IsSigned) != 0; }
    bool isNullable() const { return (m_info & IsNullable) != 0; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("StructGet%s ", Value::isPackedType(m_type) ? ((m_info & IsSigned) != 0 ? "S" : "U") : "");
        DUMP_BYTECODE_OFFSET(srcOffset);
        DUMP_BYTECODE_OFFSET(dstOffset);
    }
#endif

private:
    uint32_t m_memberOffset;
    ByteCodeStackOffset m_srcOffset;
    ByteCodeStackOffset m_dstOffset;
    Value::Type m_type;
    uint8_t m_info;
};

class StructSet : public ByteCode {
public:
    StructSet(ByteCodeStackOffset src0Offset, ByteCodeStackOffset src1Offset,
              uint32_t memberOffset, Value::Type type, uint8_t info)
        : ByteCode(Opcode::StructSetOpcode)
        , m_memberOffset(memberOffset)
        , m_src0Offset(src0Offset)
        , m_src1Offset(src1Offset)
        , m_type(type)
        , m_info(info)
    {
    }

    ByteCodeStackOffset src0Offset() const { return m_src0Offset; }
    ByteCodeStackOffset src1Offset() const { return m_src1Offset; }
    uint32_t memberOffset() const { return m_memberOffset; }
    Value::Type type() const { return m_type; }
    bool isNullable() const { return (m_info & StructGet::IsNullable) != 0; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("StructSet ");
        DUMP_BYTECODE_OFFSET(src0Offset);
        DUMP_BYTECODE_OFFSET(src1Offset);
    }
#endif

private:
    uint32_t m_memberOffset;
    ByteCodeStackOffset m_src0Offset;
    ByteCodeStackOffset m_src1Offset;
    Value::Type m_type;
    uint8_t m_info;
};

class GlobalGet32 : public ByteCodeOffsetValue {
public:
    GlobalGet32(ByteCodeStackOffset dstOffset, uint32_t index)
        : ByteCodeOffsetValue(Opcode::GlobalGet32Opcode, dstOffset, index)
    {
    }

    ByteCodeStackOffset dstOffset() const { return stackOffset(); }
    uint32_t index() const { return uint32Value(); }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("global.get32 ");
        DUMP_BYTECODE_OFFSET(stackOffset);
        printf("index: %" PRId32, uint32Value());
    }
#endif
};

class GlobalGet64 : public ByteCodeOffsetValue {
public:
    GlobalGet64(ByteCodeStackOffset dstOffset, uint32_t index)
        : ByteCodeOffsetValue(Opcode::GlobalGet64Opcode, dstOffset, index)
    {
    }

    ByteCodeStackOffset dstOffset() const { return stackOffset(); }
    uint32_t index() const { return uint32Value(); }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("global.get64 ");
        DUMP_BYTECODE_OFFSET(stackOffset);
        printf("index: %" PRId32, uint32Value());
    }
#endif
};

class GlobalGet128 : public ByteCodeOffsetValue {
public:
    GlobalGet128(ByteCodeStackOffset dstOffset, uint32_t index)
        : ByteCodeOffsetValue(Opcode::GlobalGet128Opcode, dstOffset, index)
    {
    }

    ByteCodeStackOffset dstOffset() const { return stackOffset(); }
    uint32_t index() const { return uint32Value(); }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("global.get128 ");
        DUMP_BYTECODE_OFFSET(stackOffset);
        printf("index: %" PRId32, uint32Value());
    }
#endif
};

class GlobalSet32 : public ByteCodeOffsetValue {
public:
    GlobalSet32(ByteCodeStackOffset srcOffset, uint32_t index)
        : ByteCodeOffsetValue(Opcode::GlobalSet32Opcode, srcOffset, index)
    {
    }

    ByteCodeStackOffset srcOffset() const { return stackOffset(); }
    uint32_t index() const { return uint32Value(); }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("global.set32 ");
        DUMP_BYTECODE_OFFSET(stackOffset);
        printf("index: %" PRId32, uint32Value());
    }
#endif
};

class GlobalSet64 : public ByteCodeOffsetValue {
public:
    GlobalSet64(ByteCodeStackOffset srcOffset, uint32_t index)
        : ByteCodeOffsetValue(Opcode::GlobalSet64Opcode, srcOffset, index)
    {
    }

    ByteCodeStackOffset srcOffset() const { return stackOffset(); }
    uint32_t index() const { return uint32Value(); }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("global.set64 ");
        DUMP_BYTECODE_OFFSET(stackOffset);
        printf("index: %" PRId32, uint32Value());
    }
#endif
};

class GlobalSet128 : public ByteCodeOffsetValue {
public:
    GlobalSet128(ByteCodeStackOffset srcOffset, uint32_t index)
        : ByteCodeOffsetValue(Opcode::GlobalSet128Opcode, srcOffset, index)
    {
    }

    ByteCodeStackOffset srcOffset() const { return stackOffset(); }
    uint32_t index() const { return uint32Value(); }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("global.set128 ");
        DUMP_BYTECODE_OFFSET(stackOffset);
        printf("index: %" PRId32, uint32Value());
    }
#endif
};

class Throw : public ByteCode {
public:
    Throw(uint32_t index, uint32_t offsetsSize)
        : ByteCode(Opcode::ThrowOpcode)
        , m_tagIndex(index)
        , m_offsetsSize(offsetsSize)
    {
    }

    uint32_t tagIndex() const { return m_tagIndex; }
    ByteCodeStackOffset* dataOffsets() const
    {
        return reinterpret_cast<ByteCodeStackOffset*>(reinterpret_cast<size_t>(this) + sizeof(Throw));
    }

    uint32_t offsetsSize() const
    {
        return m_offsetsSize;
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("throw tagIndex: %" PRId32 " ",
               m_tagIndex);

        if (m_tagIndex != std::numeric_limits<uint32_t>::max()) {
            auto arr = dataOffsets();
            printf("resultOffsets: ");
            for (size_t i = 0; i < offsetsSize(); i++) {
                printf("%" PRIu32 " ", (uint32_t)arr[i]);
            }
        }
    }
#endif

protected:
    uint32_t m_tagIndex;
    uint32_t m_offsetsSize;
};

class ThrowRef : public ByteCodeOffsetValue {
public:
    ThrowRef(ByteCodeStackOffset srcOffset, bool isNullable)
        : ByteCodeOffsetValue(Opcode::ThrowRefOpcode, srcOffset, isNullable ? 1 : 0)
    {
    }

    ByteCodeStackOffset srcOffset() const { return stackOffset(); }
    bool isNullable() const { return uint32Value() != 0; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("throw_ref ");
        DUMP_BYTECODE_OFFSET(stackOffset);
        printf("nullable: %s", isNullable() ? "true" : "false");
    }
#endif
};

#if !defined(NDEBUG)
class Nop : public ByteCode {
public:
    Nop()
        : ByteCode(Opcode::NopOpcode)
    {
    }


    void dump(size_t pos)
    {
        printf("nop");
    }

protected:
};
#endif /* !NDEBUG*/

#if defined(WALRUS_PROFILER)
class ProfileBlock : public ByteCode {
public:
    ProfileBlock(uint32_t slot, uint32_t length)
        : ByteCode(Opcode::ProfileBlockOpcode)
        , m_slot(slot)
        , m_length(length)
    {
    }

    uint32_t slot() const { return m_slot; }
    uint32_t length() const { return m_length; }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("profile_block slot: %" PRIu32 " length: %" PRIu32, slot(), length());
    }
#endif

protected:
    uint32_t m_slot;
    uint32_t m_length;
};
#endif

class Unreachable : public ByteCode {
public:
    Unreachable()
        : ByteCode(Opcode::UnreachableOpcode)
    {
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("unreachable");
    }
#endif

protected:
};

class End : public ByteCode {
public:
    End(uint32_t offsetsSize)
        : ByteCode(Opcode::EndOpcode)
        , m_offsetsSize(offsetsSize)
    {
    }

    ByteCodeStackOffset* resultOffsets() const
    {
        return reinterpret_cast<ByteCodeStackOffset*>(reinterpret_cast<size_t>(this) + sizeof(End));
    }

    uint32_t offsetsSize() const
    {
        return m_offsetsSize;
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("end");
        if (offsetsSize()) {
            printf(" resultOffsets: ");
            auto arr = resultOffsets();
            for (size_t i = 0; i < offsetsSize(); i++) {
                printf("%" PRIu32 " ", arr[i]);
            }
        }
    }
#endif

protected:
    uint32_t m_offsetsSize;
};

class FillOpcodeTable : public ByteCode {
public:
    FillOpcodeTable()
        : ByteCode(Opcode::FillOpcodeTableOpcode)
    {
    }

#if !defined(NDEBUG)
    void dump(size_t pos)
    {
        printf("fill opcode table");
    }
#endif
};

template <typename F>
void forEachJumpTarget(const ByteCode* byteCode, size_t position, F f)
{
    switch (byteCode->opcode()) {
    case ByteCode::JumpOpcode:
        f(position + reinterpret_cast<const Jump*>(byteCode)->offset());
        break;
    case ByteCode::JumpIfTrueOpcode:
    case ByteCode::JumpIfFalseOpcode:
    case ByteCode::JumpIfNullOpcode:
    case ByteCode::JumpIfNonNullOpcode:
    case ByteCode::JumpIfCastGenericOpcode:
    case ByteCode::JumpIfCastDefinedOpcode:
        f(position + reinterpret_cast<const ByteCodeOffsetValue*>(byteCode)->int32Value());
        break;
    case ByteCode::BrTableOpcode: {
        const BrTable* brTable = reinterpret_cast<const BrTable*>(byteCode);
        f(position + brTable->defaultOffset());

        int32_t* jumpOffsets = brTable->jumpOffsets();
        int32_t* jumpOffsetsEnd = jumpOffsets + brTable->tableSize();

        while (jumpOffsets < jumpOffsetsEnd) {
            f(position + *jumpOffsets);
            jumpOffsets++;
        }
        break;
    }
    default:
        break;
    }
}

inline bool isConditionalJump(ByteCode::Opcode opcode)
{
    switch (opcode) {
    case ByteCode::JumpIfTrueOpcode:
    case ByteCode::JumpIfFalseOpcode:
    case ByteCode::JumpIfNullOpcode:
    case ByteCode::JumpIfNonNullOpcode:
    case ByteCode::JumpIfCastGenericOpcode:
    case ByteCode::JumpIfCastDefinedOpcode:
        return true;
    default:
        return false;
    }
}

inline bool isBasicBlockTerminator(ByteCode::Opcode opcode)
{
    switch (opcode) {
    case ByteCode::JumpOpcode:
    case ByteCode::BrTableOpcode:
    case ByteCode::EndOpcode:
    case ByteCode::UnreachableOpcode:
    case ByteCode::ThrowOpcode:
    case ByteCode::ThrowRefOpcode:
    case ByteCode::ReturnCallOpcode:
    case ByteCode::ReturnCallIndirectOpcode:
    case ByteCode::ReturnCallIndirectM64Opcode:
    case ByteCode::ReturnCallRefOpcode:
        return true;
    default:
        return isConditionalJump(opcode);
    }
}

// Calls f for each block start. Positions may repeat and are not ordered.
template <typename F>
void forEachBasicBlockStart(const uint8_t* code, size_t size, const Vector<ModuleFunction::CatchInfo, std::allocator<ModuleFunction::CatchInfo>>& catchInfo, F f)
{
    for (const auto& item : catchInfo) {
        f(item.m_tryStart);
        f(item.m_catchStartPosition);
    }

    size_t position = 0;

    while (position < size) {
        const ByteCode* byteCode = reinterpret_cast<const ByteCode*>(code + position);
        ByteCode::Opcode opcode = byteCode->opcode();
        size_t next = position + byteCode->getSize();

        forEachJumpTarget(byteCode, position, f);

        if (next < size && isBasicBlockTerminator(opcode)
            && !(isConditionalJump(opcode) && reinterpret_cast<const ByteCode*>(code + next)->opcode() == ByteCode::JumpOpcode)) {
            f(next);
        }

        position = next;
    }
}

} // namespace Walrus

#endif // __WalrusByteCode__
