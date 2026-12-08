#!/usr/bin/env python3
"""Focused serial086 menu bridge and banks validation; immutable historical tests reused."""
from pathlib import Path
import argparse, hashlib, json, os, subprocess, time, re
R = Path(__file__).resolve().parents[1]
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('mode', choices=['native', 'i686', 'sanitizers', 'sanitizers-i686', 'extracted'])
a = p.parse_args(); Q = R / 'qa' / ('validation86-' + a.mode); Q.mkdir(parents=True, exist_ok=True)
E = os.environ.copy(); E.update(LIBGL_ALWAYS_SOFTWARE='1', MESA_GL_VERSION_OVERRIDE='1.4', SDL_AUDIODRIVER='dummy', MESA_SHADER_CACHE_DISABLE='true', ASAN_OPTIONS='detect_leaks=0:halt_on_error=1', UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1', XDG_DATA_HOME=str(Q / 'xdg-data'), XDG_CONFIG_HOME=str(Q / 'xdg-config'))
flags = ['-std=c++17', '-O1', '-g0', '-ffp-contract=off']
if 'i686' in a.mode:
    flags += ['-m32', '-march=i686', '-mtune=atom', '-msse2', '-mfpmath=sse']; E['PKG_CONFIG_LIBDIR'] = '/usr/lib/i386-linux-gnu/pkgconfig:/usr/share/pkgconfig'
if 'sanitizers' in a.mode:
    flags[flags.index('-O1')] = '-O0'
    flags += ['--param=ggc-min-expand=10', '--param=ggc-min-heapsize=32768']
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
            assert body.count('// BEGIN86\n') == body.count('// END86\n') == 7
            body = re.sub(r'// BEGIN86\n.*?// END86\n', '', body, flags=re.S)
            assert body.count('int voyagerAppEntry(int argc, char **argv, bool returnTitle=false) {') == 1
            body = body.replace('int voyagerAppEntry(int argc, char **argv, bool returnTitle=false) {', 'int main(int argc, char **argv) {', 1)
            body = body.rstrip() + '\n' 
            for line in ['#include "journey_host.hpp"\n', '#include "journey_manager.hpp"\n', '    for(int i=1;i<argc;++i)if(std::string(argv[i]).rfind("--journey-",0)==0)return expedition::journeyLaunch(argc,argv);\n']:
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

def build(src, name, legacy=False, low=False):
    f = flags[:]
    if (low or legacy and a.mode == 'native') and '-O1' in f: f[f.index('-O1')] = '-O0'
    b = Q / name; run(['g++', *f, *cf, R / src, '-o', b, *libs], name + '-build'); return b

evidence = Q / ('evidence-' + str(os.getpid())); evidence.mkdir()
b = build('tests/journey86_tests.cpp', 'journey86')
text = run([b, evidence], 'journey86-run', gui=True)
assert 'JOURNEY86_SDL_GL_PASS' in text and 'JOURNEY82_SDL_GL_PASS' in text
if 'i686' in a.mode: assert 'pointerBits=32' in text
menu=build('tests/journey_menu86_tests.cpp', 'app-menu86', low=True)
assert 'JOURNEY86_APP_MENU_PASS' in run([menu, evidence], 'app-menu86-run', gui=True)
if a.mode == 'native':
    regression=build('tests/journey85_tests.cpp', 'manager85-regression')
    assert 'JOURNEY85_SDL_GL_PASS' in run([regression, evidence/'regression85'], 'manager85-regression-run', gui=True)
if 'sanitizers' in a.mode:
    assert 'JOURNEY86_CPU_PASS' in run([b, '--cpu'], 'slots-cpu-leaks', leak=True)
if a.mode in ['native', 'i686']:
    app = build('src/main.cpp', 'voyager86', legacy=True)
    profile = evidence / 'cli'; before = sha(profile / 'journey.vyjourney')
    run([app, '--journey-resume', profile, '--journey-frames', '3'], 'experimental-cli', gui=True)
    assert sha(profile / 'journey.vyjourney') == before
    run([app, '--journey-resume', profile, '--journey-frames', '3', '--journey-no-audio'], 'disabled-audio-cli', gui=True)
    run([app, '--journey-resume', profile, '--journey-frames', '3', '--journey-silent', '--journey-volume', '25'], 'muted-audio-cli', gui=True)
    run([app, '--journey-resume', profile, '--journey-frames', '3', '--journey-volume', '101'], 'invalid-volume-cli', expected=1)
    assert sha(profile / 'journey.vyjourney') == before
    menuRoot = Q / 'menu-slots'
    run([app, '--journey-menu', '--journey-slots', menuRoot, '--journey-browse', evidence, '--journey-frames', '3'], 'manager-cli', gui=True)
    assert not list(menuRoot.iterdir()), 'Render-only manager must not import or write records'
    run([app, '--journey-menu', '--journey-slots', menuRoot, '--journey-import', evidence/'import-source.native', '--journey-frames', '3'], 'manager-preview-cli', gui=True)
    assert not list(menuRoot.iterdir()), 'CLI source opens confirmation only'
    run([app, '--journey-menu', '--journey-slots', menuRoot, '--journey-import', evidence/'import-bank.vnbank', '--journey-frames', '3'], 'manager-bank-cli', gui=True)
    assert not list(menuRoot.iterdir()), 'CLI bank opens selection only'
    run([app, '--journey-menu', '--journey-slots', menuRoot, '--journey-frames', '0'], 'manager-invalid-cli', expected=1)
    run([app, '--assets', R / 'assets', '--game', '--frames', '3'], 'default-cli', gui=True)
    run([app, '--journey-resume', Q / 'missing', '--journey-frames', '1'], 'missing-resume', expected=1)
    assert not (Q / 'missing').exists()
    if a.mode == 'native':
        legacy = build('tests/pc_controls_game_tests.cpp', 'pc-controls', legacy=True)
        run([legacy], 'pc-controls-run', gui=True)
files = {str(p.relative_to(R)): sha(p) for p in [R/'src/journey_host.hpp', R/'src/journey_visual.hpp', R/'src/journey_audio.hpp', R/'src/journey_audio_data.hpp', R/'src/journey_manager.hpp', R/'src/frontend.hpp', R/'src/journey_menu_bridge.hpp', R/'tests/journey_menu86_tests.cpp', R/'src/journey_slots.hpp', R/'tools/package_experimental.py', R/'src/main.cpp', R/'tests/journey86_tests.cpp', R/'tests/journey82_tests.cpp']}
(Q / 'results.json').write_text(json.dumps(dict(mode=a.mode, status='PASS', serial=True, sources=files, flags=flags, evidence=str(evidence.relative_to(R)), GL_LSan='OFF_EXTERNAL_SDL_MESA', CPU_LSan='ON_SANITIZER_MODES', records=records), indent=2)+'\n')
print('JOURNEY86_' + a.mode.upper().replace('-', '_') + '_PASS=1', flush=True)
