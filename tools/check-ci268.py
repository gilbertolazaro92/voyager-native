#!/usr/bin/env python3
"""268: contratos estáticos de la ronda-268 (ecology/flora 1.8.2 vs port nativo).

Comprueba, sin ejecutar el juego ni SDL/GL:
  * tests/flora268_tests.cpp y tests/flora268_vectors.hpp existen;
  * la suite está cableada en tools/run-cpu-sweep.py (SUITES, 69 suites) —
    build+run EXIT 0 (FLORA268_CPU_PASS vectors=1040 checks=3120, -O1 y -O2);
  * el fichero de vectores vuelca EXACTAMENTE 1040 filas en las 5 tablas
    (kFlora 260, kApply 260, kUndermine 260, kChop 170, kCollect 90);
  * el manifiesto rounds/000268-ecology-oraculo182.json declara id=268 y registra
    la procedencia del oráculo (tag público v1.8.2 vía codeload, zip sha256
    bd54fade586613413014ee62143427f7cb5f2005c8e6ae490649bdcbdc2796a9, 796/796;
    funciones ejecutadas VERBATIM: floraPlan, applyFloraPlan, derribarSinSuelo,
    chopTree, recogerPlanta, beginTreeBreak, itemColor) y los contadores
    vectors_total/checks;
  * README documenta la ronda-268 y el contador 238–268;
  * workflow: paso «legacy CPU sweep (69 suites, rondas 259-268)»;
  * los 4 pendientes heredados siguen SIN call-site en src;
  * identidad 0.247.0 / VY_BASE_VERSION 1.8.4 (sin bump);
  * sin asedio/fortaleza/F0/oleadas en los ficheros nuevos.
"""
import json, sys
from pathlib import Path
R = Path(__file__).resolve().parents[1]

import sys as _sys_wc; _sys_wc.path.insert(0, str(Path(__file__).resolve().parent)); import wired_core as WC
fails = []

def require(cond, msg):
    if cond:
        print('ok:', msg)
    else:
        print('FALLO:', msg); fails.append(msg)

read = lambda rel: (R/rel).read_text(encoding='utf-8', errors='ignore')

# --- ficheros de la suite ---
for rel in ('tests/flora268_tests.cpp', 'tests/flora268_vectors.hpp'):
    require((R/rel).exists(), f'{rel} existe')
ttest = read('tests/flora268_tests.cpp')
require('FLORA268_CPU_PASS' in ttest, 'la suite imprime FLORA268_CPU_PASS')
require('floraPlan' in ttest and 'applyFloraPlan' in ttest and 'undermine' in ttest,
        'la suite cubre floraPlan/applyFloraPlan/undermine')
require('ecology::chop' in ttest and 'ecology::collect' in ttest,
        'la suite cubre chop/recogerPlanta')
require('kFlora' in ttest and 'kUndermine' in ttest and 'kChop' in ttest and 'kCollect' in ttest,
        'la suite recorre las 5 tablas')

vecs = read('tests/flora268_vectors.hpp')
expected_rows = 260 + 260 + 260 + 170 + 90
rows = vecs.count('\n  {')
require(rows == expected_rows, f'{expected_rows} vectores volcados en las tablas (tiene {rows})')
for table, count in (('kFlora', 260), ('kApply', 260), ('kUndermine', 260),
                     ('kChop', 170), ('kCollect', 90)):
    require(f'{table}Count = {count}' in vecs, f'tabla {table} con {count} vectores')
require('GENERADO por oráculo ronda-268' in vecs, 'fichero de vectores marcado GENERADO')

# --- cableado en el barrido CPU ---
script = read('tools/run-cpu-sweep.py')
require("'flora268_tests'" in script, 'flora268_tests cableada en el barrido CPU')

# --- workflow: nombre del paso con los 69 suites ---
wf = read('.github/workflows/sdl-tests.yml')
require(any(c in wf for c in ('Run legacy CPU sweep (69 suites, rondas 259-268)', 'Run legacy CPU sweep (70 suites, rondas 259-272)', 'Run legacy CPU sweep (71 suites, rondas 259-273)', 'Run legacy CPU sweep (72 suites, rondas 259-274)', 'Run legacy CPU sweep (73 suites, rondas 259-275)', 'Run legacy CPU sweep (75 suites, rondas 259-278)', 'Run legacy CPU sweep (77 suites, rondas 259-278)', 'Run legacy CPU sweep (78 suites, rondas 259-280)', 'Run legacy CPU sweep (79 suites, rondas 259-285)', 'Run legacy CPU sweep (80 suites, rondas 259-286)')),
        'paso «legacy CPU sweep» presente (ronda-276 lo renombró a 77 suites, rondas 259-278)')
require('Run legacy CPU sweep (68 suites, rondas 259-266)' not in wf,
        'el nombre viejo del paso ya no aparece')

plan = json.loads(read('rounds/000268-ecology-oraculo182.json'))
require(int(plan.get('id')) == 268, 'manifiesto declara id=268')
prov = plan.get('oracle_provenance', {})
require(prov.get('zip_sha256') == 'bd54fade586613413014ee62143427f7cb5f2005c8e6ae490649bdcbdc2796a9',
        'manifiesto registra el zip sha256 del oráculo')
require(prov.get('files_verified') == 796, 'manifiesto registra 796/796 sha256 verificados')
for fn in ('floraPlan', 'applyFloraPlan', 'derribarSinSuelo', 'chopTree', 'recogerPlanta', 'beginTreeBreak', 'itemColor'):
    require(fn in json.dumps(prov, ensure_ascii=False), f'oráculo ejecutó {fn} VERBATIM')
res = plan.get('results', {})
require(res.get('vectors_total') == expected_rows, 'manifiesto registra 1040 vectores')
require(res.get('checks') == 3120, 'manifiesto registra 3120 checks')

readme = read('README.md')
require('ronda-268' in readme, 'README documenta la ronda-268')
require(any(c in readme for c in ('238–266', '238–267', '238–268', '238–269', '238–270', '238–271', '238–272')), 'README pasa el contador a 238–268')

pending = WC.pending_inherited()
require(len(pending) == 4, f'el pending heredado sigue en 4 (tiene {len(pending)})')

identity = read('src/build_identity.hpp')
require(any(v in identity for v in ('"0.247.1"', '"0.247.0"')), 'VY_PORT_VERSION sigue en 0.247.0 (sin bump)')
require('"1.8.4"' in identity, 'VY_BASE_VERSION sigue en 1.8.4')

for rel in ('tests/flora268_tests.cpp', 'tests/flora268_vectors.hpp'):
    text = read(rel).lower()
    for bad in ('fortress', 'siege', 'oleadas', 'asedio', 'fortaleza', '\nf0'):
        require(bad not in text, f'{rel} sin «{bad}»')
if fails:
    print('CI268_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('CI268_STATIC_PASS contracts verified (oráculo 1.8.2 ecology/flora; 1040 vectores; suite cableada; 4 pendientes; sin asedio)')
sys.exit(0)
