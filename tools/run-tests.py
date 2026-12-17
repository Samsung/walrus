#!/usr/bin/env python3

# Copyright 2018-present Samsung Electronics Co., Ltd.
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

import os
import traceback
import sys
import time
import re
import fnmatch
import platform
import tarfile
import socket
import asyncio

from argparse import ArgumentParser
from difflib import unified_diff
from glob import glob
from os.path import abspath, basename, dirname, join, relpath
from shutil import copy
from subprocess import PIPE, Popen, run, CalledProcessError, DEVNULL
from urllib.request import urlretrieve, HTTPError

PROJECT_SOURCE_DIR = dirname(dirname(abspath(__file__)))
DEFAULT_WALRUS = join(PROJECT_SOURCE_DIR, 'walrus')

COLOR_RED = '\033[31m'
COLOR_GREEN = '\033[32m'
COLOR_YELLOW = '\033[33m'
COLOR_BLUE = '\033[34m'
COLOR_PURPLE = '\033[35m'
COLOR_RESET = '\033[0m'

RUNNERS = {}
DEFAULT_RUNNERS = []
JIT_EXCLUDE_FILES = []
jit = False
jit_no_reg_alloc = False
jit_eager = False
web_assembly3 = False


class runner(object):

    def __init__(self, suite, default=False):
        self.suite = suite
        self.default = default

    def __call__(self, fn):
        RUNNERS[self.suite] = fn
        if self.default:
            DEFAULT_RUNNERS.append(self.suite)
        return fn


def _run_network_tests(engine, files, is_fail, mapdir="./", args=None):
    fails = 0
    if (jit or jit_no_reg_alloc) and ('udp_receive' in JIT_EXCLUDE_FILES or
                                      'udp_send' in JIT_EXCLUDE_FILES):
        return 2
    subprocess_args = qemu + [engine, "--mapdirs", mapdir, "/var"]
    if jit or jit_no_reg_alloc:
        subprocess_args.append("--jit")
    if jit_no_reg_alloc:
        subprocess_args.append("--jit-no-reg-alloc")
    if web_assembly3:
        subprocess_args.append("--enable-web-assembly3")

    try:

        async def network(receive_args, send_args):
            readline_limit = 0
            receive = await asyncio.create_subprocess_exec(
                *receive_args, stdout=asyncio.subprocess.PIPE,
                stderr=asyncio.subprocess.STDOUT)
            while True:
                if readline_limit >= 10000:
                    return (1, 1)
                line = await receive.stdout.readline()
                if "listening on 127.0.0.1:12345" in line.decode():
                    break
                readline_limit += 1

            send = await asyncio.create_subprocess_exec(
                *send_args, stdout=asyncio.subprocess.PIPE,
                stderr=asyncio.subprocess.STDOUT)
            await send.wait()
            await receive.wait()
            return (receive.returncode, send.returncode)

        receive_file = [x for x in files if ("receive" in x)]
        send_file = [x for x in files if ("send" in x)]
        returncodes = asyncio.run(
            network(subprocess_args + receive_file,
                    subprocess_args + send_file))
        if returncodes[0] == returncodes[1] and returncodes[0] == 0:
            returncode = 0
        else:
            returncode = 1
    except CalledProcessError as e:
        returncode = e.returncode

    if is_fail and returncode or not is_fail and not returncode:
        print('%sOK: %s%s' % (COLOR_GREEN, files[1], COLOR_RESET))
        print('%sOK: %s%s' % (COLOR_GREEN, files[0], COLOR_RESET))
    else:
        print('%sFAIL(%d): %s%s' %
              (COLOR_RED, returncode, files[0], COLOR_RESET))
        print('%sFAIL(%d): %s%s' %
              (COLOR_RED, returncode, files[1], COLOR_RESET))
        fails += 2

    return fails


