#!/usr/bin/env python3
"""283: contratos estáticos de la ronda-283 (capacidad de catálogo 41 + timeouts del sweep).

La re-corrida de CI del PR #37 (run 51518328683) dejó el sweep en rojo con
n=2 (log del job leído en verde de evidencia):
  * meadow_surface_tests: «Meadow watch exceeds catalogue capacity». Con los
    cupos JS de la 280, una fortaleza danger-1 llena su roster (40 = suma de
    cupos ×5 con tope 15/zona) y la vigía de pradera es la unidad 41; en JS
    `addMeadowWatch` empuja sin tope. El tope 40 del port (validate/readPatrol
    + append) reventaba el test y los caminos reales de new-game/restore.
    La capacidad de catálogo pasa a 41 en los sitios exactos. La divergencia
    danger-2 (rueda base 1 por native29) queda intacta: a base 2 darían 45.
  * fort280_tests TIMEOUT 180s en el sweep (su generación pesada dura ~10 min;
    el paso dedicado del workflow sí la corre sin ese tope). El script gana
    `SUITE_TIMEOUTS` por suite; el tope general de 180 s no se toca.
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
plan = json.loads(read('rounds/000283-capacidad41-timeouts.json'))
require(int(plan.get('id')) == 283, 'manifiesto declara id=283')

# --- capacidad de catálogo 41 en los sitios exactos ---
require('rosterLimit!=8&&rosterLimit!=40&&rosterLimit!=41' in read('src/combat.hpp'),
        'combat.hpp: capacidades admitidas {8,40,41} (40 histórico; 41 desde la 283; validate y readPatrol)')
require('next.size()>41' in read('src/meadow_surface.hpp'),
        'meadow_surface.hpp: append admite la vigía como unidad 41')
require('?41:8' in read('src/state.hpp'), 'state.hpp: readPatrol/validate de catálogo con límite 41')
require('?41:8' in read('src/surface_restore.hpp'), 'surface_restore.hpp: validate de catálogo con límite 41')
require('roster.size()<=41' in read('tests/meadow_surface_tests.cpp'),
        'meadow_surface_tests: aserción de capacidad evolucionada a 41 (283, comentada)')

# --- timeouts del sweep por suite ---
sweep = read('tools/run-cpu-sweep.py')
require("'fort280_tests': 1200" in sweep, 'run-cpu-sweep.py: SUITE_TIMEOUTS da 1200 s a fort280_tests')
require('SUITE_TIMEOUTS.get(n, SUITE_TIMEOUT)' in sweep, 'run-cpu-sweep.py: el timeout efectivo sale de SUITE_TIMEOUTS')
require('78 suites' in sweep, 'run-cpu-sweep.py sigue con las 78 suites (283 no quita ninguna)')

# --- documentación de cierre ---
readme = read('README.md')
require('ronda-283' in readme, 'README documenta la ronda-283')
require('238–283' in readme, 'README pasa el rango vigente a 238–283')
av = json.loads(read('reference/active-version.json'))
require('283' in (av.get('current_priority') or ''), 'active-version: prioridad a la ronda-283')
require(av.get('port_source_version') == '0.247.1' and av.get('version') == '1.8.4', 'active-version: identidad intacta')

# --- cableado ---
require('"ci283"' in read('tools/check-all.py'), 'check-all.py registra ci283')
require("'238–283'" in read('tools/check-manifests.py'), 'check-manifests admite el rango 238–283')
require('Run CI283 static contracts' in read('.github/workflows/sdl-tests.yml'), 'workflow ejecuta CI283 en fast-contracts')

if fails:
    print(f'CI283_STATIC_FAIL n={len(fails)} -> {"; ".join(fails)}')
    sys.exit(1)
print('CI283_STATIC_PASS capacidad de catálogo 41 (fortaleza danger-1 llena + vigía) y timeout por suite en el sweep (fort280: 1200 s)')
