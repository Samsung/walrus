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


def read_leb(data, pos):
    result = shift = 0
    while True:
        byte = data[pos]
        pos += 1
        result |= (byte & 0x7f) << shift
        shift += 7
        if byte < 0x80:
            return result, pos


def read_function_names(path):
    with open(path, 'rb') as f:
        data = f.read()

    names = {}
    pos = 8
    while pos < len(data):
        section = data[pos]
        size, pos = read_leb(data, pos + 1)
        end = pos + size

        length, start = read_leb(data, pos)
        if section == 0 and data[start:start + length] == b'name':
            pos = start + length
            while pos < end:
                subsection = data[pos]
                size, pos = read_leb(data, pos + 1)
                if subsection == 1:
                    count, entry = read_leb(data, pos)
                    for _ in range(count):
                        index, entry = read_leb(data, entry)
                        length, entry = read_leb(data, entry)
                        names[index] = data[entry:entry + length].decode('utf-8', 'replace')
                        entry += length
                pos += size
        pos = end

    return names


class Profile:
    def __init__(self):
        self.header = {}
        self.counts = Counter()
        self.skipped = Counter()
        self.lengths = {}
        self.functions = []
        self.snapshots = []


def read_profile(path):
    profile = Profile()
    stack = []

    with open(path) as f:
        lines = iter(f.readlines())

    for line in lines:
        fields = line.split()
        if not fields:
            continue

        kind = fields[0]
        if kind == 'snapshot':
            instructions, entries, pages = int(fields[2]), int(fields[3]), int(fields[4])
            for _ in range(entries):
                slot, count = next(lines).split()
                profile.counts[int(slot)] += int(count)
            while pages > 0:
                count = int(next(lines).split()[3])
                for _ in range(count):
                    next(lines)
                pages -= count
            profile.snapshots.append([instructions, stack, len(stack)])
        elif kind == 'stack':
            keep = int(fields[1])
            pushed = [int(slot) for slot in next(lines).split()] if int(fields[2]) else []
            stack = stack[:keep] + pushed
            profile.snapshots[-1][1:] = [stack, keep]
        elif kind == 'exit':
            profile.skipped[int(fields[3])] += int(fields[4])
        elif kind == 'function':
            profile.functions.append((int(fields[1]), int(fields[2]), int(fields[3])))
        elif kind == 'block':
            profile.lengths[int(fields[1])] = int(fields[2])
        elif kind not in ('keyframe', 'layout', 'memory', 'end'):
            profile.header[kind] = fields[1:]

    return profile


def collect_calls(snapshots):
    calls = {}

    for instructions, stack, keep in snapshots:
        for depth, edge in enumerate(zip(stack, stack[1:])):
            if edge not in calls:
                calls[edge] = [0, 0]
            if depth + 1 >= keep:
                calls[edge][0] += 1
        for edge in set(zip(stack, stack[1:])):
            calls[edge][1] += instructions

    return calls


def write_callgrind(output, profile, names, command, wasm):
    def function_name(first):
        return names.get(index_of[first], 'func[%d]' % index_of[first])

    index_of = {first: index for index, first, _ in profile.functions}
    calls = collect_calls(profile.snapshots)
    costs = {slot: count * profile.lengths[slot] - profile.skipped[slot] for slot, count in profile.counts.items()}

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
    if int(profile.header['walrus-profile'][0]) < 6:
        print('%s: profile format 6 or later is required' % args.profile)
        sys.exit(1)

    names = read_function_names(args.wasm) if args.wasm else {}
    output = open(args.output, 'w') if args.output else sys.stdout
    write_callgrind(output, profile, names, args.profile, args.wasm or '???')


if __name__ == '__main__':
    main()
