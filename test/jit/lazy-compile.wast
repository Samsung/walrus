(module
  (func (export "a") (result i32) (loop) (i32.const 1))
  (func (export "b") (result i32) (loop) (i32.const 2))
  (func (export "c") (param i32) (result i32) (i32.div_u (i32.const 10) (local.get 0))))

(assert_return (invoke "a") (i32.const 1))
(assert_return (invoke "b") (i32.const 2))
(assert_return (invoke "c" (i32.const 2)) (i32.const 5))
(assert_return (invoke "c" (i32.const 5)) (i32.const 2))
(assert_return (invoke "c" (i32.const 1)) (i32.const 10))
(assert_trap (invoke "c" (i32.const 0)) "integer divide by zero")
(assert_return (invoke "a") (i32.const 1))
