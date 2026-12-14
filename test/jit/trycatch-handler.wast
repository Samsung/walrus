;; A catch handler can start at a label that branches reach as well:
;; the last handler of a try is empty, or the handler starts with a loop.

(module
  (tag $i32 (param i32))
  (tag $other (param i32))
  (tag $i64 (param i64))
  (tag $f64 (param f64))

  (func $throw (param i32)
    (if (i32.eq (local.get 0) (i32.const 1)) (then (throw $i32 (i32.const 77))))
    (if (i32.eq (local.get 0) (i32.const 2)) (then (throw $other (i32.const 88))))
    (if (i32.eq (local.get 0) (i32.const 3)) (then (throw $i64 (i64.const 0x1122334455667788))))
    (if (i32.eq (local.get 0) (i32.const 4)) (then (throw $f64 (f64.const 2.5)))))

  (func (export "empty-handler") (param $c i32) (param $v i32) (result i32)
    (try (result i32)
      (do (call $throw (local.get $c)) (i32.add (local.get $v) (i32.const 1)))
      (catch $i32 (i32.add (i32.const 1000)))
      (catch $other)))

  (func (export "empty-handler-i64") (param $c i32) (param $v i64) (result i64)
    (try (result i64)
      (do (call $throw (local.get $c)) (i64.add (local.get $v) (i64.const 1)))
      (catch $i64)))

  (func (export "empty-handler-f64") (param $c i32) (param $v f64) (result f64)
    (try (result f64)
      (do (call $throw (local.get $c)) (f64.add (local.get $v) (f64.const 1)))
      (catch $f64)))

  (func (export "loop-handler") (param $c i32) (result i32) (local $n i32)
    (try (result i32)
      (do (call $throw (local.get $c)) (i32.const 0))
      (catch $i32
        (loop $l (param i32) (result i32)
          (i32.add (i32.const 1))
          (local.set $n (i32.add (local.get $n) (i32.const 1)))
          (br_if $l (i32.lt_u (local.get $n) (i32.const 3)))))))

  (func (export "loop-handlers") (param $c i32) (param $n i32) (result i32)
    (try (result i32)
      (do (call $throw (local.get $c)) (i32.const 0))
      (catch $i32
        (loop $l (param i32) (result i32)
          (i32.add (i32.const 1))
          (local.set $n (i32.sub (local.get $n) (i32.const 1)))
          (br_if $l (local.get $n))))
      (catch $other
        (loop $l (param i32) (result i32)
          (i32.add (i32.const 2))
          (local.set $n (i32.sub (local.get $n) (i32.const 1)))
          (br_if $l (local.get $n))))
      (catch $f64
        (loop $l (param f64) (result i32)
          (br $l)))))
)

(assert_return (invoke "empty-handler" (i32.const 0) (i32.const 41)) (i32.const 42))
(assert_return (invoke "empty-handler" (i32.const 1) (i32.const 41)) (i32.const 1077))
(assert_return (invoke "empty-handler" (i32.const 2) (i32.const 41)) (i32.const 88))
(assert_return (invoke "empty-handler-i64" (i32.const 0) (i64.const 41)) (i64.const 42))
(assert_return (invoke "empty-handler-i64" (i32.const 3) (i64.const 41)) (i64.const 0x1122334455667788))
(assert_return (invoke "empty-handler-f64" (i32.const 0) (f64.const 41)) (f64.const 42))
(assert_return (invoke "empty-handler-f64" (i32.const 4) (f64.const 41)) (f64.const 2.5))
(assert_return (invoke "loop-handler" (i32.const 0)) (i32.const 0))
(assert_return (invoke "loop-handler" (i32.const 1)) (i32.const 80))
(assert_return (invoke "loop-handlers" (i32.const 0) (i32.const 3)) (i32.const 0))
(assert_return (invoke "loop-handlers" (i32.const 1) (i32.const 3)) (i32.const 80))
(assert_return (invoke "loop-handlers" (i32.const 2) (i32.const 3)) (i32.const 94))
