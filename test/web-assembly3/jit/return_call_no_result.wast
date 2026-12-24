;; Code after a return call is reached only by branches, also when the call
;; has no results. The f64 argument must not share a variable with the i32
;; result of the block.

(module
  (type $set (func (param f64)))

  (global $i (export "i") (mut i32) (i32.const 0))
  (global $f (export "f") (mut f64) (f64.const 0))

  (table $t funcref (elem $set-f))
  (table $t64 i64 funcref (elem $set-f))

  (func $set-f (type $set) (global.set $f (local.get 0)))

  (func (export "call") (param i32 i32 f64)
    (block $b (result i32)
      (br_if $b (local.get 1) (local.get 0))
      (drop)
      (return_call $set-f (f64.add (local.get 2) (f64.const 1))))
    (global.set $i))

  (func (export "call-indirect") (param i32 i32 f64)
    (block $b (result i32)
      (br_if $b (local.get 1) (local.get 0))
      (drop)
      (return_call_indirect $t (type $set) (f64.add (local.get 2) (f64.const 1)) (i32.const 0)))
    (global.set $i))

  (func (export "call-indirect64") (param i32 i32 f64)
    (block $b (result i32)
      (br_if $b (local.get 1) (local.get 0))
      (drop)
      (return_call_indirect $t64 (type $set) (f64.add (local.get 2) (f64.const 1)) (i64.const 0)))
    (global.set $i))

  (func (export "call-ref") (param i32 i32 f64)
    (block $b (result i32)
      (br_if $b (local.get 1) (local.get 0))
      (drop)
      (return_call_ref $set (f64.add (local.get 2) (f64.const 1)) (ref.func $set-f)))
    (global.set $i))
)

(assert_return (invoke "call" (i32.const 0) (i32.const 10) (f64.const 1.5)))
(assert_return (get "f") (f64.const 2.5))
(assert_return (invoke "call" (i32.const 1) (i32.const 10) (f64.const 1.5)))
(assert_return (get "i") (i32.const 10))

(assert_return (invoke "call-indirect" (i32.const 0) (i32.const 20) (f64.const 2.5)))
(assert_return (get "f") (f64.const 3.5))
(assert_return (invoke "call-indirect" (i32.const 1) (i32.const 20) (f64.const 2.5)))
(assert_return (get "i") (i32.const 20))

(assert_return (invoke "call-indirect64" (i32.const 0) (i32.const 30) (f64.const 3.5)))
(assert_return (get "f") (f64.const 4.5))
(assert_return (invoke "call-indirect64" (i32.const 1) (i32.const 30) (f64.const 3.5)))
(assert_return (get "i") (i32.const 30))

(assert_return (invoke "call-ref" (i32.const 0) (i32.const 40) (f64.const 4.5)))
(assert_return (get "f") (f64.const 5.5))
(assert_return (invoke "call-ref" (i32.const 1) (i32.const 40) (f64.const 4.5)))
(assert_return (get "i") (i32.const 40))
