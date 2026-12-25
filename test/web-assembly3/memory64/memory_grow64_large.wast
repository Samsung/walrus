;; Page counts that need more than 32 bits, and the largest one that does not.
(module
    (memory i64 1)
    (func (export "grow") (param i64) (result i64) (memory.grow (local.get 0)))
    (func (export "grow_imm") (result i64) (memory.grow (i64.const 0x1_0000_0001)))
)

(assert_return (invoke "grow" (i64.const 0x1_0000_0000)) (i64.const -1))
(assert_return (invoke "grow" (i64.const 0x1_0000_0001)) (i64.const -1))
(assert_return (invoke "grow" (i64.const -1)) (i64.const -1))
(assert_return (invoke "grow_imm") (i64.const -1))
(assert_return (invoke "grow" (i64.const 0xffff_ffff)) (i64.const -1))
(assert_return (invoke "grow" (i64.const 1)) (i64.const 1))
