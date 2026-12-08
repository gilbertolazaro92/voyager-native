#!/usr/bin/env python3
"""Focused serial084 audio validation; immutable historical tests reused."""
from pathlib import Path
import argparse, hashlib, json, os, subprocess, time
R = Path(__file__).resolve().parents[1]
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('mode', choices=['native', 'i686', 'sanitizers', 'sanitizers-i686', 'extracted'])
a = p.parse_args(); Q = R / 'qa' / ('validation84-' + a.mode); Q.mkdir(parents=True, exist_ok=True)
E = os.environ.copy(); E.update(LIBGL_ALWAYS_SOFTWARE='1', MESA_GL_VERSION_OVERRIDE='1.4', SDL_AUDIODRIVER='dummy', MESA_SHADER_CACHE_DISABLE='true', ASAN_OPTIONS='detect_leaks=0:halt_on_error=1', UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1', XDG_DATA_HOME=str(Q / 'xdg-data'), XDG_CONFIG_HOME=str(Q / 'xdg-config'))
flags = ['-std=c++17', '-O1', '-g0', '-ffp-contract=off']
if 'i686' in a.mode:
    flags += ['-m32', '-march=i686', '-mtune=atom', '-msse2', '-mfpmath=sse']; E['PKG_CONFIG_LIBDIR'] = '/usr/lib/i386-linux-gnu/pkgconfig:/usr/share/pkgconfig'
if 'sanitizers' in a.mode:
    flags += ['-fsanitize=address,undefined', '-fno-omit-frame-pointer', '-fno-pie', '-no-pie']
cf = subprocess.check_output(['pkg-config', '--cflags', 'sdl2'], env=E, text=True).split()
libs = subprocess.check_output(['pkg-config', '--libs', 'sdl2', 'gl'], env=E, text=True).split() + ['-lz']
sha = lambda path: hashlib.sha256(path.read_bytes()).hexdigest()
# Corpus and historical provenance checks, no regeneration.
for folder in ['ship-flight-1.6.11', 'handoff-native-072', 'transit-1.6.11', 'journey-audio-084']:
    d = R / 'reference' / folder; m = json.loads((d / 'manifest.json').read_text())
    for name, digest in m['files'].items(): assert sha(d / name) == digest, name
    for name, digest in m['source'].items():
        src = R / 'reference/original-1.6.11/src/game' / name if folder == 'ship-flight-1.6.11' else R / name
        if src == R / 'src/main.cpp':
            body = src.read_text()
            for line in ['#include "journey_host.hpp"\n', '    for(int i=1;i<argc;++i)if(std::string(argv[i]).rfind("--journey-",0)==0)return expedition::journeyEntry(argc,argv);\n']:
                assert body.count(line) == 1; body = body.replace(line, '', 1)
            assert hashlib.sha256(body.encode()).hexdigest() == digest
        else:
            if folder == 'journey-audio-084': src = R / name
            assert sha(src) == digest, name
records = []
def run(cmd, name, gui=False, expected=0, leak=False):
    cmd = list(map(str, cmd)); actual = ['xvfb-run', '-a', *cmd] if gui else cmd
    env = E.copy()
    if leak: env['ASAN_OPTIONS'] = 'detect_leaks=1:halt_on_error=1'
    start = time.monotonic(); result = subprocess.run(actual, cwd=R, env=env, capture_output=True, text=True, timeout=600)
    (Q / (name + '.log')).write_text(result.stdout); (Q / (name + '-stderr.log')).write_text(result.stderr)
    print(name, 'rc=' + str(result.returncode), result.stdout[-600:], flush=True)
    records.append(dict(name=name, command=actual, returncode=result.returncode, seconds=time.monotonic()-start, stdout=result.stdout, stderr=result.stderr))
    assert result.returncode == expected, (actual, result.stdout[-2000:], result.stderr[-4000:])
    return result.stdout

def build(src, name, legacy=False):
    f = flags[:]
    if legacy and a.mode == 'native': f[f.index('-O1')] = '-O0'
    b = Q / name; run(['g++', *f, *cf, R / src, '-o', b, *libs], name + '-build'); return b

# No audio device is a supported configuration, checked in a fresh process.
evidence = Q / ('evidence-' + str(os.getpid())); evidence.mkdir()
b = build('tests/journey84_tests.cpp', 'journey84')
old_driver=E['SDL_AUDIODRIVER'];E['SDL_AUDIODRIVER']='voyager-no-such-driver'
assert 'JOURNEY84_DEVICE_FAILURE_PASS' in run([b, '--device-failure'], 'no-audio-device', leak='sanitizers' in a.mode)
E['SDL_AUDIODRIVER']=old_driver
text = run([b, evidence], 'journey84-run', gui=True)
assert 'JOURNEY84_SDL_GL_AUDIO_PASS' in text and 'JOURNEY82_SDL_GL_PASS' in text
if 'i686' in a.mode: assert 'pointerBits=32' in text
if 'sanitizers' in a.mode:
    assert 'JOURNEY84_CPU_PASS' in run([b, '--cpu'], 'audio-cpu-leaks', leak=True)
if a.mode in ['native', 'i686']:
    app = build('src/main.cpp', 'voyager84', legacy=True)
    profile = evidence / 'cli'; before = sha(profile / 'journey.vyjourney')
    run([app, '--journey-resume', profile, '--journey-frames', '3'], 'experimental-cli', gui=True)
    assert sha(profile / 'journey.vyjourney') == before
    run([app, '--journey-resume', profile, '--journey-frames', '3', '--journey-no-audio'], 'disabled-audio-cli', gui=True)
    run([app, '--journey-resume', profile, '--journey-frames', '3', '--journey-silent', '--journey-volume', '25'], 'muted-audio-cli', gui=True)
    run([app, '--journey-resume', profile, '--journey-frames', '3', '--journey-volume', '101'], 'invalid-volume-cli', expected=1)
    assert sha(profile / 'journey.vyjourney') == before
    run([app, '--assets', R / 'assets', '--game', '--frames', '3'], 'default-cli', gui=True)
    run([app, '--journey-resume', Q / 'missing', '--journey-frames', '1'], 'missing-resume', expected=1)
    assert not (Q / 'missing').exists()
    if a.mode == 'native':
        legacy = build('tests/pc_controls_game_tests.cpp', 'pc-controls', legacy=True)
        run([legacy], 'pc-controls-run', gui=True)
files = {str(p.relative_to(R)): sha(p) for p in [R/'src/journey_host.hpp', R/'src/journey_visual.hpp', R/'src/journey_audio.hpp', R/'src/journey_audio_data.hpp', R/'src/main.cpp', R/'tests/journey84_tests.cpp', R/'tests/journey82_tests.cpp']}
(Q / 'results.json').write_text(json.dumps(dict(mode=a.mode, status='PASS', serial=True, sources=files, flags=flags, evidence=str(evidence.relative_to(R)), GL_LSan='OFF_EXTERNAL_SDL_MESA', CPU_LSan='ON_SANITIZER_MODES', records=records), indent=2)+'\n')
print('JOURNEY84_' + a.mode.upper().replace('-', '_') + '_PASS=1', flush=True)
