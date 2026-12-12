;; A try block can start at the label of a catch handler, and at a label
;; that is reached only by branches.

(module
  (tag $e)
  (tag $e-i64 (param i64))

  (func $throw (throw $e))

  (func $throw-if (param i32)
    (if (local.get 0) (then (throw $e))))

  ;; The inner handler reads a local that the inner try has set.
  (func (export "handler-local") (param i32) (result i32)
    (local $x i32)
    (try
      (do (call $throw))
      (catch_all
        (try
          (do
            (local.set $x (i32.add (local.get 0) (i32.const 1)))
            (call $throw))
          (catch_all
            (return (local.get $x))))))
    (i32.const -1))

  ;; The payload of the outer handler is the result after the inner try.
  (func (export "handler-payload") (param i64 i64) (result i64)
    (try (result i64)
      (do
        (i64.add (local.get 0) (i64.const 1))
        (throw $e-i64 (local.get 1)))
      (catch $e-i64
        (try
          (do (throw $e))
          (catch_all)))))

  ;; The try_table starts where a block ends that is left only by br_if.
  (func (export "branch-only") (param i32 i32 f32) (result i32)
    (block $b (result i32)
      (br_if $b (local.get 0) (local.get 1))
      (drop)
      (drop (f32.add (local.get 2) (f32.const 1)))
      (unreachable))
    (block $h
      (try_table (catch_all $h)
        (call $throw-if (local.get 1))))
    (i32.add (i32.const 1)))
)

(assert_return (invoke "handler-local" (i32.const 6)) (i32.const 7))
(assert_return (invoke "handler-payload" (i64.const 1) (i64.const 42)) (i64.const 42))
(assert_return (invoke "branch-only" (i32.const 41) (i32.const 1) (f32.const 2.5)) (i32.const 42))