def _run_wast_tests(engine, files, is_fail, mapdir="./", args=None):
    fails = 0
    for file in files:
        if jit or jit_no_reg_alloc:
            filename = os.path.basename(file)
            if filename in JIT_EXCLUDE_FILES:
                continue
        subprocess_args = qemu + [engine, "--mapdirs", mapdir, "/var"]
        if jit or jit_no_reg_alloc:
            subprocess_args.append("--jit")
        if jit_no_reg_alloc:
            subprocess_args.append("--jit-no-reg-alloc")
        if jit_eager:
            subprocess_args.append("--jit-eager")
        if web_assembly3:
            subprocess_args.append("--enable-web-assembly3")
        if args:
            subprocess_args.append("--args")
        subprocess_args.append(file)
        if args:
            subprocess_args.extend(args)

        if len(qemu) == 0:
            proc = Popen(subprocess_args, stdout=PIPE, stderr=PIPE)
            out, _ = proc.communicate()
            returncode = proc.returncode
        else:
            try:
                run(subprocess_args, check=True, stdout=PIPE, stderr=PIPE)
                returncode = 0
                out = ""
            except CalledProcessError as e:
                returncode = e.returncode
                out = e.stdout.decode('utf-8') + e.stderr.decode('utf-8')

        if is_fail and returncode or not is_fail and not returncode:
            print('%sOK: %s%s' % (COLOR_GREEN, file, COLOR_RESET))
        else:
            print('%sFAIL(%d): %s%s' %
                  (COLOR_RED, returncode, file, COLOR_RESET))
            print(out)
            fails += 1

    return fails


@runner('basic-tests', default=True)
def run_basic_tests(engine):
    TEST_DIR = join(PROJECT_SOURCE_DIR, 'test', 'basic')

    print('Running basic tests:')
    xpass = glob(join(TEST_DIR, '*.wast'))
    xpass_result = _run_wast_tests(engine, xpass, False)

    tests_total = len(xpass)
    fail_total = xpass_result
    print('TOTAL: %d' % (tests_total))
    print('%sPASS : %d%s' %
          (COLOR_GREEN, tests_total - fail_total, COLOR_RESET))
    print('%sFAIL : %d%s' % (COLOR_RED, fail_total, COLOR_RESET))

    if fail_total > 0:
        raise Exception("basic tests failed")


@runner('wasm-test-core', default=True)
def run_core_tests(engine):
    TEST_DIR = join(PROJECT_SOURCE_DIR, 'test', 'wasm-spec', 'core')

    print('Running wasm-test-core tests:')
    xpass = glob(join(TEST_DIR, '*.wast'))
    xpass_result = _run_wast_tests(engine, xpass, False)

    tests_total = len(xpass)
    fail_total = xpass_result
    print('TOTAL: %d' % (tests_total))
    print('%sPASS : %d%s' %
          (COLOR_GREEN, tests_total - fail_total, COLOR_RESET))
    print('%sFAIL : %d%s' % (COLOR_RED, fail_total, COLOR_RESET))

    if fail_total > 0:
        raise Exception("wasm-test-core failed")


@runner('wasip1', default=True)
def run_wasi_tests(engine):
    TEST_DIR = join(PROJECT_SOURCE_DIR, 'test', 'wasi', 'preview1')

    print('Running wasi preview1 tests:')
    xpass = glob(join(TEST_DIR, '*.wast'))
    xpass_result = _run_wast_tests(
        engine, xpass, False,
        mapdir=join(PROJECT_SOURCE_DIR, 'test', 'wasi', 'preview1'), args=[
            "Hello", "World!",
            "Lorem ipsum dolor sit amet, consectetur adipiscing elit"
        ])

    os.remove(join(TEST_DIR, 'linked.txt'))
    with open(join(TEST_DIR, "write_to_this.txt"), "r+") as file:
        file.truncate(0)
    tests_total = len(xpass)
    fail_total = xpass_result
    print('TOTAL: %d' % (tests_total))
    print('%sPASS : %d%s' %
          (COLOR_GREEN, tests_total - fail_total, COLOR_RESET))
    print('%sFAIL : %d%s' % (COLOR_RED, fail_total, COLOR_RESET))

    if fail_total > 0:
        raise Exception("basic wasi tests failed")


