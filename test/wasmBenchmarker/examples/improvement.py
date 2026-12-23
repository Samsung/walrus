#!/usr/bin/env python3
# %%
import sys
from typing import Any

import pandas as pd
import json
from pathlib import Path
from argparse import ArgumentParser

# %%
parser = ArgumentParser()
parser.add_argument("old", metavar="old.jsonl", type=Path)
parser.add_argument("new", metavar="new.jsonl", type=Path)
parser.description="""
Compare before/after measurements
"""
args = parser.parse_args()

# %%
path_old, path_new = args.old, args.new

# %%
def load_df(p: Path)-> pd.DataFrame:
    with p.open() as f:
        return pd.json_normalize((json.loads(line) for line in f))

# %%
old, new = [load_df(p) for p in [path_old, path_new]]

# %%
def clean_df(df: pd.DataFrame) -> pd.DataFrame:
    df = df.drop(columns=["experiment.walrus","experiment.test.expected_stdout"])
    df["experiment.test.wasm"] = [Path(wasm_path).with_suffix("").name for wasm_path in df["experiment.test.wasm"]]
    return df

# %%
res_old, res_new = [clean_df(df).set_index(["experiment.test.wasm"]) for df in [old, new]]

# %%
ratio_old_new = res_old / res_new

# %%
ratio_old_new = ratio_old_new.rename(columns={"result.time_user":"time old/new", "result.rss_max": "RSS old/new"})

# %%
ratio_old_new.index = ratio_old_new.index.rename("test")

# %%
ratio_old_new.to_markdown(sys.stdout)
