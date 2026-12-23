;; Samsung/walrus#551: an exnref must keep reference payloads alive.
(module
  (import "spectest" "walrus_gc" (func $gc))
  (type $s (struct (field i32)))
  (tag $t (param (ref $s)))
  (global $e (mut exnref) (ref.null exn))
  (func $make (result (ref $s)) (struct.new $s (i32.const 42)))
  (func (export "throw")
    (block $h (result exnref)
      (try_table (catch_all_ref $h)
        (throw $t (call $make)))
      (unreachable))
    global.set $e)
  (func (export "check") (result i32)
    (local $i i32)
    ;; Only the exception reaches the struct when these collections run.
    (call $gc)
    (call $gc)
    ;; Reuse any storage the collections freed.
    (loop $l
      (drop (struct.new $s (i32.const 7)))
      (local.set $i (i32.add (local.get $i) (i32.const 1)))
      (br_if $l (i32.lt_u (local.get $i) (i32.const 1000))))
    (block $c (result (ref $s))
      (try_table (catch $t $c)
        (throw_ref (global.get $e)))
      (unreachable))
    (struct.get $s 0))
  (func (export "clear")
    (global.set $e (ref.null exn)))
  (func (export "gc")
    (call $gc)))

(assert_return (invoke "throw"))
(assert_return (invoke "check") (i32.const 42))

;; Release the exception and collect its payload before store teardown.
(assert_return (invoke "clear"))
(assert_return (invoke "gc"))
(assert_return (invoke "gc"))
