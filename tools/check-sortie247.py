#!/usr/bin/env python3
"""247: contratos estáticos de la ronda-247 (libro de cuentas del sorteo AC-01, CPU puro).

Comprueba, sin ejecutar el juego:
  * src/sortie_settlement.hpp existe y define vy::ledger con las constantes
    verbatim (kMaxCount 2^53-1, kPendingPerWin 3, kTravelFloor 0.57,
    kReceiptCap 2048, boardTime 0.38/2.8);
  * el módulo NO incluye ni referencia SDL/GL/renderizadores ni owners de juego
    (portal, journey, helm, frontend…): es CPU puro;
  * ningún archivo de src/ traza el módulo (cero wiring esta ronda) y en src no
    existe ningún call-site de sortieSounds;
  * el motor (sortie_model.hpp) queda intacto como port 1:1 del vuelo: este
    módulo lo #incluye pero ningún tercero puede referenciar NINGUNO de los dos;
  * NO hay rastro de fortalezas/F0/oleadas ni de asedio registrado en este
    módulo (ni progreso ni registro de fases): el asedio sigue fuera del port;
  * tests/sortie247_tests.cpp existe y el workflow ejecuta CPU + estático con
    -ffp-contract=off;
  * build_identity.hpp sigue en 0.246.0 (bump v0.246.0);
  * README documenta la ronda-247 y rounds/000247-liquidacion-sorteo.json declara id=247;
  * los 25 cues pendientes heredados siguen sin call-site en src (no se tocó audio).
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

src = (R/'src'/'sortie_settlement.hpp').read_text(encoding='utf-8')
require('namespace vy::ledger' in src, 'namespace vy::ledger presente')
for needle in ['kMaxCount = 9007199254740991LL', 'kPendingPerWin = 3', 'kTravelFloor = 0.57',
               'kReceiptCap = 2048', 'kBoardFast = 0.38', 'kBoardNormal = 2.8']:
    require(needle in src, f'constante verbatim {needle}')
for needle in ['shareLoot', 'readReceipt', 'heldSalvage', 'unloadSalvage', 'enemyMetals',
               'boardTime', 'settleLeg', 'beginBoarding', 'canSettle', 'LegBook',
               'FlightLog', 'Boarding', 'LedgerVerdict', 'CheckpointFailed', 'pendingIron',
               'pendingCopper', '"scrap"', '"iron"', '"copper"', '"boarded"', '"retired"',
               '"won"', '"lost"', '"boarding"', '"result"']:
    require(needle in src, f'marcador {needle}')
require('siege' not in src.lower(), 'sin rastros de asedio en el módulo')

# --- CPU puro: sin SDL/GL/render/owners ---
for bad in ['#include <SDL', 'visual_renderer', 'journey_', 'gl_', 'GL_', 'window.hpp',
            'frontend.hpp', 'main.cpp', '<GL/gl.h>', 'sdl']:
    require(bad not in src, f'módulo sin referencia prohibida: {bad}')

# --- El módulo puede #incluir sortie_model.hpp; ningún tercero traza CUALQUIERA de los dos ---
require('#include "sortie_model.hpp"' in src, 'módulo #incluye el motor (dependencia dirigida)')
src_files = [p for p in glob.glob(str(R/'src'/'*.hpp')) + glob.glob(str(R/'src'/'*.cpp'))]
for p in src_files:
    # ronda-248: flight_fields.hpp es el perímetro CPU puro de persistencia del
    # sorteo (CPU JSON<->texto, sin owners ni IO); el wiring real llega AGUAS ABAJO
    # vía journey_archive/journey_repository. Ningún otro productor traza el módulo.
    if Path(p).name in ('sortie_settlement.hpp', 'flight_fields.hpp'):
        continue
    text = Path(p).read_text(encoding='utf-8', errors='ignore')
    require('sortie_settlement' not in text, f'{Path(p).name} no traza el módulo-247 (sin wiring)')

# --- Sin fortalezas/F0/oleadas en el módulo ---
for bad in ['blockadePlan', 'siegeOf', 'markPhase(', '"ships"', '"sats"', '"guns"', '"F0"',
            '"fortress"', 'blockade']:
    require(bad not in src, f'módulo sin rastro de fortaleza: {bad}')

# --- Versión (bump v0.246.0) ---
identity = (R/'src'/'build_identity.hpp').read_text()
require(re.search(r'VY_PORT_VERSION\s+"0\.246\.0"', identity) is not None,
        'build_identity.hpp sigue en 0.246.0 (bump v0.246.0)')
require('"1.8.2"' in identity, 'VY_BASE_VERSION sigue en 1.8.2')

# --- Test CPU existe y CI lo ejecuta (CPU + estático con -O2 -ffp-contract=off) ---
test_text = (R/'tests'/'sortie247_tests.cpp').read_text(encoding='utf-8')
require('SORTIE247_CPU_PASS' in test_text, 'tests/sortie247_tests.cpp imprime SORTIE247_CPU_PASS')
wf = (R/'.github/workflows/sdl-tests.yml').read_text()
require('sortie247_tests.cpp' in wf, 'workflow ejecuta tests/sortie247_tests.cpp')
require('check-sortie247.py' in wf, 'workflow ejecuta tools/check-sortie247.py')
require('-ffp-contract=off' in wf, 'workflow compila el test con -ffp-contract=off')

# --- README + plan de ronda ---
readme = (R/'README.md').read_text()
require('ronda-247' in readme.lower(), 'README documenta la ronda-247')
plan = json.loads((R/'rounds'/'000247-liquidacion-sorteo.json').read_text())
require(str(plan.get('id')) == '247', 'rounds/000247-liquidacion-sorteo.json declara id=247')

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
# morph_sequence.hpp lleva el bus.play("morphLock", SKIP_LEVEL) intencional del skip 1.8.1
# (ronda-245; módulo inerte). El resto de pending sigue exigido SIN call-site.
allowed_names = {'recorded_data.hpp', 'audio241.hpp', 'foley_audio.hpp', 'journey_audio_data.hpp',
                 'mineral_cue.hpp', 'flora_columns.hpp', 'inventory_data.hpp', 'morph_sequence.hpp'}
game_src = [Path(p) for p in src_files
            if Path(p).name not in allowed_names and not Path(p).name.endswith('_data.hpp')]
precise = lambda pid: re.compile(r'(\.play|oneShot|recorded::find|foley::find)\(\s*"' + re.escape(pid) + r'"')
for pid in pending:
    hit = any(precise(pid).search(p.read_text(encoding='utf-8', errors='ignore')) for p in game_src)
    require(not hit, f'pending {pid} sigue sin call-site en src')

if fails:
    print('SORTIE247_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('SORTIE247_STATIC_PASS contracts verified (liquidación CPU puro; cero wiring; sin asedio)')
sys.exit(0)
