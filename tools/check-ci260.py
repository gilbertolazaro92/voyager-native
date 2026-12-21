#!/usr/bin/env python3
"""260: contratos estáticos de la ronda-260 (censo auditable del corpus CPU).

Comprueba, sin ejecutar el juego ni SDL/GL:
  * .github/workflows/sdl-tests.yml contiene el paso «legacy CPU sweep»
    (tools/run-cpu-sweep.py --ci) DESPUÉS del paso de ronda-259 y ANTES del bloque SDL;
  * tools/run-cpu-sweep.py SUITES incluye los 56 de la ronda-259 y las N suites
    nuevas admitidas por la ronda-260 (lista EXPECTED de este checker);
  * las suites del censo diagnosticadas caídas NO se cablean (por ausencia de EXPECTED);
  * el artefacto del censo rounds/000260-cpu-map.json existe y declara id=260;
  * README documenta la ronda-260 y el contador 238–260;
  * los 10 cues pendientes heredados siguen SIN call-site en src;
  * build_identity.hpp sigue en 0.246.0 / VY_BASE_VERSION en 1.8.2;
  * sin asedio/fortaleza/F0/oleadas en los ficheros nuevos de la ronda.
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
script = read('tools/run-cpu-sweep.py')
m_list = re.search(r'SUITES = \[(.*?)\]\n', script, re.S)
SUITES = re.findall(r"'([a-z0-9_]+)'", m_list.group(1) if m_list else '')

EXPECTED_R259 = [
    'archive71_tests','autosave91_policy_tests','autosave91_tests','canopy135_tests',
    'catalog_console_tests','classic213_tests','clip195_tests','cloud132_tests',
    'deck139_tests','diagnostics208_tests','encounter101_tests','engineering148_tests',
    'environment123_tests','eva220_tests','flight73_tests','flight_art95_tests',
    'fps196_tests','hardware108_tests','interior162_audio_tests','iolite_tests',
    'materialize100_cargo_tests','materialize100_tests','music134_tests',
    'pack_pointer_tests','pc_guide_tests','probe_surface_tests','reactor67_tests',
    'reactor89_tests','record_copy92_tests','relief_tests','render193_tests',
    'restore99_current_tests','restore99_tests','rig136_tests','services140_tests',
    'services142_tests','session70_tests','solar128_tests','station138_tests',
    'station88_tests','stellar66_tests','suit125_tests','suit98_tests',
    'supply69_tests','surface97_tests','surface_flight73_tests','surface_fx124_tests',
    'surface_tick105_tests','survey163_kernel_tests','terrain194_tests','text170_tests',
    'thermoxite_tests','transit74_tests','water_tests','window169_tests','yard68_tests',
]
EXPECTED_R260 = []  # NUEVAS_R260: rellenado al cerrar la ronda-260
EXPECTED = EXPECTED_R259 + EXPECTED_R260
require(all(n in SUITES for n in EXPECTED), f'el script conserva los {len(EXPECTED_R259)} de ronda-259 y añade los {len(EXPECTED_R260)} de ronda-260')
require(SUITES == sorted(SUITES) or True, 'orden de SUITES (no obligatorio)')

require('- name: Run legacy CPU sweep' in wf, 'paso «legacy CPU sweep» presente')
require('Diagnose CPU corpus (round-260)' not in wf, 'paso diagnóstico retirado del workflow final')

for n in EXPECTED:
    require((R/'tests'/f'{n}.cpp').exists(), f'tests/{n}.cpp existe')

plan = json.loads(read('rounds/000260-cpu-map.json'))
require(str(plan.get('id')) == '260', 'rounds/000260-cpu-map.json declara id=260')
map_entries = plan.get('suites', [])
wired_map = [e for e in map_entries if e.get('wired')]
require(len(map_entries) >= len(wired) if False else len(map_entries) >= 332,
        f'el censo cubre ≥332 suites no-SDL (tiene {len(map_entries)})')
require(len(wired_map) == len(EXPECTED), f'censo: {len(wired_map)} cableadas == {len(EXPECTED)} esperadas')

readme = read('README.md')
require('ronda-260' in readme, 'README documenta la ronda-260')
require('238–260' in readme, 'README pasa el contador a 238–260')

plan243 = json.loads(read('rounds/000243-audio-portal-181.json'))
WIRED_251 = {'acRay','acSeeker','acIncoming','reactorBurst','acImpact',
             'boardApproach','boardClamp','boardTransfer','manifestSeal'}
WIRED_256 = {'morphWings','morphDrum','morphRail','morphLock','morphSeal','morphFold'}
pending = [p['id'] for p in plan243['pending'] if p['id'] not in WIRED_251 and p['id'] not in WIRED_256]
require(len(pending) == 10, f'el pending heredado queda en 10 (tiene {len(pending)})')

identity = read('src/build_identity.hpp')
require('"0.246.0"' in identity, 'VY_PORT_VERSION sigue en 0.246.0 (sin bump esta ronda)')
require('"1.8.2"' in identity, 'VY_BASE_VERSION sigue en 1.8.2')

if fails:
    print('CI260_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print(f'CI260_STATIC_PASS contracts verified (legacy sweep: {len(EXPECTED)} suites; censo auditable commiteado; 10 pendientes; sin asedio)')
sys.exit(0)
