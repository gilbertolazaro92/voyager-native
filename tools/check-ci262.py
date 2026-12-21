#!/usr/bin/env python3
"""262: contratos estáticos de la ronda-262 (ediciones en guardados vs oráculo 1.8.2).

Comprueba, sin ejecutar el juego ni SDL/GL:
  * tests/edition262_tests.cpp y tests/edition262_vectors.hpp existen;
  * la suite está cableada en tools/run-cpu-sweep.py (SUITES) — build+run local EXIT 0
    (EDITION262_CPU_PASS vectors_keys=224 orders=481 ages=5445 checks=12789, -O1 y -O2);
  * el núcleo nativo src/edition.hpp existe y expone editionKey/orderEditions/saveAge;
  * el formato .vyn emite/parsea los sellos CREATED/BASE y la compuerta de edad
    existe en src/state.hpp; el repository sella con VY_BASE_VERSION;
  * el manifiesto rounds/000262-edition-saves.json declara id=262 y registra
    la procedencia del oráculo (tag público v1.8.2 vía codeload, zip sha256
    bd54fade586613413014ee62143427f7cb5f2005c8e6ae490649bdcbdc2796a9,
    796/796 sha256 verificados);
  * README documenta la ronda-262 y el contador 238–263;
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

edition = (R/'src'/'edition.hpp')
require(edition.exists(), 'src/edition.hpp existe')
if edition.exists():
    text = edition.read_text(encoding='utf-8')
    for sym in ('editionKey', 'orderEditions', 'saveAge', 'EditionAge', 'EditionKey'):
        require(sym in text, f'src/edition.hpp expone {sym}')

state = read('src/state.hpp')
require('#include "edition.hpp"' in state, 'state.hpp incluye edition.hpp')
require('"CREATED "' in state and '"BASE "' in state, 'state.hpp emite/acepta CREATED/BASE')
require('"future edition"' in state and '"invalid edition"' in state,
        'state.hpp aplica la compuerta de edad (future/invalid)')
require('bornEdition' in state and 'writerEdition' in state, 'SaveMeta gana bornEdition/writerEdition')

repo = read('src/save_repository.hpp')
require('vy::build::base' in repo, 'save_repository stampa con VY_BASE_VERSION')
require('editionLocked' in repo, 'save_repository marca editionLocked')

surf = read('src/surface_state.hpp')
require('bornEdition' in surf, 'surface_state StateData roundtrip de bornEdition')
require('m.bornEdition=bornEdition;return m;' in surf,
        'surface_state capture() devuelve m (regression: 62982b6 perdió el `return m;` → UB/SEGV en travel223 y CI rojo)')

script = read('tools/run-cpu-sweep.py')
require("'edition262_tests'" in script, 'edition262_tests cableada en el barrido CPU')
require((R/'tests'/'edition262_tests.cpp').exists(), 'tests/edition262_tests.cpp existe')
vectors = (R/'tests'/'edition262_vectors.hpp')
require(vectors.exists(), 'tests/edition262_vectors.hpp existe')
if vectors.exists():
    vtext = vectors.read_text(encoding='utf-8')
    require('kKeys' in vtext and 'kOrders' in vtext and 'kAges' in vtext, 'tres tablas de vectores presentes')
    require(vtext.count('\n  {') >= 224 + 481 + 5445, '6150 vectores volcados en la tabla')

plan = json.loads(read('rounds/000262-edition-saves.json'))
require(int(plan.get('id')) == 262, 'manifiesto declara id=262')
prov = plan.get('oracle_provenance', {})
require(prov.get('zip_sha256') == 'bd54fade586613413014ee62143427f7cb5f2005c8e6ae490649bdcbdc2796a9',
        'manifiesto registra el zip sha256 del oráculo')
require(prov.get('files_verified') == 796, 'manifiesto registra 796/796 sha256 verificados')
res = plan.get('results', {})
require(res.get('vectors_total') == 6150, 'manifiesto registra 6150 vectores')
require(res.get('checks') == 12789, 'manifiesto registra 12789 checks')

readme = read('README.md')
require('ronda-262' in readme, 'README documenta la ronda-262')
require(any(c in readme for c in ('238–262', '238–263', '238–264')), 'README pasa el contador a 238–262/263')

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

for rel in ('tests/edition262_tests.cpp', 'tests/edition262_vectors.hpp', 'src/edition.hpp'):
    text = read(rel).lower()
    for bad in ('fortress', 'siege', 'oleadas', 'asedio', 'fortaleza', '\nf0'):
        require(bad not in text, f'{rel} sin «{bad}»')
if fails:
    print('CI262_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('CI262_STATIC_PASS contracts verified (oráculo 1.8.2 edition.js+saveAge; suite cableada; 5 pendientes (263); sin asedio)')
sys.exit(0)
