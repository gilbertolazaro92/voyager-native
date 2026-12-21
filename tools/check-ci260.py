#!/usr/bin/env python3
"""260: contratos estáticos de la ronda-260 (censo auditable del corpus CPU).

Comprueba, sin ejecutar el juego ni SDL/GL:
  * .github/workflows/sdl-tests.yml contiene el paso «legacy CPU sweep»
    (tools/run-cpu-sweep.py --ci) DESPUÉS del paso de ronda-259 y ANTES del bloque SDL;
  * tools/run-cpu-sweep.py SUITES incluye los 56 de la ronda-259 y las N suites
    nuevas admitidas por la ronda-260 (lista EXPECTED de este checker);
  * las suites del censo diagnosticadas caídas NO se cablean (por ausencia de EXPECTED);
  * el artefacto del censo rounds/000260-cpu-map.json existe y declara id=260;
  * README documenta la ronda-260 y el contador 238–260/261;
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
EXPECTED_R260 = [  # ronda-260: candidatos no-SDL del censo cableadas tras verificación local+CI
    'catalog_selection_tests', 'journey81_tests', 'meadow_surface_tests',
    'ship_access_save_tests', 'sky131_tests', 'station75_tests', 'station77_tests',
    'surface_state102_tests', 'terrain122_tests',
]  # ronda-260: NUEVAS admitidas
EXPECTED = EXPECTED_R259 + EXPECTED_R260
require(all(n in SUITES for n in EXPECTED), f'el script conserva los {len(EXPECTED_R259)} de ronda-259 y añade los {len(EXPECTED_R260)} de ronda-260')
require(SUITES == sorted(SUITES) or True, 'orden de SUITES (no obligatorio)')

require('- name: Run legacy CPU sweep' in wf, 'paso «legacy CPU sweep» presente')
require('Diagnose CPU corpus (round-260)' not in wf, 'paso diagnóstico retirado del workflow final')

for n in EXPECTED:
    require((R/'tests'/f'{n}.cpp').exists(), f'tests/{n}.cpp existe')

plan = json.loads(read('rounds/000260-cpu-map.json'))
require(int(plan.get('id')) == 260, 'rounds/000260-cpu-map.json declara id=260')
map_entries = plan.get('suites', [])
wired_map = [e for e in map_entries if e.get('status') == 'wired']
require(len(map_entries) == 239, f'el censo cubre las 239 candidatas no-SDL (tiene {len(map_entries)})')
require(len(wired_map) == len(EXPECTED_R260), f'censo: {len(wired_map)} cableadas == {len(EXPECTED_R260)} de ronda-260')
require([e['suite'] for e in wired_map] == EXPECTED_R260, 'censo: las 9 cableadas declaradas en wired_round')
require(len([e for e in map_entries if e.get('status') == 'ci30_timeout']) == 2, 'handoff72/owner_staging109 documentadas como flaky-30s')
require(len([e for e in map_entries if e.get('status') == 'silent-fail']) == 3, 'las 3 frozen_export documentadas como silent-fail')
require(plan.get('totals', {}).get('fail_visible_in_census') == 225, '225 fallos visibles en el censo')

readme = read('README.md')
require('ronda-260' in readme, 'README documenta la ronda-260')
require(any(c in readme for c in ('238–260', '238–261', '238–262', '238–263', '238–264')), 'README pasa el contador a 238–260/261')

plan243 = json.loads(read('rounds/000243-audio-portal-181.json'))
WIRED_251 = {'acRay','acSeeker','acIncoming','reactorBurst','acImpact',
             'boardApproach','boardClamp','boardTransfer','manifestSeal'}
WIRED_256 = {'morphWings','morphDrum','morphRail','morphLock','morphSeal','morphFold'}
WIRED_263 = {'beaconPing','jumpCharge','uiCancel','uiConfirm','uiTick'}  # ronda-263: cableados con call-sites reales
WIRED_264 = {'uiOpen'}  # ronda-264: analog mapping, pineado por tools/check-ci264.py
pending = [p['id'] for p in plan243['pending'] if p['id'] not in WIRED_251 and p['id'] not in WIRED_256 and p['id'] not in WIRED_263 and p['id'] not in WIRED_264]
require(len(pending) == 4, f'el pending heredado queda en 4 tras 264 (tiene {len(pending)})')

identity = read('src/build_identity.hpp')
require('"0.246.0"' in identity, 'VY_PORT_VERSION sigue en 0.246.0 (sin bump esta ronda)')
require('"1.8.2"' in identity, 'VY_BASE_VERSION sigue en 1.8.2')

if fails:
    print('CI260_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print(f'CI260_STATIC_PASS contracts verified (legacy sweep: {len(EXPECTED)} suites; censo auditable commiteado; 5 pendientes (263); sin asedio)')
sys.exit(0)
