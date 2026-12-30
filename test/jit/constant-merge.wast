(module
  ;; int f(int sel, int x)
  ;; {
  ;;     int v = x;        // X
  ;;     if (sel == 0)
  ;;         goto B;
  ;;     if (sel == 1)
  ;;         goto C;
  ;;     v = 255;          // V1: reaches A and B
  ;;     if (sel == 2)
  ;;         goto A;
  ;;     goto B;
  ;; C:
  ;;     v = 255;          // V2: reaches only A
  ;;     goto A;
  ;; B:
  ;;     return v + 100;   // v is X or V1
  ;; A:
  ;;     return v;         // v is V1 or V2, always 255
  ;; }
  (func (export "f") (param $sel i32) (param $x i32) (result i32)
    (local $v i32)

    ;; Fill the constant slots shared by the function, so that
    ;; each (i32.const 255) below is a separate constant.
    (drop (i32.add (i32.const 1001) (i32.const 1001)))
    (drop (i32.add (i32.const 1002) (i32.const 1002)))
    (drop (i32.add (i32.const 1003) (i32.const 1003)))
    (drop (i32.add (i32.const 1004) (i32.const 1004)))
    (drop (i32.add (i32.const 1005) (i32.const 1005)))
    (drop (i32.add (i32.const 1006) (i32.const 1006)))

    (local.set $v (local.get $x))
    (block $A
      (block $B
        (block $C
          (br_if $B (i32.eqz (local.get $sel)))
          (br_if $C (i32.eq (local.get $sel) (i32.const 1)))
          (local.set $v (i32.const 255))
          (br_if $A (i32.eq (local.get $sel) (i32.const 2)))
          (br $B))
        (local.set $v (i32.const 255))
        (br $A))
      (return (i32.add (local.get $v) (i32.const 100))))
    (local.get $v)))

(assert_return (invoke "f" (i32.const 0) (i32.const 7)) (i32.const 107))
(assert_return (invoke "f" (i32.const 1) (i32.const 7)) (i32.const 255))
(assert_return (invoke "f" (i32.const 2) (i32.const 7)) (i32.const 255))
(assert_return (invoke "f" (i32.const 3) (i32.const 7)) (i32.const 355))
