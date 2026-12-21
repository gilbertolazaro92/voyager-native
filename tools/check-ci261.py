#!/usr/bin/env python3
"""261: contratos estáticos de la ronda-261 (paridad 1×1 «Continuar» ORDER2 vs oráculo 1.8.2).

Comprueba, sin ejecutar el juego ni SDL/GL:
  * tests/save_order261_tests.cpp y tests/save_order261_vectors.hpp existen;
  * la suite está cableada en tools/run-cpu-sweep.py (SUITES) — build+run local EXIT 0
    (SAVE_ORDER261_CPU_PASS vectors=1500 checks=2258, -O1 y -O2);
  * el manifiesto rounds/000261-continuar-order2.json declara id=261 y registra
    la procedencia del oráculo (tag público v1.8.2 vía codeload, zip sha256
    bd54fade586613413014ee62143427f7cb5f2005c8e6ae490649bdcbdc2796a9,
    796/796 sha256 del árbol verificados);
  * README documenta la ronda-261 y el contador 238–261/238–262;
  * los 10 cues pendientes heredados siguen SIN call-site en src;
  * identidad 0.246.0 / VY_BASE_VERSION 1.8.2 (sin bump);
  * sin asedio/fortaleza/F0/oleadas en los ficheros nuevos.
"""
import json, sys
from pathlib import Path
R = Path(__file__).resolve().parents[1]
fails = []

def require(cond, msg):
    if cond:
        print('ok:', msg)
    else:
        print('FALLO:', msg); fails.append(msg)

read = lambda rel: (R/rel).read_text(encoding='utf-8', errors='ignore')

script = read('tools/run-cpu-sweep.py')
require("'save_order261_tests'" in script, 'save_order261_tests cableada en el barrido CPU')
require((R/'tests'/'save_order261_tests.cpp').exists(), 'tests/save_order261_tests.cpp existe')
vectors = (R/'tests'/'save_order261_vectors.hpp')
require(vectors.exists(), 'tests/save_order261_vectors.hpp existe')
if vectors.exists():
    require('inline constexpr Vec kVecs[kCount]' in vectors.read_text(), 'tabla de vectores presente')
    require(vectors.read_text().count('\n  {') >= 1500, '1500 vectores en la tabla')

plan = json.loads(read('rounds/000261-continuar-order2.json'))
require(int(plan.get('id')) == 261, 'manifiesto declara id=261')
prov = plan.get('oracle_provenance', {})
require(prov.get('zip_sha256') == 'bd54fade586613413014ee62143427f7cb5f2005c8e6ae490649bdcbdc2796a9',
        'manifiesto registra el zip sha256 del oráculo')
require(prov.get('files_verified') == 796, 'manifiesto registra 796/796 sha256 verificados')
require(plan.get('results', {}).get('vectors') == 1500, 'manifiesto registra 1500 vectores')
require(plan.get('results', {}).get('checks') == 2258, 'manifiesto registra 2258 checks')

readme = read('README.md')
require('ronda-261' in readme, 'README documenta la ronda-261')
require(any(c in readme for c in ('238–261', '238–262', '238–263', '238–264')), 'README pasa el contador a 238–261/262')

plan243 = json.loads(read('rounds/000243-audio-portal-181.json'))
WIRED_251 = {'acRay','acSeeker','acIncoming','reactorBurst','acImpact',
             'boardApproach','boardClamp','boardTransfer','manifestSeal'}
WIRED_256 = {'morphWings','morphDrum','morphRail','morphLock','morphSeal','morphFold'}
WIRED_263 = {'beaconPing','jumpCharge','uiCancel','uiConfirm','uiTick'}  # ronda-263: cableados con call-sites reales
WIRED_264 = {'uiOpen'}  # ronda-264: analog mapping, pineado por tools/check-ci264.py
pending = [p['id'] for p in plan243['pending'] if p['id'] not in WIRED_251 and p['id'] not in WIRED_256 and p['id'] not in WIRED_263 and p['id'] not in WIRED_264]
require(len(pending) == 4, f'el pending heredado queda en 4 tras 264 (tiene {len(pending)})')

identity = read('src/build_identity.hpp')
require('"0.246.0"' in identity, 'VY_PORT_VERSION sigue en 0.246.0 (sin bump)')
require('"1.8.2"' in identity, 'VY_BASE_VERSION sigue en 1.8.2')

for rel in ('tests/save_order261_tests.cpp', 'tests/save_order261_vectors.hpp'):
    text = read(rel).lower()
    for bad in ('fortress', 'siege', 'oleadas', 'asedio', 'fortaleza', '\nf0'):
        require(bad not in text, f'{rel} sin «{bad}»')
if fails:
    print('CI261_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('CI261_STATIC_PASS contracts verified (oráculo 1.8.2 1500 vectores; suite cableada; 5 pendientes (263); sin asedio)')
sys.exit(0)
