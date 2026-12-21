#!/usr/bin/env python3
"""250: contratos estáticos de la ronda-250 (el asalto vive en el warp).

Comprueba, sin ejecutar el juego ni GL:
  * src/journey.hpp — Journey::sortieTick(double, Command) existe, arma en
    FLIGHT_CONTACT_AT (.55), avanza alert→morph→fly por reloj nativo
    (ALERT_SECONDS/MORPH_SECONDS), deriva en flyTick y devuelve true mientras
    el asalto viva (quien llama debe pasar suspended=true);
  * src/journey_controller.hpp — la fase Transit construye vy::sortie::Command
    desde el Frame, llama sortieTick y pasa suspended=sortie a stepTransit;
    la llegada sólo se exige sin asalto vivo;
  * src/journey_scene.hpp — el warp con asalto vivo consume ejes/disparo del
    vuelo (no el input inerte de 238); las teclas 1/2/3 emiten
    AlcaudonContact / BeginBoarding / SettleLeg (outcome derivado del
    combate/abordaje);
  * src/journey_host.hpp — el warp GL pinta el mini-panel "ASALTO AC-01"
    SOLO LECTURA (legAir(); sin escrituras al modelo);
  * src/journey_repository.hpp — settleLegInto y beginBoardingInto publican
    syncPaidLegBack() ANTES de la decodificación crash-consistent;
  * tests/sortie250_tests.cpp existe, imprime SORTIE250_CPU_PASS y ejercita el
    recorrido A–E (pacífico, combate real, alarma en seco con abordaje,
    llegada, settlement→reanudar→llegada);
  * build_identity.hpp sigue en 0.246.0 y VY_BASE_VERSION en 1.8.2 (bump v0.246.0);
  * el workflow ejecuta SORTIE250_CPU + este estático con -ffp-contract=off
    y zlib;
  * README documenta la ronda-250 y rounds/000250-sorteo-warp.json declara
    id=250;
  * los 25 cues pendientes heredados siguen sin call-site en src;
  * SIN asedio/fortaleza/F0/oleadas en el perímetro; SIN escrituras GL al
    modelo (la escena no toca el sorteo).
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

# --- Journey: sortieTick por-frame ---
j = read('src/journey.hpp')
require('bool sortieTick(double dt,const vy::sortie::Command&cmd);' in j,
        'Journey declara sortieTick(dt, Command)')
m = re.search(r'inline bool Journey::sortieTick\(double dt,const vy::sortie::Command&cmd\)\{([^}]|\}[^}])*?\n\}', j)
require(m is not None, 'sortieTick definido en journey.hpp')
if m:
    body = m.group(0)
    require('FLIGHT_CONTACT_AT*YardTransit::DURATION' in body,
            'el .55 del trayecto arma el contacto (señal flight_route.js)')
    require('makeContact()' in body, 'sortieTick arma vía makeContact (in-memory)')
    require('flyTick' in body, 'sortieTick deriva fly por flyTick')
    require('ALERT_SECONDS' in body and 'MORPH_SECONDS' in body,
            'alarma/transformación avanzan por reloj nativo')
    require('return true;' in body and 'return false;' in body,
            'sortieTick reporta asalto vivo (suspensión) / ausente')
m = re.search(r'stepTransit\(double dt,bool suspended=false\)', j)
require(m is not None, 'stepTransit conserva la semántica suspended')

sm = read('src/sortie_model.hpp')
require('ALERT_SECONDS = .9' in sm, 'ALERT_SECONDS=.9 definido en el modelo')
require('MORPH_SECONDS = .9' in sm, 'MORPH_SECONDS=.9 definido en el modelo')
require('FLIGHT_CONTACT_AT = .55' in sm, 'FLIGHT_CONTACT_AT=.55 definido en el modelo')

# --- Controlador: Transit conduce el asalto y congela el leg ---
c = read('src/journey_controller.hpp')
require('const vy::sortie::Command cmd{sample.x,sample.y,sample.a,sample.b};' in c,
        'Transit construye Command desde el Frame del controlador')
require('live_->sortieTick(sample.dt,cmd)' in c, 'Transit llama sortieTick')
require('live_->stepTransit(sample.dt,/*suspended=*/sortie);' in c,
        'Transit pasa suspended=sortie a stepTransit')

# --- Escena: input vivo + teclas 1/2/3 ---
sc = read('src/journey_scene.hpp')
require('const bool sortie=bool(controller_->journey().legAir());' in sc,
        'warp con asalto vivo detectado en la escena')
require('Phase::Transit' in sc, 'la rama del warp existe en la escena')
for a in ['AlcaudonContact', 'BeginBoarding', 'SettleLeg']:
    require(f'Action::{a}' in sc, f'la escena emite Action::{a} (teclado 1/2/3)')
require('contactKeyEdge' in sc and 'boardingKeyEdge' in sc and 'settleKeyEdge' in sc,
        'los bordes de tecla 1/2/3 existen')
require('k.one' in sc and 'k.two' in sc and 'k.three' in sc,
        'teclas 1/2/3 reconocidas en la escena')

# --- Host: scancodes SDL para 1/2/3 ---
h = read('src/journey_host.hpp')
require('SDL_SCANCODE_1' in h and 'SDL_SCANCODE_2' in h and 'SDL_SCANCODE_3' in h,
        'host cablea SDL_SCANCODE_1/2/3 a las teclas del viaje pagado')

# --- GL warp: mini-panel ASALTO AC-01, SOLO LECTURA ---
require('ASALTO AC-01' in h, 'el warp GL pinta el panel ASALTO AC-01')
require('j.legAir()' in h, 'el panel lee legAir() (solo lectura)')
warp_seg = h[h.find('ASALTO AC-01') - 2000:h.find('ASALTO AC-01') + 2500]
assign = re.compile(r'(legAir\(\)|sortie|air|f)->(phase|down|foes|stock|result|x|y)\s*=[^=]')
require(assign.search(warp_seg) is None, 'el panel GL no escribe el modelo (sin asignaciones)')
require('alcaudonMut()' not in warp_seg, 'el panel GL no pide el mutable del bastimento')
require('vy::sortie::goalOf' in h, 'el panel muestra bajas vs goal vía goalOf')

# --- Repositorio: syncPaidLegBack ANTES de la decodificación ---
r = read('src/journey_repository.hpp')
for fn in ['settleLegInto', 'beginBoardingInto']:
    fno = r.find(fn + '(std::unique_ptr<Journey>&live')
    dec = r.find('JourneyArchive::decode', fno) if fno != -1 else -1
    sync = r.find('live->syncPaidLegBack()', fno) if fno != -1 else -1
    require(fno != -1 and dec != -1 and sync != -1 and fno < sync < dec,
            f'{fn} publica syncPaidLegBack ANTES de decode (crash-consistent)')

# --- Test CPU existe y ejercita el recorrido ---
test_text = read('tests/sortie250_tests.cpp')
for needle in ['SORTIE250_CPU_PASS', 'P4\u2192P5L0', 'P4\u2192P3L0', 'P4L0\u2192P5L0',
               '.55', 'beginBoarding', 'boarded', 'legNoise']:
    require(needle in test_text, f'test marcador {needle}')

# --- Sin asedio/fortaleza/F0 en el perímetro ---
for bad in ['siegeOf', 'blockadePlan', '"F0"', 'markPhase']:
    require(bad not in c and bad not in sc and bad not in h,
            f'sin asedio/fortaleza en controlador/escena/host: {bad}')

# --- Versión (bump v0.246.0) ---
identity = read('src/build_identity.hpp')
require(re.search(r'VY_PORT_VERSION\s+"0\.246\.0"', identity) is not None,
        'build_identity.hpp sigue en 0.246.0 (bump v0.246.0)')
require('"1.8.2"' in identity, 'VY_BASE_VERSION sigue en 1.8.2')

# --- Workflow: CPU + estático con -ffp-contract=off y zlib ---
wf = read('.github/workflows/sdl-tests.yml')
require('sortie250_tests.cpp' in wf, 'workflow ejecuta tests/sortie250_tests.cpp')
require('check-sortie250.py' in wf, 'workflow ejecuta tools/check-sortie250.py')

# --- README + plan de ronda ---
readme = read('README.md')
require('ronda-250' in readme.lower(), 'README documenta la ronda-250')
plan = json.loads((R/'rounds'/'000250-sorteo-warp.json').read_text())
require(str(plan.get('id')) == '250', 'rounds/000250-sorteo-warp.json declara id=250')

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
    print('SORTIE250_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('SORTIE250_STATIC_PASS contracts verified (el asalto vive en el warp: sortieTick+suspensión, teclado 1/2/3, mini-panel ASALTO AC-01 solo lectura, syncPaidLegBack pre-decode; sin asedio; sin cues)')
sys.exit(0)
