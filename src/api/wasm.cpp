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

#ifndef __WalrusAPI__
#define __WalrusAPI__

#include "Walrus.h"
#include "wasm.h"

#include "runtime/Engine.h"
#include "runtime/Store.h"
#include "runtime/Module.h"
#include "runtime/GCBase.h"
#include "runtime/Function.h"
#include "runtime/Table.h"
#include "runtime/Memory.h"
#include "runtime/Global.h"
#include "runtime/Tag.h"
#include "runtime/Instance.h"
#include "runtime/Trap.h"
#include "runtime/TypeStore.h"
#include "parser/WASMParser.h"
#include "wabt/walrus/binary-reader-walrus-shared.h"
#include <memory>
#ifdef WALRUS_API_TESTS
#include "wabt/common.h"
#include "wabt/walrus/binary-reader-walrus.h"
#endif

using namespace Walrus;

#define own

// Structures
struct wasm_importtype_t {
    wasm_importtype_t(std::string& m, std::string& n, own wasm_externtype_t* et)
        : externType(et)
    {
        wasm_byte_vec_new(&module, m.length(), m.data());
        wasm_byte_vec_new(&name, n.length(), n.data());
    }

    wasm_importtype_t(own wasm_name_t* m, own wasm_name_t* n, own wasm_externtype_t* et)
        : module(*m)
        , name(*n)
        , externType(et)
    {
    }

    virtual ~wasm_importtype_t()
    {
        wasm_name_delete(&module);
        wasm_name_delete(&name);
        wasm_externtype_delete(externType);
    }

    own wasm_name_t module;
    own wasm_name_t name;
    own wasm_externtype_t* externType;
};

struct wasm_exporttype_t {
    wasm_exporttype_t(std::string& n, own wasm_externtype_t* t)
        : type(t)
    {
        wasm_byte_vec_new(&name, n.length(), n.data());
    }

    wasm_exporttype_t(own wasm_name_t* n, own wasm_externtype_t* t)
        : name(*n)
        , type(t)
    {
    }

    virtual ~wasm_exporttype_t()
    {
        wasm_name_delete(&name);
        wasm_externtype_delete(type);
    }

    own wasm_name_t name;
    own wasm_externtype_t* type;
};

struct wasm_config_t {
};

struct wasm_engine_t {
    wasm_engine_t(Engine* e)
        : engine(e)
    {
    }

    ~wasm_engine_t()
    {
        delete engine;
    }

    Engine* get() const
    {
        ASSERT(engine);
        return engine;
    }

    Engine* engine;
};

struct wasm_store_t {
    wasm_store_t(Store* s)
        : store(s)
    {
        store->enableAPICollection();
    }

    ~wasm_store_t()
    {
        delete store;
    }

    Store* get() const
    {
        ASSERT(store);
        return store;
    }

    Store* store;
};

struct wasm_valtype_t {
    wasm_valtype_t(const wasm_valtype_t& other)
        : type(other.type)
    {
    }

    wasm_valtype_t(Value::Type t)
        : type(t)
    {
    }

    Value::Type type;
};

// Holds one TypeStore reference to a concrete composite type, as Global and
// Tag do, so a C API type copy can outlive the module that declared it.
struct RetainedCompositeType {
    explicit RetainedCompositeType(const CompositeType* t = nullptr)
        : type(t)
    {
        if (type) {
            TypeStore::AddRef(type);
        }
    }

    RetainedCompositeType(const RetainedCompositeType& other)
        : RetainedCompositeType(other.type)
    {
    }

    RetainedCompositeType& operator=(const RetainedCompositeType& other)
    {
        RetainedCompositeType copy(other);
        std::swap(type, copy.type);
        return *this;
    }

    ~RetainedCompositeType()
    {
        if (type) {
            TypeStore::ReleaseRef(type->subTypeList());
        }
    }

    const CompositeType* type;
};

typedef std::vector<RetainedCompositeType> RetainedCompositeTypes;

struct wasm_externtype_t {
    wasm_externtype_t(wasm_externkind_t k)
        : kind(k)
    {
    }

    virtual ~wasm_externtype_t() {}

    own wasm_externtype_t* clone() const
    {
        return new wasm_externtype_t(kind);
    }

    wasm_externkind_t kind;
};

struct wasm_functype_t : wasm_externtype_t {
    wasm_functype_t(own wasm_valtype_vec_t* param, own wasm_valtype_vec_t* result)
        : wasm_externtype_t(WASM_EXTERN_FUNC)
        , params(*param)
        , results(*result)
    {
    }

    wasm_functype_t(const FunctionType* type);

    virtual ~wasm_functype_t()
    {
        wasm_valtype_vec_delete(&params);
        wasm_valtype_vec_delete(&results);
    }

    own wasm_functype_t* clone() const
    {
        wasm_valtype_vec_t param;
        wasm_valtype_vec_t result;
        wasm_valtype_vec_copy(&param, &params);
        wasm_valtype_vec_copy(&result, &results);

        wasm_functype_t* copy = new wasm_functype_t(&param, &result);
        copy->paramRefs = paramRefs;
        copy->resultRefs = resultRefs;
        return copy;
    }

    wasm_valtype_vec_t params;
    wasm_valtype_vec_t results;
    // Concrete types of the DefinedRef/NullDefinedRef entries, in order.
    // Only reflected function types have them.
    RetainedCompositeTypes paramRefs;
    RetainedCompositeTypes resultRefs;
};

struct wasm_globaltype_t : wasm_externtype_t {
    wasm_globaltype_t(const wasm_valtype_t& type, const wasm_mutability_t& m)
        : wasm_externtype_t(WASM_EXTERN_GLOBAL)
        , valtype(type)
        , mut(m)
    {
    }

    wasm_globaltype_t(const GlobalType* type)
        : wasm_externtype_t(WASM_EXTERN_GLOBAL)
        , valtype(type->type().type())
        , mut(type->isMutable() ? WASM_VAR : WASM_CONST)
        , ref(type->type().ref())
    {
    }

    wasm_globaltype_t(const wasm_globaltype_t& other)
        : wasm_externtype_t(WASM_EXTERN_GLOBAL)
        , valtype(other.valtype)
        , mut(other.mut)
        , ref(other.ref)
    {
    }

    own wasm_globaltype_t* clone() const
    {
        return new wasm_globaltype_t(*this);
    }

    wasm_valtype_t valtype;
    wasm_mutability_t mut;
    RetainedCompositeType ref;
};

struct wasm_tabletype_t : wasm_externtype_t {
    wasm_tabletype_t(const wasm_valtype_t& type, const wasm_limits_t& limit)
        : wasm_externtype_t(WASM_EXTERN_TABLE)
        , valtype(type)
        , limits(limit)
    {
    }

    wasm_tabletype_t(const TableType* type)
        : wasm_externtype_t(WASM_EXTERN_TABLE)
        , valtype(type->type())
        , limits{ static_cast<uint32_t>(type->initialSize()), static_cast<uint32_t>(type->maximumSize()) }
    {
    }

    own wasm_tabletype_t* clone() const
    {
        return new wasm_tabletype_t(valtype, limits);
    }

    wasm_valtype_t valtype;
    wasm_limits_t limits;
};

struct wasm_memorytype_t : wasm_externtype_t {
    wasm_memorytype_t(const wasm_limits_t& limit)
        : wasm_externtype_t(WASM_EXTERN_MEMORY)
        , limits(limit)
    {
    }

    wasm_memorytype_t(const MemoryType* type)
        : wasm_externtype_t(WASM_EXTERN_MEMORY)
        , limits{ (uint32_t)type->initialSize() / (uint32_t)MEMORY_PAGE_SIZE, (uint32_t)type->maximumSize() / (uint32_t)MEMORY_PAGE_SIZE }
    {
    }

    own wasm_memorytype_t* clone() const
    {
        return new wasm_memorytype_t(limits);
    }

    wasm_limits_t limits;
};

struct wasm_tagtype_t : wasm_externtype_t {
    wasm_tagtype_t(const wasm_functype_t* type)
        : wasm_externtype_t(WASM_EXTERN_TAG)
        , functype(type->clone())
    {
    }

    wasm_tagtype_t(const TagType* type)
        : wasm_externtype_t(WASM_EXTERN_TAG)
        , functype(new wasm_functype_t(type->functionType()))
    {
    }

    wasm_tagtype_t(const FunctionType* type)
        : wasm_externtype_t(WASM_EXTERN_TAG)
        , functype(new wasm_functype_t(type))
    {
    }

    virtual ~wasm_tagtype_t()
    {
        delete functype;
    }

    own wasm_tagtype_t* clone() const
    {
        return new wasm_tagtype_t(functype);
    }

    wasm_functype_t* functype;
};

struct wasm_ref_t {
    wasm_ref_t(const Object* o)
        : obj(o)
    {
        ASSERT(!!o);
        // Ignore i31 values
        if (!(reinterpret_cast<uintptr_t>(o) & 1)) {
            storeLifetime = Store::addAPIReference(o);

#ifdef ENABLE_GC
            if (Object::isStructOrArray(o->kind())) {
                const_cast<GCBase*>(reinterpret_cast<const GCBase*>(o))->addRef();
            }
#endif
        }
    }

    wasm_ref_t(const wasm_ref_t& other)
        : wasm_ref_t(other.obj)
    {
    }

