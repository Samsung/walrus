#!/usr/bin/env python3
import os
import sys
from typing import Any, Iterator, NewType
import subprocess
from pathlib import Path
from dataclasses import dataclass, asdict
import json
import argparse


@dataclass(frozen=True)
class Measurement:
    max_rss: int
    user_time: int


# use a list to let the user express arbitrary command lines,
# incudling but not limited to using wrappers like qemu-user
WalrusCmdline = NewType("WalrusCmdline", list[str])


def with_jit(walrus: WalrusCmdline) -> WalrusCmdline:
    r = walrus.copy()
    if "--jit" not in r:
        r.append("--jit")
    return WalrusCmdline(r)


@dataclass(frozen=True)
class TestCase:
    wasm: Path
    expected_stdout: str


@dataclass(frozen=True)
class Experiment:
    walrus: WalrusCmdline
    test: TestCase


@dataclass(frozen=True)
class Result:
    time_user: float
    rss_max: int


def perform(exp: Experiment) -> Result:
    proc = subprocess.Popen(
        exp.walrus + [exp.test.wasm.as_posix()], stdout=subprocess.PIPE, text=True
    )
    assert proc.stdout
    output = proc.stdout.read()
    assert isinstance(output, str)
    output = output.strip()
    expected_stdout = exp.test.expected_stdout
    if expected_stdout != output:
        raise AssertionError(f"{expected_stdout} != {output}", exp)

    _, status, rusage = os.wait4(proc.pid, 0)
    if status != 0:
        raise RuntimeError()

    return Result(
        rss_max=rusage.ru_maxrss,
        time_user=rusage.ru_utime,
    )


def load_tests(wasm_dir: Path, expected_dir: Path) -> Iterator[TestCase]:
    assert wasm_dir.is_dir
    assert expected_dir.is_dir
    for wasm in wasm_dir.glob("*.wasm"):
        expected_basename = wasm.with_suffix(".txt").name
        expected_path = expected_dir / expected_basename
        # manual edits can add/remove newline at end of file
        # better to just strip the string
        expected_stdout = expected_path.read_text().strip()
        yield TestCase(wasm, expected_stdout)


# json(l) dump can't handle Path, so we need this
def dict_with_path_conversion(items: list[tuple[str, Any]]) -> dict[str, Any]:
    ret: dict[str, Any] = dict()
    for k, v in items:
        if isinstance(v, Path):
            v = v.as_posix()
        ret[k] = v
    return ret


# cmdline = WalrusCmdline(["out/x86_64-linux-gnu/walrus"])
# cmdline = with_jit(cmdline)
# wasm_dir = Path("test/wasmBenchmarker/ctests/wasm/")
# samples = 10


def run(cmdline: WalrusCmdline, samples: int, wasm_dir: Path, expected_dir: Path):
    for _ in range(samples):
        for test in load_tests(wasm_dir, expected_dir):
            experiment = Experiment(cmdline, test)
            result = perform(experiment)
            # fingers crossed, this should be jsonl
            json.dump(
                {
                    "experiment": asdict(
                        experiment, dict_factory=dict_with_path_conversion
                    ),
                    "result": asdict(result),
                },
                sys.stdout,
            )
            print()
            sys.stdout.flush()


# run(cmdline, samples, wasm_dir)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--wasm_dir", type=Path, required=True)
    parser.add_argument("--expected_dir", type=Path, required=True)
    parser.add_argument("--samples", type=int, default=1)
    parser.add_argument("walrus_cmd", nargs="+", type=str)

    args = parser.parse_args()
    wasm_dir = args.wasm_dir
    cmdline = WalrusCmdline(args.walrus_cmd)
    expected_dir = args.expected_dir
    run(cmdline, 5, wasm_dir, expected_dir)


if __name__ == "__main__":
    main()
