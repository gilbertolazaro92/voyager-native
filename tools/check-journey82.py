#!/usr/bin/env python3
"""Focused082 serial SDL/GL validation. Does not replace protected bin/ artifacts."""
from pathlib import Path
import argparse
import hashlib
import json
import os
import subprocess
import time

R = Path(__file__).resolve().parents[1]
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('mode', choices=['native', 'i686', 'sanitizers', 'sanitizers-i686', 'extracted'])
a = p.parse_args()
Q = R / 'qa' / ('validation82-' + a.mode)
Q.mkdir(parents=True, exist_ok=True)
E = os.environ.copy()
E.update(LIBGL_ALWAYS_SOFTWARE='1', MESA_GL_VERSION_OVERRIDE='1.4', MESA_SHADER_CACHE_DISABLE='true', SDL_AUDIODRIVER='dummy')
if 'i686' in a.mode:
    E['PKG_CONFIG_LIBDIR'] = '/usr/lib/i386-linux-gnu/pkgconfig:/usr/share/pkgconfig'
# Mesa/SDL external driver allocations: GL tests use ASan/UBSan but not LSan.
# The same new owner is covered by the unchanged081 headless leak-enabled test.
E.update(ASAN_OPTIONS='detect_leaks=0:halt_on_error=1', UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1')
flags = ['-std=c++17', '-O1', '-g0', '-ffp-contract=off']
if 'i686' in a.mode:
    flags += ['-m32', '-march=i686', '-mtune=atom', '-msse2', '-mfpmath=sse']
if 'sanitizers' in a.mode:
    flags += ['-fsanitize=address,undefined', '-fno-omit-frame-pointer', '-fno-pie', '-no-pie']
cf = subprocess.check_output(['pkg-config', '--cflags', 'sdl2'], env=E, text=True).split()
libs = subprocess.check_output(['pkg-config', '--libs', 'sdl2', 'gl'], env=E, text=True).split() + ['-lz']
records = []
sha = lambda path: hashlib.sha256(path.read_bytes()).hexdigest()
# Independent original data remains immutable, never regenerated here.
for folder in ['ship-flight-1.6.11', 'handoff-native-072', 'transit-1.6.11']:
    d = R / 'reference' / folder
    m = json.loads((d / 'manifest.json').read_text())
    for name, digest in m['files'].items():
        assert sha(d / name) == digest, name
    for name, digest in m['source'].items():
        source = R / 'reference/original-1.6.11/src/game' / name if folder == 'ship-flight-1.6.11' else R / name
        if source == R / 'src/main.cpp':
            # Fixture72 records historical App source provenance.082 adds ONLY
            # an include and explicit opt-in dispatch. Verify its entire old body
            # byte-for-byte, rather than rewrite a frozen independent manifest.
            old = source.read_text()
            for line in ['#include "journey_host.hpp"\n', '    for(int i=1;i<argc;++i)if(std::string(argv[i]).rfind("--journey-",0)==0)return expedition::journeyEntry(argc,argv);\n']:
                assert old.count(line) == 1
                old = old.replace(line, '', 1)
            assert hashlib.sha256(old.encode()).hexdigest() == digest, name
        else:
            assert sha(source) == digest, name

def run(command, name, gui=False, expected=0, env=None):
    command = list(map(str, command))
    actual = ['xvfb-run', '-a', *command] if gui else command
    start = time.monotonic()
    result = subprocess.run(actual, cwd=R, env=env or E, capture_output=True, text=True, timeout=600)
    (Q / (name + '.log')).write_text(result.stdout)
    (Q / (name + '-stderr.log')).write_text(result.stderr)
    print(name, 'rc=' + str(result.returncode), result.stdout[-800:], flush=True)
    assert result.returncode == expected, (actual, result.stdout[-2000:], result.stderr[-4000:])
    records.append({'name': name, 'command': actual, 'returncode': result.returncode,
                    'seconds': time.monotonic() - start, 'stdout': result.stdout, 'stderr': result.stderr})
    return result.stdout

def build(source, name, app=False):
    binary = Q / name
    # O0 only for native legacy/App consumers to avoid costly unrelated optimizer
    # work. Actual i686 package and new SDL scene tests retain O1, no march=native.
    f = flags[:]
    if app and a.mode == 'native':
        f[f.index('-O1')] = '-O0'
    run(['g++', *f, *cf, R / source, '-o', binary, *libs], name + '-build')
    return binary

evidence = Q / ('evidence-' + str(os.getpid()))
evidence.mkdir()
binary = build('tests/journey82_tests.cpp', 'journey82')
text = run([binary, evidence], 'journey82-run', gui=True)
assert 'JOURNEY82_SDL_GL_PASS' in text and 'images=5' in text and 'VIRTUAL_PAD=1' in text
if 'i686' in a.mode:
    assert 'pointerBits=32' in text
if a.mode in {'native', 'i686'}:
    app = build('src/main.cpp', 'voyager82', app=True)
    # All default and experimental CLI operations use private test profiles.
    E['XDG_DATA_HOME'] = str(Q / 'profile-data')
    E['XDG_CONFIG_HOME'] = str(Q / 'profile-config')
    saved = evidence / 'cli/journey.vyjourney'
    before = sha(saved)
    run([app, '--journey-resume', evidence / 'cli', '--journey-frames', '3'], 'experimental-cli', gui=True)
    assert sha(saved) == before, 'render-only CLI must not write or advance disk'
    run([app, '--game', '--frames', '3', '--capture', Q / 'default.bmp', '--assets', R / 'assets'], 'default-cli', gui=True)
    assert (Q / 'default.bmp').is_file()
    missing = Q / 'absent-profile'
    run([app, '--journey-resume', missing, '--journey-frames', '1'], 'missing-resume', expected=1)
    assert not missing.exists(), 'failed resume cannot create a new profile'
    create = Q / ('create-profile-' + str(os.getpid()))
    create.mkdir()
    native = R / 'reference/handoff-native-072/native25.vyn'
    native_hash = sha(native)
    run([app, '--journey-create', native, '--journey-dir', create, '--journey-frames', '2'], 'create-cli', gui=True)
    assert sha(native) == native_hash
    original = sha(create / 'journey.vyjourney')
    run([app, '--journey-create', native, '--journey-dir', create, '--journey-frames', '1'], 'create-conflict', expected=1)
    assert sha(create / 'journey.vyjourney') == original
    for source, name in [('tests/pc_controls_game_tests.cpp', 'legacy-pc'), ('tests/stellar66_game_tests.cpp', 'legacy-atlas')]:
        b = build(source, name, app=True)
        run([b], name + '-run', gui=True)
    run(['g++', *flags, R / 'tests/journey81_tests.cpp', '-o', Q / 'journey81', '-lz'], 'journey81-build')
    run([Q / 'journey81'], 'journey81-run')
elif a.mode == 'sanitizers':
    run(['g++', *flags, R / 'tests/journey81_tests.cpp', '-o', Q / 'journey81', '-lz'], 'leak-owner-build')
    leak = E.copy()
    leak['ASAN_OPTIONS'] = 'detect_leaks=1:halt_on_error=1'
    run([Q / 'journey81'], 'leak-owner-run', env=leak)
files = {str(x.relative_to(R)): sha(x) for x in [R / 'src/journey_host.hpp', R / 'src/main.cpp', R / 'tests/journey82_tests.cpp']}
proof = {'mode': a.mode, 'status': 'PASS', 'sources': files, 'serial': True, 'flags': flags,
         'GL_LSan': 'DISABLED_EXTERNAL_SDL_MESA', 'headless_LSan': 'ENABLED_IN_NATIVE_SANITIZERS_MODE',
         'evidence': str(evidence.relative_to(R)), 'records': records}
(Q / 'results.json').write_text(json.dumps(proof, indent=2) + '\n')
print('JOURNEY82_' + a.mode.upper().replace('-', '_') + '_PASS=1', flush=True)
