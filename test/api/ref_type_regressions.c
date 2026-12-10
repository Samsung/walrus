#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "test_helpers.h"
#include "wat.h"

static void check(int condition, const char* message)
{
    if (!condition) {
        fprintf(stderr, "FAIL: %s\n", message);
        exit(1);
    }
}

static wasm_module_t* module_from_wat(wasm_store_t* store, const char* name)
{
    wasm_byte_vec_t bytes;
    wasm_test_wat(&bytes, name);
    wasm_module_t* module = wasm_test_module_new_gc(store, &bytes);
    wasm_byte_vec_delete(&bytes);
    check(module != NULL, "compile reference-type fixture");
    return module;
}

static wasm_instance_t* new_instance(wasm_store_t* store, wasm_module_t* module)
{
    wasm_extern_vec_t imports = WASM_EMPTY_VEC;
    wasm_trap_t* trap = NULL;
    wasm_instance_t* instance = wasm_instance_new(store, module, &imports, &trap);
    check(instance != NULL && trap == NULL, "instantiate reference-type fixture");
    return instance;
}

static wasm_extern_vec_t instance_exports(wasm_instance_t* instance)
{
    wasm_extern_vec_t exports;
    wasm_instance_exports(instance, &exports);
    check(exports.size == 5, "reference-type fixture exports");
    return exports;
}

static void reflected_globaltype_uses_simple_type(wasm_store_t* store)
{
    wasm_module_t* module = module_from_wat(store, "global_composite");
    wasm_importtype_vec_t imports;
    wasm_module_imports(module, &imports);
    check(imports.size == 1, "one concrete global import");
    const wasm_globaltype_t* declared =
        wasm_externtype_as_globaltype_const(wasm_importtype_type(imports.data[0]));
    check(declared != NULL, "reflected concrete global type");
    check(wasm_valtype_kind(wasm_globaltype_content(declared)) == WASM_ANYREF,
          "concrete global type is reflected as anyref");
    check(wasm_valtype_heapkind(wasm_globaltype_content(declared)) == WASM_HEAP_STRUCT,
          "reflected global type has a simple heap kind");
    wasm_globaltype_t* copied = wasm_globaltype_copy(declared);
    wasm_importtype_vec_delete(&imports);
    wasm_module_delete(module);
    check(wasm_test_store_object_count(store) == 0, "source module is collected");

    wasm_val_t value = WASM_INIT_VAL;
    value.kind = WASM_ANYREF;
    value.of.ref = NULL;
    wasm_global_t* global = wasm_global_new(store, copied, &value);
    check(global != NULL, "copied simple global type remains valid");
    wasm_globaltype_delete(copied);
    wasm_global_delete(global);
}

static void reflected_tabletype_uses_simple_type(wasm_store_t* store)
{
    wasm_module_t* module = module_from_wat(store, "table_composite");
    wasm_importtype_vec_t imports;
    wasm_module_imports(module, &imports);
    check(imports.size == 1, "one concrete table import");
    const wasm_tabletype_t* declared =
        wasm_externtype_as_tabletype_const(wasm_importtype_type(imports.data[0]));
    check(declared != NULL, "reflected concrete table type");
    check(wasm_valtype_kind(wasm_tabletype_element(declared)) == WASM_ANYREF,
          "concrete table element type is reflected as anyref");
    check(wasm_valtype_heapkind(wasm_tabletype_element(declared)) == WASM_HEAP_STRUCT,
          "reflected table element type has a simple heap kind");
    wasm_tabletype_t* copied = wasm_tabletype_copy(declared);
    wasm_importtype_vec_delete(&imports);
    wasm_module_delete(module);
    check(wasm_test_store_object_count(store) == 0, "source module is collected");

    wasm_table_t* table = wasm_table_new(store, copied, NULL);
    check(table != NULL, "copied simple table type remains valid");
    wasm_tabletype_delete(copied);

    module = module_from_wat(store, "ref_type_regressions");
    wasm_instance_t* instance = new_instance(store, module);
    wasm_extern_vec_t exports = instance_exports(instance);
    wasm_val_vec_t empty = WASM_EMPTY_VEC;
    wasm_val_t value = WASM_INIT_VAL;
    wasm_val_vec_t values = { 1, &value };
    wasm_trap_t* trap = wasm_func_call(wasm_extern_as_func(exports.data[2]), &empty, &values);
    check(trap == NULL && value.of.ref != NULL, "make concrete struct reference");
    check(wasm_table_set(table, 0, value.of.ref), "store concrete struct reference");
    check(wasm_table_grow(table, 1, value.of.ref), "grow table with concrete struct reference");
    wasm_val_delete(&value);
    wasm_table_delete(table);
    wasm_extern_vec_delete(&exports);
    wasm_instance_delete(instance);
    wasm_module_delete(module);
}