    virtual ~wasm_ref_t()
    {
        // Ignore i31 values
        if (obj && !isI31()) {
            // Store destruction already freed this object. Only the wrapper remains.
            if (storeLifetime && !*storeLifetime) {
                return;
            }
#ifdef ENABLE_GC
            if (Object::isStructOrArray(obj->kind())) {
                const_cast<GCBase*>(reinterpret_cast<const GCBase*>(obj))->releaseRef();
            }
#endif
            Store::removeAPIReference(obj);
        }
    }

    bool isI31() const
    {
        return isI31(obj);
    }

    const Object* get() const
    {
        ASSERT(obj);
        return obj;
    }

    static bool isI31(const Object* o)
    {
        return (reinterpret_cast<uintptr_t>(o) & 1) != 0;
    }

    const Object* obj;
    std::shared_ptr<bool> storeLifetime;
};

// Foreign values have identity and Store ownership, but no host payload.
DEFINE_GLOBAL_TYPE_INFO(foreignTypeInfo, ForeignKind);
class Foreign : public Extern {
public:
    Foreign(Store* store)
        : Extern(GET_GLOBAL_TYPE_INFO(foreignTypeInfo))
    {
        store->appendExtern(this);
    }
};

struct wasm_foreign_t : wasm_ref_t {
    wasm_foreign_t(const Object* object)
        : wasm_ref_t(object)
    {
        ASSERT(object->kind() == Object::ForeignKind);
    }
};

struct wasm_extern_t : wasm_ref_t {
    wasm_extern_t(const Extern* ext, own const wasm_externtype_t* type)
        : wasm_ref_t(ext)
        , objectType(type)
    {
    }

    virtual ~wasm_extern_t()
    {
        wasm_externtype_delete(const_cast<wasm_externtype_t*>(objectType));
    }

    Extern* get() const
    {
        ASSERT(obj);
        return const_cast<Extern*>(static_cast<const Extern*>(obj));
    }

    own const wasm_externtype_t* objectType;
};

struct wasm_module_t : wasm_ref_t {
    wasm_module_t(own const Module* module)
        : wasm_ref_t(module)
    {
    }

    Module* get() const
    {
        ASSERT(obj && obj->isModule());
        return const_cast<Module*>(static_cast<const Module*>(obj));
    }
};

struct wasm_func_t : wasm_extern_t {
    wasm_func_t(const wasm_func_t& other)
        : wasm_extern_t(other.get(), other.type()->clone())
    {
    }

    wasm_func_t(Function* func, own const wasm_functype_t* ft)
        : wasm_extern_t(func, ft)
    {
    }

    Function* get() const
    {
        ASSERT(obj && obj->isFunction());
        return const_cast<Function*>(static_cast<const Function*>(obj));
    }

    const wasm_functype_t* type() const
    {
        return static_cast<const wasm_functype_t*>(objectType);
    }
};

struct wasm_global_t : wasm_extern_t {
    wasm_global_t(const wasm_global_t& other)
        : wasm_extern_t(other.get(), other.type()->clone())
    {
    }

    wasm_global_t(Global* glob, own const wasm_globaltype_t* gt)
        : wasm_extern_t(glob, gt)
    {
    }

    Global* get() const
    {
        ASSERT(obj && obj->isGlobal());
        return const_cast<Global*>(static_cast<const Global*>(obj));
    }

    const wasm_globaltype_t* type() const
    {
        return static_cast<const wasm_globaltype_t*>(objectType);
    }
};

struct wasm_table_t : wasm_extern_t {
    wasm_table_t(const wasm_table_t& other)
        : wasm_extern_t(other.get(), other.type()->clone())
    {
    }

    wasm_table_t(Table* table, own const wasm_tabletype_t* tt)
        : wasm_extern_t(table, tt)
    {
    }

    Table* get() const
    {
        ASSERT(obj && obj->isTable());
        return const_cast<Table*>(static_cast<const Table*>(obj));
    }

    const wasm_tabletype_t* type() const
    {
        return static_cast<const wasm_tabletype_t*>(objectType);
    }
};

struct wasm_memory_t : wasm_extern_t {
    wasm_memory_t(const wasm_memory_t& other)
        : wasm_extern_t(other.get(), other.type()->clone())
    {
    }

    wasm_memory_t(Memory* mem, own const wasm_memorytype_t* mt)
        : wasm_extern_t(mem, mt)
    {
    }

    Memory* get() const
    {
        ASSERT(obj && obj->isMemory());
        return const_cast<Memory*>(static_cast<const Memory*>(obj));
    }

    const wasm_memorytype_t* type() const
    {
        return static_cast<const wasm_memorytype_t*>(objectType);
    }
};

struct wasm_tag_t : wasm_extern_t {
    wasm_tag_t(const wasm_tag_t& other)
        : wasm_extern_t(other.get(), other.type()->clone())
    {
    }

    wasm_tag_t(Tag* tag, own const wasm_tagtype_t* tt)
        : wasm_extern_t(tag, tt)
    {
    }

    Tag* get() const
    {
        ASSERT(obj && obj->isTag());
        return const_cast<Tag*>(static_cast<const Tag*>(obj));
    }

    const wasm_tagtype_t* type() const
    {
        return static_cast<const wasm_tagtype_t*>(objectType);
    }
};

struct wasm_instance_t : wasm_ref_t {
    wasm_instance_t(own const Instance* ins)
        : wasm_ref_t(ins)
    {
    }

    const Instance* get() const
    {
        ASSERT(obj && obj->isInstance());
        return static_cast<const Instance*>(obj);
    }
};

struct wasm_trap_t : wasm_ref_t {
    wasm_trap_t(own const Trap* t, const wasm_message_t* msg)
        : wasm_ref_t(t)
        , trap(t)
    {
        wasm_byte_vec_copy(&message, msg);
    }

    wasm_trap_t(own const Trap* t, const std::string& msg)
        : wasm_ref_t(t)
        , trap(t)
    {
        // wasm_message_t is null terminated (wasm.h); callers print it as a C string.
        wasm_byte_vec_new(&message, msg.length() + 1, msg.c_str());
    }

    wasm_trap_t(const wasm_trap_t& other)
        : wasm_ref_t(other)
        , trap(other.trap)
    {
        wasm_byte_vec_copy(&message, &other.message);
    }

    virtual ~wasm_trap_t()
    {
        wasm_byte_vec_delete(&message);
        // Trap is not Store-owned and may die before the base destructor.
        obj = nullptr;
    }

    const Trap* get() const
    {
        ASSERT(obj && obj->isTrap());
        return static_cast<const Trap*>(obj);
    }

    std::shared_ptr<const Trap> trap;
    wasm_message_t message;
};

static bool CheckWalrusRefType(const Type& type, const wasm_ref_t* ref)
{
    if (ref == nullptr) {
        return Value::isNullableRefType(type);
    }

    if (!ref->isI31()) {
        const Object* obj = ref->obj;

        if (type == Value::DefinedRef || type == Value::NullDefinedRef) {
            const CompositeType* expected = type.ref();
            const CompositeType* actual = obj->objectTypeInfo();
            return expected != nullptr && actual != nullptr && expected->isSubTypeOf(actual);
        }

        Object::Kind kind = obj->kind();

        if (kind == Object::FunctionKind) {
            return type == Value::NullFuncRef || type == Value::FuncRef;
        }

        if (kind == Object::ExceptionKind) {
            return type == Value::NullExnRef || type == Value::ExnRef;
        }
    }

    if (type == Value::ExternRef || type == Value::NullExternRef
        || type == Value::AnyRef || type == Value::NullAnyRef
        || type == Value::EqRef || type == Value::NullEqRef) {
        return true;
    }

    if (ref->isI31()) {
        return type == Value::I31Ref || type == Value::NullI31Ref;
    }

    switch (ref->obj->kind()) {
    case Object::StructKind:
        return type == Value::StructRef || type == Value::NullStructRef;
    case Object::ArrayKind:
        return type == Value::ArrayRef || type == Value::NullArrayRef;
    default:
        return false;
    }
}

static bool CheckWalrusType(const Type& type, const wasm_val_t* val)
{
    switch (val->kind) {
    case WASM_I32:
        return type == Value::I32;
    case WASM_I64:
        return type == Value::I64;
    case WASM_F32:
        return type == Value::F32;
    case WASM_F64:
        return type == Value::F64;
    case WASM_V128:
        return type == Value::V128;
    case WASM_FUNCREF:
        if (val->of.ref != nullptr && (val->of.ref->isI31() || val->of.ref->obj->kind() != Object::FunctionKind)) {
            return false;
        }
        return CheckWalrusRefType(type, val->of.ref);
    case WASM_ANYREF:
        if (val->of.ref != nullptr && !val->of.ref->isI31()
            && (val->of.ref->obj->kind() == Object::FunctionKind || val->of.ref->obj->kind() == Object::ExceptionKind)) {
            return false;
        }
        return CheckWalrusRefType(type, val->of.ref);
    case WASM_EXNREF:
        if (val->of.ref != nullptr && (val->of.ref->isI31() || val->of.ref->obj->kind() != Object::ExceptionKind)) {
            return false;
        }
        return CheckWalrusRefType(type, val->of.ref);
    default:
        RELEASE_ASSERT_NOT_REACHED();
        return false;
    }
}

