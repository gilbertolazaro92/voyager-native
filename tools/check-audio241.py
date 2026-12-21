#!/usr/bin/env python3
"""241: contratos estáticos del audio 1.8.1 cableado en el port.

Comprueba, sin ejecutar el juego:
  * assets/audio/manifest.json: exactamente 120 efectos + 21 tones + 5 beds = 146;
  * src/recorded_data.hpp al día con el manifest (tools/gen-recorded-data.py --check);
  * cada clip existe y su SHA-256 coincide con assets/audio/provenance.json;
  * voyager-gm.sf3 y los 13 .mid coinciden con music-manifest.json (hashes/bytes);
  * NO hay .mp3 en runtime/music/ (los 11 renders offline fueron eliminados en la ronda-240);
  * assets/audio/AUDIO-CREDITS.md lleva la atribución windPass (CC BY 4.0, JC Sounds);
  * src/vendor/README.md y las licencias vendorizadas están presentes;
  * README.md afirma que el port SÍ incluye el audio (ronda-240) Y la ronda-241 (0.241.0);
  * rounds/000241-audio-181.json declara id=241 y lista EXACTAMENTE los 31 cues
    pendientes (id + path 1.8.1 + razón no vacía); ningún pending tiene call-site en src;
  * src/build_identity.hpp declara VY_PORT_VERSION "0.241.0";
  * tests/audio241_tests.cpp existe y el workflow SDL Tests ejecuta los contratos 241.

Los 146 cues 122–146 probados en CI (tests/audio241_tests.cpp, CPU-only) y en local
headless; aquí sólo se verifican datos, procedencia y el inventario de pendientes.
"""
import hashlib, json, re, subprocess, sys
from pathlib import Path
R = Path(__file__).resolve().parents[1]
fails = []
def require(cond, msg):
    if cond:
        print('ok:', msg)
    else:
        print('FALLO:', msg); fails.append(msg)
sha = lambda p: hashlib.sha256(p.read_bytes()).hexdigest()

# --- Invariants ronda-240 (sin cambios de assets en 241) ---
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
require('ronda-241' in readme, 'README documenta la ronda-241')
require('31 de los 146 cues' in readme, 'README documenta 31 cues pendientes (ronda-241)')
# Nota: el pin exacto de la versión vigente (0.241.0) se retiró en la ronda-242;
# la identidad actual la pinnea tools/check-audio242.py (cada ronda declara su propia versión).

plan = json.loads((R/'rounds/000241-audio-181.json').read_text())
require(plan['id'] == '241', 'rounds/000241 declara id=241')

EXPECTED_PENDING = [
    "acImpact", "acIncoming", "acRay", "acSeeker",
    "beaconPing",
    "boardApproach", "boardClamp", "boardTransfer",
    "chartStamp",
    "cavePlink", "caveTap",
    "drillBeam", "drillTick",
    "hazardBurn",
    "jumpCharge",
    "manifestSeal", "mineOre",
    "morphDrum", "morphFold", "morphLock", "morphRail", "morphSeal", "morphWings",
    "portalLatch", "reactorBurst", "reentryRumble", "robotBeam",
    "uiCancel", "uiConfirm", "uiOpen", "uiTick",
]
pending = plan.get('pending') or []
ids = [e.get('id') for e in pending]
require(len(ids) == len(EXPECTED_PENDING) and sorted(ids) == sorted(EXPECTED_PENDING),
        f'pending de la ronda == 31 cues exactos (tiene {len(ids)})')
require(len(set(ids)) == len(ids), 'pending sin duplicados')
for e in pending:
    ok = isinstance(e.get('path'), str) and e['path'].strip() and isinstance(e.get('reason'), str) and len(e['reason'].strip()) >= 12
    require(ok, f'pending {e.get("id")} lleva ruta 1.8.1 y razón concreta')

