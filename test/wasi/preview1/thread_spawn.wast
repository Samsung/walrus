;; wasi-threads: each thread adds its start argument and thread id to shared counters,
;; and the main thread sleeps until every thread has finished.
;; The two modules differ only in where the shared memory comes from.

;; The module defines the shared memory.
(module
  (import "wasi" "thread-spawn" (func $thread_spawn (param i32) (result i32)))
  (memory 1 1 shared)

  ;; Addresses of the shared counters
  (global $finished i32 (i32.const 0))
  (global $arg_sum i32 (i32.const 4))
  (global $tid_sum i32 (i32.const 8))

  (func (export "wasi_thread_start") (param $tid i32) (param $arg i32)
    (drop (i32.atomic.rmw.add (global.get $arg_sum) (local.get $arg)))
    (drop (i32.atomic.rmw.add (global.get $tid_sum) (local.get $tid)))

    (drop (i32.atomic.rmw.add (global.get $finished) (i32.const 1)))
    (drop (memory.atomic.notify (global.get $finished) (i32.const -1)))
  )

  ;; Starts $n threads with the arguments 100, 200, ..., $n * 100.
  (func $spawn_threads (param $n i32) (result i32)
    (local $i i32)

    (loop $next
      (local.set $i (i32.add (local.get $i) (i32.const 1)))

      (if (i32.le_s (call $thread_spawn (i32.mul (local.get $i) (i32.const 100))) (i32.const 0))
        (then (return (i32.const -1))))

      (br_if $next (i32.lt_u (local.get $i) (local.get $n)))
    )

    (i32.const 0)
  )

  (func $wait_threads (param $n i32)
    (local $count i32)

    (loop $again
      (local.set $count (i32.atomic.load (global.get $finished)))

      (if (i32.lt_u (local.get $count) (local.get $n))
        (then
          ;; Returns at once if a thread finished after the load
          (drop (memory.atomic.wait32 (global.get $finished) (local.get $count) (i64.const -1)))
          (br $again)))
    )
  )

  (func (export "run") (param $n i32) (result i32)
    (if (i32.ne (call $spawn_threads (local.get $n)) (i32.const 0))
      (then (return (i32.const -1))))

    (call $wait_threads (local.get $n))
    (i32.const 0)
  )

  (func (export "arg_sum") (result i32)
    (i32.atomic.load (global.get $arg_sum))
  )

  (func (export "tid_sum") (result i32)
    (i32.atomic.load (global.get $tid_sum))
  )
)

(assert_return (invoke "run" (i32.const 8)) (i32.const 0))
;; 100 + 200 + ... + 800
(assert_return (invoke "arg_sum") (i32.const 3600))
;; 1 + 2 + ... + 8
(assert_return (invoke "tid_sum") (i32.const 36))

;; The shared memory is imported from "env".
(module
  (import "wasi" "thread-spawn" (func $thread_spawn (param i32) (result i32)))
  (import "env" "memory" (memory 1 1 shared))

  ;; Addresses of the shared counters
  (global $finished i32 (i32.const 0))
  (global $arg_sum i32 (i32.const 4))
  (global $tid_sum i32 (i32.const 8))

  (func (export "wasi_thread_start") (param $tid i32) (param $arg i32)
    (drop (i32.atomic.rmw.add (global.get $arg_sum) (local.get $arg)))
    (drop (i32.atomic.rmw.add (global.get $tid_sum) (local.get $tid)))

    (drop (i32.atomic.rmw.add (global.get $finished) (i32.const 1)))
    (drop (memory.atomic.notify (global.get $finished) (i32.const -1)))
  )

  ;; Starts $n threads with the arguments 100, 200, ..., $n * 100.
  (func $spawn_threads (param $n i32) (result i32)
    (local $i i32)

    (loop $next
      (local.set $i (i32.add (local.get $i) (i32.const 1)))

      (if (i32.le_s (call $thread_spawn (i32.mul (local.get $i) (i32.const 100))) (i32.const 0))
        (then (return (i32.const -1))))

      (br_if $next (i32.lt_u (local.get $i) (local.get $n)))
    )

    (i32.const 0)
  )

  (func $wait_threads (param $n i32)
    (local $count i32)

    (loop $again
      (local.set $count (i32.atomic.load (global.get $finished)))

      (if (i32.lt_u (local.get $count) (local.get $n))
        (then
          ;; Returns at once if a thread finished after the load
          (drop (memory.atomic.wait32 (global.get $finished) (local.get $count) (i64.const -1)))
          (br $again)))
    )
  )

  (func (export "run") (param $n i32) (result i32)
    (if (i32.ne (call $spawn_threads (local.get $n)) (i32.const 0))
      (then (return (i32.const -1))))

    (call $wait_threads (local.get $n))
    (i32.const 0)
  )

  (func (export "arg_sum") (result i32)
    (i32.atomic.load (global.get $arg_sum))
  )

  (func (export "tid_sum") (result i32)
    (i32.atomic.load (global.get $tid_sum))
  )
)

(assert_return (invoke "run" (i32.const 8)) (i32.const 0))
;; 100 + 200 + ... + 800
(assert_return (invoke "arg_sum") (i32.const 3600))
;; 1 + 2 + ... + 8
(assert_return (invoke "tid_sum") (i32.const 36))