static Type GetNextWalrusType(const TypeVector& types, Value::Type type, size_t& refIndex)
{
    if (type != Value::DefinedRef && type != Value::NullDefinedRef) {
        return Type(type);
    }

    if (refIndex >= types.refs().size() || types.refs()[refIndex] == nullptr) {
        return Type(Value::Void);
    }

    return Type(type, types.refs()[refIndex++]);
}

// Common Internal Methods
static wasm_valkind_t FromWalrusValueType(const Value::Type& type)
{
    switch (type) {
    case Value::Type::I32:
        return WASM_I32;
    case Value::Type::I64:
        return WASM_I64;
    case Value::Type::F32:
        return WASM_F32;
    case Value::Type::F64:
        return WASM_F64;
    case Value::Type::V128:
        return WASM_V128;
    case Value::Type::FuncRef:
    case Value::Type::NullFuncRef:
    case Value::Type::NoFuncRef:
    case Value::Type::NullNoFuncRef:
        return WASM_FUNCREF;
    case Value::Type::ExnRef:
    case Value::Type::NullExnRef:
    case Value::Type::NoExnRef:
    case Value::Type::NullNoExnRef:
        return WASM_EXNREF;
    default:
        // In Walrus, every reference is compatible with
        // nullexternref except func and exception references.
        ASSERT(Value::isRefType(type));
        return WASM_ANYREF;
    }
}

static Value::Type ToWalrusValueType(const wasm_valkind_t& kind)
{
    switch (kind) {
    case WASM_I32:
        return Value::Type::I32;
    case WASM_I64:
        return Value::Type::I64;
    case WASM_F32:
        return Value::Type::F32;
    case WASM_F64:
        return Value::Type::F64;
    case WASM_V128:
        return Value::Type::V128;
    case WASM_FUNCREF:
        return Value::Type::NullFuncRef;
    case WASM_EXNREF:
        return Value::Type::NullExnRef;
    case WASM_ANYREF:
        return Value::Type::NullExternRef;
    default:
        RELEASE_ASSERT_NOT_REACHED();
        return Value::Type::Void;
    }
}

static void FromWalrusValueTypes(const TypeVector& types, wasm_valtype_vec_t* out, RetainedCompositeTypes& refs)
{
    wasm_valtype_vec_new_uninitialized(out, types.size());
    size_t refIndex = 0;
    for (size_t i = 0; i < types.size(); i++) {
        Value::Type type = types.types()[i];
        if (type == Value::DefinedRef || type == Value::NullDefinedRef) {
            refs.emplace_back(refIndex < types.refs().size() ? types.refs()[refIndex++] : nullptr);
        }
        out->data[i] = new wasm_valtype_t(type);
    }
}

// wasm_ref_as_func() is a plain cast, so function references must carry
// the function type stored in wasm_func_t.
static own wasm_ref_t* NewWasmRef(const Object* obj)
{
    if (wasm_ref_t::isI31(obj)) {
        return new wasm_ref_t(obj);
    }
    if (obj->isFunction()) {
        Function* func = const_cast<Object*>(obj)->asFunction();
        return new wasm_func_t(func, new wasm_functype_t(func->functionType()));
    }
    if (obj->kind() == Object::ForeignKind) {
        return new wasm_foreign_t(obj);
    }
    if (obj->isTag()) {
        Tag* tag = const_cast<Object*>(obj)->asTag();
        return new wasm_tag_t(tag, new wasm_tagtype_t(tag->functionType()));
    }
    return new wasm_ref_t(obj);
}

static wasm_val_t FromWalrusValue(const Value& val, const Type* declaredType = nullptr)
{
    wasm_val_t result;
    switch (val.type()) {
    case Value::Type::I32:
        result.kind = WASM_I32;
        result.of.i32 = val.asI32();
        break;
    case Value::Type::I64:
        result.kind = WASM_I64;
        result.of.i64 = val.asI64();
        break;
    case Value::Type::F32:
        result.kind = WASM_F32;
        result.of.f32 = val.asF32();
        break;
    case Value::Type::F64:
        result.kind = WASM_F64;
        result.of.f64 = val.asF64();
        break;
    case Value::Type::V128:
        result.kind = WASM_V128;
        result.of.i64 = 0; // NOT USED
        break;
    case Value::Type::FuncRef:
    case Value::Type::NullFuncRef:
        result.kind = WASM_FUNCREF;
        result.of.ref = val.asFunction() ? NewWasmRef(val.asFunction()) : nullptr;
        break;
    case Value::Type::NoFuncRef:
        RELEASE_ASSERT_NOT_REACHED();
        break;
    case Value::Type::NullNoFuncRef:
        result.kind = WASM_FUNCREF;
        result.of.ref = nullptr;
        break;
    case Value::Type::ExnRef:
    case Value::Type::NullExnRef:
    case Value::Type::NoExnRef:
    case Value::Type::NullNoExnRef:
        result.kind = WASM_EXNREF;
        result.of.ref = val.isNull() ? nullptr : NewWasmRef(static_cast<Object*>(val.asReference()));
        break;
    default:
        ASSERT(Value::isRefType(val.type()));
        result.kind = WASM_ANYREF;
        if (val.type() == Value::DefinedRef || val.type() == Value::NullDefinedRef) {
            const Object* obj = reinterpret_cast<Object*>(val.asReference());
            const CompositeType* concrete = declaredType ? declaredType->ref() : nullptr;
            if ((obj && obj->kind() == Object::FunctionKind)
                || (!obj && concrete && concrete->kind() == ObjectType::FunctionKind)) {
                result.kind = WASM_FUNCREF;
            }
        }
        result.of.ref = val.asReference() != nullptr ? NewWasmRef(reinterpret_cast<Object*>(val.asReference())) : nullptr;
        break;
    }
    return result;
}

static Value ToWalrusValue(const wasm_val_t& val)
{
    switch (val.kind) {
    case WASM_I32:
        return Value(val.of.i32);
    case WASM_I64:
        return Value(val.of.i64);
    case WASM_F32:
        return Value(val.of.f32);
    case WASM_F64:
        return Value(val.of.f64);
    case WASM_V128:
        return Value(Value::V128); // dummy value for V128
    case WASM_ANYREF:
        return Value(Value::NullExternRef, val.of.ref ? const_cast<Object*>(val.of.ref->get()) : nullptr);
    case WASM_EXNREF:
        return Value(Value::NullExnRef, val.of.ref ? const_cast<Object*>(val.of.ref->get()) : nullptr);
    case WASM_FUNCREF:
        return Value(val.of.ref ? static_cast<Function*>(const_cast<Object*>(val.of.ref->get())) : nullptr);
    default:
        RELEASE_ASSERT_NOT_REACHED();
        return Value();
    }
}

static void FromWalrusValues(wasm_val_t* results, const Value* values, const uint32_t num,
                             const TypeVector* types = nullptr)
{
    size_t refIndex = 0;
    for (uint32_t i = 0; i < num; i++) {
        Type declared = types ? GetNextWalrusType(*types, types->types()[i], refIndex) : Type(Value::Void);
        results[i] = FromWalrusValue(values[i], types ? &declared : nullptr);
    }
}

static void ToWalrusValues(Value* results, const wasm_val_t* values, const uint32_t num)
{
    for (uint32_t i = 0; i < num; i++) {
        results[i] = ToWalrusValue(values[i]);
    }
}

// Rest of Structure Methods
wasm_functype_t::wasm_functype_t(const FunctionType* type)
    : wasm_externtype_t(WASM_EXTERN_FUNC)
{
    FromWalrusValueTypes(type->param(), &params, paramRefs);
    FromWalrusValueTypes(type->result(), &results, resultRefs);
}

