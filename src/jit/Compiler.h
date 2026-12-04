/*
 * Copyright (c) 2023-present Samsung Electronics Co., Ltd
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

#ifndef __WalrusJITCompiler__
#define __WalrusJITCompiler__

#if defined(WALRUS_ENABLE_JIT)

#include "interpreter/ByteCode.h"
#include "jit/SljitLir.h"
#include "runtime/Module.h"

// Backend compiler structures.
struct sljit_compiler;
struct sljit_jump;
struct sljit_label;

namespace Walrus {

#define STACK_OFFSET(v) ((v) >> 2)

class JITFunction;
class Instruction;
class ExtendedInstruction;
class BrTableInstruction;
class Label;
class JITModule;
class DataSegment;
class ElementSegment;
struct CompileContext;
struct ExecutionContext;

// Defined in ObjectType.h.
class FunctionType;

class InstructionListItem {
    friend class JITCompiler;

public:
    enum Group : uint8_t {
        // Not in a group.
        CodeLabel,
        // Generic instruction, also start of the instructions.
        Any,
        // I32Const, I64Const, F32Const, F64Const, V128Const.
        Immediate,
        // Binary operation (e.g. I32Add, I64Sub).
        Binary,
        // Binary float operation
        BinaryFloat,
        // Unary operation (e.g. I32Ctz, U64Clz).
        Unary,
        // Unary float operation
        UnaryFloat,
        // Compare operation. (e.g. I32Eqz, I64LtU)
        Compare,
        // Compare operation. (e.g. F32Eq, F64Lt)
        CompareFloat,
        // Covert operation. (e.g. I64ExtendI32S, I32WrapI64)
        Convert,
        // Covert to/from float operation. (e.g. I32TruncSatF32U, F64ConvertI32S)
        ConvertFloat,
        // Load operation. (e.g. Load32, I64Load16S)
        Load,
        // Store operation. (e.g. Store64, F32Store)
        Store,
        // Table operation. (e.g. TableInit, TableGet)
        Table,
        // Memory management operation. (e.g. MemorySize, MemoryInit)
        Memory,
        // Move operation. (e.g. Move32, Move64)
        Move,
        // Extract lane SIMD opcodes (e.g. I8X16ExtractLaneS, F64X2ExtractLane)
        ExtractLaneSIMD,
        // Replace lane SIMD opcodes (e.g. I8X16ReplaceLane, F64X2ReplaceLane)
        ReplaceLaneSIMD,
        // Splat to all lanes operation (e.g. I8X16Splat, F32X4Splat)
        SplatSIMD,
        // Binary SIMD opcodes (e.g. F64X2Min)
        BinarySIMD,
        // Unary SIMD opcodes (e.g. F64X2Abs)
        UnarySIMD,
        // Unary Conditional SIMD opcodes (e.g. I8x16AllTrue)
        UnaryCondSIMD,
        // Load lane SIMD opcodes (e.g. V128Load16Lane)
        LoadLaneSIMD,
        // Bitmask SIMD opcodes (e.g. I16X8Bitmask)
        BitMaskSIMD,
        // Shift SIMD opcodes (e.g. I8X16SHL)
        ShiftSIMD,
        // Ternary SIMD opcodes (e.g. V128BitSelect)
        TernarySIMD,
        // Garbage Collector unary operations
        GCUnary,
        // Garbage Collector generic type casting operations
        GCCastGeneric,
        // Garbage Collector defined type casting operations
        GCCastDefined,
        // Garbage Collector array creation (e.g. ArrayNew)
        GCArrayNew,
        // Garbage Collector array operations (e.g. ArrayFill)
        GCArrayOp,
        // Garbage Collector array init from data/elem
        GCArrayInitFromExt,
        // Garbage Collector array getter/setter operators
        GCArrayAccess,
        // Garbage Collector StructNew and StructNewDefault
        GCStructNew,
        // Garbage Collector structure getter/setter operators
        GCStructAccess,
        // Atomic memory operations (e.g. I32AtomicRmwAdd, I64AtomicRmw16OrU)
        Atomic,
        // Special types for thread synchronization operations
        AtomicFence,
        AtomicWait,
        AtomicNotify,

        // Extended types
        // Br, BrIf, InterpBrUnless.
        DirectBranch,
        // BrTable.
        BrTable,
        // Call, CallIndirect, ReturnCall, ReturnCallIndirect.
        Call,
        // JIT specific opcode for stack mainpulation
        StackOp,
    };

    InstructionListItem* next() { return m_next; }

    size_t id() const { return m_id; }
    uint16_t info() const { return m_info; }
    void setInfo(uint16_t value) { m_info = value; }
    void addInfo(uint16_t value) { m_info |= value; }
    void clearInfo(uint16_t value) { m_info &= static_cast<uint16_t>(~value); }
    Group group() const { return static_cast<Group>(m_group); }
    bool hasResult() const { return m_resultCount != 0; }

    bool isInstruction() { return group() >= Group::Any; }

    Instruction* asInstruction()
    {
        ASSERT(isInstruction());
        return reinterpret_cast<Instruction*>(this);
    }

    bool isLabel() { return group() == Group::CodeLabel; }

    Label* asLabel()
    {
        ASSERT(isLabel());
        return reinterpret_cast<Label*>(this);
    }

    void convertBinaryToCompare()
    {
        ASSERT(m_group == Binary);
        m_group = Compare;
    }

    static Label* asLabelOrNull(InstructionListItem* item)
    {
        ASSERT(item == nullptr || item->isLabel());
        return reinterpret_cast<Label*>(item);
    }

protected:
    explicit InstructionListItem(Group group)
        : m_next(nullptr)
        , m_id(0)
        , m_group(group)
        , m_resultCount(0)
        , m_info(0)
    {
    }

    uint8_t internalResultCount() { return m_resultCount; }

    void deleteObject();

    static bool isExtendedGroup(Group group)
    {
        ASSERT(static_cast<uint8_t>(group) < static_cast<uint8_t>(DirectBranch)
               || group == DirectBranch || group == BrTable || group == Call || group == StackOp);
        return static_cast<uint8_t>(group) >= static_cast<uint8_t>(DirectBranch);
    }

private:
    InstructionListItem* m_next;
    size_t m_id;
    uint8_t m_group;
    uint8_t m_resultCount;
    uint16_t m_info;
};

typedef uintptr_t VariableRef;
typedef VariableRef Operand;

// These macros provide VariableRefs related operations.
#define VARIABLE_SET(v, type) ((static_cast<VariableRef>(v) << 2) | (type))
#define VARIABLE_SET_PTR(v) (reinterpret_cast<VariableRef>(v))
#define VARIABLE_TYPE(v) ((v)&0x3)
#define VARIABLE_GET_REF(v) ((v) >> 2)
#define VARIABLE_GET_OFFSET(v) ((v) & ~(VariableRef)0x3)
#define VARIABLE_GET_IMM(v) (reinterpret_cast<InstructionListItem*>(v)->asInstruction())

class Instruction : public InstructionListItem {
    friend class JITCompiler;

public:
    enum OperandDescriptor : uint8_t {
        // Int64LowOperand is a special destination operand type for 32 bit
        // systems. It represents that a single register is enough to allocate
        // when the operand is memory (must be combined with TmpRequired).
        Int64LowOperand = 0,
        Int32Operand = 1,
        Int64Operand = 2,
        V128Operand = 4,
        // Int32Operand | Float32Operand == Float32Operand
        Float32Operand = 5,
        // Int64Operand | Float64Operand == Float64Operand
        Float64Operand = 6,
        // Helper constants for managing type info.
        FloatOperandMarker = V128Operand,
        TypeMask = 0x7,
        // A temporary register must be allocated for the source or destination
        // operand. In case of source operands, the register is not modified.
        TmpRequired = (1 << 3),
        // Flags for source operands.
        TmpNotAllowed = (1 << 4),
        // Similar to Int64LowOperand, except it applies to source operands
        LowerHalfNeeded = (1 << 5),
        // Flags for destination and temporary operands.
        // Registers assigned to these operands can take the role of source operands
        Src0Allowed = (1 << 4),
        Src1Allowed = (1 << 5),
        Src2Allowed = (1 << 6),
    };

    enum OperandType : Operand {
        // ConstPtr type must be 0, because they are ByteCode pointers.
        ConstPtr = 0,
        Register = 1,
        Offset = 2,
    };

    static const uint32_t TemporaryTypeShift = 4;
    static const uint32_t TemporaryTypeMask = 0xf;

    // Various info bits. Depends on type.
    static const uint16_t kIs32Bit = 1 << 0;
    static const uint16_t kIsCallback = 1 << 1;
    static const uint16_t kDestroysR0R1 = 1 << 2;
    static const uint16_t kHasFloatOperand = 1 << 3;
    static const uint16_t kIsShift = 1 << 4;
    static const uint16_t kIsMemory = 1 << 5;
    static const uint16_t kIsMergeCompare = 1 << 6;
    static const uint16_t kFreeUnusedEarly = 1 << 7;
    // Start of shared flags.
    // Immedaite specific flags:
    static const uint16_t kKeepInstruction = 1 << 8;
    // Memory specific flags:
    static const uint16_t kMultiMemory = 1 << 8;
    static const uint16_t kMemory64 = 1 << 9;
    // End opcode specific flags:
    static const uint16_t kEarlyReturn = 1 << 8;
    // Type cast specific flags:
    static const uint16_t kIsInvertedCast = 1 << 8;

    ByteCode::Opcode opcode() { return static_cast<ByteCode::Opcode>(m_opcode); }

    ByteCode* byteCode() { return m_byteCode; }

    // Params and results are stored in the same operands
    // array, where params come first followed by results.
    Operand* operands() { return reinterpret_cast<Operand*>(this + 1); }
    uint32_t paramCount() { return m_paramCount; }
    Operand* getParam(size_t i) { return operands() + i; }
    Operand* params() { return operands(); }
    uint32_t resultCount();
    Operand* getResult(size_t i)
    {
        ASSERT(hasResult());
        return operands() + m_paramCount + i;
    }
    Operand* results()
    {
        ASSERT(hasResult());
        return operands() + m_paramCount;
    }

    bool isExtended() const
    {
        return isExtendedGroup(group());
    }

    ExtendedInstruction* asExtended()
    {
        ASSERT(isExtended());
        return reinterpret_cast<ExtendedInstruction*>(this);
    }

    BrTableInstruction* asBrTable()
    {
        ASSERT(opcode() == ByteCode::BrTableOpcode);
        return reinterpret_cast<BrTableInstruction*>(this);
    }

    void setRequiredRegsDescriptor(uint32_t requiredRegsDescriptor)
    {
        ASSERT(requiredRegsDescriptor <= static_cast<uint16_t>(~0));
        m_requiredRegsDescriptor = static_cast<uint16_t>(requiredRegsDescriptor);
    }

    uint8_t requiredReg(size_t n)
    {
        ASSERT(n < sizeof(u.m_requiredRegs));
        return u.m_requiredRegs[n];
    }

    void setRequiredReg(size_t n, uint8_t value)
    {
        ASSERT(n < sizeof(u.m_requiredRegs));
        u.m_requiredRegs[n] = value;
    }

    inline const uint8_t* getOperandDescriptor()
    {
        return m_operandDescriptors + m_requiredRegsDescriptor;
    }

    static inline const uint8_t* getOperandDescriptorByOffset(uint32_t offset)
    {
        return m_operandDescriptors + offset;
    }

    static uint32_t valueTypeToOperandType(Value::Type type);

protected:
    explicit Instruction(ByteCode* byteCode, Group group, ByteCode::Opcode opcode, uint32_t paramCount)
        : InstructionListItem(group)
        , m_byteCode(byteCode)
        , m_opcode(static_cast<uint16_t>(opcode))
        , m_requiredRegsDescriptor(0)
        , m_paramCount(paramCount)
    {
        ASSERT(opcode <= static_cast<uint16_t>(~0));
        u.m_requiredRegsReset = 0;
    }

    static Instruction* create(ByteCode* byteCode, Group group, ByteCode::Opcode opcode, uint32_t paramCount, size_t slots);

private:
    static const uint8_t m_operandDescriptors[];

    ByteCode* m_byteCode;
    uint16_t m_opcode;
    uint16_t m_requiredRegsDescriptor;
    uint32_t m_paramCount;
    union {
        uint32_t m_requiredRegsReset;
        uint8_t m_requiredRegs[4];
    } u;
};

union InstructionValue {
    // For direct branches.
    Label* targetLabel;
    // For calls.
    uint32_t resultCount;
    // For StackOp group.
    VariableRef offset;
    // For BrTable instruction.
    size_t targetLabelCount;
};

class ExtendedInstruction : public Instruction {
    friend class JITCompiler;

public:
    InstructionValue& value()
    {
        ASSERT(isExtended());
        return reinterpret_cast<InstructionValue*>(this)[-1];
    }

protected:
    static ExtendedInstruction* create(ByteCode* byteCode, Group group, ByteCode::Opcode opcode, uint32_t paramCount, size_t slots)
    {
        ASSERT(isExtendedGroup(group));
        return Instruction::create(byteCode, group, opcode, paramCount, slots)->asExtended();
    }
};

class BrTableInstruction : public ExtendedInstruction {
    friend class JITCompiler;

public:
    Label** targetLabels() { return reinterpret_cast<Label**>(operands() + TargetLabelsIndex); }
    size_t targetLabelCount() { return value().targetLabelCount; }

protected:
    static BrTableInstruction* create(ByteCode* byteCode, size_t targetLabelCount)
    {
        BrTableInstruction* brTable = reinterpret_cast<BrTableInstruction*>(Instruction::create(byteCode, Instruction::BrTable, ByteCode::BrTableOpcode, 1, TargetLabelsIndex + targetLabelCount));
        brTable->value().targetLabelCount = targetLabelCount;
        return brTable;
    }

private:
    static const uint32_t TargetLabelsIndex = 1;

    Label** m_targetLabels;
};

struct LabelJumpList;
struct LabelData;

class Label : public InstructionListItem {
    friend class JITCompiler;

public:
    // Various info bits.
    static const uint16_t kHasJumpList = 1 << 0;
    static const uint16_t kHasLabelData = 1 << 1;
    static const uint16_t kHasTryInfo = 1 << 2;
    static const uint16_t kHasCatchInfo = 1 << 3;
    static const uint16_t kIsSingleJump = 1 << 4;
    static const uint16_t kIsConditional = 1 << 5;
    // Temporary, can be reused after buildBasicBlocks().
    static const uint16_t kIsMarkedLabel = 1 << 6;
    static const uint16_t kIsCompiled = 1 << 6;

    static const size_t kNoTryBlock = ~static_cast<size_t>(0);

    union Ptr {
        Ptr(Instruction* value)
        {
            instr = value;
        }

        Ptr(sljit_jump* value)
        {
            jump = value;
        }

        Instruction* instr;
        sljit_jump* jump;
    };

    explicit Label()
        : InstructionListItem(CodeLabel)
        , m_lastInstr(nullptr)
        , m_tryBlock(kNoTryBlock)
        , m_handlerOfTryBlock(kNoTryBlock)
    {
    }

    const std::vector<Ptr>& branches() { return m_branches; }
    size_t tryBlock() { return m_tryBlock; }
    size_t handlerOfTryBlock() { return m_handlerOfTryBlock; }
    Instruction* lastInstruction() { return m_lastInstr; }

    sljit_label* label()
    {
        if (info() & Label::kIsSingleJump) {
            return finalTarget()->label();
        }

        ASSERT(info() & Label::kHasLabelData);
        return m_label;
    }

    void setLastInstruction(Instruction* instr)
    {
        ASSERT(m_lastInstr == nullptr && instr != nullptr);
        m_lastInstr = instr;
    }

    Instruction* getBlockEnd()
    {
        return (info() & kIsConditional) ? m_lastInstr->next()->asInstruction() : m_lastInstr;
    }

    Label* finalTarget();
    void append(Instruction* instr);
    void removeBranch(Instruction* instr);
    // Should be called before removing the other instruction.
    void merge(Label* other);

    void jumpFrom(sljit_jump* jump);
    void emit(sljit_compiler* compiler);

private:
    std::vector<Ptr> m_branches;
    // Last instruction of the block. When kIsConditional is
    // set, it is the instruction before the last instruction.
    Instruction* m_lastInstr;

    size_t m_tryBlock;
    size_t m_handlerOfTryBlock;

    // Contexts used by different compiling stages.
    union {
        size_t m_dependencyStart;
        sljit_label* m_label;
    };
};

struct TryBlock {
    struct CatchBlock {
        CatchBlock(Label* handler, size_t stackSizeToBe, uint32_t tagIndex, bool pushExnRef)
            : stackSizeToBe(stackSizeToBe)
            , tagIndex(tagIndex)
            , pushExnRef(pushExnRef)
        {
            u.handler = handler;
        }

        union {
            Label* handler;
            sljit_label* handlerLabel;
        } u;
        size_t stackSizeToBe;
        uint32_t tagIndex;
        bool pushExnRef;
    };

    TryBlock(Label* start, size_t size)
        : start(start)
        , parent(0)
        , findHandlerLabel(nullptr)
        , returnToLabel(nullptr)
    {
        catchBlocks.reserve(size);
    }

    Label* start;
    size_t parent;
    sljit_label* findHandlerLabel;
    sljit_label* returnToLabel;
    std::vector<CatchBlock> catchBlocks;
    std::vector<sljit_jump*> throwJumps;
#if defined(WALRUS_PROFILER)
    std::vector<Instruction*> throwInstrs;
#endif
};

class JITCompiler;
class SlowCase;

struct TrapBlock {
    TrapBlock(sljit_label* endLabel, size_t tryBlockId)
        : endLabel(endLabel)
    {
        u.tryBlockId = tryBlockId;
    }

    TrapBlock(sljit_label* endLabel, sljit_label* handlerLabel)
        : endLabel(endLabel)
    {
        u.handlerLabel = handlerLabel;
    }

    sljit_label* endLabel;

    union {
        sljit_label* handlerLabel;
        size_t tryBlockId;
    } u;
};

struct TrapJump {
#if defined(WALRUS_PROFILER)
    TrapJump(uint32_t jumpType, sljit_jump* jump, Instruction* instr)
        : jumpType(jumpType)
        , jump(jump)
        , instr(instr)
    {
    }
#else
    TrapJump(uint32_t jumpType, sljit_jump* jump)
        : jumpType(jumpType)
        , jump(jump)
    {
    }
#endif

    bool operator<(const TrapJump& other) const
    {
        return jumpType < other.jumpType;
    }

    uint32_t jumpType;
    sljit_jump* jump;
#if defined(WALRUS_PROFILER)
    Instruction* instr;
#endif
};

struct MemoryInitArguments {
    Memory* memory;
    DataSegment* data;
};

struct MemoryCopyArguments {
    Memory* srcMemory;
    Memory* dstMemory;
};

struct TableInitArguments {
    Table* table;
    ElementSegment* source;
};

struct TableCopyArguments {
    Table* srcTable;
    Table* dstTable;
};

struct GCArrayInitFromExtArguments {
    void* ptr;
    uint32_t size;
    uint8_t log2Size;
};

struct GCArrayFillArguments {
    void* value;
    uint8_t log2Size;
};

struct GCArrayCopyArguments {
    uint32_t srcOffset;
    uint32_t size;
    uint8_t log2Size;
};

#if defined(WALRUS_PROFILER)
struct ProfileCallLabel {
    const void* site;
    sljit_label* label;
};
#endif

struct CompileContext {
    CompileContext(Module* module, JITCompiler* compiler);

    static CompileContext* get(sljit_compiler* compiler);

#if defined(WALRUS_PROFILER)
    void add(SlowCase* slowCase)
    {
        slowCases.push_back(slowCase);
        profileSlowCaseInstrs.push_back(profileInstr);
    }
    void appendTrapJump(uint32_t jumpType, sljit_jump* jump) { trapJumps.push_back(TrapJump(jumpType, jump, profileInstr)); }
#else
    void add(SlowCase* slowCase) { slowCases.push_back(slowCase); }
    void appendTrapJump(uint32_t jumpType, sljit_jump* jump) { trapJumps.push_back(TrapJump(jumpType, jump)); }
#endif
    void appendThrowJump(sljit_jump* jump);
    void emitSlowCases(sljit_compiler* compiler);

    JITCompiler* compiler;
    // Label at the top of the current function body (right after the prolog).
    // Self tail calls jump here to reuse the frame instead of recursing.
    sljit_label* tailCallLabel;
    sljit_label* earlyReturnLabel;
    uintptr_t branchTableOffset;
#if (defined SLJIT_CONFIG_X86 && SLJIT_CONFIG_X86)
    uintptr_t shuffleOffset;
#endif /* SLJIT_CONFIG_X86 */
    size_t targetBuffersStart;
    size_t globalsStart;
    size_t tableStart;
    size_t functionsStart;
    size_t dataSegmentsStart;
    size_t elementSegmentsStart;
    sljit_sw stackTmpStart;
    size_t currentTryBlock;
    size_t trapBlocksStart;
    Module* module;
    std::vector<TrapBlock> trapBlocks;
    std::vector<SlowCase*> slowCases;
    std::vector<sljit_jump*> earlyReturns;
    std::vector<TrapJump> trapJumps;
