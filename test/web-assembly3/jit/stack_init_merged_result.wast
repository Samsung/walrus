;; The normal path carries the try_table parameter to the result block.
;; The catch handler must load the tag payload into the same variable.
(module
  (tag $tag (param i32))

  (func (export "test") (param $should-throw i32) (result i32)
    (block $result (result i32)
      (i32.const 0)
      (try_table (param i32) (result i32) (catch $tag $result)
        (if (local.get $should-throw)
          (then (throw $tag (i32.const 42)))))))
)

(assert_return (invoke "test" (i32.const 0)) (i32.const 0))
(assert_return (invoke "test" (i32.const 1)) (i32.const 42))
