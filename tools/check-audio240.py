#!/usr/bin/env python3
"""240: contratos estáticos del audio 1.8.1 portado.

Comprueba, sin ejecutar el juego:
  * assets/audio/manifest.json: exactamente 120 efectos + 21 tones + 5 beds = 146;
  * src/recorded_data.hpp al día con el manifest (tools/gen-recorded-data.py --check);
  * cada clip existe y su SHA-256 coincide con assets/audio/provenance.json;
  * voyager-gm.sf3 y los 13 .mid coinciden con music-manifest.json (hashes/bytes);
  * NO hay .mp3 en runtime/music/ (los 11 renders offline fueron eliminados en la ronda);
  * assets/audio/AUDIO-CREDITS.md lleva la atribución windPass (CC BY 4.0, JC Sounds);
  * src/vendor/README.md y las licencias vendorizadas están presentes;
  * README.md afirma que el port SÍ incluye el audio (ronda-240);
  * rounds/000240-audio-181.json declara id=240.

El motor se prueba en CI (fixtures tests/audio240_tests.cpp, CPU-only) y en local
headless; aquí sólo se verifican datos y procedencia.
"""
import hashlib, json, subprocess, sys
from pathlib import Path
R = Path(__file__).resolve().parents[1]
fails = []
def require(cond, msg):
    if cond:
        print('ok:', msg)
    else:
        print('FALLO:', msg); fails.append(msg)
sha = lambda p: hashlib.sha256(p.read_bytes()).hexdigest()

manifest = json.loads((R/'assets/audio/manifest.json').read_text())
counts = {k: len(manifest[k]) for k in ('effects', 'beds', 'tones')}
require(counts == {'effects': 120, 'beds': 5, 'tones': 21}, f'manifest 120/5/21 (tiene {counts})')
require(sum(counts.values()) == 146, 'manifest lista 146 recursos')

proc = subprocess.run([sys.executable, str(R/'tools/gen-recorded-data.py'), '--check'],
                      capture_output=True, text=True)
require(proc.returncode == 0, 'recorded_data.hpp al día con el manifest')

prov = json.loads((R/'assets/audio/provenance.json').read_text())
require(len(prov) == 146, f'provenance lista 146 clips (tiene {len(prov)})')
bad, missing = [], []
for e in prov:
    p = R / e['path']
    if not p.is_file():
        missing.append(e['path']); continue
    if sha(p) != e['output_sha256']:
        bad.append(e['id'])
require(not missing, f'146/146 clips presentes ({len(missing)} ausentes)')
require(not bad, f'146/146 hashes de provenance coinciden ({bad})')

mm = json.loads((R/'assets/audio/music-manifest.json').read_text())
sf3 = R / 'assets/audio/runtime/music/voyager-gm.sf3'
require(sf3.is_file() and sf3.stat().st_size == mm['soundfont']['bytes'],
        'voyager-gm.sf3 presente con los bytes del manifest')
require(sha(sf3) == mm['soundfont']['outputSha256'], 'voyager-gm.sf3 SHA-256 = outputSha256 del manifest')
for name, info in mm['tracks'].items():
    p = R / 'assets/audio/runtime/music' / Path(info['path']).name
    ok = p.is_file() and p.stat().st_size == info['bytes'] and sha(p) == info['sha256']
    require(ok, f'track {name} presente, bytes y sha256 coinciden con music-manifest.json')

leftover = sorted((R/'assets/audio/runtime/music').glob('*.mp3'))
require(not leftover, f'sin .mp3 en runtime/music/ (quedan: {[p.name for p in leftover]})')
require((R/'assets/audio/runtime/music/FLUIDR3-LICENSE.txt').is_file(), 'FLUIDR3-LICENSE.txt presente')

credits = (R/'assets/audio/AUDIO-CREDITS.md').read_text()
require('windPass' in credits and 'CC BY 4.0' in credits and 'JC Sounds' in credits,
        'AUDIO-CREDITS.md conserva la atribución windPass (CC-BY 4.0)')
require('Nota del port nativo' in credits, 'AUDIO-CREDITS.md incluye la nota del port (ronda-240)')

vendor = R/'src/vendor'
for rel in ['README.md', 'tsf.h', 'tml.h', 'stb_vorbis.c', 'tsf-LICENSE.txt',
            'minimp3/minimp3.h', 'minimp3/minimp3_ex.h', 'minimp3/LICENSE', 'minimp3/UPSTREAM.md']:
    require((vendor/rel).is_file(), f'vendor/{rel} presente')

readme = (R/'README.md').read_text()
require('SÍ incluye desde la ronda-240' in readme, 'README afirma que el port SÍ incluye el audio (ronda-240)')

plan = json.loads((R/'rounds/000240-audio-181.json').read_text())
require(plan['id'] == '240', 'rounds/000240 declara id=240')

if fails:
    print(f'AUDIO240_STATIC_FAIL total={len(fails)}')
    sys.exit(1)
print('AUDIO240_STATIC_PASS')
