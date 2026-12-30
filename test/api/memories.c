#include <stdio.h>
#include <stdlib.h>

#include "wasm.h"
#include "wat.h"

static void check(int condition, const char* message)
{
    if (!condition) {
        fprintf(stderr, "FAIL: %s\n", message);
        exit(1);
    }
}

static wasm_module_t* new_module(wasm_store_t* store, const char* name)
{
    wasm_byte_vec_t binary;
    wasm_test_wat(&binary, name);
    wasm_module_t* module = wasm_module_new(store, &binary);
    wasm_byte_vec_delete(&binary);
    check(module != NULL, name);
    return module;
}

static wasm_memory_t* new_memory(wasm_store_t* store, uint32_t min, uint32_t max)
{
    wasm_limits_t limits = { min, max };
    wasm_memorytype_t* type = wasm_memorytype_new(&limits);
    wasm_memory_t* memory = wasm_memory_new(store, type);
    wasm_memorytype_delete(type);
    return memory;
}

static int links(wasm_store_t* store, const char* name, wasm_memory_t* memory)
{
    wasm_module_t* module = new_module(store, name);
    wasm_extern_t* externs[] = { wasm_memory_as_extern(memory) };
    wasm_extern_vec_t imports = WASM_ARRAY_VEC(externs);
    wasm_trap_t* trap = NULL;
    wasm_instance_t* instance = wasm_instance_new(store, module, &imports, &trap);
    if (instance) {
        wasm_instance_delete(instance);
    } else {
        wasm_trap_delete(trap);
    }
    wasm_module_delete(module);
    return instance != NULL;
}

static void check_maximum(wasm_store_t* store)
{
    wasm_memory_t* memory = new_memory(store, 1, wasm_limits_max_default);
    check(links(store, "memory_import", memory), "no maximum, imported without one");
    check(!links(store, "memory_import_maximum", memory), "no maximum, imported with one");
    check(!wasm_memory_grow(memory, 65536), "growing to 65537 pages");
    check(wasm_memory_grow(memory, 1) && wasm_memory_size(memory) == 2, "growing to 2 pages");
    wasm_memory_delete(memory);

    check(!new_memory(store, 65537, wasm_limits_max_default), "creating 65537 pages");
    check(!new_memory(store, 2, 1), "creating more pages than the maximum");
}

static void check_limits(const wasm_externtype_t* type, uint32_t max, const char* message)
{
    const wasm_limits_t* limits = wasm_memorytype_limits(wasm_externtype_as_memorytype_const(type));
    check(limits->min == 1 && limits->max == max, message);
}

static void check_import_limits(wasm_store_t* store, const char* name, uint32_t max)
{
    wasm_module_t* module = new_module(store, name);
    wasm_importtype_vec_t types;
    wasm_module_imports(module, &types);
    check(types.size == 1, "number of imports");
    check_limits(wasm_importtype_type(types.data[0]), max, "limits of an import");
    wasm_importtype_vec_delete(&types);
    wasm_module_delete(module);
}

static void check_export_limits(wasm_store_t* store)
{
    const uint32_t max[] = { 8, wasm_limits_max_default, wasm_limits_max_default };
    wasm_module_t* module = new_module(store, "memory_exports");
    wasm_exporttype_vec_t types;
    wasm_module_exports(module, &types);
    wasm_extern_vec_t imports = WASM_EMPTY_VEC;
    wasm_instance_t* instance = wasm_instance_new(store, module, &imports, NULL);
    check(instance != NULL, "instance with three memories");
    wasm_extern_vec_t externs;
    wasm_instance_exports(instance, &externs);
    check(types.size == 3 && externs.size == 3, "number of exports");
    for (size_t i = 0; i < 3; i++) {
        check_limits(wasm_exporttype_type(types.data[i]), max[i], "limits of an export");
        check(wasm_memory_max_size(wasm_extern_as_memory(externs.data[i])) == max[i], "maximum of an exported memory");
    }
    wasm_extern_vec_delete(&externs);
    wasm_exporttype_vec_delete(&types);
    wasm_instance_delete(instance);
    wasm_module_delete(module);
}

int main(void)
{
    wasm_engine_t* engine = wasm_engine_new();
    wasm_store_t* store = wasm_store_new(engine);
    check_maximum(store);
    check_import_limits(store, "memory_import", wasm_limits_max_default);
    check_import_limits(store, "memory_import_maximum", 65536);
    check_export_limits(store);
    wasm_store_delete(store);
    wasm_engine_delete(engine);
    return 0;
}
