(module
  (type $T (struct (field i32)))
  (import "env" "t" (table 1 (ref null $T)))
)
