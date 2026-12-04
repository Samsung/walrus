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

MAGIC = b'WPRF'
FORMAT_VERSION = 8
HEADER_RECORD = ord('H')
KEYFRAME_RECORD = ord('K')
LAYOUT_RECORD = ord('L')

ENTRY_NEXT_COUNT = 0
ENTRY_JUMP_COUNT = 1
ENTRY_NEXT_RUN = 2
ENTRY_JUMP_SAME = 3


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


class Reader:
    def __init__(self, data, pos):
        self.data = data
        self.pos = pos

    def read(self):
        value, self.pos = read_leb(self.data, self.pos)
        return value


class Snapshot:
    def __init__(self, id, instructions):
        self.id = id
        self.instructions = instructions
        self.entries = []
        self.pages = []
        self.keep = 0
        self.pushed = []


class Keyframe:
    def __init__(self):
        self.snapshots = []
        self.exits = []


class Profile:
    def __init__(self):
        self.version = None
        self.interval = None
        self.keyframe_interval = None
        self.page_shift = None
        self.features = []
        self.keyframes = []
        self.functions = []
        self.lengths = []
        self.memories = []

    def has_feature(self, name):
        return name in self.features

    def snapshots(self):
        for keyframe in self.keyframes:
            for snapshot in keyframe.snapshots:
                yield snapshot

    def exits(self):
        for keyframe in self.keyframes:
            for exit in keyframe.exits:
                yield exit


def read_keyframe(profile, reader):
    id = reader.read()
    keyframe = Keyframe()

    for _ in range(reader.read()):
        snapshot = Snapshot(id, reader.read())
        id += 1

        slot = 0
        count = 0
        remaining = reader.read()
        while remaining > 0:
            value = reader.read()
            tag = value & 3
            value >>= 2
            run = 1
            if tag == ENTRY_NEXT_COUNT:
                count = value
            elif tag == ENTRY_JUMP_COUNT:
                count = value
                slot += reader.read()
            elif tag == ENTRY_NEXT_RUN:
                run = value
            else:
                slot += value
            for _ in range(run):
                snapshot.entries.append((slot, count))
                slot += 1
            remaining -= run

        for _ in range(reader.read()):
            memory = reader.read()
            page = 0
            for _ in range(reader.read()):
                page += reader.read()
                snapshot.pages.append((memory, page, reader.read(), reader.read()))
                page += 1

        if profile.has_feature('stack'):
            snapshot.keep = reader.read()
            snapshot.pushed = [reader.read() for _ in range(reader.read())]

        keyframe.snapshots.append(snapshot)

    for _ in range(reader.read()):
        keyframe.exits.append((reader.read(), 'exception' if reader.read() else 'trap', reader.read(), reader.read()))

    profile.keyframes.append(keyframe)


def read_layout(profile, reader):
    functions, blocks, memories = reader.read(), reader.read(), reader.read()

    profile.functions = [(reader.read(), reader.read(), reader.read()) for _ in range(functions)]
    profile.lengths = [reader.read() for _ in range(blocks)]
    profile.memories = [(reader.read(), reader.read()) for _ in range(memories)]


FEATURE_BITS = (('memory', 1), ('exit', 2), ('stack', 4))


def read_header(profile, reader):
    profile.version = reader.read()
    profile.interval = reader.read()
    profile.keyframe_interval = reader.read()
    profile.page_shift = reader.read()
    features = reader.read()
    profile.features = ['block']
    for name, bit in FEATURE_BITS:
        if features & bit:
            profile.features.append(name)


def read_profile(path):
    with open(path, 'rb') as f:
        data = f.read()

    if data[:len(MAGIC)] != MAGIC:
        raise ValueError('%s: not a walrus profile' % path)

    profile = Profile()
    pos = len(MAGIC)
    while pos < len(data):
        tag = data[pos]
        length, pos = read_leb(data, pos + 1)
        reader = Reader(data, pos)
        if tag == HEADER_RECORD:
            read_header(profile, reader)
            if profile.version != FORMAT_VERSION:
                raise ValueError('%s: unsupported profile format %d' % (path, profile.version))
        elif profile.version is None:
            raise ValueError('%s: missing header record' % path)
        elif tag == KEYFRAME_RECORD:
            read_keyframe(profile, reader)
        elif tag == LAYOUT_RECORD:
            read_layout(profile, reader)
        else:
            raise ValueError('%s: unknown record %d at %d' % (path, tag, pos - 1))
        assert reader.pos == pos + length
        pos += length

    return profile
