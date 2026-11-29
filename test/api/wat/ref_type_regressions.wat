(module
  (type $F (func (param i32) (result i32)))
  (type $T (struct (field i32)))
  (func $increment (type $F) (param i32) (result i32)
    local.get 0
    i32.const 1
    i32.add)
  (elem declare func $increment)
  (func (export "make_function") (result (ref $F))
    ref.func $increment)
  (func (export "call_function") (param (ref $F)) (result i32)
    i32.const 41
    local.get 0
    call_ref $F)
  (func (export "make_struct") (result (ref $T))
    i32.const 42
    struct.new $T)
  (func (export "echo_struct") (param (ref null $T)) (result (ref null $T))
    local.get 0)
  (func (export "take_struct") (param (ref $T)) (result i32)
    local.get 0
    struct.get $T 0)
)
