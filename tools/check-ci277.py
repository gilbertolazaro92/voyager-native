#!/usr/bin/env python3
"""277: contratos estáticos de la ronda-277 (viajes a planetas con enemigos).

En el original 1.8.4 `danger` nunca cierra un viaje: el único cierre orbital es
blockadePlan (blockade.js), que sólo existe para fortalezas. Esta ronda:
  * retira el cierre por `danger` en viaje local, salto interestelar y llegada a
    estación; las fortalezas siguen cerradas con su propio motivo;
  * muestra la lectura de hostiles de la ficha original antes de viajar;
  * pasa el labio de gruta (v43) a TODAS las envolturas del serializador: sin eso
    había mundos que no se podían generar ni guardar;
  * tests/travel277_tests.cpp (TRAVEL277_CPU_PASS) con paso propio en el workflow.
"""
import json, re, sys
from pathlib import Path
R = Path(__file__).resolve().parents[1]
fails = []
def require(cond, msg):
    print(('ok: ' if cond else 'FALLO: ') + msg)
    if not cond: fails.append(msg)
read = lambda rel: (R/rel).read_text(encoding='utf-8', errors='ignore')
flat = lambda s: re.sub(r'\s+', '', s)

require(json.loads(read('rounds/000277-hostile-travel.json')).get('id') == 277, 'manifiesto declara id=277')

# --- cierres: sólo fortaleza, y sigue cerrada en los cinco puntos ---
scope = read('src/journey_destination_scope.hpp')
require('staticboolreachable(constcatalog::Celestial&b){return!b.fortress.value_or(false);}' in flat(scope),
        'journey_destination_scope.hpp: reachable() depende sólo de la fortaleza')
for rel, n in (('src/journey.hpp', 2), ('src/journey_crossing.hpp', 2), ('src/station_archive.hpp', 2), ('src/journey_panel.hpp', 2)):
    src = read(rel)
    require(src.count('JourneyDestinationScope::reachable(') == n, f'{rel}: {n} puertas usan reachable()')
    require(re.search(r'(?:->|\.)danger\b', src) is None, f'{rel}: ninguna puerta mira danger')
srcs = ''.join(p.read_text(encoding='utf-8', errors='ignore') for p in sorted((R/'src').glob('*.hpp')))
require('hostile-origin-not-integrated' not in srcs and 'hostile-orbit-not-integrated' not in srcs, 'motivos «hostile-*» retirados')
require('"fortress-orbit-not-integrated"' in srcs and '"fortress-origin-not-integrated"' in srcs, 'motivos «fortress-*» presentes')
require('Fortaleza: no porteado' in read('src/journey_panel.hpp'), 'panel: la fortaleza conserva su aviso')

# --- riesgo visible antes de viajar ---
for text in ('Hostiles / Ninguno', 'Hostiles: bajo / Solo cuevas', 'Hostiles: alto / Cuevas y superficie', 'Hostiles: alto / Cuevas y claro'):
    require(text in scope, f'ficha original: «{text}»')
require('p.orbitRisk' in read('src/journey_local_nav.hpp'), 'carta orbital: pinta la lectura de hostiles')
require('JourneyDestinationScope::risk(*b,journey.patrolUnits(b->id)).text' in read('src/journey_panel.hpp'), 'confirmación: avisa del riesgo')

# --- labio de gruta en todas las envolturas ---
state = read('src/state.hpp')
body = state[state.index('inline std::string serializePrototype('):]
body = body[:body.index('Cash requires portable account')]
require('bag,&old)' not in body and body.count('bag,&old,rim)') == 8, 'state.hpp: las 8 envolturas interiores reciben el labio')
require('parsePrototype(inner)' not in body and body.count('parsePrototype(inner,rim)') == 8, 'state.hpp: y su relectura también')

# --- contratos CPU ---
t = read('tests/travel277_tests.cpp')
require('TRAVEL277_CPU_PASS' in t, 'tests/travel277_tests.cpp imprime TRAVEL277_CPU_PASS')
wf = read('.github/workflows/sdl-tests.yml')
require('Run travel277 CPU contracts' in wf and 'tests/travel277_tests.cpp -o /tmp/travel277_tests' in wf, 'workflow ejecuta travel277')
require('ronda-277' in read('README.md'), 'README documenta la ronda-277')

if fails:
    print(f'CI277_STATIC_FAIL n={len(fails)} -> {"; ".join(fails)}'); sys.exit(1)
print('CI277_STATIC_PASS riesgo en suelo no cierra viajes; fortalezas cerradas; lectura de hostiles; labio de gruta en todas las envolturas')
