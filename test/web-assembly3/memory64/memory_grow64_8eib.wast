;; Twice the new size does not fit in 64 bits.
(module
    (memory i64 1 0xffff_ffff_ffff)
    (func (export "grow_by_8EiB") (result i64) (memory.grow (i64.const 0x8000_0000_0000)))
)

(assert_return (invoke "grow_by_8EiB") (i64.const -1))
