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

int main(void)
{
    wasm_engine_t* engine = wasm_engine_new();
    wasm_store_t* store = wasm_store_new(engine);
    check_maximum(store);
    wasm_store_delete(store);
    wasm_engine_delete(engine);
    return 0;
}
