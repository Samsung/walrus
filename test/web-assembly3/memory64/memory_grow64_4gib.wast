;; A 32-bit platform has no room for 4 GiB more. Where there is room, address
;; 2^32 is not address 0.
(module
    (memory i64 1 0x1_0000_0000)
    (data (i64.const 0) "\01\02\03\04\05\06\07\08")

    (func (export "grow_by_4GiB") (result i64)
        (if (i64.ne (memory.grow (i64.const 0x1_0000)) (i64.const -1))
            (then (i64.store (i64.const 0x1_0000_0000) (i64.const -1))))
        (i64.load (i64.const 0))
    )
)

(assert_return (invoke "grow_by_4GiB") (i64.const 0x0807060504030201))
