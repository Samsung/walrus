# WASM benchmarks

## Compiling tests

It's recommened to run this step on your development machine, then copy them over SSH.

### Emscripten

```sh
emcmake cmake -DCMAKE_C_FLAGS=-O2 -GNinja -Bout/em && ninja -C out/em
```

### WASI-SDK

```sh
cmake -DCMAKE_C_COMPILER=/opt/wasi-sdk/bin/clang -DCMAKE_BUILD_TYPE=Release -GNinja -Bout/ws && ninja -C out/ws
```

## Benchmarking

This step only needs `nextbench.py`, the WASM files from the previous build step, and their corresponding expected output `.txt` files.  And Walrus, of course.

```sh
./nextbench.py --wasm_dir out/ws --expected_dir ./ctests/ -- ../../out/x86_64-linux-gnu/walrus | tee x64-jit.jsonl
```

`--wasm_dir` is the directory of WASM files from the [previous step](#compiling-tests).

`--expected_dir` is the directory with the expected stdout contents for each WASM test.  The expected naming scheme is `name.wasm` must have a matching `name.txt`.

## Output format

Benchmark output is JSONL, meaning one complete JSON object per line.

Here is one entry converted to regular JSON for readability:

```json
{
    "experiment": {
        "walrus": [
            "../../out/x86_64-linux-gnu/walrus",
            "--jit"
        ],
        "test": {
            "wasm": "out/pidigits.wasm",
            "expected_stdout": "5621537181112947474"
        }
    },
    "result": {
        "time_user": 2.155086,
        "rss_max": 17492
    }
}
```

Tests store both the path to the walrus binary and how it was invoked.  It's recommended to keep the binaries for each architecture on separate paths, which is what the included `analyze.py` script expects.

You can also add other arbitrary metadata, like the hostname of the machine a test ran on, when it was ran, or what the CPU load was.

Storing every benchmark measurement instead of only the minimum — or some other aggregate — gives more freedom to developers to analyze the data without having to re-run the benchmarks.

## Analyzing results

```sh
cat *.jsonl | \
sed \
    -e s/--jit/jit/ \
    -e s,out/,, \
    -e s,/walrus,, \
    -e s,test/wasmBenchmarker/ctests/wasm/,, | \
./analyze.py -o /dev/stdout -f md /dev/stdin
```

## Benchmarking multiple versions

Simply copy this directory somewhere outside your Walrus worktree.