#if defined(WALRUS_PROFILER)
    Instruction* profileInstr;
    bool profileCode;
    std::vector<Instruction*> profileSlowCaseInstrs;
    std::vector<sljit_jump*> profileSnapshotCalls;
    std::vector<ProfileCallLabel> profileCallLabels;
#endif
};

struct VariableList {
    // Used by DependencyGenContext
    static const uint32_t kIsCallback = 1 << 4;
    static const uint32_t kDestroysR0R1 = 1 << 5;
    static const uint32_t kIsMerged = 1 << 6;
    static const uint32_t kIsImmediate = 1 << 7;

    static const uint32_t kConstraints = kIsCallback | kDestroysR0R1;
    static const size_t kRangeMax = ~(VariableRef)0;
    static const uint8_t kUnusedReg = 0xff;

    struct Variable {
        Variable(VariableRef value, uint32_t typeInfo, size_t id)
            : value(value)
            , info(typeInfo)
            , reg1(kUnusedReg)
            , reg2(kUnusedReg)
            , rangeEnd(id)
        {
            u.rangeStart = id;
        }

        Variable(VariableRef value, uint32_t typeInfo, Instruction* instr)
            : value(value)
            , info(typeInfo)
            , reg1(kUnusedReg)
            , reg2(kUnusedReg)
            , rangeEnd(instr->id())
        {
            if (instr->group() == Instruction::Immediate) {
                info |= kIsImmediate;
                u.immediate = instr;
            } else {
                u.rangeStart = rangeEnd;
            }
        }

