;; 2^48 pages, the largest maximum of a 64-bit memory, are 2^64 bytes.
(module
    (memory i64 1 0x1_0000_0000_0000)
    (data $d "\01\02\03\04\05\06\07\08")

    (func (export "size") (result i64) (memory.size))
    (func (export "grow") (param i64) (result i64) (memory.grow (local.get 0)))
    (func (export "load") (param i64) (result i64) (i64.load (local.get 0)))
    (func (export "store") (param i64 i64) (i64.store (local.get 0) (local.get 1)))
    (func (export "init") (param i64) (memory.init $d (local.get 0) (i32.const 0) (i32.const 8)))
    (func (export "fill") (param i64) (memory.fill (local.get 0) (i32.const 0x11) (i64.const 8)))
    (func (export "copy") (param i64 i64) (memory.copy (local.get 0) (local.get 1) (i64.const 8)))
)

(assert_return (invoke "size") (i64.const 1))
(assert_return (invoke "init" (i64.const 8)))
(assert_return (invoke "load" (i64.const 8)) (i64.const 0x0807060504030201))
(assert_return (invoke "store" (i64.const 0) (i64.const 0x0102030405060708)))
(assert_return (invoke "load" (i64.const 0)) (i64.const 0x0102030405060708))
(assert_return (invoke "copy" (i64.const 0xfff8) (i64.const 8)))
(assert_return (invoke "load" (i64.const 0xfff8)) (i64.const 0x0807060504030201))
(assert_return (invoke "fill" (i64.const 8)))
(assert_return (invoke "load" (i64.const 8)) (i64.const 0x1111111111111111))

(assert_trap (invoke "load" (i64.const 0xfff9)) "out of bounds memory access")
(assert_trap (invoke "store" (i64.const 0xfff9) (i64.const 0)) "out of bounds memory access")
(assert_trap (invoke "init" (i64.const 0xfff9)) "out of bounds memory access")
(assert_trap (invoke "fill" (i64.const 0xfff9)) "out of bounds memory access")
(assert_trap (invoke "copy" (i64.const 0) (i64.const 0xfff9)) "out of bounds memory access")

(assert_return (invoke "grow" (i64.const 1)) (i64.const 1))
(assert_return (invoke "load" (i64.const 8)) (i64.const 0x1111111111111111))
(assert_return (invoke "load" (i64.const 0x1fff8)) (i64.const 0))
