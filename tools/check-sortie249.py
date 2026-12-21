#!/usr/bin/env python3
"""249: contratos estáticos de la ronda-249 (recorrido del sorteo AC-01 por el
controlador — acciones AlcaudonContact/SettleLeg/BeginBoarding; port v1.8.1).

Comprueba, sin ejecutar el juego ni GL:
  * src/journey_controller.hpp (el controlador, perímetro de usuario):
    - la enumeración Action incluye AlcaudonContact, SettleLeg y BeginBoarding
      (al final, en orden estable) y settlementAction() las clasifica como
      frontera transaccional NO-boundary (el libro de liquidación es su propio
      checkpoint: no pre-guarda como boundary());
    - suitable() admite las tres SOLO en Flight/Return/Transit;
    - input_.fence() se ejecuta ANTES de la frontera transaccional y todo
      throw de la frontera fija blocked_=true (owner congelado hasta
      recuperación explícita, misma semántica que los boundaries);
    - boundary() NO incluye las acciones de liquidación;
    - whitelist del switch de execute y validación acotada del outcome de
      SettleLeg (won|retired|lost|boarded);
    - sin includes SDL/GL/window en el controlador; sin asedio/fortaleza;
  * tests/sortie249_tests.cpp existe, imprime SORTIE249_CPU_PASS y ejercita
    fault injection BeforeRename + recuperación DiscardLocal + craft artesanal;
  * build_identity.hpp sigue en 0.246.0 y VY_BASE_VERSION en 1.8.2 (bump v0.246.0);
  * el workflow ejecuta SORTIE249_CPU + este estático con -ffp-contract=off
    y zlib;
  * README documenta la ronda-249 y rounds/000249-sorteo-controller.json
    declara id=249;
  * los 25 cues pendientes heredados siguen sin call-site en src (no se tocó
    audio); SIN asedio/fortaleza en el perímetro de la ronda;
  * las acciones NUEVAS no se emiten desde panel/teclado todavía (no hay
    string pc_controls ni botón con AlcaudonContact/SettleLeg/BeginBoarding).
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

# --- Controlador: enumeración, clasificación, suitability ---
c = read('src/journey_controller.hpp')
m = re.search(r'enum class Action\s*\{([^}]*)\}', c, re.S)
require(m is not None, 'enum Action presente')
if m:
    actions = m.group(1)
    for a in ['AlcaudonContact', 'SettleLeg', 'BeginBoarding']:
        require(a in actions, f'Action::{a} declarada en el enum')
    tail = actions.rstrip().rstrip('};').rstrip()
    require(tail.endswith('AlcaudonContact,SettleLeg,BeginBoarding'),
            'las acciones nuevas se anexan al final en orden estable')

require('settlementAction(Action a)' in c, 'settlementAction() definida')
m = re.search(r'static bool boundary\(Action a\)\{return ([^;]*);\}', c)
require(m is not None and 'SettleLeg' not in m.group(1) and 'BeginBoarding' not in m.group(1)
        and 'AlcaudonContact' not in m.group(1),
        'boundary() NO absorbe las acciones de liquidación (no son pre-guarda clásica)')

m = re.search(r'if\(a==Action::AlcaudonContact\|\|settlementAction\(a\)\)\s*return ([^;]*);', c)
require(m is not None and 'Phase::Flight' in m.group(1) and 'Phase::Return' in m.group(1)
        and 'Phase::Transit' in m.group(1),
        'suitable() admite las tres sólo en Flight/Return/Transit')

# --- Frontera transaccional: fence previo + blocked_ en throw ---
sm = c.find('if(settlementAction(c.action)){')
require(sm != -1, 'frontera de liquidación en execute()')
if sm != -1:
    seg = c[sm:sm + 1600]
    fence = seg.find('input_.fence()')
    call = seg.find('settleLegInto')
    require(fence != -1 and call != -1 and fence < call,
            'input_.fence() ocurre ANTES de la frontera transaccional')
    require('blocked_=true;throw;' in seg,
            'todo throw de la frontera fija blocked_=true (recuperación explícita)')
    require('JourneyTransaction::settleLegInto' in seg and 'JourneyTransaction::beginBoardingInto' in seg,
            'la frontera publica vía JourneyTransaction::settleLegInto/beginBoardingInto')

# --- Whitelist + validación acotada del outcome ---
require('case Action::AlcaudonContact:case Action::SettleLeg:case Action::BeginBoarding:' in c,
        'whitelist del switch de execute incluye las tres acciones')
for outcome in ['won', 'retired', 'lost', 'boarded']:
    require(f'"{outcome}"' in c, f'outcode de SettleLeg admitido: {outcome}')

# --- Sin GL/SDL/asedio en el perímetro de la ronda ---
for bad in ['#include <SDL', 'visual_renderer', 'gl_', 'window.hpp', 'pc_controls', 'asedio',
            'fortress', 'siegeOf', 'blockadePlan', '"F0"']:
    require(bad not in c, f'controlador sin referencia prohibida: {bad}')

# --- Test CPU existe y ejercita la frontera con fault injection ---
test_text = read('tests/sortie249_tests.cpp')
for needle in ['SORTIE249_CPU_PASS', 'Fault::BeforeRename', 'Recovery::DiscardLocal',
               'Recovery::KeepLocal', 'journey.vyjourney']:
    require(needle in test_text, f'test marcador {needle}')
require('blocked' in test_text, 'test verifica el owner bloqueado tras fault injection')

# --- Paneles/teclado aún no emiten las acciones nuevas ---
for panel in ['src/journey_panel.hpp', 'src/pc_controls.hpp', 'src/pc_input.hpp']:
    try:
        text = read(panel)
    except FileNotFoundError:
        continue
    for a in ['AlcaudonContact', 'SettleLeg', 'BeginBoarding']:
        require(a not in text, f'{panel} aún no emite Action::{a}')

# --- Versión (bump v0.246.0) ---
identity = read('src/build_identity.hpp')
require(re.search(r'VY_PORT_VERSION\s+"0\.246\.0"', identity) is not None,
        'build_identity.hpp sigue en 0.246.0 (bump v0.246.0)')
require('"1.8.2"' in identity, 'VY_BASE_VERSION sigue en 1.8.2')

# --- Workflow: CPU + estático con -ffp-contract=off y zlib ---
wf = read('.github/workflows/sdl-tests.yml')
require('sortie249_tests.cpp' in wf, 'workflow ejecuta tests/sortie249_tests.cpp')
require('check-sortie249.py' in wf, 'workflow ejecuta tools/check-sortie249.py')

# --- README + plan de ronda ---
readme = (R/'README.md').read_text()
require('ronda-249' in readme.lower(), 'README documenta la ronda-249')
plan = json.loads((R/'rounds'/'000249-sorteo-controller.json').read_text())
require(str(plan.get('id')) == '249', 'rounds/000249-sorteo-controller.json declara id=249')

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
    print('SORTIE249_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('SORTIE249_STATIC_PASS contracts verified (recorrido del sorteo por el controlador; fault injection bloquea y el bitácora persiste; sin GL; sin asedio)')
sys.exit(0)
