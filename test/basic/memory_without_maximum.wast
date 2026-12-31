;; A memory without a maximum matches only imports without one.
(module $None
    (memory (export "memory") 1)
    (func (export "grow") (param i32) (result i32) (memory.grow (local.get 0)))
)
(register "None" $None)

(module (memory (import "None" "memory") 1))
(assert_unlinkable
    (module (memory (import "None" "memory") 1 65536))
    "incompatible import type"
)

;; An import without a maximum takes a memory with the largest one.
(module $Largest (memory (export "memory") 1 65536))
(register "Largest" $Largest)

(module (memory (import "Largest" "memory") 1))
(module (memory (import "Largest" "memory") 1 65536))
(assert_unlinkable
    (module (memory (import "Largest" "memory") 1 65535))
    "incompatible import type"
)

;; The addresses of a 32-bit memory end at 65536 pages.
(assert_return (invoke $None "grow" (i32.const 65536)) (i32.const -1))
(assert_return (invoke $None "grow" (i32.const -1)) (i32.const -1))
(assert_return (invoke $None "grow" (i32.const 1)) (i32.const 1))
