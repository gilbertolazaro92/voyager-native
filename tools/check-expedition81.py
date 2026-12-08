#!/usr/bin/env python3
"""Authorized081 serial, focused C++ validation. Never builds protected App binaries.
Each invocation uses its own qa/validation81-MODE; no concurrent compiler jobs.
"""
from pathlib import Path
import argparse
import hashlib
import json
import os
import subprocess
import time

ROOT = Path(__file__).resolve().parents[1]
SUITES = ['journey81', 'journey80', 'journey79', 'journey78', 'station77', 'station76', 'station75',
          'session70', 'archive71', 'handoff72', 'flight73', 'surface_flight73', 'transit74']
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('mode', choices=['native', 'i686', 'sanitizers', 'sanitizers-i686', 'extracted'])
p.add_argument('suites', nargs='*', help='Explicit suite names; default depends on mode')
a = p.parse_args()
if any(suite not in SUITES for suite in a.suites):
    p.error('Unknown suite; allowed: ' + ', '.join(SUITES))
suites = a.suites or (['journey81'] if a.mode == 'extracted' else SUITES)
out = ROOT / 'qa' / ('validation81-' + a.mode)
out.mkdir(parents=True, exist_ok=True)
# Fail closed on an altered independent fixture: never regenerate an oracle here.
for folder in ['ship-flight-1.6.11', 'handoff-native-072', 'transit-1.6.11']:
    directory = ROOT / 'reference' / folder
    manifest = json.loads((directory / 'manifest.json').read_text())
    for name, digest in manifest['files'].items():
        assert hashlib.sha256((directory / name).read_bytes()).hexdigest() == digest, name
    for name, digest in manifest['source'].items():
        source = ROOT / 'reference/original-1.6.11/src/game' / name if folder == 'ship-flight-1.6.11' else ROOT / name
        assert hashlib.sha256(source.read_bytes()).hexdigest() == digest, name
flags = ['-std=c++17', '-O1', '-g0', '-ffp-contract=off']
if 'i686' in a.mode:
    flags += ['-m32', '-march=i686', '-mtune=atom', '-msse2', '-mfpmath=sse']
if 'sanitizers' in a.mode:
    flags += ['-fsanitize=address,undefined', '-fno-omit-frame-pointer', '-fno-pie', '-no-pie']
env = dict(os.environ)
env.update(ASAN_OPTIONS='detect_leaks=1:halt_on_error=1', UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1')
results = json.loads((out / 'results.json').read_text()) if (out / 'results.json').exists() else []
for suite in suites:
    source = ROOT / 'tests' / (suite + '_tests.cpp')
    binary = out / suite
    command = ['g++', *flags, str(source), '-o', str(binary), '-lz']
    print('BUILD81', a.mode, suite, flush=True)
    start = time.monotonic()
    with (out / (suite + '-build.log')).open('w') as log:
        built = subprocess.run(command, cwd=ROOT, stdout=log, stderr=subprocess.STDOUT, timeout=300)
    assert built.returncode == 0, 'compile failed: ' + str(out / (suite + '-build.log'))
    compile_seconds = time.monotonic() - start
    start = time.monotonic()
    with (out / (suite + '-run.log')).open('w') as log:
        ran = subprocess.run([str(binary)], cwd=ROOT, env=env, stdout=log, stderr=subprocess.STDOUT, timeout=900)
    text = (out / (suite + '-run.log')).read_text()
    print(text, end='', flush=True)
    assert ran.returncode == 0 and 'PASS' in text and 'FAIL' not in text, 'native test failed: ' + str(out / (suite + '-run.log'))
    results = [r for r in results if r['suite'] != suite]
    results.append({'suite': suite, 'command': command, 'source_sha256': hashlib.sha256(source.read_bytes()).hexdigest(),
                    'binary_sha256': hashlib.sha256(binary.read_bytes()).hexdigest(), 'compile_seconds': compile_seconds,
                    'run_seconds': time.monotonic() - start, 'result': text.strip(), 'status': 'PASS'})
    (out / 'results.json').write_text(json.dumps(results, indent=2) + '\n')
print('EXPEDITION81_' + a.mode.upper().replace('-', '_') + '_PASS suites=' + str(len(results)), flush=True)
