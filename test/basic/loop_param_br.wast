;; A br to a loop with parameters moves the new parameter values into
;; place first, and the jump after those moves must reach the loop start.
(module
  ;; The new parameter is a constant.
  (func (export "const") (result i32)
    (local $sum i32)
    i32.const 1
    loop $l (param i32) (result i32)
      local.get $sum
      i32.add
      local.tee $sum
      i32.const 30
      i32.ge_u
      if
        local.get $sum
        return
      end
      i32.const 10
      br $l
    end
  )

  ;; The new parameter is a local.
  (func (export "local") (param $x i32) (result i32)
    (local $sum i32)
    i32.const 1
    loop $l (param i32) (result i32)
      local.get $sum
      i32.add
      local.tee $sum
      i32.const 30
      i32.ge_u
      if
        local.get $sum
        return
      end
      local.get $x
      br $l
    end
  )

  ;; A value below the new parameter is discarded.
  (func (export "discard") (result i32)
    (local $sum i32)
    i32.const 1
    loop $l (param i32) (result i32)
      local.get $sum
      i32.add
      local.tee $sum
      i32.const 30
      i32.ge_u
      if
        local.get $sum
        return
      end
      i64.const 5
      i32.const 10
      br $l
    end
  )

  ;; The old parameter stays below the new one.
  (func (export "keep") (result i32)
    (local $i i32)
    block $out (result i32)
      i32.const 1
      loop $l (param i32) (result i32)
        local.get $i
        i32.const 1
        i32.add
        local.tee $i
        i32.const 3
        i32.ge_u
        br_if $out
        local.get $i
        i32.const 10
        i32.mul
        br $l
      end
    end
  )

  ;; Two parameters, the first one from a local.
  (func (export "fib") (param $n i32) (result i32)
    (local $a i32)
    (local $b i32)
    i32.const 0
    i32.const 1
    loop $l (param i32 i32) (result i32)
      local.set $b
      local.set $a
      local.get $n
      i32.eqz
      if
        local.get $a
        return
      end
      local.get $n
      i32.const 1
      i32.sub
      local.set $n
      local.get $b
      local.get $a
      local.get $b
      i32.add
      br $l
    end
  )

  ;; The br is in a block inside the loop.
  (func (export "nested") (result i32)
    (local $sum i32)
    i32.const 1
    loop $l (param i32) (result i32)
      local.get $sum
      i32.add
      local.set $sum
      block
        local.get $sum
        i32.const 30
        i32.ge_u
        br_if 0
        i32.const 10
        br $l
      end
      local.get $sum
    end
  )

  ;; br_table to the loop and to an outer block.
  (func (export "table") (param $x i32) (result i32)
    (local $sum i32)
    block $out (result i32)
      i32.const 1
      loop $l (param i32) (result i32)
        local.get $sum
        i32.add
        local.tee $sum
        i32.const 30
        i32.ge_u
        if
          local.get $sum
          return
        end
        i32.const 10
        local.get $x
        br_table $l $out $l
      end
    end
  )
)

(assert_return (invoke "const") (i32.const 31))
(assert_return (invoke "local" (i32.const 10)) (i32.const 31))
(assert_return (invoke "discard") (i32.const 31))
(assert_return (invoke "keep") (i32.const 20))
(assert_return (invoke "fib" (i32.const 10)) (i32.const 55))
(assert_return (invoke "nested") (i32.const 31))
(assert_return (invoke "table" (i32.const 0)) (i32.const 31))
(assert_return (invoke "table" (i32.const 1)) (i32.const 10))
(assert_return (invoke "table" (i32.const 7)) (i32.const 31))