extern "C" {

// Import Types
own wasm_importtype_t* wasm_importtype_new(
    own wasm_name_t* module, own wasm_name_t* name, own wasm_externtype_t* type)
{
    return new wasm_importtype_t(module, name, type);
}

const wasm_name_t* wasm_importtype_module(const wasm_importtype_t* importType)
{
    return &importType->module;
}

const wasm_name_t* wasm_importtype_name(const wasm_importtype_t* importType)
{
    return &importType->name;
}

const wasm_externtype_t* wasm_importtype_type(const wasm_importtype_t* importType)
{
    return importType->externType;
}

// Export Types
own wasm_exporttype_t* wasm_exporttype_new(own wasm_name_t* name, own wasm_externtype_t* type)
{
    return new wasm_exporttype_t(name, type);
}

const wasm_name_t* wasm_exporttype_name(const wasm_exporttype_t* exportType)
{
    return &exportType->name;
}

const wasm_externtype_t* wasm_exporttype_type(const wasm_exporttype_t* exportType)
{
    return exportType->type;
}

///////////////////////////////////////////////////////////////////////////////
// Runtime Environment

// Configuration
own wasm_config_t* wasm_config_new()
{
    // TODO
    RELEASE_ASSERT_NOT_REACHED();
    return nullptr;
}

// Engine
own wasm_engine_t* wasm_engine_new()
{
    return new wasm_engine_t(new Engine());
}

own wasm_engine_t* wasm_engine_new_with_config(own wasm_config_t*)
{
    // TODO
    RELEASE_ASSERT_NOT_REACHED();
    return nullptr;
}

// Store
own wasm_store_t* wasm_store_new(wasm_engine_t* engine)
{
    ASSERT(engine);
    return new wasm_store_t(new Store(engine->get()));
}

///////////////////////////////////////////////////////////////////////////////
// Type Representations

// Value Types
own wasm_valtype_t* wasm_valtype_new(wasm_valkind_t kind)
{
    return new wasm_valtype_t{ ToWalrusValueType(kind) };
}

wasm_valkind_t wasm_valtype_kind(const wasm_valtype_t* type)
{
    return FromWalrusValueType(type->type);
}

wasm_heapkind_t wasm_valtype_heapkind(const wasm_valtype_t* type)
{
    switch (type->type) {
    case Value::Type::FuncRef:
    case Value::Type::NullFuncRef:
        return WASM_HEAP_FUNC;
    case Value::Type::ExternRef:
    case Value::Type::NullExternRef:
        return WASM_HEAP_EXTERN;
    case Value::Type::AnyRef:
    case Value::Type::NullAnyRef:
        return WASM_HEAP_ANY;
    case Value::Type::EqRef:
    case Value::Type::NullEqRef:
        return WASM_HEAP_EQ;
    case Value::Type::I31Ref:
    case Value::Type::NullI31Ref:
        return WASM_HEAP_I31;
    case Value::Type::StructRef:
    case Value::Type::NullStructRef:
        return WASM_HEAP_STRUCT;
    case Value::Type::ArrayRef:
    case Value::Type::NullArrayRef:
        return WASM_HEAP_ARRAY;
    case Value::Type::NoAnyRef:
    case Value::Type::NullNoAnyRef:
        return WASM_HEAP_NONE;
    case Value::Type::NoExternRef:
    case Value::Type::NullNoExternRef:
        return WASM_HEAP_NOEXTERN;
    case Value::Type::NoFuncRef:
    case Value::Type::NullNoFuncRef:
        return WASM_HEAP_NOFUNC;
    case Value::Type::ExnRef:
    case Value::Type::NullExnRef:
        return WASM_HEAP_EXN;
    case Value::Type::NoExnRef:
    case Value::Type::NullNoExnRef:
        return WASM_HEAP_NOEXN;
    case Value::Type::DefinedRef:
    case Value::Type::NullDefinedRef:
        return WASM_HEAP_DEFINED;
    default:
        return WASM_HEAP_UNKNOWN;
    }
}

// Function Types
own wasm_functype_t* wasm_functype_new(
    own wasm_valtype_vec_t* params, own wasm_valtype_vec_t* results)
{
    return new wasm_functype_t(params, results);
}

const wasm_valtype_vec_t* wasm_functype_params(const wasm_functype_t* ft)
{
    return &ft->params;
}

const wasm_valtype_vec_t* wasm_functype_results(const wasm_functype_t* ft)
{
    return &ft->results;
}

// Global Types
own wasm_globaltype_t* wasm_globaltype_new(own wasm_valtype_t* valtype, wasm_mutability_t mut)
{
    wasm_globaltype_t* result = new wasm_globaltype_t(*valtype, mut);
    // valtype is no longer valid
    wasm_valtype_delete(valtype);
    return result;
}

const wasm_valtype_t* wasm_globaltype_content(const wasm_globaltype_t* gt)
{
    return &gt->valtype;
}

wasm_mutability_t wasm_globaltype_mutability(const wasm_globaltype_t* gt)
{
    return gt->mut;
}

// Table Types
own wasm_tabletype_t* wasm_tabletype_new(
    own wasm_valtype_t* valtype, const wasm_limits_t* limits)
{
    wasm_tabletype_t* result = new wasm_tabletype_t(*valtype, *limits);
    // valtype is no longer valid
    wasm_valtype_delete(valtype);
    return result;
}

const wasm_valtype_t* wasm_tabletype_element(const wasm_tabletype_t* tt)
{
    return &tt->valtype;
}

const wasm_limits_t* wasm_tabletype_limits(const wasm_tabletype_t* tt)
{
    return &tt->limits;
}

// Memory Types
own wasm_memorytype_t* wasm_memorytype_new(const wasm_limits_t* limits)
{
    return new wasm_memorytype_t(*limits);
}

const wasm_limits_t* wasm_memorytype_limits(const wasm_memorytype_t* mt)
{
    return &mt->limits;
}

// Extern Types
wasm_externkind_t wasm_externtype_kind(const wasm_externtype_t* type)
{
    return type->kind;
}

///////////////////////////////////////////////////////////////////////////////
// Runtime Objects
// Values
void wasm_val_delete(own wasm_val_t* val)
{
    // FIXME
    if (wasm_valkind_is_ref(val->kind)) {
        delete val->of.ref;
        val->of.ref = nullptr;
    }
}

void wasm_val_copy(own wasm_val_t* out, const wasm_val_t* src)
{
    if (!wasm_valkind_is_ref(src->kind)) {
        *out = *src;
        return;
    }

    out->kind = src->kind;
    out->of.ref = src->of.ref != nullptr ? NewWasmRef(src->of.ref->get()) : nullptr;
}

// References
// Frames

// Traps
own wasm_trap_t* wasm_trap_new(wasm_store_t* store, const wasm_message_t* message)
{
    Trap* trap = new Trap();
    return new wasm_trap_t(trap, message);
}

void wasm_trap_message(const wasm_trap_t* trap, own wasm_message_t* out)
{
    wasm_byte_vec_copy(out, &trap->message);
}

own wasm_frame_t* wasm_trap_origin(const wasm_trap_t*)
{
    // TODO
    RELEASE_ASSERT_NOT_REACHED();
}

void wasm_trap_trace(const wasm_trap_t*, own wasm_frame_vec_t* out)
{
    // TODO
    RELEASE_ASSERT_NOT_REACHED();
}

void wasm_trap_trigger(const char* message, size_t length)
{
    // FIXME : throw an Exception
    // NOTE) this thrown exception should be catched by walrus side
    Trap::throwException(std::string(message, length));
}

// Modules
own wasm_module_t* wasm_module_new(wasm_store_t* store, const wasm_byte_vec_t* binary)
{
#if defined(WALRUS_ENABLE_JIT)
    // Embedders reach wasm only through this API, so without a flag here the
    // JIT is built but never used.
    const uint32_t jitFlags = JITFlagValue::useJIT;
#else
    const uint32_t jitFlags = 0;
#endif
    auto parseResult = WASMParser::parseBinary(store->get(), std::string(), reinterpret_cast<uint8_t*>(binary->data), binary->size,
                                               jitFlags, wabt::FeatureFlagValue::enableWebAssembly3);
    if (!parseResult.first.hasValue()) {
        return nullptr;
    }
    return new wasm_module_t(parseResult.first.unwrap());
}

bool wasm_module_validate(wasm_store_t* store, const wasm_byte_vec_t* binary)
{
    Store::CollectionScope scope;
    store->get()->requestCollection();
    auto parseResult = WASMParser::parseBinary(store->get(), std::string(), reinterpret_cast<uint8_t*>(binary->data), binary->size,
                                               0, wabt::FeatureFlagValue::enableWebAssembly3);
    return parseResult.first.hasValue();
}

void wasm_module_imports(const wasm_module_t* module, own wasm_importtype_vec_t* out)
{
    const VectorWithFixedSize<ImportType*, std::allocator<ImportType*>>& importTypes = module->get()->imports();

    wasm_importtype_vec_new_uninitialized(out, importTypes.size());
    own wasm_externtype_t* type;

    for (size_t i = 0; i < importTypes.size(); i++) {
        ImportType* importType = importTypes[i];
        switch (importType->importType()) {
        case ImportType::Function:
            type = new wasm_functype_t(importType->functionType());
            break;
        case ImportType::Global:
            type = new wasm_globaltype_t(importType->globalType());
            break;
        case ImportType::Table:
            type = new wasm_tabletype_t(importType->tableType());
            break;
        case ImportType::Memory:
            type = new wasm_memorytype_t(importType->memoryType());
            break;
        case ImportType::Tag:
            type = new wasm_tagtype_t(importType->tagType());
            break;
        default:
            RELEASE_ASSERT_NOT_REACHED();
            break;
        }
        out->data[i] = new wasm_importtype_t(importType->moduleName(), importType->fieldName(), type);
    }
}

void wasm_module_exports(const wasm_module_t* module, own wasm_exporttype_vec_t* out)
{
    const Module* mod = module->get();
    const VectorWithFixedSize<ExportType*, std::allocator<ExportType*>>& exportTypes = mod->exports();

    wasm_exporttype_vec_new_uninitialized(out, exportTypes.size());
    own wasm_externtype_t* type;

    for (size_t i = 0; i < exportTypes.size(); i++) {
        uint32_t itemIndex = exportTypes[i]->itemIndex();
        switch (exportTypes[i]->exportType()) {
        case ExportType::Function:
            type = new wasm_functype_t(mod->function(itemIndex)->functionType());
            break;
        case ExportType::Global:
            type = new wasm_globaltype_t(mod->globalType(itemIndex));
            break;
        case ExportType::Table:
            type = new wasm_tabletype_t(mod->tableType(itemIndex));
            break;
        case ExportType::Memory:
            type = new wasm_memorytype_t(mod->memoryType(itemIndex));
            break;
        case ExportType::Tag:
            type = new wasm_tagtype_t(mod->tagType(itemIndex));
            break;
        default:
            RELEASE_ASSERT_NOT_REACHED();
            break;
        }

        out->data[i] = new wasm_exporttype_t(exportTypes[i]->name(), type);
    }
}

void wasm_module_serialize(const wasm_module_t*, own wasm_byte_vec_t* out)
{
    // TODO
    RELEASE_ASSERT_NOT_REACHED();
}

own wasm_module_t* wasm_module_deserialize(wasm_store_t*, const wasm_byte_vec_t*)
{
    // TODO
    RELEASE_ASSERT_NOT_REACHED();
    return nullptr;
}

// Function Instances
static FunctionType* ToWalrusFunctionType(const wasm_functype_t* ft, bool canonicalize = false)
{
    size_t paramRefsCount = 0;
    size_t resultRefsCount = 0;
    for (size_t i = 0; i < ft->params.size; ++i) {
        Value::Type type = ft->params.data[i]->type;
        paramRefsCount += type == Value::DefinedRef || type == Value::NullDefinedRef;
    }
    for (size_t i = 0; i < ft->results.size; ++i) {
        Value::Type type = ft->results.data[i]->type;
        resultRefsCount += type == Value::DefinedRef || type == Value::NullDefinedRef;
    }

    FunctionType* functionType = new FunctionType(ft->params.size, paramRefsCount,
                                                  ft->results.size, resultRefsCount, true,
                                                  canonicalize ? reinterpret_cast<const CompositeType**>(TypeStore::NoIndex) : nullptr);
    TypeVector* params = functionType->initParam();
    TypeVector* results = functionType->initResult();

    size_t paramRefIndex = 0;
    for (uint32_t i = 0; i < ft->params.size; i++) {
        const wasm_valtype_t* valtype = ft->params.data[i];
        params->setType(i, valtype->type);
        if (valtype->type == Value::DefinedRef || valtype->type == Value::NullDefinedRef) {
            const CompositeType* ref = paramRefIndex < ft->paramRefs.size() ? ft->paramRefs[paramRefIndex].type : nullptr;
            if (!ref) {
                delete functionType;
                return nullptr;
            }
            params->setRef(paramRefIndex++, ref);
        }
    }
    size_t resultRefIndex = 0;
    for (uint32_t i = 0; i < ft->results.size; i++) {
        const wasm_valtype_t* valtype = ft->results.data[i];
        results->setType(i, valtype->type);
        if (valtype->type == Value::DefinedRef || valtype->type == Value::NullDefinedRef) {
            const CompositeType* ref = resultRefIndex < ft->resultRefs.size() ? ft->resultRefs[resultRefIndex].type : nullptr;
            if (!ref) {
                delete functionType;
                return nullptr;
            }
            results->setRef(resultRefIndex++, ref);
        }
    }

    functionType->initDone();
    return functionType;
}

own wasm_func_t* wasm_func_new(
    wasm_store_t* store, const wasm_functype_t* ft, wasm_func_callback_t callback)
{
    auto typeOwner = std::shared_ptr<wasm_functype_t>(ft->clone(), wasm_functype_delete);
    FunctionType* reflected = ToWalrusFunctionType(typeOwner.get());
    if (!reflected) {
        return nullptr;
    }
    auto functionType = std::shared_ptr<FunctionType>(reflected, [typeOwner](FunctionType* type) { delete type; });
    ImportedFunction* func = ImportedFunction::createImportedFunction(
        store->get(),
        functionType.get(),
        [=](ExecutionState& state, Value* argv, Value* result, void* d) {
            auto argc = state.currentFunction()->functionType()->param().size();
            // A callback may throw after populating only some results. Keep
            // every slot safe to destroy and release both vectors on unwind.
            wasm_val_vec_t params = { argc, new wasm_val_t[argc]() };
            std::unique_ptr<wasm_val_vec_t, decltype(&wasm_val_vec_delete)> paramsOwner(&params, wasm_val_vec_delete);
            auto resultCount = functionType->result().size();
            wasm_val_vec_t results = { resultCount, new wasm_val_t[resultCount]() };
            std::unique_ptr<wasm_val_vec_t, decltype(&wasm_val_vec_delete)> resultsOwner(&results, wasm_val_vec_delete);
            FromWalrusValues(params.data, argv, argc, &functionType->param());

            auto trap = callback(&params, &results);

            if (trap) {
                size_t messageSize = trap->message.size;
                if (messageSize && trap->message.data[messageSize - 1] == '\0') {
                    --messageSize;
                }
                std::string msg;
                if (messageSize) {
                    msg.assign(trap->message.data, messageSize);
                }
                wasm_trap_delete(trap);
                Trap::throwException(msg);
            }

            size_t refIndex = 0;
            for (size_t i = 0; i < resultCount; ++i) {
                Value::Type type = functionType->result().types()[i];
                if (!CheckWalrusType(GetNextWalrusType(functionType->result(), type, refIndex), &results.data[i])) {
                    Trap::throwException("incompatible callback result");
                }
            }

            ToWalrusValues(result, results.data, results.size);
        },
        nullptr);

    return new wasm_func_t(func, ft->clone());
}

own wasm_func_t* wasm_func_new_with_env(
    wasm_store_t* store, const wasm_functype_t* ft, wasm_func_callback_with_env_t callback,
    void* env, void (*finalizer)(void*))
{
    // TODO: finalizer
    auto typeOwner = std::shared_ptr<wasm_functype_t>(ft->clone(), wasm_functype_delete);
    FunctionType* reflected = ToWalrusFunctionType(typeOwner.get());
    if (!reflected) {
        return nullptr;
    }
    auto functionType = std::shared_ptr<FunctionType>(reflected, [typeOwner](FunctionType* type) { delete type; });
    ImportedFunction* func = ImportedFunction::createImportedFunction(
        store->get(),
        functionType.get(),
        [=](ExecutionState& state, Value* argv, Value* result, void* d) {
            auto argc = state.currentFunction()->functionType()->param().size();
            // A callback may throw after populating only some results. Keep
            // every slot safe to destroy and release both vectors on unwind.
            wasm_val_vec_t params = { argc, new wasm_val_t[argc]() };
            std::unique_ptr<wasm_val_vec_t, decltype(&wasm_val_vec_delete)> paramsOwner(&params, wasm_val_vec_delete);
            auto resultCount = functionType->result().size();
            wasm_val_vec_t results = { resultCount, new wasm_val_t[resultCount]() };
            std::unique_ptr<wasm_val_vec_t, decltype(&wasm_val_vec_delete)> resultsOwner(&results, wasm_val_vec_delete);
            FromWalrusValues(params.data, argv, argc, &functionType->param());

            auto trap = callback(env, &params, &results);

            if (trap) {
                size_t messageSize = trap->message.size;
                if (messageSize && trap->message.data[messageSize - 1] == '\0') {
                    --messageSize;
                }
                std::string msg;
                if (messageSize) {
                    msg.assign(trap->message.data, messageSize);
                }
                wasm_trap_delete(trap);
                Trap::throwException(msg);
            }

            size_t refIndex = 0;
            for (size_t i = 0; i < resultCount; ++i) {
                Value::Type type = functionType->result().types()[i];
                if (!CheckWalrusType(GetNextWalrusType(functionType->result(), type, refIndex), &results.data[i])) {
                    Trap::throwException("incompatible callback result");
                }
            }

            ToWalrusValues(result, results.data, results.size);
        },
        env);

    return new wasm_func_t(func, ft->clone());
}

own wasm_functype_t* wasm_func_type(const wasm_func_t* func)
{
    return func->type()->clone();
}

size_t wasm_func_param_arity(const wasm_func_t* func)
{
    return func->get()->functionType()->param().size();
}

size_t wasm_func_result_arity(const wasm_func_t* func)
{
    return func->get()->functionType()->result().size();
}

own wasm_trap_t* wasm_func_call(
    const wasm_func_t* func, const wasm_val_vec_t* args, wasm_val_vec_t* results)
{
    Store::ExecutionScope scope;
    size_t paramNum = wasm_func_param_arity(func);
    size_t resultNum = wasm_func_result_arity(func);

    const FunctionType* functionType = func->get()->functionType();
    const auto& params = functionType->param();
    const auto& resultTypes = functionType->result();
    size_t refIndex = 0;
    for (size_t i = 0; i < paramNum; ++i) {
        Value::Type type = params.types()[i];
        if (!CheckWalrusType(GetNextWalrusType(params, type, refIndex), &args->data[i])) {
            return new wasm_trap_t(new Trap(), "incompatible function argument");
        }
    }

    ValueVector walrusArgs, walrusResults;
    walrusArgs.resize(paramNum);
    walrusResults.resize(resultNum);
    scope.setValueRoots(walrusArgs.data(), paramNum, walrusResults.data(), resultNum);

    ToWalrusValues(walrusArgs.data(), args->data, paramNum);

    struct RunData {
        Function* fn;
        Walrus::ValueVector& args;
        Walrus::ValueVector& results;
    } data = { func->get(), walrusArgs, walrusResults };
    Trap trap;
    auto trapResult = trap.run([](ExecutionState& state, void* d) {
        RunData* data = reinterpret_cast<RunData*>(d);

        data->fn->call(state, data->args.data(), data->results.data());
    },
                               &data);

    if (trapResult.exception) {
        // FIXME
        return new wasm_trap_t(new Trap(), trapResult.exception->message());
    }

    FromWalrusValues(results->data, walrusResults.data(), resultNum, &resultTypes);
    return nullptr;
}

// Global Instances
own wasm_global_t* wasm_global_new(
    wasm_store_t* store, const wasm_globaltype_t* gt, const wasm_val_t* val)
{
    Value::Type kind = gt->valtype.type;
    if ((kind == Value::DefinedRef || kind == Value::NullDefinedRef) && !gt->ref.type) {
        return nullptr;
    }
    Type declaredType(kind, gt->ref.type);
    if (!CheckWalrusType(declaredType, val)) {
        return nullptr;
    }
    Value value = ToWalrusValue(*val);
    Global* glob = Global::createGlobal(store->get(), value,
                                        MutableType(declaredType.type(), declaredType.ref(), gt->mut));
    return new wasm_global_t(glob, gt->clone());
}

own wasm_globaltype_t* wasm_global_type(const wasm_global_t* glob)
{
    return glob->type()->clone();
}

void wasm_global_get(const wasm_global_t* glob, own wasm_val_t* out)
{
    Type declared = glob->get()->type();
    *out = FromWalrusValue(glob->get()->value(), &declared);
}

void wasm_global_set(wasm_global_t* glob, const wasm_val_t* val)
{
    if (CheckWalrusType(glob->get()->type(), val)) {
        glob->get()->setValue(ToWalrusValue(*val));
        glob->get()->ownerStore()->requestCollection();
    }
}

// Table Instances

// used to mark special ref address passed from external modules
static const size_t OTHER_EXTERN_REF_TAG = 1;

own wasm_table_t* wasm_table_new(
    wasm_store_t* store, const wasm_tabletype_t* tt, wasm_ref_t* init)
{
    Table* table = nullptr;
    if (UNLIKELY((size_t)init & OTHER_EXTERN_REF_TAG)) {
        table = Table::createTable(store->get(), tt->valtype.type, tt->limits.min, tt->limits.max, false, reinterpret_cast<Object*>(init));
    } else {
        table = Table::createTable(store->get(), tt->valtype.type, tt->limits.min, tt->limits.max, false, init ? const_cast<Object*>(init->get()) : nullptr);
    }

    return new wasm_table_t(table, tt->clone());
}

own wasm_tabletype_t* wasm_table_type(const wasm_table_t* table)
{
    return table->type()->clone();
}

own wasm_ref_t* wasm_table_get(const wasm_table_t* table, wasm_table_size_t index)
{
    if (UNLIKELY(index >= table->get()->size())) {
        return nullptr;
    }

    wasm_ref_t* ref = static_cast<wasm_ref_t*>(table->get()->uncheckedGetElement(index));
    if (UNLIKELY((size_t)ref & OTHER_EXTERN_REF_TAG)) {
        return NewWasmRef(reinterpret_cast<Object*>(ref));
    }

    Value val(Value::NullExternRef, ref);
    if (val.isNull()) {
        return nullptr;
    }

    // FIXME
    return NewWasmRef(val.asObject());
}

bool wasm_table_set(wasm_table_t* table, wasm_table_size_t index, wasm_ref_t* ref)
{
    if (UNLIKELY(index >= table->get()->size() || !CheckWalrusRefType(table->get()->type(), ref))) {
        return false;
    }

    if (UNLIKELY((size_t)ref & OTHER_EXTERN_REF_TAG)) {
        table->get()->uncheckedSetElement(index, reinterpret_cast<Object*>(ref));
    } else {
        table->get()->uncheckedSetElement(index, ref ? const_cast<Object*>(ref->get()) : reinterpret_cast<void*>(Value::NullBits));
    }
    table->get()->ownerStore()->requestCollection();
    return true;
}

wasm_table_size_t wasm_table_size(const wasm_table_t* table)
{
    return table->get()->size();
}

bool wasm_table_grow(wasm_table_t* table, wasm_table_size_t delta, wasm_ref_t* init)
{
    if (UNLIKELY(delta + table->get()->size() > table->get()->maximumSize())) {
        return false;
    }

    if (UNLIKELY((size_t)init & OTHER_EXTERN_REF_TAG)) {
        table->get()->grow(delta + table->get()->size(), reinterpret_cast<Object*>(init));
    } else {
        table->get()->grow(delta + table->get()->size(), init ? const_cast<Object*>(init->get()) : reinterpret_cast<void*>(Value::NullBits));
    }
    table->get()->ownerStore()->requestCollection();
    return true;
}

// Memory Instances
own wasm_memory_t* wasm_memory_new(wasm_store_t* store, const wasm_memorytype_t* mt)
{
    try {
        Memory* mem = Memory::createMemory(store->get(), mt->limits.min * MEMORY_PAGE_SIZE, mt->limits.max * MEMORY_PAGE_SIZE, false, false);
        return new wasm_memory_t(mem, mt->clone());
    } catch (Exception* e) {
        e->releaseRef();
        return nullptr;
    }
}

own wasm_memory_t* wasm_shared_memory_new(wasm_store_t* store, const wasm_memorytype_t* mt)
{
    try {
        Memory* mem = Memory::createMemory(store->get(), mt->limits.min * MEMORY_PAGE_SIZE, mt->limits.max * MEMORY_PAGE_SIZE, true, false);
        return new wasm_memory_t(mem, mt->clone());
    } catch (Exception* e) {
        e->releaseRef();
        return nullptr;
    }
}

own wasm_memorytype_t* wasm_memory_type(const wasm_memory_t* mem)
{
    return mem->type()->clone();
}

bool wasm_memory_is_shared(const wasm_memory_t* mem)
{
    return mem->get()->isShared();
}

byte_t* wasm_memory_data(wasm_memory_t* mem)
{
    return reinterpret_cast<byte_t*>(mem->get()->buffer());
}

size_t wasm_memory_data_size(const wasm_memory_t* mem)
{
    return mem->get()->sizeInByte();
}

wasm_memory_pages_t wasm_memory_size(const wasm_memory_t* mem)
{
    return mem->get()->sizeInPageSize();
}

wasm_memory_pages_t wasm_memory_max_size(const wasm_memory_t* mem)
{
    return mem->get()->maximumSizeInPageSize();
}

bool wasm_memory_grow(wasm_memory_t* mem, wasm_memory_pages_t delta)
{
    return mem->get()->grow(delta * MEMORY_PAGE_SIZE);
}

// Tag Types
own wasm_tagtype_t* wasm_tagtype_new(own wasm_functype_t* type)
{
    wasm_tagtype_t* result = new wasm_tagtype_t(type);
    wasm_functype_delete(type);
    return result;
}

const wasm_functype_t* wasm_tagtype_type(const wasm_tagtype_t* tt)
{
    return tt->functype;
}

// Tag Instances
own wasm_tag_t* wasm_tag_new(wasm_store_t* store, const wasm_tagtype_t* tt)
{
    Store::CollectionScope scope;
    store->get()->requestCollection();

    Vector<CompositeType*> types;
    FunctionType* functionType = ToWalrusFunctionType(tt->functype, true);
    if (!functionType) {
        return nullptr;
    }
    types.push_back(functionType);
    store->get()->getTypeStore().updateTypes(types);
    Tag* tag = Tag::createTag(store->get(), types[0]->asFunction());
    store->get()->getTypeStore().releaseTypes(types);
    return new wasm_tag_t(tag, tt->clone());
}

own wasm_tagtype_t* wasm_tag_type(const wasm_tag_t* tag)
{
    return tag->type()->clone();
}

// Externals

wasm_externkind_t wasm_extern_kind(const wasm_extern_t* ext)
{
    switch (ext->get()->kind()) {
    case Object::FunctionKind:
        return WASM_EXTERN_FUNC;
    case Object::GlobalKind:
        return WASM_EXTERN_GLOBAL;
    case Object::TableKind:
        return WASM_EXTERN_TABLE;
    case Object::MemoryKind:
        return WASM_EXTERN_MEMORY;
    case Object::TagKind:
        return WASM_EXTERN_TAG;
    default:
        RELEASE_ASSERT_NOT_REACHED();
        return WASM_EXTERN_MEMORY;
    }
}

own wasm_externtype_t* wasm_extern_type(const wasm_extern_t* ext)
{
    switch (ext->get()->kind()) {
    case Object::FunctionKind:
        return static_cast<const wasm_func_t*>(ext)->type()->clone();
    case Object::GlobalKind:
        return static_cast<const wasm_global_t*>(ext)->type()->clone();
    case Object::TableKind:
        return static_cast<const wasm_table_t*>(ext)->type()->clone();
    case Object::MemoryKind:
        return static_cast<const wasm_memory_t*>(ext)->type()->clone();
    case Object::TagKind:
        return static_cast<const wasm_tag_t*>(ext)->type()->clone();
    default:
        RELEASE_ASSERT_NOT_REACHED();
        return nullptr;
    }
}

// Module Instances
own wasm_instance_t* wasm_instance_new(
    wasm_store_t* store, const wasm_module_t* module, const wasm_extern_vec_t* imports,
    own wasm_trap_t** outTrap)
{
    Store::ExecutionScope scope;
    struct RunData {
        Module* module;
        ExternVector importValues;
        Instance* instance;
    } data = { module->get(), ExternVector(), nullptr };

    data.importValues.reserve(imports->size);
    for (size_t i = 0; i < imports->size; i++) {
        data.importValues.push_back(imports->data[i]->get());
    }

    Walrus::Trap trap;
    auto trapResult = trap.run([](ExecutionState& state, void* d) {
        RunData* data = reinterpret_cast<RunData*>(d);
        data->instance = data->module->instantiate(state, data->importValues);
    },
                               &data);

    if (trapResult.exception) {
        // FIXME
        if (outTrap) {
            *outTrap = new wasm_trap_t(new Trap(), trapResult.exception->message());
        }
        return nullptr;
    }

    ASSERT(data.instance);
    return new wasm_instance_t(data.instance);
}

void wasm_instance_exports(const wasm_instance_t* ins, own wasm_extern_vec_t* out)
{
    Instance* instance = const_cast<Instance*>(ins->get());
    const VectorWithFixedSize<ExportType*, std::allocator<ExportType*>>& exports = instance->module()->exports();

    wasm_extern_vec_new_uninitialized(out, exports.size());
    for (size_t i = 0; i < exports.size(); i++) {
        wasm_externtype_t* type;
        uint32_t itemIndex = exports[i]->itemIndex();
        switch (exports[i]->exportType()) {
        case ExportType::Function: {
            Function* func = instance->function(itemIndex);
            out->data[i] = new wasm_func_t(func, new wasm_functype_t(func->functionType()));
            break;
        }
        case ExportType::Table: {
            Table* table = instance->table(itemIndex);
            out->data[i] = new wasm_table_t(table, new wasm_tabletype_t(instance->module()->tableType(itemIndex)));
            break;
        }
        case ExportType::Memory: {
            Memory* mem = instance->memory(itemIndex);
            out->data[i] = new wasm_memory_t(mem, new wasm_memorytype_t(instance->module()->memoryType(itemIndex)));
            break;
        }
        case ExportType::Global: {
            Global* glob = instance->global(itemIndex);
            out->data[i] = new wasm_global_t(glob, new wasm_globaltype_t(instance->module()->globalType(itemIndex)));
            break;
        }
        case ExportType::Tag: {
            Tag* tag = instance->tag(itemIndex);
            out->data[i] = new wasm_tag_t(tag, new wasm_tagtype_t(instance->module()->tagType(itemIndex)));
            break;
        }
        default: {
            RELEASE_ASSERT_NOT_REACHED();
            break;
        }
        }
    }
}

// FIXME
uint32_t wasm_instance_func_index(const wasm_instance_t* ins, const wasm_func_t* f)
{
    Instance* instance = const_cast<Instance*>(ins->get());
    Function* func = f->get();

    const Function* const* funcs = instance->functions();
    size_t size = instance->module()->numberOfFunctions();

    for (size_t i = 0; i < size; i++) {
        if (funcs[i] == func) {
            return i;
        }
    }

    return wasm_limits_max_default;
}

void* wasm_instance_get_host_info(const wasm_instance_t* ins)
{
    return ins->get()->hostInfo();
}

void wasm_instance_set_host_info(wasm_instance_t* ins, void* info)
{
    const_cast<Instance*>(ins->get())->setHostInfo(info);
}

void* wasm_func_get_host_info(const wasm_func_t* f)
{
    Function* function = f->get();
    if (function->kind() == Function::DefinedFunctionKind) {
        return function->asDefinedFunction()->instance()->hostInfo();
    }
    if (function->kind() == Function::ImportedFunctionKind) {
        return static_cast<ImportedFunction*>(function)->data();
    }
    return nullptr;
}

#ifdef WALRUS_API_TESTS
// Exercise GC reachability without changing the product API's feature set.
extern "C" WASM_API_EXTERN wasm_module_t* wasm_test_module_new_gc(wasm_store_t* store, const wasm_byte_vec_t* binary)
{
#ifdef WALRUS_ENABLE_JIT
    const uint32_t jitFlags = JITFlagValue::useJIT;
#else
    const uint32_t jitFlags = 0;
#endif
    auto parsed = WASMParser::parseBinary(store->get(), std::string(), reinterpret_cast<uint8_t*>(binary->data), binary->size, jitFlags, wabt::FeatureFlagValue::enableWebAssembly3);
    return parsed.first.hasValue() ? new wasm_module_t(parsed.first.unwrap()) : nullptr;
}

extern "C" WASM_API_EXTERN size_t wasm_test_store_object_count(const wasm_store_t* store)
{
    return store->get()->apiTestObjectCount();
}

extern "C" WASM_API_EXTERN size_t wasm_test_store_collection_count(const wasm_store_t* store)
{
    return store->get()->apiTestCollectionCount();
}

extern "C" WASM_API_EXTERN size_t wasm_test_store_graph_build_count(const wasm_store_t* store)
{
    return store->get()->apiTestGraphBuildCount();
}

extern "C" WASM_API_EXTERN size_t wasm_test_store_table_slot_count(const wasm_store_t* store)
{
    return store->get()->apiTestTableSlotCount();
}

extern "C" WASM_API_EXTERN size_t wasm_test_store_graph_trace_count(const wasm_store_t* store)
{
    return store->get()->apiTestGraphTraceCount();
}

extern "C" WASM_API_EXTERN size_t wasm_test_store_stack_scan_count(const wasm_store_t* store)
{
    return store->get()->apiTestStackScanCount();
}

extern "C" WASM_API_EXTERN size_t wasm_test_store_owned_frame_scan_count(const wasm_store_t* store)
{
    return store->get()->apiTestOwnedFrameScanCount();
}

extern "C" WASM_API_EXTERN size_t wasm_test_store_graph_edge_count(const wasm_store_t* store)
{
    return store->get()->apiTestGraphEdgeCount();
}
#endif

// Vector Types
#define WASM_IMPL_OWN(name)                           \
    void wasm_##name##_delete(own wasm_##name##_t* t) \
    {                                                 \
        ASSERT(t);                                    \
        delete t;                                     \
    }

//WASM_IMPL_OWN(frame);
//WASM_IMPL_OWN(config);
WASM_IMPL_OWN(engine);
WASM_IMPL_OWN(store);

#define WASM_IMPL_VEC_BASE(name, ptr_or_none)                               \
    void wasm_##name##_vec_new_empty(own wasm_##name##_vec_t* out)          \
    {                                                                       \
        wasm_##name##_vec_new_uninitialized(out, 0);                        \
    }                                                                       \
    void wasm_##name##_vec_new_uninitialized(own wasm_##name##_vec_t* vec,  \
                                             size_t size)                   \
    {                                                                       \
        vec->size = size;                                                   \
        vec->data = size ? new wasm_##name##_t ptr_or_none[size] : nullptr; \
    }

