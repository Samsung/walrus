(module
  (memory (export "a") 1 8)
  (memory (export "b") 1)
  ;; More pages than wasm_limits_t holds.
  (memory (export "c") i64 1 0x1_0000_0005)
)
