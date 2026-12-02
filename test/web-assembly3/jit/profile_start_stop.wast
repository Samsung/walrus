(module
  (import "walrus" "profile_start" (func $start))
  (import "walrus" "profile_stop" (func $stop))
  (tag $e (param i32))

  (func $fib (param $n i32) (result i32)
    (if (result i32) (i32.lt_u (local.get $n) (i32.const 2))
      (then (local.get $n))
      (else
        (i32.add
          (call $fib (i32.sub (local.get $n) (i32.const 1)))
          (call $fib (i32.sub (local.get $n) (i32.const 2)))))))

  (func $toggle (param $n i32) (result i32)
    (if (i32.eq (local.get $n) (i32.const 7)) (then (call $start)))
    (if (i32.eq (local.get $n) (i32.const 4)) (then (call $stop)))
    (if (result i32) (i32.lt_u (local.get $n) (i32.const 2))
      (then (local.get $n))
      (else
        (i32.add
          (call $toggle (i32.sub (local.get $n) (i32.const 1)))
          (call $toggle (i32.sub (local.get $n) (i32.const 2)))))))

  (func $thrower (param $n i32) (result i32)
    (call $start)
    (if (i32.eq (i32.and (local.get $n) (i32.const 3)) (i32.const 0))
      (then (call $stop) (throw $e (local.get $n))))
    (call $stop)
    (local.get $n))

  (func (export "loop") (param $n i32) (result i32)
    (local $i i32) (local $acc i32)
    (block $done
      (loop $next
        (br_if $done (i32.ge_u (local.get $i) (local.get $n)))
        (if (i32.eq (local.get $i) (i32.div_u (local.get $n) (i32.const 3))) (then (call $start)))
        (if (i32.eq (local.get $i) (i32.div_u (i32.mul (local.get $n) (i32.const 2)) (i32.const 3))) (then (call $stop)))
        (local.set $acc (i32.add (local.get $acc) (call $fib (i32.const 12))))
        (local.set $i (i32.add (local.get $i) (i32.const 1)))
        (br $next)))
    (local.get $acc))

  (func (export "toggle") (param $n i32) (result i32)
    (call $toggle (local.get $n)))

  (func (export "catch") (param $n i32) (result i32)
    (local $i i32) (local $acc i32)
    (block $done
      (loop $next
        (br_if $done (i32.ge_u (local.get $i) (local.get $n)))
        (local.set $acc (i32.add (local.get $acc)
          (block $h (result i32)
            (try_table (result i32) (catch $e $h)
              (call $thrower (local.get $i))))))
        (local.set $i (i32.add (local.get $i) (i32.const 1)))
        (br $next)))
    (local.get $acc))
)
(assert_return (invoke "loop" (i32.const 300)) (i32.const 43200))
(assert_return (invoke "toggle" (i32.const 22)) (i32.const 17711))
(assert_return (invoke "catch" (i32.const 100)) (i32.const 4950))
