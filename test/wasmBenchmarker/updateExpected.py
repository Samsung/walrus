#!/usr/bin/env python3
import argparse
from pathlib import Path
import subprocess

parser = argparse.ArgumentParser()
parser.add_argument("walrus", type=Path)
parser.add_argument("wasm", type=Path, nargs="*")
args = parser.parse_args()

walrus = args.walrus
assert isinstance(walrus, Path)
for wasm in args.wasm:
    assert isinstance(wasm, Path)
    out_path = Path("ctests") / wasm.with_suffix(".txt").name
    with out_path.open("w") as out_file:
        cmdline = (walrus.as_posix(), "--jit", wasm.as_posix())
        print(*cmdline, ">", out_path)
        subprocess.run(cmdline, stdout=out_file).check_returncode()