        VariableRef value;
        uint16_t info;
        uint8_t reg1;
        uint8_t reg2;
        union {
            size_t rangeStart;
            size_t parent;
            Instruction* immediate;
        } u;
        size_t rangeEnd;
    };

    struct CatchUpdate {
        CatchUpdate(Label* handler, size_t variableListStart, size_t variableListSize)
            : handler(handler)
            , variableListStart(variableListStart)
            , variableListSize(variableListSize)
        {
        }

        Label* handler;
        size_t variableListStart;
        size_t variableListSize;
    };

    VariableList(size_t variableCount, size_t paramCount)
        : paramCount(paramCount)
    {
        variables.reserve(variableCount);
    }

    VariableRef getMergeHeadSlowCase(VariableRef ref);

    VariableRef getMergeHead(VariableRef ref)
    {
        if (!(variables[ref].info & kIsMerged)) {
            return ref;
        }

        return getMergeHeadSlowCase(ref);
    }

    void pushCatchUpdate(Label* handler, size_t variableListSize)
    {
        catchUpdates.push_back(CatchUpdate(handler, variables.size(), variableListSize));
    }

    const uint8_t* getOperandDescriptor(Instruction* instr);

    size_t paramCount;
    std::vector<Variable> variables;
    std::vector<CatchUpdate> catchUpdates;
};

