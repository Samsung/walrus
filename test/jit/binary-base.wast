(module
(func (export "test1") (result i64 i64) (local i64)
  i64.const 020030040050060070
  local.set 0
  i64.const 100200300400500600
  local.get 0
  i64.add
  local.tee 0
  i64.const 220330440550660770
  local.get 0
  i64.sub

  (; 120230340450560670, 100100100100100100 ;)
)

(func (export "test2") (param i64) (result i64)
   local.get 0
   i64.const 0x200000000
   i64.sub
   local.set 0

   i64.const 0x500000000
   local.get 0
   i64.add

   i64.const 0x600000000
   i64.xor
   local.set 0

   i64.const 0x1000000000
   local.get 0
   i64.or
   i64.const 0x3
   i64.or
   local.set 0

   i64.const 0x6
   local.get 0
   i64.xor
)
)

(assert_return (invoke "test1") (i64.const 120230340450560670) (i64.const 100100100100100100))
(assert_return (invoke "test2" (i64.const 0)) (i64.const 0x1500000005))
