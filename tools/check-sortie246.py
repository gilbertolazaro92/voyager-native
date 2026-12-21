#!/usr/bin/env python3
"""246: contratos estáticos de la ronda-246 (motor del sorteo AC-01, CPU puro).

Comprueba, sin ejecutar el juego:
  * src/sortie_model.hpp existe y define vy::sortie con las constantes verbatim
    TRACK (400×210, goal 3) y TRACK_RELOAD .82; perfiles nave/satelite/canon;
    mulberry32 (rngFirst) + legNoise con la dirección origen>destino;
  * el módulo NO incluye ni referencia SDL/GL/renderizadores ni owners de juego
    (portal, journey, helm, frontend…): es CPU puro;
  * ningún archivo de src/ traza el módulo (cero wiring esta ronda) y en src no
    existe ningún call-site de sortieSounds;
  * NO hay rastro de fortalezas/F0/oleadas: no aparece blockadePlan/siegeOf/
    ships/sats/guns ni el campo siege;
  * usa alcaudon::shipHit/stepShipShield (el daño escala EN el registro AC-01);
  * tests/sortie246_tests.cpp existe y el workflow ejecuta CPU + estático;
  * build_identity.hpp sigue en 0.246.0 (bump v0.246.0);
  * README documenta la ronda-246 y rounds/000246-motor-sorteo.json declara id=246;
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

src = (R/'src'/'sortie_model.hpp').read_text(encoding='utf-8')
require('namespace vy::sortie' in src, 'namespace vy::sortie presente')
for needle in ['TRACK_W = 400', 'TRACK_H = 210', 'TRACK_GOAL = 3', 'TRACK_RELOAD = .82']:
    require(needle in src, f'constante verbatim {needle}')
for needle in ['profile', '"satelite"', '"canon"', '"nave"']:
    require(needle in src, f'marcador {needle}')
for needle in ['rngFirst', 'legNoiseBits', 'legNoise', 'rollTicket', 'armForFlight',
               'flyTick', 'dryFlight', 'restoreFrame', 'snapshot', 'alcaudon::shipHit',
               'alcaudon::stepShipShield', 'changePhase', 'hyp1']:
    require(needle in src, f'marcador {needle}')

# --- CPU puro: sin SDL/GL/render/owners ---
for bad in ['#include <SDL', 'visual_renderer', 'journey_', 'gl_', 'GL_', 'window.hpp',
            'frontend.hpp', 'main.cpp', '<GL/gl.h>', 'sdl']:
    require(bad not in src, f'módulo sin referencia prohibida: {bad}')

# --- Cero wiring en src: sólo los módulos del motor pueden trazarlo ---
# (ronda-247: sortie_settlement.hpp es el segundo módulo sancionado del motor;
# ningún OTRO archivo lo referencia tampoco — ver check-sortie247.py)
# ronda-251: encounter_score.hpp (port verbatim de encounter_score.js) es el
# módulo sancionado del tablero de cues del encuentro; sólo él define sortieSounds.
ENGINE_MODULES = {'sortie_model.hpp', 'sortie_settlement.hpp', 'encounter_score.hpp'}
# ronda-251: el controlador planea los bordes del encuentro post-tick (sortieSounds/
# boardingBeat vía frameCues_); la soundscape outcome→foley los reproduce.
CUE_WIRING = ENGINE_MODULES | {'journey_controller.hpp'}
src_files = [p for p in glob.glob(str(R/'src'/'*.hpp')) + glob.glob(str(R/'src'/'*.cpp'))]
for p in src_files:
    if Path(p).name in ENGINE_MODULES:
        continue
    text = Path(p).read_text(encoding='utf-8', errors='ignore')
    require('sortie_model' not in text, f'{Path(p).name} no traza el módulo (sin wiring)')
# sortieSounds (contrato JS) sólo puede aparecer en comentarios del propio módulo;
# ningún otro archivo del port lo menciona.
for p in src_files:
    if Path(p).name in CUE_WIRING:
        continue
    text = Path(p).read_text(encoding='utf-8', errors='ignore')
    require('sortieSounds' not in text, f'{Path(p).name} no menciona sortieSounds')

# --- Sin fortalezas/F0/oleadas: ni en el módulo ni en sus llamadas ---
for bad in ['blockadePlan', 'siegeOf(', '"ships"', '"sats"', '"guns"', '"fortress"', '"F0"']:
    require(bad not in src, f'módulo sin rastro de fortaleza: {bad}')

# --- Versión (bump v0.246.0) ---
identity = (R/'src'/'build_identity.hpp').read_text()
require(re.search(r'VY_PORT_VERSION\s+"0\.246\.0"', identity) is not None,
        'build_identity.hpp sigue en 0.246.0 (bump v0.246.0)')
require('"1.8.2"' in identity, 'VY_BASE_VERSION sigue en 1.8.2')

# --- Test CPU existe y CI lo ejecuta (CPU + estático con -O2 -ffp-contract=off) ---
test_text = (R/'tests'/'sortie246_tests.cpp').read_text(encoding='utf-8')
require('SORTIE246_CPU_PASS' in test_text, 'tests/sortie246_tests.cpp imprime SORTIE246_CPU_PASS')
wf = (R/'.github/workflows/sdl-tests.yml').read_text()
require('sortie246_tests.cpp' in wf, 'workflow ejecuta tests/sortie246_tests.cpp')
require('check-sortie246.py' in wf, 'workflow ejecuta tools/check-sortie246.py')
require('-ffp-contract=off' in wf, 'workflow compila el test con -ffp-contract=off')

# --- README + plan de ronda ---
readme = (R/'README.md').read_text()
require('ronda-246' in readme.lower(), 'README documenta la ronda-246')
plan = json.loads((R/'rounds'/'000246-motor-sorteo.json').read_text())
require(str(plan.get('id')) == '246', 'rounds/000246-motor-sorteo.json declara id=246')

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
# (ronda-245) y #256 lo cablea al asalto del trayecto con allowlist explícita
# (allowed_names lo excluye de game_src; el cableado lo ejerce check-morph256.py).
allowed_names = {'recorded_data.hpp', 'audio241.hpp', 'foley_audio.hpp', 'journey_audio_data.hpp',
                 'mineral_cue.hpp', 'flora_columns.hpp', 'inventory_data.hpp', 'morph_sequence.hpp'}
game_src = [Path(p) for p in src_files
            if Path(p).name not in allowed_names and not Path(p).name.endswith('_data.hpp')]
precise = lambda pid: re.compile(r'(\.play|oneShot|recorded::find|foley::find)\(\s*"' + re.escape(pid) + r'"')
for pid in pending:
    hit = any(precise(pid).search(p.read_text(encoding='utf-8', errors='ignore')) for p in game_src)
    require(not hit, f'pending {pid} sigue sin call-site en src')

if fails:
    print('SORTIE246_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('SORTIE246_STATIC_PASS contracts verified (motor CPU puro; cero wiring; sin fortalezas)')
sys.exit(0)