class JITCompiler {
public:
#ifdef WALRUS_JITPERF
    struct DebugEntry {
        DebugEntry()
            : line(0)
        {
            u.label = nullptr;
        }

        DebugEntry(sljit_label* label, uint32_t line)
            : line(line)
        {
            u.label = label;
        }

        union {
            sljit_label* label;
            uintptr_t address;
        } u;
        uint32_t line;
    };
#endif

    struct BranchTableLabels {
        BranchTableLabels(JITCompiler* compiler, size_t labelCount)
            : jump(nullptr)
        {
            labels.reserve(labelCount);

            this->header.next = reinterpret_cast<sljit_read_only_buffer*>(compiler->m_brTableLabels);
            compiler->m_brTableLabels = this;

            if (compiler->m_lastBrTableLabels == nullptr) {
                compiler->m_lastBrTableLabels = this;
            }
        }

        union Item {
            Item(Label* value)
            {
                label = value;
            }

            Label* label;
            sljit_label* jitLabel;
        };

        sljit_read_only_buffer header;
        sljit_jump* jump;
        std::vector<Item> labels;
    };

    static const uint32_t kHasCondMov = 1 << 0;
    static const uint32_t kHasShortAtomic = 1 << 1;

    static const uint32_t kMaxInlinedBranchTable = 1024;

