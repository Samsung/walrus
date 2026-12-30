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

/* Only included by Backend.cpp */

#if (defined SLJIT_SEPARATE_VECTOR_REGISTERS && SLJIT_SEPARATE_VECTOR_REGISTERS)
constexpr sljit_sw kProfileFloatSaveSize = sizeof(sljit_f64);
#ifdef HAS_SIMD
constexpr sljit_sw kProfileVectorSaveCount = SLJIT_NUMBER_OF_SCRATCH_VECTOR_REGISTERS;
#else /* !HAS_SIMD */
constexpr sljit_sw kProfileVectorSaveCount = 0;
#endif /* HAS_SIMD */
#else /* !SLJIT_SEPARATE_VECTOR_REGISTERS */
#ifdef HAS_SIMD
constexpr sljit_sw kProfileFloatSaveSize = 16;
#else /* !HAS_SIMD */
constexpr sljit_sw kProfileFloatSaveSize = sizeof(sljit_f64);
#endif /* HAS_SIMD */
constexpr sljit_sw kProfileVectorSaveCount = 0;
#endif /* SLJIT_SEPARATE_VECTOR_REGISTERS */

constexpr sljit_sw kProfileSaveSize = (1 + SLJIT_NUMBER_OF_SCRATCH_REGISTERS) * sizeof(sljit_sw)
    + SLJIT_NUMBER_OF_SCRATCH_FLOAT_REGISTERS * kProfileFloatSaveSize + kProfileVectorSaveCount * 16;

static void emitProfileBlock(sljit_compiler* compiler, Instruction* instr)
{
    ProfileBlock* block = reinterpret_cast<ProfileBlock*>(instr->byteCode());
    CompileContext* context = CompileContext::get(compiler);
    sljit_sw budget = reinterpret_cast<sljit_sw>(Profiler::instance().budgetAddress());

    sljit_emit_op2(compiler, SLJIT_SUB | SLJIT_SET_SIG_LESS_EQUAL, SLJIT_MEM0(), budget, SLJIT_MEM0(), budget, SLJIT_IMM, block->length());

    sljit_jump* skip = sljit_emit_jump(compiler, SLJIT_SIG_GREATER);
    sljit_emit_op1(compiler, SLJIT_MOV32, SLJIT_MEM0(), reinterpret_cast<sljit_sw>(Profiler::instance().lastSlotAddress()), SLJIT_IMM, block->slot());
    context->profileTickCalls.push_back(sljit_emit_jump(compiler, SLJIT_FAST_CALL));
    sljit_set_label(skip, sljit_emit_label(compiler));

    context->profileReadIndex = 0;
    context->profileWriteIndex = 0;
}

static void emitProfileAccess(sljit_compiler* compiler, sljit_sw targetBufferOffset, sljit_s32 addressReg, sljit_uw address, uint32_t access)
{
    if (access == 0 || !Profiler::instance().hasFeature(Profiler::MemoryFeature)) {
        return;
    }

    CompileContext* context = CompileContext::get(compiler);
    sljit_sw field = targetBufferOffset;

    if (access == Memory::WriteAccess) {
        field += offsetof(Memory::TargetBuffer, writeAccessPattern) + (context->profileWriteIndex++ % Memory::AccessPatternSize) * sizeof(size_t);
    } else {
        field += offsetof(Memory::TargetBuffer, readAccessPattern) + (context->profileReadIndex++ % Memory::AccessPatternSize) * sizeof(size_t);
    }

    if (addressReg == 0) {
        sljit_emit_op1(compiler, SLJIT_MOV, SLJIT_MEM1(kInstanceReg), field, SLJIT_IMM, static_cast<sljit_sw>(address));
    } else {
        sljit_emit_op1(compiler, SLJIT_MOV, SLJIT_MEM1(kInstanceReg), field, addressReg, 0);
    }
}

static void emitProfileScratchTransfer(sljit_compiler* compiler, sljit_sw base, bool load)
{
    sljit_sw offset = base + sizeof(sljit_sw);

    for (sljit_s32 i = 0; i < SLJIT_NUMBER_OF_SCRATCH_REGISTERS; i++) {
        if (load) {
            sljit_emit_op1(compiler, SLJIT_MOV, SLJIT_R(i), 0, SLJIT_MEM1(SLJIT_SP), offset);
        } else {
            sljit_emit_op1(compiler, SLJIT_MOV, SLJIT_MEM1(SLJIT_SP), offset, SLJIT_R(i), 0);
        }
        offset += sizeof(sljit_sw);
    }

    for (sljit_s32 i = 0; i < SLJIT_NUMBER_OF_SCRATCH_FLOAT_REGISTERS; i++) {
#if defined(HAS_SIMD) && !(defined SLJIT_SEPARATE_VECTOR_REGISTERS && SLJIT_SEPARATE_VECTOR_REGISTERS)
        sljit_emit_simd_mov(compiler, (load ? SLJIT_SIMD_LOAD : SLJIT_SIMD_STORE) | SLJIT_SIMD_REG_128, SLJIT_FR(i), SLJIT_MEM1(SLJIT_SP), offset);
#else /* !HAS_SIMD || SLJIT_SEPARATE_VECTOR_REGISTERS */
        if (load) {
            sljit_emit_fop1(compiler, SLJIT_MOV_F64, SLJIT_FR(i), 0, SLJIT_MEM1(SLJIT_SP), offset);
        } else {
            sljit_emit_fop1(compiler, SLJIT_MOV_F64, SLJIT_MEM1(SLJIT_SP), offset, SLJIT_FR(i), 0);
        }
#endif /* HAS_SIMD && !SLJIT_SEPARATE_VECTOR_REGISTERS */
        offset += kProfileFloatSaveSize;
    }

    for (sljit_s32 i = 0; i < kProfileVectorSaveCount; i++) {
#if defined(HAS_SIMD) && (defined SLJIT_SEPARATE_VECTOR_REGISTERS && SLJIT_SEPARATE_VECTOR_REGISTERS)
        sljit_emit_simd_mov(compiler, (load ? SLJIT_SIMD_LOAD : SLJIT_SIMD_STORE) | SLJIT_SIMD_REG_128, SLJIT_VR(i), SLJIT_MEM1(SLJIT_SP), offset);
#endif /* HAS_SIMD && SLJIT_SEPARATE_VECTOR_REGISTERS */
        offset += 16;
    }
}

static void emitProfileTickStub(sljit_compiler* compiler, sljit_sw base)
{
    std::vector<sljit_jump*>& calls = CompileContext::get(compiler)->profileTickCalls;

    if (calls.empty()) {
        return;
    }

    sljit_label* label = sljit_emit_label(compiler);
    for (auto it : calls) {
        sljit_set_label(it, label);
    }
    calls.clear();

    sljit_emit_op_dst(compiler, SLJIT_FAST_ENTER, SLJIT_MEM1(SLJIT_SP), base);
    emitProfileScratchTransfer(compiler, base, false);
    sljit_emit_op1(compiler, SLJIT_MOV, SLJIT_R0, 0, SLJIT_MEM1(SLJIT_SP), kContextOffset);
    sljit_emit_icall(compiler, SLJIT_CALL, SLJIT_ARGS1V(P), SLJIT_IMM, GET_FUNC_ADDR(sljit_sw, Profiler::tickFromJIT));
    emitProfileScratchTransfer(compiler, base, true);
    sljit_emit_op_src(compiler, SLJIT_FAST_RETURN, SLJIT_MEM1(SLJIT_SP), base);
}
