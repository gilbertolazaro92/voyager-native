#!/usr/bin/env python3
"""284: contratos estáticos de la ronda-284 (allow-list de capacidad {8,40,41}).

La tercera CI del PR #37 (run 51532717253) dejó el sweep en n=4:
materialize100, probe_surface y catalog_selection («Unsupported patrol
capacity») y surface_state102. Causa: la 283 cambió la allow-list de
combat.hpp a {8,41}, pero consumidores históricos (tests y el header de
referencia de materialize100) validan con el límite 40. La allow-list
vigente es {8,40,41}: el límite lo declara el llamador según la generación
del campo (40 histórico; 41 catálogo desde la 283), y un roster de 41
validado con límite 40 sigue rechazado por tamaño. La sonda negativa de
catalog_selection_tests («41 es inválido») pasa a 42.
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

# --- identidad (sin bump) ---
bi = read('src/build_identity.hpp')
require('#define VY_PORT_VERSION "0.247.1"' in bi, 'VY_PORT_VERSION sigue en 0.247.1 (sin bump)')
require('#define VY_BASE_VERSION "1.8.4"' in bi, 'VY_BASE_VERSION sigue en 1.8.4')

# --- manifiesto de ronda ---
plan = json.loads(read('rounds/000284-capacidad-40-41.json'))
require(int(plan.get('id')) == 284, 'manifiesto declara id=284')

# --- allow-list triple y sonda negativa ---
combat = read('src/combat.hpp')
require('rosterLimit!=8&&rosterLimit!=40&&rosterLimit!=41' in combat,
        'combat.hpp: capacidades admitidas {8,40,41} (validate y readPatrol)')
require('f.validate(World{},true,42)' in read('tests/catalog_selection_tests.cpp'),
        'catalog_selection_tests: la sonda de límite inválido es 42 (41 válido desde la 283)')
require('next.size()>41' in read('src/meadow_surface.hpp'),
        'meadow_surface.hpp: el append sigue admitiendo la unidad 41 (283 intacta)')

# --- documentación de cierre ---
readme = read('README.md')
require('ronda-284' in readme, 'README documenta la ronda-284')
require('238–284' in readme, 'README pasa el rango vigente a 238–284')
av = json.loads(read('reference/active-version.json'))
require('284' in (av.get('current_priority') or ''), 'active-version: prioridad a la ronda-284')
require(av.get('port_source_version') == '0.247.1' and av.get('version') == '1.8.4', 'active-version: identidad intacta')

# --- cableado ---
require('"ci284"' in read('tools/check-all.py'), 'check-all.py registra ci284')
require("'238–284'" in read('tools/check-manifests.py'), 'check-manifests admite el rango 238–284')
require('Run CI284 static contracts' in read('.github/workflows/sdl-tests.yml'), 'workflow ejecuta CI284 en fast-contracts')
require("'fort280_tests': 1200" in read('tools/run-cpu-sweep.py'), 'run-cpu-sweep.py conserva SUITE_TIMEOUTS (283 intacta)')

if fails:
    print(f'CI284_STATIC_FAIL n={len(fails)} -> {"; ".join(fails)}')
    sys.exit(1)
print('CI284_STATIC_PASS allow-list de capacidad {8,40,41}; sonda negativa de catalog_selection en 42')
