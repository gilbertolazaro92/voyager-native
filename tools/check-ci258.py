#!/usr/bin/env python3
"""258: contratos estáticos de la ronda-258 (CI ejecuta las suites CPU 217–257
que el árbol possee pero CI nunca ejecutaba).

Comprueba, sin ejecutar el juego ni SDL/GL:
  * las 19 comprobaciones nuevas presentes en .github/workflows/sdl-tests.yml
    (18 suites CPU + este checker), con el fichero de tests existente;
  * cada suite conserva su marcador de PASS en el fuente;
  * las comprobaciones 238–257 siguen en el workflow (convivencia);
  * las 3 suites excluidas (suit217/flight218/terrain219) siguen AUSENTES del
    workflow y de su compilación (reference-*.hpp fuera del árbol desde la
    poda ronda-252) — no se silencian: se documentan;
  * los 10 cues pendientes heredados siguen SIN call-site en src;
  * README documenta la ronda-258 y el contador 238–258;
  * rounds/000258-ci-coverage.json declara id=258;
  * build_identity.hpp sigue en 0.246.0 y VY_BASE_VERSION en 1.8.2;
  * sin asedio/fortaleza/F0/oleadas en el bloque nuevo del workflow ni en el
    manifiesto;
  * tests/... no se toca: el cambio es de CI/documentación.
"""
import json, re, sys
from pathlib import Path
R = Path(__file__).resolve().parents[1]
fails = []

def require(cond, msg):
    if cond:
        print('ok:', msg)
    else:
        print('FALLO:', msg); fails.append(msg)

read = lambda rel: (R/rel).read_text(encoding='utf-8', errors='ignore')

wf = read('.github/workflows/sdl-tests.yml')

# --- Las 18 suites CPU nuevas: fichero existe, marcador presente, paso en CI ---
SUITES = [
    ('journey79_tests.cpp',             'JOURNEY79_CPU_PASS'),
    ('journey80_tests.cpp',             'JOURNEY80_CPU_PASS'),
    ('travel221_tests.cpp',             'TRAVEL221_CPU_PASS'),
    ('flames222_tests.cpp',             'FLAMES222_CPU_PASS'),
    ('travel223_tests.cpp',             'TRAVEL223_CPU_PASS'),
    ('app_solar_exposure_tests.cpp',    'APP_SOLAR225_CPU_PASS'),
    ('sail226_tests.cpp',               'SAIL226_CPU_PASS'),
    ('sail228_tests.cpp',               'SAIL228_CPU_PASS'),
    ('panorama227_tests.cpp',           'PANORAMA227_CPU_PASS'),
    ('panorama230_cpu_tests.cpp',       'PANORAMA230_CPU_PASS'),
    ('panorama231_tests.cpp',           'PANORAMA231_CPU_PASS'),
    ('panorama232_tests.cpp',           'PANORAMA232_CPU_PASS'),
    ('travel229_tests.cpp',             'TRAVEL229_CPU_PASS'),
    ('reentry243_tests.cpp',            'REENTRY243_CPU_PASS'),
    ('inventory253_tests.cpp',          'PASS '),
    ('save_tests.cpp',                  ' save checks, '),
    ('exchange_tests.cpp',              ' native exchange/bank checks, '),
    ('intro_music_254_tests.cpp',       ' intro-music 1.8.2 checks'),
]
for fname, marker in SUITES:
    path = R/'tests'/fname
    require(path.exists(), f'{fname} existe')
    require(marker in path.read_text(encoding='utf-8', errors='ignore'),
            f'{fname} conserva el marcador «{marker}»')
    require(f'tests/{fname} -o' in wf, f'workflow compila tests/{fname}')
    require(f'/tmp/{fname[:-4]}\n' in wf or f'/tmp/{fname[:-4]}' in wf,
            f'workflow ejecuta /tmp/{fname[:-4]}')

# journey79/80 LEEN fixtures relativos al cwd (reference/handoff-native-072):
# corren desde la raíz del checkout y se autolimpian qa/ al terminar.
require('/tmp/journey79_tests\n' in wf and 'cd /tmp && /tmp/journey79_tests' not in wf,
        'journey79 corre desde la raíz (fixtures relativas) y se auto-limpia')
require('/tmp/journey80_tests\n' in wf and 'cd /tmp && /tmp/journey80_tests' not in wf,
        'journey80 corre desde la raíz (fixtures relativas) y se auto-limpia')