@runner('wasip2', default=True)
def run_wasi_tests(engine):
    TEST_DIR = join(PROJECT_SOURCE_DIR, 'test', 'wasi', 'preview2')
    can_compile_sources = True
    download_compiler = True
    wasi_clang_path = "wasm32-wasip2-clang++"
    system = ""

    if os.system(wasi_clang_path + " --version >/dev/null") == 0:
        print("wasm32-wasip2-clang++ was found on the system")
        download_compiler = False
    else:
        if sys.platform == 'linux':
            system = 'linux'
        elif sys.platform == 'win32':
            system = 'windows'
        elif sys.platform == 'darwin':
            system = 'macos'
        else:
            print("Could not identify system: " + sys.platform)
            can_compile_sources = False

        arch = platform.machine().lower()
        if arch not in ['arm64', 'riscv64', 'x86_64', 'amd64']:
            print("Wasi compiler incompatible with cpu architecture.")
            can_compile_sources = False
        if arch == 'amd64':
            arch = 'x86_64'

    if can_compile_sources:
        successfull_download = True
        if download_compiler:
            folder_name = "wasi-sdk-32.0-" + arch + "-" + system
            if system != "" and not os.path.exists(folder_name):
                print("downloading wasi-sdk for compilation...")
                url = (
                    "https://github.com/WebAssembly/wasi-sdk/releases/download/wasi-sdk-32/"
                    + folder_name + ".tar.gz")
                try:
                    socket.setdefaulttimeout(10)
                    urlretrieve(
                        url, join(PROJECT_SOURCE_DIR, folder_name + ".tar.gz"))
                    with tarfile.open(folder_name + ".tar.gz") as file:
                        file.extractall("./")
                    wasi_clang_path = folder_name + "/bin/wasm32-wasip2-clang++"
                except:
                    print("Error happened while downloading the wasi-sdk")
                    successfull_download = False
            else:
                wasi_clang_path = join(folder_name, "bin", wasi_clang_path)
                print("using wasm32-wasip2-clang++ found in current directory")

        if successfull_download or can_compile_sources:
            cpp_sources = os.listdir(join(TEST_DIR, 'sources'))
            print("compiling test sources...")
            if not os.path.exists(join(TEST_DIR, "wasm")):
                os.mkdir(join(TEST_DIR, "wasm"))
            for source in cpp_sources:
                proc = Popen([
                    wasi_clang_path,
                    join(TEST_DIR, 'sources', source), "-fno-exceptions", "-o",
                    join(TEST_DIR, "wasm", source + ".wasm")
                ])
                proc.wait()
    else:
        print("Could not compile test sources, running existing tests only.")

    print('Running wasi preview2 tests:')
    xpass = glob(join(TEST_DIR, "wasm", '*.wasm')) + glob(
        join(TEST_DIR, '*.wast'))

    xpass_result = _run_wast_tests(
        engine, [x for x in xpass if not ('udp' in x)], False,
        mapdir="./test/wasi/preview2", args=[
            "/var/temp.txt", "Hello", "World!",
            "Lorem ipsum dolor sit amet, consectetur adipiscing elit"
        ])

    network_tests = [x for x in xpass if ('udp' in x)]
    if network_tests:
        xpass_result += _run_network_tests(
            engine, network_tests, False, mapdir="./test/wasi/preview2", args=[
                "/var/temp.txt", "Hello", "World!",
                "Lorem ipsum dolor sit amet, consectetur adipiscing elit"
            ])
    else:
        xpass = [x for x in xpass if not ('udp' in x)]

    tests_total = len(xpass)
    fail_total = xpass_result
    print('TOTAL: %d' % (tests_total))
    print('%sPASS : %d%s' %
          (COLOR_GREEN, tests_total - fail_total, COLOR_RESET))
    print('%sFAIL : %d%s' % (COLOR_RED, fail_total, COLOR_RESET))

    with open(join(TEST_DIR, "temp.txt"), "r+") as file:
        file.truncate(0)

    if fail_total > 0:
        raise Exception("wasi preveiw2 tests failed")


@runner('jit', default=True)
def run_jit_tests(engine):
    global jit_eager
    TEST_DIR = join(PROJECT_SOURCE_DIR, 'test', 'jit')

    print('Running jit tests:')
    xpass = glob(join(TEST_DIR, '*.wast'))
    xpass_result = _run_wast_tests(engine, xpass, False)

    tests_total = len(xpass)
    fail_total = xpass_result

    if jit or jit_no_reg_alloc:
        jit_eager = True
        fail_total += _run_wast_tests(engine, xpass, False)
        jit_eager = False
        tests_total += len(xpass)

    print('TOTAL: %d' % (tests_total))
    print('%sPASS : %d%s' %
          (COLOR_GREEN, tests_total - fail_total, COLOR_RESET))
    print('%sFAIL : %d%s' % (COLOR_RED, fail_total, COLOR_RESET))

    if fail_total > 0:
        raise Exception("basic wasm-test-core failed")


@runner('wasm-test-extended', default=True)
def run_extended_tests(engine):
    TEST_DIR = join(PROJECT_SOURCE_DIR, 'test', 'extended')

    print('Running wasm-extended tests:')
    xpass = glob(join(TEST_DIR, '**/*.wast'), recursive=True)
    xpass_result = _run_wast_tests(engine, xpass, False)

    tests_total = len(xpass)
    fail_total = xpass_result
    print('TOTAL: %d' % (tests_total))
    print('%sPASS : %d%s' %
          (COLOR_GREEN, tests_total - fail_total, COLOR_RESET))
    print('%sFAIL : %d%s' % (COLOR_RED, fail_total, COLOR_RESET))

    if fail_total > 0:
        raise Exception("wasm-test-extended failed")


