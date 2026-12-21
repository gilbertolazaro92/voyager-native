#!/usr/bin/env python3
"""248: contratos estáticos de la ronda-248 (wiring del sorteo AC-01 — port v1.8.1).

Comprueba, sin ejecutar el juego ni GL:
  * src/flight_fields.hpp existe y define el perímetro CPU puro de persistencia
    (vy::fields: ticket/flightLog/frame(air)/board acotados, lectores tolerantes
    que NUNCA tiran la partida por datos ajenos ni por fase desconocida);
  * ningún productor de src/ traza sortie_model.hpp/sortie_settlement.hpp por
    #include literal salvo el perímetro (flight_fields.hpp los #incluye; journey
    los recibe vía flight_fields.hpp): el wiring es dirigido;
  * src/journey_repository.hpp (frontera transaccional): settleLegInto y
    beginBoardingInto guardan el checkpoint INTERMEDIO y publican SIEMPRE el
    estado post-liquidación desde el owner vivo (r.save(*live, ...)); la
    publicación final jamás guarda el objeto candidato stale — la ronda-248
    arregla exactamente ese contrato (el token devuelto describe los bytes del
    vivo; en fallo el disco queda en el estado pre-reset, crash-consistent);
  * src/journey.hpp: syncPaidLegBack publica inventario/bodega/AC al Session
    PERSISTIDO (session().yard().state()) y al recibo en vivo
    (resources().state()) del propietario suspendido Y del gemelo pagado, y la
    liquidación/abordaje sólo lo llaman en el camino Applied;
  * src/journey_archive.hpp: legJson persiste {destination,elapsed,ticket?,
    air?}; restoreLegTicket degrada a pacífico ante ticket incoherente;
    acceptArrival consume el bastimento pagado (return_.swap(bodyLeg_->paid));
  * build_identity.hpp sigue en 0.246.0 (bump v0.246.0) y VY_BASE_VERSION
    en 1.8.1;
  * tests/sortie248_tests.cpp existe, imprime SORTIE248_CPU_PASS y el workflow
    ejecuta CPU + estático con -ffp-contract=off;
  * README documenta la ronda-248 y rounds/000248-sorteo-wiring.json declara
    id=248;
  * los 25 cues pendientes heredados siguen sin call-site en src (no se tocó
    audio); SIN asedio/fortaleza en el perímetro del sorteo;
  * tests/sortie246_tests.cpp/sortie247_tests.cpp siguen siendo el oráculo CPU
    de los módulos CPU puro (no se reescribieron).
"""
import glob, json, re, sys
from pathlib import Path
R = Path(__file__).resolve().parents[1]
fails = []

def require(cond, msg):
    if cond:
        print('ok:', msg)
    else:
        print('FALLO:', msg); fails.append(msg)

read = lambda rel: (R/rel).read_text(encoding='utf-8', errors='ignore')

# --- Perímetro CPU de persistencia (flight_fields.hpp) ---
fields = read('src/flight_fields.hpp')
for needle in ['namespace vy::fields', 'ticketFromJson', 'flightLogFromJson', 'frameJson',
               'airFromJson', 'boardFromJson', 'flightLogJson', 'ticketJson', 'restoreLeg',
               'kMaxCount', 'Boarding']:
    require(needle in fields, f'flight_fields marcador {needle}')
for bad in ['#include <SDL', 'visual_renderer', 'journey_', 'gl_', 'GL_', 'window.hpp',
            'frontend.hpp', 'main.cpp', 'sdl', 'blockadePlan', 'siegeOf', '"F0"']:
    require(bad not in fields, f'perímetro sin referencia prohibida: {bad}')

# --- Wiring dirigido: sólo el perímetro incluye los módulos del motor/libro ---
SORTIE_MODULES = ('sortie_model.hpp', 'sortie_settlement.hpp')
# ronda-251: encounter_score.hpp (port de encounter_score.js, hoja CPU pura)
# #incluye sortie_model.hpp dirigido; sólo el perímetro lo referencia.
BLESSED = {'sortie_model.hpp', 'sortie_settlement.hpp', 'flight_fields.hpp', 'encounter_score.hpp'}
src_files = [Path(p) for p in glob.glob(str(R/'src'/'*.hpp')) + glob.glob(str(R/'src'/'*.cpp'))]
for p in src_files:
    if p.name in BLESSED:
        continue
    text = p.read_text(encoding='utf-8', errors='ignore')
    for mod in SORTIE_MODULES:
        require(f'#include "{mod}"' not in text,
                f'{p.name} no incluye directamente {mod} (wiring sólo vía flight_fields.hpp)')

# --- Frontera transaccional: checkpoint intermedio + publicación desde el vivo ---
jr = read('src/journey_repository.hpp')
for needle in ['settleLegInto', 'beginBoardingInto', 'checkpoint', 'live.swap(candidate)',
               'saved=r.save(*candidate,token,f)', 'crash-consistent']:
    require(needle in jr, f'frontera marcador {needle}')
require(re.search(r'r\.save\(\*live\s*,\s*saved->token\s*,\s*f\)', jr) is not None,
        'la liquidación/abordaje publican el leg liquidado desde el owner vivo (r.save(*live))')
require(re.search(r'r\.save\(\*candidate\s*,\s*saved->token', jr) is None,
        'la publicación final NUNCA guarda el candidato stale (contrato ronda-248)')

# --- journey.hpp: dueño real del AC en vuelo ---
journey = read('src/journey.hpp')
for needle in ['syncPaidLegBack', 'legExpedition', 'makeContact', 'issueTicket',
               'flightLog_.serial+1']:
    require(needle in journey, f'journey marcador {needle}')