    JITCompiler(Module* module, uint32_t JITFlags);

    ~JITCompiler()
    {
        clear();
        m_functionList.clear();

        if (m_brTableLabels != nullptr) {
            sljit_read_only_buffer* current = &m_brTableLabels->header;
            while (current != nullptr) {
                sljit_read_only_buffer* next = current->next;
                delete reinterpret_cast<BranchTableLabels*>(current);
                current = next;
            };
        }
    }

    Module* module() { return m_module; }
    ModuleFunction* moduleFunction() { return m_moduleFunction; }
    CompileContext& context() { return m_context; }
    uint32_t JITFlags() { return m_JITFlags; }
    uint32_t options() { return m_options; }
    InstructionListItem* first() { return m_first; }
    InstructionListItem* last() { return m_last; }

    void clear();

    Instruction* append(ByteCode* byteCode, Instruction::Group group, ByteCode::Opcode opcode, uint32_t paramCount, uint32_t resultCount);
    ExtendedInstruction* appendExtended(ByteCode* byteCode, Instruction::Group group, ByteCode::Opcode opcode, uint32_t paramCount, uint32_t resultCount);
    Instruction* appendBranch(ByteCode* byteCode, ByteCode::Opcode opcode, Label* label, uint32_t offset);
    BrTableInstruction* appendBrTable(ByteCode* byteCode, uint32_t numTargets, uint32_t offset);
    static void insertJumpAtBlockEnd(InstructionListItem* prev);
    InstructionListItem* insertStackOp(InstructionListItem* prev, VariableList::Variable& variable, VariableRef ref);
    void insertStackLoadList(InstructionListItem* prev, size_t variableListStart, size_t variableListSize);