@runner('wasm-test-web-assembly3', default=True)
def run_extended_tests(engine):
    global web_assembly3
    TEST_DIR = join(PROJECT_SOURCE_DIR, 'test', 'web-assembly3')

    print('Running wasm-extended tests:')
    xpass = glob(join(TEST_DIR, '**/*.wast'), recursive=True)
    web_assembly3 = True
    xpass_result = _run_wast_tests(engine, xpass, False)
    web_assembly3 = False

    tests_total = len(xpass)
    fail_total = xpass_result
    print('TOTAL: %d' % (tests_total))
    print('%sPASS : %d%s' %
          (COLOR_GREEN, tests_total - fail_total, COLOR_RESET))
    print('%sFAIL : %d%s' % (COLOR_RED, fail_total, COLOR_RESET))

    if fail_total > 0:
        raise Exception("wasm-test-web-assembly3 failed")


@runner('regression', default=True)
def run_extended_tests(engine):
    TEST_DIR = join(PROJECT_SOURCE_DIR, 'test', 'regression')

    print('Running regression tests:')
    should_fail = glob(join(TEST_DIR, '**/*.wast'), recursive=True) + glob(
        join(TEST_DIR, '**/*.wasm'), recursive=True)

    # remove tests that should pass
    should_pass = glob(join(TEST_DIR, 'assertion_allocateRegister.wasm'))
    should_fail.remove(join(TEST_DIR, 'assertion_allocateRegister.wasm'))

    xpass_result = _run_wast_tests(engine, should_fail,
                                   True) + _run_wast_tests(
                                       engine, should_pass, False)

    tests_total = len(should_fail) + len(should_pass)
    fail_total = xpass_result
    print('TOTAL: %d' % (tests_total))
    print('%sPASS : %d%s' %
          (COLOR_GREEN, tests_total - fail_total, COLOR_RESET))
    print('%sFAIL : %d%s' % (COLOR_RED, fail_total, COLOR_RESET))

    if fail_total > 0:
        raise Exception("regression tests failed")


def main():
    parser = ArgumentParser(description='Walrus Test Suite Runner')
    parser.add_argument(
        '--engine', metavar='PATH', default=DEFAULT_WALRUS,
        help='path to the engine to be tested (default: %(default)s)')
    parser.add_argument('--qemu', metavar='PATH', default=None,
                        help='path to qemu')
    parser.add_argument(
        'suite', metavar='SUITE', nargs='*', default=sorted(DEFAULT_RUNNERS),
        help='test suite to run (%s; default: %s)' %
        (', '.join(sorted(RUNNERS.keys())), ' '.join(sorted(DEFAULT_RUNNERS))))
    parser.add_argument('--jit', action='store_true', help='test with JIT')
    parser.add_argument('--jit-no-reg-alloc', action='store_true',
                        help='test with JIT without register allocation')
    args = parser.parse_args()
    global jit
    jit = args.jit

    global jit_no_reg_alloc
    jit_no_reg_alloc = args.jit_no_reg_alloc

    global qemu
    qemu = [args.qemu] if args.qemu else []

    if jit and jit_no_reg_alloc:
        parser.error('jit and jit-no-reg-alloc cannot be used together')

    if jit or jit_no_reg_alloc:
        exclude_list_file = join(PROJECT_SOURCE_DIR, 'tools',
                                 'jit_exclude_list.txt')
        with open(exclude_list_file) as f:
            global JIT_EXCLUDE_FILES
            JIT_EXCLUDE_FILES = f.read().replace('\n', ' ').split()

    for suite in args.suite:
        if suite not in RUNNERS:
            parser.error('invalid test suite: %s' % suite)

    success, fail = [], []

    for suite in args.suite:
        text = ""
        if jit:
            text = " with jit"
        elif jit_no_reg_alloc:
            text = " with jit without register allocation"
        print(COLOR_PURPLE + f'running test suite{text}: ' + suite +
              COLOR_RESET)
        try:
            RUNNERS[suite](args.engine)
            success += [suite]
        except Exception as e:
            print('\n'.join(COLOR_YELLOW + line + COLOR_RESET
                            for line in traceback.format_exc().splitlines()))
            fail += [suite]

    if success:
        print(COLOR_GREEN + sys.argv[0] + ': success: ' + ', '.join(success) +
              COLOR_RESET)
    sys.exit(COLOR_RED + sys.argv[0] + ': fail: ' + ', '.join(fail) +
             COLOR_RESET if fail else None)


if __name__ == '__main__':
    main()