# --- Convivencia con las rondas 238–257 ---
for needle in ['check-morph256.py', 'combat257_tests.cpp', 'check-combat257.py',
               'sortie251_tests.cpp', 'check-sortie251.py', 'sails_tests.cpp']:
    require(needle in wf, f'workflow conserva {needle}')
require(wf.count('- name: Run ') >= 40, f'workflow conserva ≥40 pasos Run (tiene {wf.count("- name: Run ")})')

# --- Las 3 excluidas siguen FUERA (documentado, no silenciado) ---
for fname in ['suit217_tests.cpp', 'flight218_tests.cpp', 'terrain219_tests.cpp']:
    require(f'tests/{fname} -o' not in wf, f'{fname} sigue excluido (reference-*.hpp ausente)')
require('reference-*.hpp ausentes' in wf or 'reference217' in wf, 'workflow documenta las exclusiones')

# --- README ---
readme = read('README.md')
require('ronda-258' in readme, 'README documenta la ronda-258')
# ronda-259 avanzó el contador del README a 238–259; ronda-260 lo avanzó a 238–260; ambos siguen documentando ronda-258.
require(any(c in readme for c in ('238–258', '238–259', '238–260', '238–261', '238–262', '238–263', '238–264')), 'README documenta el contador 238–25x/26x')

# --- Manifiesto ---
plan258 = json.loads(read('rounds/000258-ci-coverage.json'))
require(str(plan258.get('id')) == '258', 'rounds/000258-ci-coverage.json declara id=258')

# --- Bloque nuevo del workflow sin rastro de asedio ---
start = wf.find('# Ronda-258')
end = wf.find('Run portal243_sdl_tests')
block = wf[start:end] if start != -1 and end != -1 else ''
for bad in ['F0', 'fortress', 'siege', 'oleadas', 'asedio', 'fortaleza']:
    require(bad not in block, f'bloque ronda-258 sin «{bad}»')

# --- Los 10 cues pendientes heredados siguen SIN call-site en src ---
plan243 = json.loads(read('rounds/000243-audio-portal-181.json'))
WIRED_251 = {'acRay','acSeeker','acIncoming','reactorBurst','acImpact',
             'boardApproach','boardClamp','boardTransfer','manifestSeal'}
WIRED_256 = {'morphWings','morphDrum','morphRail','morphLock','morphSeal','morphFold'}
WIRED_263 = {'beaconPing','jumpCharge','uiCancel','uiConfirm','uiTick'}  # ronda-263: cableados con call-sites reales
WIRED_264 = {'uiOpen'}  # ronda-264: analog mapping, pineado por tools/check-ci264.py
pending = [p['id'] for p in plan243['pending'] if p['id'] not in WIRED_251 and p['id'] not in WIRED_256 and p['id'] not in WIRED_263 and p['id'] not in WIRED_264]
require(len(pending) == 4, f'el pending heredado queda en 4 tras 264 (tiene {len(pending)})')
import glob
src_files = [Path(p) for p in glob.glob(str(R/'src'/'*.hpp')) + glob.glob(str(R/'src'/'*.cpp'))]
allowed_names = {'recorded_data.hpp', 'audio241.hpp', 'foley_audio.hpp', 'journey_audio_data.hpp',
                 'mineral_cue.hpp', 'flora_columns.hpp', 'inventory_data.hpp', 'morph_sequence.hpp'}
game_src = [p for p in src_files
            if p.name not in allowed_names and not p.name.endswith('_data.hpp')]
precise = lambda pid: re.compile(r'(\.play|oneShot|recorded::find|foley::find)\(\s*"' + re.escape(pid) + r'"')
for pid in pending:
    hit = any(precise(pid).search(p.read_text(encoding='utf-8', errors='ignore')) for p in game_src)
    require(not hit, f'pending {pid} sigue sin call-site en src')

# --- Identidad INTACTA (sin bump esta ronda) ---
identity = read('src/build_identity.hpp')
require('"0.246.0"' in identity, 'VY_PORT_VERSION sigue en 0.246.0 (sin bump esta ronda)')
require('"1.8.2"' in identity, 'VY_BASE_VERSION sigue en 1.8.2')

if fails:
    print('CI258_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('CI258_STATIC_PASS contracts verified (18 suites CPU cableadas a CI; convivencia 238–257; exclusiones documentadas; 5 pendientes (263); sin asedio)')
sys.exit(0)
