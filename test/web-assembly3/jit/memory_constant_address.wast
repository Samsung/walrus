;; Accesses to constant addresses that end at 4 GiB or later.

(module
  (memory 1 65536)

  (func (export "i32.load8_u") (result i32) (i32.load8_u (i32.const 0xffffffff)))
  (func (export "i32.load16_u") (result i32) (i32.load16_u (i32.const 0xfffffffe)))
  (func (export "i32.load") (result i32) (i32.load (i32.const 0xfffffffc)))
  (func (export "i32.load_offset") (result i32) (i32.load offset=0xfffffffc (i32.const 0)))
  (func (export "i64.load") (result i64) (i64.load (i32.const 0xfffffff8)))
  (func (export "v128.load") (result v128) (v128.load (i32.const 0xfffffff0)))
  (func (export "i32.store") (i32.store (i32.const 0xfffffffc) (i32.const 1)))
  (func (export "i64.store") (i64.store (i32.const 0xfffffff8) (i64.const 1)))
)

(assert_trap (invoke "i32.load8_u") "out of bounds memory access")
(assert_trap (invoke "i32.load16_u") "out of bounds memory access")
(assert_trap (invoke "i32.load") "out of bounds memory access")
(assert_trap (invoke "i32.load_offset") "out of bounds memory access")
(assert_trap (invoke "i64.load") "out of bounds memory access")
(assert_trap (invoke "v128.load") "out of bounds memory access")
(assert_trap (invoke "i32.store") "out of bounds memory access")
(assert_trap (invoke "i64.store") "out of bounds memory access")

(module
  (memory i64 1 65537)

  (func (export "ends_at_4GiB") (result i32) (i32.load (i64.const 0xfffffffc)))
  (func (export "crosses_4GiB") (result i32) (i32.load (i64.const 0xfffffffe)))
)

(assert_trap (invoke "ends_at_4GiB") "out of bounds memory access")
(assert_trap (invoke "crosses_4GiB") "out of bounds memory access")
