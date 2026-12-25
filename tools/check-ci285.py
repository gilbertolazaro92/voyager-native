#!/usr/bin/env python3
"""285: contratos estáticos de la ronda-285 (interior F0 jugable + «Nueva F0»).

Sub-bloque 3 del paquete fortaleza: el runtime interior F0 (fort_watch) entra
en flujo C++ tras stationLanding —guarnición por sala, cofres, botín y
persistencia inside— con eyección por derrota a órbita y salida a S0 fresca;
el Banco gana el botón «NUEVA F0» (marca fortressTest) y desaparecen los
rótulos «aplazada». Incluye las correcciones propias al cablear: pulso
enemigo normalizado, facing del Screw, roundtrip de sesión F0 (raíz fortress
sin XOR duplicado) y consumo del recibo pagado en la rama landFortress.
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
plan = json.loads(read('rounds/000285-interior-f0-jugable.json'))
require(int(plan.get('id')) == 285, 'manifiesto declara id=285')

# --- runtime F0 en flujo ---
require('markInside' in read('src/yard_fort.hpp'), 'yard_fort.hpp: runtime F0 con limpieza de sala persistida (markInside)')
require('fortChestTake' in read('src/yard_workshop.hpp'), 'yard_workshop.hpp: cofre F0 (fortChestTake)')
require('forceFortressEject' in read('src/yard_session.hpp'), 'yard_session.hpp: eyección por derrota (forceFortressEject)')
require('stageFortressArrival' in read('src/station_archive.hpp'), 'station_archive.hpp: llegada a la F0 (stageFortressArrival)')
require('fortressInside' in read('src/journey_archive.hpp'), 'journey_archive.hpp: raíz opcional fortressInside en el sobre')
require('station_.swap(next);return_.reset();parked_.swap(bodyLeg_->parked)' in read('src/journey_archive.hpp'),
        'journey_archive.hpp: la rama landFortress consume el recibo pagado (dueño único legacyPayload)')
require('startFortressTest' in read('src/journey.hpp'), 'journey.hpp: startFortressTest (entrada del Banco)')

# --- Banco «Nueva F0» ---
require('fortressTest' in read('src/dev_banco.hpp'), 'dev_banco.hpp: marca fortressTest persistida')
fe = read('src/frontend.hpp')
require('bancoFortress' in fe and '"NUEVA F0"' in fe, 'frontend.hpp: botón «NUEVA F0» del pie del Banco (bancoFortress)')

# --- rótulos retirados ---
for f in ('src/journey_destination_scope.hpp', 'src/journey_atlas.hpp', 'src/journey_navigation.hpp', 'src/journey_panel.hpp'):
    require('aplazada' not in read(f), f'{f}: sin rótulo «aplazada» (la F0 ya se aborda)')
require('F0: se aborda tras el asedio orbital' in read('src/journey_destination_scope.hpp'),
        'journey_destination_scope.hpp: mensaje de abordaje tras el asedio (284→285)')

# --- suites: fort285 nueva y fort280 evolucionada ---
require('FORT285_CPU_PASS' in read('tests/fort285_tests.cpp'), 'fort285_tests: suite del interior F0 en flujo (149 checks)')
require('clean-orbit landing enters the F0 interior' in read('tests/fort280_tests.cpp'),
        'fort280_tests: el cierre sigue la semántica 285 (llegada limpia = interior F0, fase Station)')

# --- documentación de cierre ---
readme = read('README.md')
require('ronda-285' in readme, 'README documenta la ronda-285')
require('238–285' in readme, 'README pasa el rango vigente a 238–285')
av = json.loads(read('reference/active-version.json'))
require('285' in (av.get('current_priority') or ''), 'active-version: prioridad a la ronda-285')
require(av.get('port_source_version') == '0.247.1' and av.get('version') == '1.8.4', 'active-version: identidad intacta')

# --- cableado ---
require('"ci285"' in read('tools/check-all.py'), 'check-all.py registra ci285 (47 entradas)')
require("'238–285'" in read('tools/check-manifests.py'), 'check-manifests admite el rango 238–285')
require('Run CI285 static contracts' in read('.github/workflows/sdl-tests.yml'), 'workflow ejecuta CI285 en fast-contracts')
require("'fort285_tests'" in read('tools/run-cpu-sweep.py'), 'run-cpu-sweep.py cablea fort285_tests (79 suites)')
require("'fort285_tests': 1200" in read('tools/run-cpu-sweep.py'), 'run-cpu-sweep.py: timeout propio para fort285_tests')

if fails:
    print(f'CI285_STATIC_FAIL n={len(fails)} -> {"; ".join(fails)}')
    sys.exit(1)
print('CI285_STATIC_PASS interior F0 jugable tras stationLanding + «Nueva F0» del Banco; rótulos «aplazada» retirados')
