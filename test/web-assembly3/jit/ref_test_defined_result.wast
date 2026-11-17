;; The result of a defined ref.test and the caught payload must merge as i32.
(module
  (type $struct (struct))
  (tag $tag (param i32))

  (func (export "test") (param $should-throw i32) (result i32)
    (block $result (result i32)
      (ref.test (ref $struct) (ref.null any))
      (try_table (param i32) (result i32) (catch $tag $result)
        (if (local.get $should-throw)
          (then (throw $tag (i32.const 42)))))))
)

(assert_return (invoke "test" (i32.const 0)) (i32.const 0))
(assert_return (invoke "test" (i32.const 1)) (i32.const 42))
