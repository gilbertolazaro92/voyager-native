#!/usr/bin/env python3
"""Reusable packer for a separately validated experimental i686 App.
No compilation, no remote calls/deletion, no replacement of protected packages.
"""
from pathlib import Path
import argparse
import hashlib
import json
import os
import shutil
import subprocess
import zipfile

R = Path(__file__).resolve().parents[1]
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('config', type=Path)
a = p.parse_args()
c = json.loads(a.config.read_text())
version = c['version']
assert str(c['round']).isdigit()
assert version.count('.') == 2 and all(x.isdigit() for x in version.split('.'))
name = 'voyager-native-' + version + '-i686-experimental'
O = R.parent / 'entregas'
S = O / name
Z = O / (name + '.zip')
assert not S.exists() and not Z.exists(), 'Inspect existing deliverable; never overwrite it'
sha = lambda path: hashlib.sha256(path.read_bytes()).hexdigest()
proof = json.loads((R / c['validation']).read_text())
assert proof['status'] == 'PASS' and proof['mode'] == 'i686'
for n, h in proof['sources'].items():
    assert sha(R / n) == h, n
binary = R / c['binary']
assert binary.read_bytes()[:5] == b'\x7fELF\x01', 'Expected tested ELF32 binary'
assert any(r['name'] == 'experimental-cli' and r['returncode'] == 0 and str(binary) in r['command'] for r in proof['records'])
assert any(r['name'] == 'default-cli' and r['returncode'] == 0 and str(binary) in r['command'] for r in proof['records'])
demo = R / proof['evidence'] / 'cli/journey.vyjourney'
S.mkdir(parents=True)
for folder in ['src', 'assets']:
    shutil.copytree(R / folder, S / folder)
shutil.copy2(R / 'Makefile', S / 'Makefile')
(S / 'bin').mkdir()
shutil.copy2(binary, S / 'bin/voyager-native-i686')
(S / 'bin/voyager-native-i686').chmod(0o755)
(S / 'demo').mkdir()
shutil.copy2(demo, S / 'demo/journey.vyjourney')
(S / 'qa').mkdir()
(S / 'qa/build-validation.json').write_text(json.dumps(proof, indent=2) + '\n')
(S / 'jugar.sh').write_text('''#!/bin/sh
set -eu
BASE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
exec "$BASE/bin/voyager-native-i686" --assets "$BASE/assets" "$@"
''')
(S / 'expedicion.sh').write_text('''#!/bin/sh
set -eu
BASE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
exec "$BASE/bin/voyager-native-i686" "$@"
''')
(S / 'probar-expedicion.sh').write_text('''#!/bin/sh
set -eu
BASE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [ "$#" -ne 1 ]; then echo "Uso: $0 NUEVA_CARPETA_DE_PRUEBA" >&2; exit 1; fi
# mkdir must FAIL if it exists; never copy a demo over a personal record.
mkdir -- "$1"
cp -- "$BASE/demo/journey.vyjourney" "$1/journey.vyjourney"
exec "$BASE/bin/voyager-native-i686" --journey-resume "$1"
''')
# Shared dual-target rebuild helper; no change to historical ZIPs.
for helper in ['recompilar.sh', 'recompilar-i686.sh', 'COMPILAR-DEBIAN13.md']:
    shutil.copy2(R / helper, S / helper)
# Optional dedicated manager, kept off for every historical configuration.
if c.get('manager_launcher', False):
    native_demo = R / proof['evidence'] / 'import-source.native'
    assert native_demo.is_file(), 'Manager lab native must come from the tested route'
    shutil.copy2(native_demo, S / 'demo/origen.native')
    if c.get('exchange_demo', False):
        bank_demo = R / proof['evidence'] / 'import-bank.vnbank'
        assert bank_demo.is_file(), 'Bank lab fixture must come from tested selection route'
        shutil.copy2(bank_demo, S / 'demo/seleccion.vnbank')
    (S / 'gestor-expediciones.sh').write_text('''#!/bin/sh
set -eu
BASE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
exec "$BASE/bin/voyager-native-i686" --journey-menu --journey-browse "$BASE/demo" "$@"
''')
for x in S.glob('*.sh'):
    x.chmod(0o755)
