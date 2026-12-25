;; A memory without a maximum matches only imports without one.
(module $None (memory (export "memory") i64 1))
(register "None" $None)

(module (memory (import "None" "memory") i64 1))
(assert_unlinkable
    (module (memory (import "None" "memory") i64 1 0x1_0000_0000_0000))
    "incompatible import type"
)

;; An import without a maximum takes a memory with the largest one.
(module $Largest (memory (export "memory") i64 1 0x1_0000_0000_0000))
(register "Largest" $Largest)

(module (memory (import "Largest" "memory") i64 1))
(module (memory (import "Largest" "memory") i64 1 0x1_0000_0000_0000))
(assert_unlinkable
    (module (memory (import "Largest" "memory") i64 1 0xffff_ffff_ffff))
    "incompatible import type"
)
