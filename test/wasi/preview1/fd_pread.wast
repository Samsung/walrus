(module
  (import "wasi_snapshot_preview1" "path_open" (func $path_open (param i32 i32 i32 i32 i32 i64 i64 i32 i32) (result i32)))
  (import "wasi_snapshot_preview1" "fd_pread" (func $fd_pread (param i32 i32 i32 i64 i32) (result i32)))
  (import "wasi_snapshot_preview1" "fd_tell" (func $fd_tell (param i32 i32) (result i32)))
  (import "wasi_snapshot_preview1" "fd_close" (func $fd_close (param i32) (result i32)))

  (memory 1)

  (export "memory" (memory 0))

  ;; File path.
  (data (i32.const 300) "./text.txt")

  (func (export "test_pread") (result i32)
    (local $fd i32)
    (local $errno i32)
    (local $tell_errno i32)

    ;; Open the test file.
    i32.const 3       ;; First preopened directory.
    i32.const 0       ;; No lookup flags.
    i32.const 300     ;; Pointer to the file path.
    i32.const 10      ;; Length of "./text.txt".
    i32.const 0       ;; No open flags.
    i64.const 38      ;; FD_READ (2) | FD_SEEK (4) | FD_TELL (32)
    i64.const 0
    i32.const 0       ;; No file descriptor flags.
    i32.const 0       ;; Store the opened fd at memory[0].
    call $path_open

    local.set $errno

    ;; Return immediately if path_open failed.
    local.get $errno
    if
      local.get $errno
      return
    end

    ;; Load the opened file descriptor.
    i32.const 0
    i32.load
    local.set $fd

    ;; Create one iovec at memory[100].
    ;;
    ;; iovec.buf     = 400
    ;; iovec.buf_len = 4
    i32.const 100
    i32.const 400
    i32.store

    i32.const 104
    i32.const 4
    i32.store

    ;; fd_pread(
    ;;   fd,
    ;;   iovs = 100,
    ;;   iovs_len = 1,
    ;;   offset = 1,
    ;;   nread = 200
    ;; )
    local.get $fd
    i32.const 100
    i32.const 1
    i64.const 1
    i32.const 200
    call $fd_pread

    local.set $errno

    ;; Query the file position (stored at memory[600]) before closing.
    local.get $fd
    i32.const 600
    call $fd_tell
    local.set $tell_errno

    ;; Close the file descriptor.
    local.get $fd
    call $fd_close
    drop

    ;; Return the errno if fd_pread failed.
    local.get $errno
    if
      local.get $errno
      return
    end

    ;; Verify that exactly 4 bytes were read.
    i32.const 200
    i32.load
    i32.const 4
    i32.ne

    if
      i32.const 1
      return
    end

    ;; Verify that the read bytes match "ello" (0x6f6c6c65 in little-endian).
    i32.const 400
    i32.load
    i32.const 0x6f6c6c65
    i32.ne

    if
      i32.const 2
      return
    end

    ;; fd_pread must not move the file position.
    local.get $tell_errno
    if
      local.get $tell_errno
      return
    end

    i32.const 600
    i64.load
    i64.const 0
    i64.ne

    if
      i32.const 3
      return
    end

    ;; Success.
    i32.const 0
  )
)

(assert_return (invoke "test_pread") (i32.const 0))
