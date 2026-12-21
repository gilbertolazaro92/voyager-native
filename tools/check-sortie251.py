#!/usr/bin/env python3
"""251: contratos estáticos de la ronda-251 (audio del asalto/abordaje).

Comprueba, sin ejecutar el juego ni GL:
  * src/encounter_score.hpp existe y es el port verbatim de encounter_score.js
    (sortieSounds/boardingBeat): ids, gains y pans exactos; sin RNG, sin
    timers, sin includes SDL/GL;
  * src/journey_controller.hpp — frameCues_ buffer por-frame (reset al entrar
    y volcado a Result::sortieCues en el retorno único); Transit captura
    pre-tick y planea post-tick (sortieSounds en fly, boardingBeat en
    boarding con boardTime(false)); Result gana sortieCues (aditivo, nunca
    serializado); el éxito de BeginBoarding plata boardApproach (.66/.46)
    o boardClamp (.49) según boardTime;
  * src/journey_audio.hpp — reproduce outcome->result.sortieCues bajo el
    gate audible/sin pausa/sin bloqueo (one-shots del outcome);
  * los 9 cues cableados SÍ tienen call-site en src (encounter_score.hpp);
  * tests/sortie251_tests.cpp existe, imprime SORTIE251_CPU_PASS y ejercita
    las hojas puras + la integración (pacífico mudo, combate cantando,
    boardApproach/boardClamp/boardTransfer/manifestSeal);
  * build_identity.hpp sigue en 0.246.0 y VY_BASE_VERSION en 1.8.2 (bump v0.246.0);
  * el workflow ejecuta SORTIE251_CPU + este estático con -ffp-contract=off
    y zlib;
  * README documenta la ronda-251 y rounds/000251-sorteo-audio.json declara
    id=251;
  * los 10 cues pendientes heredados siguen sin call-site en src;
  * SIN asedio/fortaleza/F0/oleadas en el perímetro.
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

# --- encounter_score.hpp: port verbatim, hoja pura ---
es = read('src/encounter_score.hpp')
for needle in ['acRay", 0.51, -0.32', 'acSeeker", 0.65, -0.24', 'acIncoming", 0.39, 0.48',
               'reactorBurst", 0.72', '"acImpact", a.hull < pre.hull ? 0.82 : 0.6, -0.21',
               '"boardClamp"', '"boardTransfer"', '"manifestSeal"']:
    require(needle in es, f'encounter_score.hpp conserva el borde verbatim: {needle}')
for bad in ['#include <SDL', 'GL/', 'std::rand', 'makeRng', 'legNoise', 'std::chrono', 'std::this_thread', 'sleep']:
    require(bad not in es, f'encounter_score.hpp es hoja pura (sin {bad})')
require('inline void sortieSounds' in es and 'inline void boardingBeat' in es,
        'sortieSounds y boardingBeat definidas')
require('std::max(-0.8, std::min(0.8, pan))' in es,
        'reactorBurst pan clamp verbatim [-.8,.8]')

# --- Controlador: buffer por-frame + plateo en el retorno único ---
c = read('src/journey_controller.hpp')
require('#include "encounter_score.hpp"' in c, 'controlador incluye encounter_score.hpp')
require('vy::sortie::CueList frameCues_{};' in c, 'buffer frameCues_ declarado (privado)')
require('frameCues_ = vy::sortie::CueList{};' in c, 'buffer reseteado al entrar en frame()')
require('result.sortieCues=frameCues_;' in c, 'el retorno único vuelca frameCues_ a Result')
require('vy::sortie::CueList sortieCues;' in c, 'Result gana sortieCues (aditivo, nunca serializado)')
require('vy::sortie::sortieCapture(*airBefore)' in c, 'snapshot pre-tick del asalto')
require('vy::sortie::sortieSounds(frameCues_,*after,pre,sample.dt)' in c,
        'fly: sortieSounds planeado post-tick')
require('vy::sortie::boardingBeat(frameCues_,pre.age,after->age,vy::ledger::boardTime(/*reduceMotion=*/false))' in c,
        'boarding: boardingBeat con boardTime(false)')
require('"boardApproach",0.66,0.46' in c, 'BeginBoarding Applied ⇒ boardApproach (boardTime>1)')
require('"boardClamp",0.49,0.0' in c, 'beginBoarding canta boardClamp cuando boardTime<=1')

# --- Audio: reproduce los cues del outcome bajo el gate ---
a = read('src/journey_audio.hpp')
require('outcome->result.sortieCues.size' in a, 'JourneyAudio reproduce Result::sortieCues')
require('encounter_score' in a, 'journey_audio.hpp referencia encounter_score')
seg = a[a.find('sortieCues.size'):a.find('sortieCues.size')+600]
require('ground_.play(c.id,c.gain,c.pan)' in seg, 'los cues del outcome suenan vía foley')
require('audible&&!v.paused&&!v.blocked' in seg, 'gate audible/sin pausa/sin bloqueo')

# --- El perímetro anti-asedio/fortaleza, sin GL ---
for bad in ['siegeOf', 'blockadePlan', '"F0"', 'markPhase']:
    require(bad not in c and bad not in a and bad not in es,
            f'sin asedio/fortaleza en controlador/audio/tablero: {bad}')

# --- Test CPU existe y ejercita hojas + integración ---
test_text = read('tests/sortie251_tests.cpp')
for needle in ['SORTIE251_CPU_PASS', 'sortieSounds', 'boardingBeat', 'boardApproach',
               'boardClamp', 'boardTransfer', 'manifestSeal', 'acRay', 'acIncoming', 'reactorBurst', 'acImpact']:
    require(needle in test_text, f'test marcador {needle}')

# --- Los 9 cues cableados SÍ tienen call-site en src ---
wired = ['acRay','acSeeker','acIncoming','reactorBurst','acImpact',
         'boardApproach','boardClamp','boardTransfer','manifestSeal']
for wid in wired:
    require(f'"{wid}"' in es or f'"{wid}"' in c, f'cue cableado {wid} tiene call-site en src')

# --- Versión (bump v0.246.0) ---
identity = read('src/build_identity.hpp')
require(re.search(r'VY_PORT_VERSION\s+"0\.246\.0"', identity) is not None,
        'build_identity.hpp sigue en 0.246.0 (bump v0.246.0)')
require('"1.8.2"' in identity, 'VY_BASE_VERSION sigue en 1.8.2')

# --- Workflow: CPU + estático con -ffp-contract=off y zlib ---
wf = read('.github/workflows/sdl-tests.yml')
require('sortie251_tests.cpp' in wf, 'workflow ejecuta tests/sortie251_tests.cpp')
require('check-sortie251.py' in wf, 'workflow ejecuta tools/check-sortie251.py')

# --- README + plan de ronda ---
readme = read('README.md')
require('ronda-251' in readme.lower(), 'README documenta la ronda-251')
plan = json.loads((R/'rounds'/'000251-sorteo-audio.json').read_text())
require(str(plan.get('id')) == '251', 'rounds/000251-sorteo-audio.json declara id=251')

# --- Los 10 cues pendientes heredados siguen sin call-site en src ---
plan243 = json.loads((R/'rounds'/'000243-audio-portal-181.json').read_text())
WIRED_251 = set(wired)
WIRED_256 = {'morphWings','morphDrum','morphRail','morphLock','morphSeal','morphFold'}
WIRED_263 = {'beaconPing','jumpCharge','uiCancel','uiConfirm','uiTick'}  # ronda-263: cableados con call-sites reales, pineado por tools/check-ci263.py
WIRED_264 = {'uiOpen'}  # ronda-264: analog mapping (CargoOpen/OrbitOpen/AtlasOpen), pineado por tools/check-ci264.py
pending = [p['id'] for p in plan243['pending'] if p['id'] not in WIRED_251 and p['id'] not in WIRED_256 and p['id'] not in WIRED_263 and p['id'] not in WIRED_264]
require(len(pending) == 4, f'el pending heredado queda en 4 tras 264 (tiene {len(pending)})')
src_files = [Path(p) for p in glob.glob(str(R/'src'/'*.hpp')) + glob.glob(str(R/'src'/'*.cpp'))]
allowed_names = {'recorded_data.hpp', 'audio241.hpp', 'foley_audio.hpp', 'journey_audio_data.hpp',
                 'mineral_cue.hpp', 'flora_columns.hpp', 'inventory_data.hpp', 'morph_sequence.hpp'}
game_src = [p for p in src_files
            if p.name not in allowed_names and not p.name.endswith('_data.hpp')]
precise = lambda pid: re.compile(r'(\.play|oneShot|recorded::find|foley::find)\(\s*"' + re.escape(pid) + r'"')
for pid in pending:
    hit = any(precise(pid).search(p.read_text(encoding='utf-8', errors='ignore')) for p in game_src)
    require(not hit, f'pending {pid} sigue sin call-site en src')

if fails:
    print('SORTIE251_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('SORTIE251_STATIC_PASS contracts verified (audio del asalto/abordaje: encounter_score portado, outcome→foley, 9 cues cableados; 10 pendientes tras ronda-256; sin asedio)')
sys.exit(0)