(S / 'LEEME.md').write_text((R / c['readme']).read_text())
files = {str(x.relative_to(S)): sha(x) for x in S.rglob('*') if x.is_file()}
(S / 'SHA256SUMS').write_text(''.join(h + '  ' + n + '\n' for n, h in sorted(files.items())))
with zipfile.ZipFile(Z, 'x', zipfile.ZIP_DEFLATED, compresslevel=9) as z:
    for x in sorted(S.rglob('*')):
        if x.is_file():
            z.write(x, name + '/' + str(x.relative_to(S)))
    assert z.testzip() is None
assert Z.stat().st_size <= 100 * 1024 * 1024
extracted = R / 'qa' / ('package' + c['round'] + '-extracted')
assert not extracted.exists()
with zipfile.ZipFile(Z) as z:
    for x in z.namelist():
        assert x.startswith(name + '/') and '..' not in Path(x).parts
        assert z.read(x) == (S / x[len(name) + 1:]).read_bytes()
    z.extractall(extracted)
T = extracted / name
for x in [T / 'bin/voyager-native-i686', *T.glob('*.sh')]:
    x.chmod(0o755)
for n, h in files.items():
    assert sha(T / n) == h, n
profile = extracted / 'profile'
profile.mkdir()
shutil.copy2(T / 'demo/journey.vyjourney', profile / 'journey.vyjourney')
before = sha(profile / 'journey.vyjourney')
E = os.environ.copy()
E.update(LIBGL_ALWAYS_SOFTWARE='1', MESA_GL_VERSION_OVERRIDE='1.4', SDL_AUDIODRIVER='dummy', MESA_SHADER_CACHE_DISABLE='true', XDG_DATA_HOME=str(extracted / 'xdg-data'), XDG_CONFIG_HOME=str(extracted / 'xdg-config'))
runs = []
for args in [[str(T / 'bin/voyager-native-i686'), '--journey-resume', str(profile), '--journey-frames', '3'],
             [str(T / 'bin/voyager-native-i686'), '--assets', str(T / 'assets'), '--game', '--frames', '3']]:
    result = subprocess.run(['xvfb-run', '-a', *args], cwd=extracted, env=E, capture_output=True, text=True, timeout=180)
    assert result.returncode == 0, result.stderr
    runs.append({'arguments': args, 'returncode': result.returncode, 'stdout': result.stdout, 'stderr': result.stderr})
assert sha(profile / 'journey.vyjourney') == before
info = {'status': 'EXPERIMENTAL_I686_PACKAGE_PASS', 'name': Z.name, 'bytes': Z.stat().st_size,
        'sha256': sha(Z), 'md5': hashlib.md5(Z.read_bytes()).hexdigest(), 'members': len(files) + 1,
        'binary_sha256': sha(binary), 'CRC': 'PASS', 'all_members_identical': 'PASS',
        'extracted_native_default_and_experimental_smokes': runs,
        'demo_source': 'Explicit lab fixture Native25 at ship doorstep; NOT a personal save or default new-game migration',
        'no_replacement_of_protected_deliverables': True}
(O / (name + '.sha256')).write_text(info['sha256'] + '  ' + Z.name + '\n')
(O / (name + '-verification.json')).write_text(json.dumps(info, indent=2) + '\n')
(R / 'qa' / ('experimental' + c['round'] + '-package.json')).write_text(json.dumps(info, indent=2) + '\n')
print('EXPERIMENTAL' + c['round'] + '_PACKAGE_PASS=1 ' + json.dumps({k: info[k] for k in ['name', 'bytes', 'sha256', 'md5']}), flush=True)