static void defined_funcref_roundtrip(wasm_store_t* store)
{
    wasm_module_t* module = module_from_wat(store, "ref_type_regressions");
    wasm_instance_t* instance = new_instance(store, module);
    wasm_extern_vec_t exports = instance_exports(instance);
    wasm_func_t* make = wasm_extern_as_func(exports.data[0]);
    wasm_func_t* call = wasm_extern_as_func(exports.data[1]);
    wasm_val_vec_t empty = WASM_EMPTY_VEC;
    wasm_val_t reference = WASM_INIT_VAL;
    wasm_val_vec_t reference_result = { 1, &reference };
    wasm_trap_t* trap = wasm_func_call(make, &empty, &reference_result);
    check(trap == NULL && reference.kind == WASM_FUNCREF && reference.of.ref != NULL,
          "concrete function reference has function tag");

    wasm_val_t result = WASM_INIT_VAL;
    wasm_val_vec_t result_vec = { 1, &result };
    trap = wasm_func_call(call, &reference_result, &result_vec);
    check(trap == NULL, "pass returned concrete function reference directly");
    check(result.kind == WASM_I32 && result.of.i32 == 42,
          "concrete function reference call returns 42");
    wasm_val_delete(&result);
    wasm_val_delete(&reference);
    wasm_extern_vec_delete(&exports);
    wasm_instance_delete(instance);
    wasm_module_delete(module);
}

static wasm_trap_t* echo_reference(const wasm_val_vec_t* args, wasm_val_vec_t* results)
{
    check(args->size == 1 && results->size == 1, "echo callback signature");
    wasm_val_copy(&results->data[0], &args->data[0]);
    return NULL;
}

static wasm_trap_t* return_42(const wasm_val_vec_t* args, wasm_val_vec_t* results)
{
    check(args->size == 1 && results->size == 1, "host callback signature");
    results->data[0] = (wasm_val_t)WASM_I32_VAL(42);
    return NULL;
}

static void reflected_host_signature_uses_simple_types(wasm_store_t* store)
{
    wasm_module_t* module = module_from_wat(store, "ref_type_regressions");
    wasm_instance_t* instance = new_instance(store, module);
    wasm_extern_vec_t exports = instance_exports(instance);
    wasm_functype_t* echo_type = wasm_func_type(wasm_extern_as_func(exports.data[3]));
    wasm_functype_t* take_type = wasm_func_type(wasm_extern_as_func(exports.data[4]));
    check(wasm_valtype_kind(wasm_functype_params(echo_type)->data[0]) == WASM_ANYREF,
          "nullable concrete argument is reflected as anyref");
    check(wasm_valtype_heapkind(wasm_functype_params(echo_type)->data[0]) == WASM_HEAP_STRUCT,
          "nullable concrete argument has a simple heap kind");
    check(wasm_valtype_kind(wasm_functype_results(echo_type)->data[0]) == WASM_ANYREF,
          "nullable concrete result is reflected as anyref");
    check(wasm_valtype_heapkind(wasm_functype_results(echo_type)->data[0]) == WASM_HEAP_STRUCT,
          "nullable concrete result has a simple heap kind");
    check(wasm_valtype_kind(wasm_functype_params(take_type)->data[0]) == WASM_ANYREF,
          "non-null concrete argument is reflected as anyref");
    check(wasm_valtype_heapkind(wasm_functype_params(take_type)->data[0]) == WASM_HEAP_STRUCT,
          "non-null concrete argument has a simple heap kind");
    wasm_func_t* echo = wasm_func_new(store, echo_type, echo_reference);
    wasm_func_t* take = wasm_func_new(store, take_type, return_42);
    wasm_functype_delete(echo_type);
    wasm_functype_delete(take_type);
    check(echo != NULL && take != NULL, "construct hosts from reflected simple types");

    wasm_val_vec_t empty = WASM_EMPTY_VEC;
    wasm_val_t argument = WASM_INIT_VAL;
    wasm_val_vec_t args = { 1, &argument };
    wasm_trap_t* trap = wasm_func_call(wasm_extern_as_func(exports.data[2]), &empty, &args);
    check(trap == NULL && argument.of.ref != NULL, "make concrete struct reference");
    wasm_val_t result = WASM_INIT_VAL;
    wasm_val_vec_t results = { 1, &result };
    trap = wasm_func_call(take, &args, &results);
    check(trap == NULL && result.kind == WASM_I32 && result.of.i32 == 42,
          "pass non-null concrete argument to host");
    wasm_val_delete(&result);

    result = (wasm_val_t)WASM_INIT_VAL;
    trap = wasm_func_call(echo, &args, &results);
    check(trap == NULL && result.of.ref != NULL
              && wasm_ref_same(argument.of.ref, result.of.ref),
          "return concrete reference from callback");
    wasm_val_delete(&result);
    wasm_val_delete(&argument);

    argument = (wasm_val_t)WASM_INIT_VAL;
    argument.kind = WASM_ANYREF;
    result = (wasm_val_t)WASM_INIT_VAL;
    trap = wasm_func_call(echo, &args, &results);
    check(trap == NULL && result.of.ref == NULL,
          "nullable concrete callback round-trip");
    wasm_val_delete(&result);
    wasm_func_delete(take);
    wasm_func_delete(echo);
    wasm_extern_vec_delete(&exports);
    wasm_instance_delete(instance);
    wasm_module_delete(module);
}

