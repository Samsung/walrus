;; A trap in an initializer expression must fail the instantiation.
(assert_trap
  (module
    (type $a (array (mut i64)))
    (global (ref $a) (array.new_default $a (i32.const 536870911))))
  "memory allocation failed")

(assert_trap
  (module
    (type $a (array (mut i64)))
    (table 1 (ref $a) (array.new_default $a (i32.const 536870911))))
  "memory allocation failed")

(assert_trap
  (module
    (type $a (array (mut i64)))
    (elem (ref $a) (array.new_default $a (i32.const 536870911))))
  "memory allocation failed")

;; A function stored in an imported table before the trap must not see
;; the unfinished element segment.
(module $M
  (type $t (func (result i32)))
  (table (export "table") 1 funcref)
  (func (export "call") (result i32) (call_indirect (type $t) (i32.const 0))))
(register "M" $M)

(assert_trap
  (module
    (type $t (func (result i32)))
    (type $a (array (mut i64)))
    (import "M" "table" (table 1 funcref))
    (table $arrays 2 (ref $a) (array.new_default $a (i32.const 3)))
    (elem (table 0) (i32.const 0) func $f)
    (elem $e (ref $a)
      (item (array.new_default $a (i32.const 5)))
      (item (array.new_default $a (i32.const 536870911))))
    (func $f (type $t)
      (table.init $arrays $e (i32.const 0) (i32.const 0) (i32.const 2))
      (array.len (table.get $arrays (i32.const 1)))))
  "memory allocation failed")

(assert_trap (invoke $M "call") "out of bounds table access")
