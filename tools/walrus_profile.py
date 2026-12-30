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
FORMAT_VERSION = 1
HEADER_RECORD = ord('H')
SAMPLE_RECORD = ord('S')
LAYOUT_RECORD = ord('L')

FEATURE_BITS = (('memory', 1), ('stack', 2))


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


class Sample:
    def __init__(self, slot):
        self.slot = slot
        self.keep = 0
        self.pushed = []
        self.windows = []


class Profile:
    def __init__(self):
        self.version = None
        self.interval = None
        self.page_shift = None
        self.features = []
        self.samples = []
        self.functions = []
        self.lengths = []

    def has_feature(self, name):
        return name in self.features


def memory_accesses(profile):
    for sample in profile.samples:
        for slot, pages in sample.windows:
            if slot is None:
                continue
            weight = 1.0 / profile.lengths[slot]
            for memory, page, kind in pages:
                yield memory, page, kind, weight


def read_samples(profile, reader, end):
    while reader.pos < end:
        slot = reader.read()
        sample = Sample(slot - 1 if slot else None)

        if profile.has_feature('stack'):
            sample.keep = reader.read()
            sample.pushed = [reader.read() for _ in range(reader.read())]

        if profile.has_feature('memory'):
            for _ in range(reader.read()):
                window_slot = reader.read()
                pages = []
                for _ in range(reader.read()):
                    memory = reader.read()
                    for _ in range(reader.read()):
                        value = reader.read()
                        pages.append((memory, value >> 1, 'write' if value & 1 else 'read'))
                sample.windows.append((window_slot - 1 if window_slot else None, pages))

        profile.samples.append(sample)


def read_layout(profile, reader):
    functions, blocks = reader.read(), reader.read()

    profile.functions = [(reader.read(), reader.read(), reader.read()) for _ in range(functions)]
    profile.lengths = [reader.read() for _ in range(blocks)]


def read_header(profile, reader):
    profile.version = reader.read()
    if profile.version != FORMAT_VERSION:
        return
    profile.interval = reader.read()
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
        elif tag == SAMPLE_RECORD:
            read_samples(profile, reader, pos + length)
        elif tag == LAYOUT_RECORD:
            read_layout(profile, reader)
        else:
            raise ValueError('%s: unknown record %d at %d' % (path, tag, pos - 1))
        if reader.pos != pos + length:
            raise ValueError('%s: malformed record %d at %d' % (path, tag, pos - 1))
        pos += length

    return profile
