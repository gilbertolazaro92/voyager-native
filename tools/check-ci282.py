#!/usr/bin/env python3
"""282: contratos estáticos de la ronda-282 (guarda fortLandDenied acotada).

La primera CI completa del PR #37 (run 51511651422) puso en rojo
`alcaudon245_tests`: la guarda de la 280 también bloqueaba los vuelos que
*empezaron* en la superficie (vuelta return_ al origen y despegues desde
orígenes fortaleza recipe-2/legados), inalcanzable en JS por el invariante
«el mundo inicial nunca es fortaleza» (fortress.js) pero real en el port.
La ronda-282 acota la guarda con el flag transitorio `flightSurfaceBound_`
(sin serializar): la denegación solo muerde en vuelos llegados por tránsito
que aún no aterrizaron en el cuerpo (fort280 intacto, incluida la rama pagada
donde la llegada vive en return_).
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
plan = json.loads(read('rounds/000282-guarda-fortlanddenied-acotada.json'))
require(int(plan.get('id')) == 282, 'manifiesto declara id=282')

# --- guarda acotada: flag presente y condiciones en los sitios exactos ---
journey = read('src/journey.hpp')
archive = read('src/journey_archive.hpp')
require('bool flightSurfaceBound_=false;' in journey, 'journey.hpp: flag transitorio flightSurfaceBound_ declarado')
require('shipPtr->phase=="flight"&&origin&&!flightSurfaceBound_' in journey,
        'journey.hpp: primary() solo deniega con el flag apagado (vuelo llegado, aún sin aterrizar)')
require('out->flightSurfaceBound_=true;return out;' in journey, 'journey.hpp: open() nace surface-bound (spawn en superficie)')
require('bodyLeg_.reset();flightSurfaceBound_=false;return true;' in archive,
        'journey_archive.hpp: acceptArrival por bodyLeg apaga el flag (llegada por tránsito, rama pagada incluida)')
require('station_.reset();flightSurfaceBound_=true;return true;' in archive,
        'journey_archive.hpp: beginReturn enciende el flag (vuelta a origen exenta)')

# --- las dos caras quedan fijadas por sus suites (sin evolucionar) ---
require('braking to fit core in stable cabin' in read('tests/alcaudon245_tests.cpp'),
        'alcaudon245 conserva su aserción de vuelta+aterrizaje (la roja de la CI #37; no se evoluciona el test)')
require('landing denied while the orbit is sealed' in read('tests/fort280_tests.cpp'),
        'fort280 conserva la denegación en llegada a fortaleza sellada')

# --- documentación de cierre ---
readme = read('README.md')
require('ronda-282' in readme, 'README documenta la ronda-282')
require('238–282' in readme, 'README pasa el rango vigente a 238–282')
av = json.loads(read('reference/active-version.json'))
require(any(v in (av.get('current_priority') or '') for v in ('282', '283', '284')), 'active-version: prioridad al día (282 al nacer; 283/284 desde sus rondas)')
require(av.get('port_source_version') == '0.247.1' and av.get('version') == '1.8.4', 'active-version: identidad intacta')

# --- cableado ---
require('"ci282"' in read('tools/check-all.py'), 'check-all.py registra ci282')
require("'238–282'" in read('tools/check-manifests.py'), 'check-manifests admite el rango 238–282')
require('Run CI282 static contracts' in read('.github/workflows/sdl-tests.yml'), 'workflow ejecuta CI282 en fast-contracts')

if fails:
    print(f'CI282_STATIC_FAIL n={len(fails)} -> {"; ".join(fails)}')
    sys.exit(1)
print('CI282_STATIC_PASS guarda fortLandDenied acotada a vuelos llegados por tránsito (flightSurfaceBound_); alcaudon245 y fort280 fijan ambas caras')