    void appendLabel(Label* label)
    {
        append(label);
    }

    void increaseBranchTableSize(size_t value)
    {
        m_branchTableSize += value;
    }

    void increaseStackTmpSize(uint8_t value)
    {
        if (m_stackTmpSize < value) {
            m_stackTmpSize = value;
        }
    }

    void setModuleFunction(ModuleFunction* moduleFunction)
    {
        m_moduleFunction = moduleFunction;
    }

    void buildBasicBlocks();
    void buildVariables(uint32_t requiredStackSize);
    void allocateRegistersSimple();
    void allocateRegisters();
    void freeVariables();

    void compileFunction(JITFunction* jitFunc, bool isExternal);
    void generateCode();

    std::vector<TryBlock>& tryBlocks() { return m_tryBlocks; }
    void initTryBlockStart() { m_tryBlockStart = m_tryBlocks.size(); }
    size_t tryBlockOffset() { return m_tryBlockOffset; }
    bool createsJITModule();

#if !defined(NDEBUG)
    static const char** byteCodeNames()
    {
        return m_byteCodeNames;
    }
    void dump();
#endif /* !NDEBUG */

private:
    struct FunctionList {
        FunctionList(JITFunction* jitFunc, bool isExported, size_t branchTableSize)
            : jitFunc(jitFunc)
            , exportEntryLabel(nullptr)
            , isExported(isExported)
            , branchTableSize(branchTableSize)
        {
        }

