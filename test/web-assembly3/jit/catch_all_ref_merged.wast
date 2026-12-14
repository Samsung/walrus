;; The exception reference of a catch_all_ref clause must reach throw_ref
;; when its block also gets a reference from a branch.

(module
  (tag $e (param i32))

  (func $throw (param i32) (throw $e (local.get 0)))

  (func (export "rethrow") (param $saved i32) (result i32)
    (local $x exnref)
    (local.set $x
      (block $first (result exnref)
        (try_table (catch_all_ref $first)
          (call $throw (i32.const 1)))
        (unreachable)))
    (block $outer (result i32)
      (try_table (catch $e $outer)
        (block $h (result exnref)
          (try_table (catch_all_ref $h)
            (if (local.get $saved) (then (br $h (local.get $x))))
            (call $throw (i32.const 2)))
          (unreachable))
        (throw_ref))
      (unreachable)))
)

(assert_return (invoke "rethrow" (i32.const 0)) (i32.const 2))
(assert_return (invoke "rethrow" (i32.const 1)) (i32.const 1))
