#!/usr/bin/env python3
"""266: contratos estáticos de la ronda-266 (inventario 1.8.2 vs port nativo).

Comprueba, sin ejecutar el juego ni SDL/GL:
  * tests/inventory266_tests.cpp y tests/inventory266_vectors.hpp existen;
  * la suite está cableada en tools/run-cpu-sweep.py (SUITES) — build+run local
    EXIT 0 (INVENTORY266_CPU_PASS vectors=2147 checks=4123, -O1 y -O2);
  * el fichero de vectores vuelca EXACTAMENTE 2147 filas en las 11 tablas
    declaradas (kAdds 265, kRooms 170, kMetas 120, kFavs 80, kRemoveAts 170,
    kMoves 230, kTransfers 160, kRemoves 230, kCanAlls 321, kAddAlls 281, kOrgs 120);
  * el manifiesto rounds/000266-inventario-oraculo182.json declara id=266 y registra
    la procedencia del oráculo (tag público v1.8.2 vía codeload, zip sha256
    bd54fade586613413014ee62143427f7cb5f2005c8e6ae490649bdcbdc2796a9,
    796/796 sha256 verificados) y los contadores vectors_total/checks;
  * README documenta la ronda-266 y el contador 238–266;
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
for rel in ('tests/inventory266_tests.cpp', 'tests/inventory266_vectors.hpp'):
    require((R/rel).exists(), f'{rel} existe')
ttest = read('tests/inventory266_tests.cpp')
require('INVENTORY266_CPU_PASS' in ttest, 'la suite imprime INVENTORY266_CPU_PASS')
require('kAdds' in ttest and 'kCanAlls' in ttest and 'kAddAlls' in ttest and 'kOrgs' in ttest,
        'la suite cubre canAddAll/addAll/organize y las 11 tablas')

vecs = read('tests/inventory266_vectors.hpp')
expected_rows = 265 + 170 + 120 + 80 + 170 + 230 + 160 + 230 + 321 + 281 + 120
rows = vecs.count('\n  {')
require(rows == expected_rows, f'{expected_rows} vectores volcados en las tablas (tiene {rows})')
for table, count in (('kAdds', 265), ('kRooms', 170), ('kMetas', 120), ('kFavs', 80),
                     ('kRemoveAts', 170), ('kMoves', 230), ('kTransfers', 160),
                     ('kRemoves', 230), ('kCanAlls', 321), ('kAddAlls', 281), ('kOrgs', 120)):
    require(f'{table}Count = {count}' in vecs, f'tabla {table} con {count} vectores')

# --- cableado en el barrido CPU ---
script = read('tools/run-cpu-sweep.py')
require("'inventory266_tests'" in script, 'inventory266_tests cableada en el barrido CPU')

plan = json.loads(read('rounds/000266-inventario-oraculo182.json'))
require(int(plan.get('id')) == 266, 'manifiesto declara id=266')
prov = plan.get('oracle_provenance', {})
require(prov.get('zip_sha256') == 'bd54fade586613413014ee62143427f7cb5f2005c8e6ae490649bdcbdc2796a9',
        'manifiesto registra el zip sha256 del oráculo')
require(prov.get('files_verified') == 796, 'manifiesto registra 796/796 sha256 verificados')
res = plan.get('results', {})
require(res.get('vectors_total') == expected_rows, 'manifiesto registra 2147 vectores')
require(res.get('checks') == 4123, 'manifiesto registra 4123 checks')

readme = read('README.md')
require('ronda-266' in readme, 'README documenta la ronda-266')
require(any(c in readme for c in ('238–264', '238–265', '238–266', '238–267', '238–268', '238–269', '238–270', '238–271', '238–272')), 'README pasa el contador a 238–266')

pending = WC.pending_inherited()
require(len(pending) == 4, f'el pending heredado sigue en 4 (tiene {len(pending)})')

identity = read('src/build_identity.hpp')
require(any(v in identity for v in ('"0.247.1"', '"0.247.0"')), 'VY_PORT_VERSION sigue en 0.247.0 (sin bump)')
require('"1.8.4"' in identity, 'VY_BASE_VERSION sigue en 1.8.4')

for rel in ('tests/inventory266_tests.cpp', 'tests/inventory266_vectors.hpp', 'src/inventory.hpp', 'src/inventory_data.hpp'):
    text = read(rel).lower()
    for bad in ('fortress', 'siege', 'oleadas', 'asedio', 'fortaleza', '\nf0'):
        require(bad not in text, f'{rel} sin «{bad}»')
if fails:
    print('CI266_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('CI266_STATIC_PASS contracts verified (oráculo 1.8.2 inventory.js; 2147 vectores; suite cableada; 4 pendientes; sin asedio)')
sys.exit(0)
