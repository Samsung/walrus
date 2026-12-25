;; Twice the new size does not fit in 64 bits. Where there is no room for 4 GiB
;; more, as on 32-bit platforms, growing by 8 EiB is not tried.
(module
    (memory $probe i64 1 0x1_0000_0000)
    (memory $large i64 1 0xffff_ffff_ffff)

    (func (export "grow_by_8EiB") (result i64)
        (if (i64.eq (memory.grow $probe (i64.const 0x1_0000)) (i64.const -1))
            (then (return (i64.const -1))))
        (memory.grow $large (i64.const 0x8000_0000_0000))
    )
)

(assert_return (invoke "grow_by_8EiB") (i64.const -1))