# la liquidación/abordaje commiteados publican botín/desgaste en AMBAS capas, en AMBOS bastimentos
lm = journey.find('inline void Journey::syncPaidLegBack')
require(lm != -1, 'syncPaidLegBack definida')
body = journey[lm:lm + 2200]
for needle in ['session().yard().state()', 'resources().state()', '.eva=twin.inventory',
               '.cargo=twin.cargoHold', '.alcaudon=ac']:
    require(needle in body, f'syncPaidLegBack publica {needle}')
for fn in ['Journey::settleLeg', 'Journey::beginBoarding']:
    fm = journey.find('inline vy::ledger::LedgerVerdict ' + fn)
    require(fm != -1, f'{fn} presente')
    fbody = journey[fm:fm + 1400]
    ai = fbody.find('LedgerVerdict::Applied)return verdict')
    si = fbody.find('syncPaidLegBack()')
    require(ai != -1 and si != -1 and si > ai, f'{fn} sólo publica el espejo tras Applied')

# --- Archive: leg persistente + consumo del bastimento pagado en arribo ---
arch = read('src/journey_archive.hpp')
for needle in ['legJson', 'restoreLegTicket', 'return_.swap(bodyLeg_->paid)',
               'flightLogJson']:
    require(needle in arch, f'archive marcador {needle}')

# --- Legado: save anterior al sorteo (sin flightLog) sigue cargando ---
legacy = 'flightLogSynthesized'
require(legacy in fields, 'archive legado: registro fresco con lastPort G00 existe')

# --- Versión (bump v0.246.0) ---
identity = read('src/build_identity.hpp')
require(re.search(r'VY_PORT_VERSION\s+"0\.246\.0"', identity) is not None,
        'build_identity.hpp sigue en 0.246.0 (bump v0.246.0)')
require('"1.8.2"' in identity, 'VY_BASE_VERSION sigue en 1.8.2')

# --- Test CPU existe y CI lo ejecuta (CPU + estático con -O2 -ffp-contract=off) ---
test_text = read('tests/sortie248_tests.cpp')
require('SORTIE248_CPU_PASS' in test_text, 'tests/sortie248_tests.cpp imprime SORTIE248_CPU_PASS')
wf = read('.github/workflows/sdl-tests.yml')
require('sortie248_tests.cpp' in wf, 'workflow ejecuta tests/sortie248_tests.cpp')
require('check-sortie248.py' in wf, 'workflow ejecuta tools/check-sortie248.py')
require('-ffp-contract=off' in wf, 'workflow compila el test con -ffp-contract=off')
require('-lz' in wf, 'workflow enlaza zlib (crc32 del sobre del archivo)')

# --- README + plan de ronda ---
readme = (R/'README.md').read_text()
require('ronda-248' in readme.lower(), 'README documenta la ronda-248')
plan = json.loads((R/'rounds'/'000248-sorteo-wiring.json').read_text())
require(str(plan.get('id')) == '248', 'rounds/000248-sorteo-wiring.json declara id=248')

# --- Los 10 cues pendientes heredados siguen sin call-site en src ---
plan243 = json.loads((R/'rounds'/'000243-audio-portal-181.json').read_text())
pending = [p['id'] for p in plan243['pending']]
#251 cableó 9 de los 25 (encounter_score portado + outcome→foley): acRay,
#acSeeker, acIncoming, reactorBurst, acImpact, boardApproach, boardClamp,
#boardTransfer, manifestSeal; #256 cableó la suite morph. Los 10 restantes siguen exigidos SIN call-site.
WIRED_251 = {'acRay','acSeeker','acIncoming','reactorBurst','acImpact',
             'boardApproach','boardClamp','boardTransfer','manifestSeal'}
#256 cableó la suite morph (6 cues): wings/drum/rail/lock en las fracciones
#verbatim del reloj morph del trayecto + morphSeal (arista alert→morph) +
#morphFold (SettleLeg Applied). De los 25 quedan 10 SIN call-site.
WIRED_256 = {'morphWings','morphDrum','morphRail','morphLock','morphSeal','morphFold'}
WIRED_263 = {'beaconPing','jumpCharge','uiCancel','uiConfirm','uiTick'}  # ronda-263: cableados con call-sites reales, pineado por tools/check-ci263.py
WIRED_264 = {'uiOpen'}  # ronda-264: analog mapping (CargoOpen/OrbitOpen/AtlasOpen), pineado por tools/check-ci264.py
pending = [p for p in pending if p not in WIRED_251 and p not in WIRED_256 and p not in WIRED_263 and p not in WIRED_264]
allowed_names = {'recorded_data.hpp', 'audio241.hpp', 'foley_audio.hpp', 'journey_audio_data.hpp',
                 'mineral_cue.hpp', 'flora_columns.hpp', 'inventory_data.hpp', 'morph_sequence.hpp'}
game_src = [p for p in src_files
            if p.name not in allowed_names and not p.name.endswith('_data.hpp')]
precise = lambda pid: re.compile(r'(\.play|oneShot|recorded::find|foley::find)\(\s*"' + re.escape(pid) + r'"')
for pid in pending:
    hit = any(precise(pid).search(p.read_text(encoding='utf-8', errors='ignore')) for p in game_src)
    require(not hit, f'pending {pid} sigue sin call-site en src')

if fails:
    print('SORTIE248_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('SORTIE248_STATIC_PASS contracts verified (wiring del sorteo; liquidación durable; sin GL; sin asedio)')
sys.exit(0)