static wasm_trap_t* no_op(const wasm_val_vec_t* args, wasm_val_vec_t* results)
{
    check(args->size == 0 && results->size == 0, "empty host callback signature");
    return NULL;
}

static void missing_canonical_type_info_is_rejected(wasm_store_t* store)
{
    wasm_module_t* module = module_from_wat(store, "ref_type_regressions");
    wasm_instance_t* instance = new_instance(store, module);
    wasm_extern_vec_t exports = instance_exports(instance);
    wasm_functype_t* host_type = wasm_functype_new_0_0();
    wasm_func_t* host = wasm_func_new(store, host_type, no_op);
    wasm_functype_delete(host_type);
    check(host != NULL, "construct host function without canonical type info");

    wasm_val_t argument = WASM_INIT_VAL;
    argument.kind = WASM_FUNCREF;
    argument.of.ref = wasm_func_as_ref(wasm_func_copy(host));
    wasm_val_vec_t args = { 1, &argument };
    wasm_val_t result = WASM_INIT_VAL;
    wasm_val_vec_t results = { 1, &result };
    wasm_trap_t* trap = wasm_func_call(wasm_extern_as_func(exports.data[1]), &args, &results);
    check(trap != NULL, "reject function without canonical type information");
    wasm_trap_delete(trap);
    wasm_val_delete(&argument);
    wasm_val_delete(&result);
    wasm_func_delete(host);
    wasm_extern_vec_delete(&exports);
    wasm_instance_delete(instance);
    wasm_module_delete(module);
}

int main(int argc, char** argv)
{
    check(argc == 2, "select one reference-type regression");
    wasm_engine_t* engine = wasm_engine_new();
    wasm_store_t* store = wasm_store_new(engine);
    if (strcmp(argv[1], "globaltype-simplification") == 0) {
        reflected_globaltype_uses_simple_type(store);
    } else if (strcmp(argv[1], "tabletype-simplification") == 0) {
        reflected_tabletype_uses_simple_type(store);
    } else if (strcmp(argv[1], "defined-funcref-roundtrip") == 0) {
        defined_funcref_roundtrip(store);
    } else if (strcmp(argv[1], "reflected-host-signature") == 0) {
        reflected_host_signature_uses_simple_types(store);
    } else if (strcmp(argv[1], "missing-type-info") == 0) {
        missing_canonical_type_info_is_rejected(store);
    } else {
        check(0, "unknown reference-type regression");
    }
    wasm_store_delete(store);
    wasm_engine_delete(engine);
    puts("PASS: reference-type regression");
    return 0;
}
