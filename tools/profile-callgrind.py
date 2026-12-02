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


def collect_costs(profile):
    counts = Counter()
    skipped = Counter()

    for snapshot in profile.snapshots():
        for slot, count in snapshot.entries:
            counts[slot] += count
    for _, _, slot, instructions in profile.exits():
        skipped[slot] += instructions

    return {slot: count * profile.lengths[slot] - skipped[slot] for slot, count in counts.items()}


def collect_calls(profile):
    calls = {}
    stack = []

    for snapshot in profile.snapshots():
        stack = stack[:snapshot.keep] + snapshot.pushed
        for depth, edge in enumerate(zip(stack, stack[1:])):
            if edge not in calls:
                calls[edge] = [0, 0]
            if depth + 1 >= snapshot.keep:
                calls[edge][0] += 1
        for edge in set(zip(stack, stack[1:])):
            calls[edge][1] += snapshot.instructions

    return calls


def write_callgrind(output, profile, names, command, wasm):
    def function_name(first):
        return names.get(index_of[first], 'func[%d]' % index_of[first])

    index_of = {first: index for index, first, _ in profile.functions}
    calls = collect_calls(profile)
    costs = collect_costs(profile)

    output.write('# callgrind format\n')
    output.write('version: 1\n')
    output.write('creator: walrus profile-callgrind.py\n')
    output.write('cmd: %s\n' % command)
    output.write('positions: line\n')
    output.write('events: Ir\n')
    output.write('summary: %d\n' % sum(costs.values()))

    for _, first, blocks in profile.functions:
        slots = [slot for slot in range(first, first + blocks) if costs.get(slot)]
        edges = sorted((callee, value) for (caller, callee), value in calls.items() if caller == first)
        if not slots and not edges:
            continue

        output.write('\nfl=%s\n' % wasm)
        output.write('fn=%s\n' % function_name(first))
        for slot in slots:
            output.write('%d %d\n' % (slot, costs[slot]))
        for callee, (count, inclusive) in edges:
            output.write('cfn=%s\n' % function_name(callee))
            output.write('calls=%d %d\n' % (count, callee))
            output.write('%d %d\n' % (first, inclusive))


def main():
    parser = ArgumentParser(description='Convert a walrus profile into callgrind format for KCachegrind and callgrind_annotate')
    parser.add_argument('profile', metavar='PATH',
                        help='profile written by a WALRUS_PROFILER build')
    parser.add_argument('--wasm', metavar='PATH',
                        help='module whose name section gives function names')
    parser.add_argument('-o', '--output', metavar='PATH',
                        help='output file (default: stdout)')
    args = parser.parse_args()

    profile = read_profile(args.profile)
    names = read_function_names(args.wasm) if args.wasm else {}
    output = open(args.output, 'w') if args.output else sys.stdout
    write_callgrind(output, profile, names, args.profile, args.wasm or '???')


if __name__ == '__main__':
    main()
