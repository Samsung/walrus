#!/usr/bin/env python3
# %%
import pathlib
import sys
from typing import Any, Final, Iterable, Iterator
import pandas as pd
import json
import argparse

# %%
FORMATS: Final = frozenset(
    {
        "csv",
        "json",
        "md",
        "xlsx",
        "xml",
    }
)

# %%
cmdself = sys.argv[0]
parser = argparse.ArgumentParser()
parser.add_argument("-o", "--output", type=pathlib.Path, required=True)
parser.add_argument("-f", "--format", type=str, choices=FORMATS, required=False)
parser.add_argument("jsonl", nargs="+", type=pathlib.Path)

parser.description = """
Calculates simple statistics from benchmark output.
"""

parser.epilog = f"""

Basic usage:
    {cmdself} -o results.xlsx *.jsonl

In a pipeline:
    grep aarch64 *.jsonl | {cmdself} -f md -o /dev/stdout /dev/stdin
"""


# %%
def load_all_jsonl(jsonl_paths: Iterable[pathlib.Path]) -> Iterator[Any]:
    for jsonl_path in jsonl_paths:
        with jsonl_path.open() as f:
            for line in f:
                row = json.loads(line)
                # convert list to hashable tuple
                row["experiment"]["walrus"] = tuple(row["experiment"]["walrus"])
                yield row


def write_results_xlsx(results_path: pathlib.Path, mins: pd.DataFrame):
    # write an XLSX file and fit columns to their contents
    with pd.ExcelWriter(results_path, engine="xlsxwriter") as writer:
        mins.to_excel(
            writer,
            index_label=["Walrus command line", "test file"],
            header=["user time (sec)", "max RSS (KiB)"],
        )
        for sheet in writer.sheets.values():
            sheet.autofit()


def write_results(
    results_path: pathlib.Path, mins: pd.DataFrame, extension: str | None = None
):
    if extension is None:
        extension = results_path.suffix.lower()
    match extension:
        case "xlsx":
            write_results_xlsx(results_path, mins)
        case "csv":
            mins.to_csv(results_path)
        case "md":
            mins.to_markdown(results_path)
        case "json":
            mins.to_json(results_path)
        case "xml":
            mins.to_xml(results_path)
        case _:
            raise NotImplementedError(f"{extension} output is not (yet) supported")


def main():
    args = parser.parse_args()
    print(args)
    jsonl_paths = args.jsonl
    results_path = args.output
    # convert the nested JSON into a tabular format
    df = pd.json_normalize(load_all_jsonl(jsonl_paths))
    # group by walrus path + arguments, then by WASM file, then get the minimum user time and RSS in each group
    mins = calc_mins(df)
    write_results(results_path, mins, extension=args.format)


def calc_mins(df: pd.DataFrame):
    mins = df.groupby(["experiment.walrus", "experiment.test.wasm"])[
        ["result.time_user", "result.rss_max"]
    ].min()
    return mins


# %%
if __name__ == "__main__":
    main()