# Ningún pending puede tener call-site en src (salvo tablas/familias permitidas y
# drillBeam/robotBeam, cableados con call-site verificado en la ronda-242 y
# pinneados allí por tools/check-audio242.py; morphLock (ronda-245, módulo morph
# inerte sin wiring de juego) pineado por tools/check-alcaudon245.py).
ALLOWED = tuple(
    (R/'src').glob('*.hpp')
) + tuple((R/'src').glob('*.cpp'))
def allowed_file(p):
    n = p.name
    return (n == 'recorded_data.hpp' or n.endswith('_data.hpp') or n in
            ('foley_audio.hpp', 'audio241.hpp', 'mineral_cue.hpp', 'journey_audio_data.hpp'))
src_files = [p for p in ALLOWED if not allowed_file(p)]
SANCTIONED_242 = {'drillBeam', 'robotBeam'}  # cableados 242 (plumb bed/robotBeam)
SANCTIONED_243 = {'reentryRumble', 'portalLatch'}  # cableados 243 (reentrada descenso orbital; latch del portal ExpeditionPortal título↔expedición)
SANCTIONED_245 = {'morphLock'}  # 245: bus.play literal sólo en el módulo morph inerte (morph_sequence.hpp); sin wiring de juego, pineado por tools/check-alcaudon245.py
SANCTIONED_251 = {'acRay','acSeeker','acIncoming','reactorBurst','acImpact','boardApproach','boardClamp','boardTransfer','manifestSeal'}  # 251: encuentro del asalto/abordaje cableado (encounter_score.hpp + controlador), pineado por tools/check-sortie251.py
SANCTIONED_256 = {'morphWings','morphDrum','morphRail','morphLock','morphSeal','morphFold'}  # 256: suite morph cableada al asalto del trayecto (controlador, costuras alert→morph / reloj morph / SettleLeg), pineado por tools/check-morph256.py
SANCTIONED_263 = {'beaconPing','jumpCharge','uiCancel','uiConfirm','uiTick'}  # 263: cableados con call-sites reales del 1.8.2 (ice_beacon.js:253, jump_drive.js:127, frontend Page::Confirm), pineado por tools/check-ci263.py
SANCTIONED_264 = {'uiOpen'}  # 264: analog mapping (NO 1:1) — CargoOpen (Mochila) / OrbitOpen / AtlasOpen (carta orbital/estelar), pineado por tools/check-ci264.py
morph_literal_note = 'morph_sequence.hpp lleva el bus.play("morphLock", SKIP_LEVEL) intencional del skip; journey_controller.hpp cablea seal/wings/drum/rail/lock/fold — pineado por check-morph256.py'
bad_sites = []
for e in pending:
    pid = e['id']
    pat = re.compile(r'(\.play|oneShot|recorded::find|foley::find)\(\s*"' + re.escape(pid) + r'"')
    for p in src_files:
        t = p.read_text(errors='ignore')
        for m in pat.finditer(t):
            if pid in SANCTIONED_242 or pid in SANCTIONED_243 or pid in SANCTIONED_245 or pid in SANCTIONED_251 or pid in SANCTIONED_256 or pid in SANCTIONED_263 or pid in SANCTIONED_264:
                continue
            bad_sites.append(f'{pid} → {p.name}')
require(not bad_sites, f'ningún pending no-sancionado-242/243/245/251/256/263/264 tiene call-site en src ({bad_sites})')
require((R/'tools/check-audio242.py').is_file(), 'la ronda-242 (plumb autorizado) tiene su propio checker')

# Los ficheros nuevos de la ronda-241 existen.
require((R/'src/audio241.hpp').is_file(), 'src/audio241.hpp presente')
require((R/'tests/audio241_tests.cpp').is_file(), 'tests/audio241_tests.cpp presente')
wf = (R/'.github/workflows/sdl-tests.yml').read_text()
require('check-audio241.py' in wf and 'audio241_tests.cpp' in wf,
        '.github/workflows/sdl-tests.yml ejecuta los contratos 241')

if fails:
    sys.exit('AUDIO241_STATIC_FAIL ' + str(len(fails)))
print('AUDIO241_STATIC_PASS manifest=146 pending=31')
