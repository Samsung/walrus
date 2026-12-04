#!/usr/bin/env python3

# Copyright 2026-present Samsung Electronics Co., Ltd.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

from __future__ import print_function

import sys

from argparse import ArgumentParser
from collections import Counter
from walrus_profile import read_function_names, read_profile


def fold(profile, names):
    functions = {first: index for index, first, _ in profile.functions}
    folded = Counter()
    stack = []

    for snapshot in profile.snapshots():
        stack = stack[:snapshot.keep] + snapshot.pushed
        frames = [names.get(functions[slot], 'func[%d]' % functions[slot]) for slot in stack] or ['[unknown]']
        folded[';'.join(frames)] += snapshot.instructions

    return folded


def main():
    parser = ArgumentParser(description='Convert a walrus profile into folded stacks for flame graph tools')
    parser.add_argument('profile', metavar='PATH',
                        help='profile written by a WALRUS_PROFILER build')
    parser.add_argument('--wasm', metavar='PATH',
                        help='module whose name section gives function names')
    parser.add_argument('-o', '--output', metavar='PATH',
                        help='output file (default: stdout)')
    args = parser.parse_args()

    profile = read_profile(args.profile)
    if not profile.has_feature('stack'):
        print('%s: no call stack records, record with WALRUS_PROFILE_FEATURES including stack' % args.profile)
        sys.exit(1)

    names = read_function_names(args.wasm) if args.wasm else {}
    output = open(args.output, 'w') if args.output else sys.stdout
    for stack, instructions in sorted(fold(profile, names).items()):
        output.write('%s %d\n' % (stack, instructions))


if __name__ == '__main__':
    main()