        JITFunction* jitFunc;
        sljit_label* exportEntryLabel;
        bool isExported;
        size_t branchTableSize;
#if defined(WALRUS_PROFILER)
        std::vector<ProfileCallLabel> callLabels;
#endif
    };

    void append(InstructionListItem* item);

    // Backend operations.
    static bool isHintedAsTaken(Instruction* branch);
    static void invertBranch(Instruction* branch, Instruction* jump);
    Label* getNextBlock(Instruction* lastInstr, Label** defaultBlock);
    void emitBasicBlock(Instruction* from, Label* nextBlock);
    void emitProlog();
    void emitEpilog();

#if !defined(NDEBUG)
    static const char* m_byteCodeNames[];
#endif /* !NDEBUG */

    InstructionListItem* m_first;
    InstructionListItem* m_last;
    std::vector<Label*> m_preferredBlocks;

    sljit_compiler* m_compiler;
    CompileContext m_context;
    Module* m_module;
    ModuleFunction* m_moduleFunction;
    VariableList* m_variableList;
    BranchTableLabels* m_brTableLabels;
    BranchTableLabels* m_lastBrTableLabels;
    size_t m_branchTableSize;
    // Start inside the m_tryBlocks vector.
    size_t m_tryBlockStart;
    // Start inside the instance const data.
    size_t m_tryBlockOffset;
    uint32_t m_JITFlags;
    uint32_t m_options;
    uint8_t m_savedIntegerRegCount;
    uint8_t m_savedFloatRegCount;
#if (defined SLJIT_SEPARATE_VECTOR_REGISTERS && SLJIT_SEPARATE_VECTOR_REGISTERS)
    uint8_t m_savedVectorRegCount;
#endif /* SLJIT_SEPARATE_VECTOR_REGISTERS */
    uint8_t m_stackTmpSize;

    std::vector<TryBlock> m_tryBlocks;
    std::vector<FunctionList> m_functionList;
#if defined(WALRUS_JITPERF) && !defined(NDEBUG)
    std::vector<DebugEntry> m_debugEntries;
#endif /* WALRUS_JITPERF && !NDEBUG */
};

} // namespace Walrus

#endif // WALRUS_ENABLE_JIT
#endif // __WalrusJITCompiler__