#define WASM_IMPL_VEC_PLAIN(name)                                          \
    WASM_IMPL_VEC_BASE(name, )                                             \
    void wasm_##name##_vec_new(own wasm_##name##_vec_t* vec, size_t size,  \
                               own wasm_##name##_t const src[])            \
    {                                                                      \
        wasm_##name##_vec_new_uninitialized(vec, size);                    \
        memcpy(vec->data, src, size * sizeof(wasm_##name##_t));            \
    }                                                                      \
    void wasm_##name##_vec_copy(own wasm_##name##_vec_t* out,              \
                                const wasm_##name##_vec_t* vec)            \
    {                                                                      \
        wasm_##name##_vec_new_uninitialized(out, vec->size);               \
        memcpy(out->data, vec->data, vec->size * sizeof(wasm_##name##_t)); \
    }                                                                      \
    void wasm_##name##_vec_delete(own wasm_##name##_vec_t* vec)            \
    {                                                                      \
        delete[] vec->data;                                                \
        vec->size = 0;                                                     \
    }
WASM_IMPL_VEC_PLAIN(byte);

// Special implementation for wasm_val_t, since it's weird.
WASM_IMPL_VEC_BASE(val, )
void wasm_val_vec_new(own wasm_val_vec_t* vec,
                      size_t size,
                      own wasm_val_t const src[])
{
    wasm_val_vec_new_uninitialized(vec, size);
    for (size_t i = 0; i < size; ++i) {
        vec->data[i] = src[i];
    }
}

void wasm_val_vec_copy(own wasm_val_vec_t* out, const wasm_val_vec_t* vec)
{
    wasm_val_vec_new_uninitialized(out, vec->size);
    for (size_t i = 0; i < vec->size; ++i) {
        wasm_val_copy(&out->data[i], &vec->data[i]);
    }
}

void wasm_val_vec_delete(own wasm_val_vec_t* vec)
{
    Store::CollectionScope batch;
    for (size_t i = 0; i < vec->size; ++i) {
        wasm_val_delete(&vec->data[i]);
    }
    delete[] vec->data;
    vec->size = 0;
}

#define WASM_IMPL_VEC_OWN(name)                                                    \
    WASM_IMPL_VEC_BASE(name, *)                                                    \
    void wasm_##name##_vec_new(own wasm_##name##_vec_t* vec, size_t size,          \
                               own wasm_##name##_t* const src[])                   \
    {                                                                              \
        wasm_##name##_vec_new_uninitialized(vec, size);                            \
        for (size_t i = 0; i < size; ++i) {                                        \
            vec->data[i] = src[i];                                                 \
        }                                                                          \
    }                                                                              \
    void wasm_##name##_vec_copy(own wasm_##name##_vec_t* out,                      \
                                const wasm_##name##_vec_t* vec)                    \
    {                                                                              \
        wasm_##name##_vec_new_uninitialized(out, vec->size);                       \
        for (size_t i = 0; i < vec->size; ++i) {                                   \
            out->data[i] = wasm_##name##_copy(vec->data[i]);                       \
        }                                                                          \
    }                                                                              \
    void wasm_##name##_vec_delete(wasm_##name##_vec_t* vec)                        \
    {                                                                              \
        Store::CollectionScope batch;                                              \
        for (size_t i = 0; i < vec->size; ++i) {                                   \
            delete vec->data[i];                                                   \
        }                                                                          \
        delete[] vec->data;                                                        \
        vec->size = 0;                                                             \
    }                                                                              \
    void wasm_##name##_vec_delete_with_size(wasm_##name##_vec_t* vec, size_t size) \
    {                                                                              \
        Store::CollectionScope batch;                                              \
        for (size_t i = 0; i < size; ++i) {                                        \
            delete vec->data[i];                                                   \
        }                                                                          \
        delete[] vec->data;                                                        \
        vec->size = 0;                                                             \
    }

//WASM_IMPL_VEC_OWN(frame);
WASM_IMPL_VEC_OWN(extern);

#define WASM_IMPL_TYPE(name)                                              \
    WASM_IMPL_OWN(name)                                                   \
    WASM_IMPL_VEC_OWN(name)                                               \
    own wasm_##name##_t* wasm_##name##_copy(const wasm_##name##_t* other) \
    {                                                                     \
        return new wasm_##name##_t(*other);                               \
    }

WASM_IMPL_TYPE(valtype);
WASM_IMPL_TYPE(importtype);
WASM_IMPL_TYPE(exporttype);

#define WASM_IMPL_TYPE_CLONE(name)                                        \
    WASM_IMPL_OWN(name)                                                   \
    WASM_IMPL_VEC_OWN(name)                                               \
    own wasm_##name##_t* wasm_##name##_copy(const wasm_##name##_t* other) \
    {                                                                     \
        return other->clone();                                            \
    }

WASM_IMPL_TYPE_CLONE(functype);
WASM_IMPL_TYPE_CLONE(globaltype);
WASM_IMPL_TYPE_CLONE(tabletype);
WASM_IMPL_TYPE_CLONE(memorytype);
WASM_IMPL_TYPE_CLONE(tagtype);
WASM_IMPL_TYPE_CLONE(externtype);

#define WASM_IMPL_REF_BASE(name)                                        \
    WASM_IMPL_OWN(name)                                                 \
    own wasm_##name##_t* wasm_##name##_copy(const wasm_##name##_t* ref) \
    {                                                                   \
        return new wasm_##name##_t(*ref);                               \
    }                                                                   \
    bool wasm_##name##_same(const wasm_##name##_t* ref,                 \
                            const wasm_##name##_t* other)               \
    {                                                                   \
        return ref->get() == other->get();                              \
    }

#define WASM_IMPL_REF(name)                                                  \
    WASM_IMPL_REF_BASE(name)                                                 \
    wasm_ref_t* wasm_##name##_as_ref(wasm_##name##_t* subclass)              \
    {                                                                        \
        return subclass;                                                     \
    }                                                                        \
    wasm_##name##_t* wasm_ref_as_##name(wasm_ref_t* ref)                     \
    {                                                                        \
        return static_cast<wasm_##name##_t*>(ref);                           \
    }                                                                        \
    const wasm_ref_t* wasm_##name##_as_ref_const(                            \
        const wasm_##name##_t* subclass)                                     \
    {                                                                        \
        return subclass;                                                     \
    }                                                                        \
    const wasm_##name##_t* wasm_ref_as_##name##_const(const wasm_ref_t* ref) \
    {                                                                        \
        return static_cast<const wasm_##name##_t*>(ref);                     \
    }

WASM_IMPL_OWN(ref);

own wasm_ref_t* wasm_ref_copy(const wasm_ref_t* ref)
{
    return NewWasmRef(ref->get());
}

bool wasm_ref_same(const wasm_ref_t* ref, const wasm_ref_t* other)
{
    return ref->get() == other->get();
}

bool wasm_ref_is_i31(const wasm_ref_t* ref)
{
    return ref && ref->isI31();
}

uint32_t wasm_ref_i31_get_u(const wasm_ref_t* ref)
{
    ASSERT(ref && ref->isI31());
    return static_cast<uint32_t>(Value::getI31UValue(const_cast<Object*>(ref->get())));
}

int32_t wasm_ref_i31_get_s(const wasm_ref_t* ref)
{
    ASSERT(ref && ref->isI31());
    return Value::getI31SValue(const_cast<Object*>(ref->get()));
}

own wasm_ref_t* wasm_ref_i31_new(wasm_store_t*, uint32_t value)
{
    return NewWasmRef(reinterpret_cast<const Object*>(Value::toI31Value(static_cast<int32_t>(value))));
}

WASM_IMPL_REF(extern);
WASM_IMPL_REF_BASE(foreign);

wasm_ref_t* wasm_foreign_as_ref(wasm_foreign_t* foreign)
{
    return foreign;
}

const wasm_ref_t* wasm_foreign_as_ref_const(const wasm_foreign_t* foreign)
{
    return foreign;
}

wasm_foreign_t* wasm_ref_as_foreign(wasm_ref_t* ref)
{
    return ref && !(reinterpret_cast<uintptr_t>(ref->get()) & 1)
            && ref->get()->kind() == Object::ForeignKind
        ? static_cast<wasm_foreign_t*>(ref)
        : nullptr;
}

const wasm_foreign_t* wasm_ref_as_foreign_const(const wasm_ref_t* ref)
{
    return wasm_ref_as_foreign(const_cast<wasm_ref_t*>(ref));
}

own wasm_foreign_t* wasm_foreign_new(wasm_store_t* store)
{
    return new wasm_foreign_t(new Foreign(store->get()));
}

WASM_IMPL_REF_BASE(func);

wasm_ref_t* wasm_func_as_ref(wasm_func_t* subclass)
{
    return subclass;
}

const wasm_ref_t* wasm_func_as_ref_const(const wasm_func_t* subclass)
{
    return subclass;
}

wasm_func_t* wasm_ref_as_func(wasm_ref_t* ref)
{
    return ref && !(reinterpret_cast<uintptr_t>(ref->get()) & 1)
            && ref->get()->isFunction()
        ? static_cast<wasm_func_t*>(ref)
        : nullptr;
}

const wasm_func_t* wasm_ref_as_func_const(const wasm_ref_t* ref)
{
    return wasm_ref_as_func(const_cast<wasm_ref_t*>(ref));
}
WASM_IMPL_REF(global);
WASM_IMPL_REF(instance);
WASM_IMPL_REF(memory);
WASM_IMPL_REF(table);
WASM_IMPL_REF(trap);
WASM_IMPL_REF(module); // FIXME
WASM_IMPL_REF(tag);

#define WASM_IMPL_SHARABLE_REF(name)                                           \
    WASM_IMPL_REF(name)                                                        \
    WASM_IMPL_OWN(shared_##name)                                               \
    own wasm_shared_##name##_t* wasm_##name##_share(const wasm_##name##_t* t)  \
    {                                                                          \
        return static_cast<wasm_shared_##name##_t*>(                           \
            const_cast<wasm_##name##_t*>(t));                                  \
    }                                                                          \
    own wasm_##name##_t* wasm_##name##_obtain(wasm_store_t*,                   \
                                              const wasm_shared_##name##_t* t) \
    {                                                                          \
        return static_cast<wasm_##name##_t*>(                                  \
            const_cast<wasm_shared_##name##_t*>(t));                           \
    }

//WASM_IMPL_SHARABLE_REF(module)

#define WASM_IMPL_EXTERN(name)                                                 \
    const wasm_##name##type_t* wasm_externtype_as_##name##type_const(          \
        const wasm_externtype_t* t)                                            \
    {                                                                          \
        return static_cast<const wasm_##name##type_t*>(t);                     \
    }                                                                          \
    wasm_##name##type_t* wasm_externtype_as_##name##type(wasm_externtype_t* t) \
    {                                                                          \
        return static_cast<wasm_##name##type_t*>(t);                           \
    }                                                                          \
    wasm_externtype_t* wasm_##name##type_as_externtype(wasm_##name##type_t* t) \
    {                                                                          \
        return static_cast<wasm_externtype_t*>(t);                             \
    }                                                                          \
    const wasm_externtype_t* wasm_##name##type_as_externtype_const(            \
        const wasm_##name##type_t* t)                                          \
    {                                                                          \
        return static_cast<const wasm_externtype_t*>(t);                       \
    }                                                                          \
    wasm_extern_t* wasm_##name##_as_extern(wasm_##name##_t* name)              \
    {                                                                          \
        return static_cast<wasm_extern_t*>(name);                              \
    }                                                                          \
    const wasm_extern_t* wasm_##name##_as_extern_const(                        \
        const wasm_##name##_t* name)                                           \
    {                                                                          \
        return static_cast<const wasm_extern_t*>(name);                        \
    }                                                                          \
    wasm_##name##_t* wasm_extern_as_##name(wasm_extern_t* ext)                 \
    {                                                                          \
        return static_cast<wasm_##name##_t*>(ext);                             \
    }

WASM_IMPL_EXTERN(table);
WASM_IMPL_EXTERN(func);
WASM_IMPL_EXTERN(global);
WASM_IMPL_EXTERN(memory);
WASM_IMPL_EXTERN(tag);

const wasm_tag_t* wasm_extern_as_tag_const(const wasm_extern_t* ext)
{
    return static_cast<const wasm_tag_t*>(ext);
}

} // extern "C"

#endif // __WalrusAPI__
