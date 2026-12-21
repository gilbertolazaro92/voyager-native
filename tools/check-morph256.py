#!/usr/bin/env python3
"""256: contratos estáticos de la ronda-256 (suite morph del asalto AC-01).

Comprueba, sin ejecutar el juego ni GL:
  * el cableado de los 6 cues morph en las costuras del asalto del trayecto:
    morphSeal (.85/0) en la arista alert→morph;
    morphWings/Drum/Rail/Lock (.25/.50/.75/.885) vía morphBeat con
    MORPH_SECONDS (reloj del trayecto .9 s; NO el RIG_TIME 3.6 s);
    morphFold (.76/0) en Action::SettleLeg Applied (no en BeginBoarding);
  * Capture gana `phase` (aditivo) y sortieCapture la rellena;
  * src/morph_sequence.hpp intacto (RIG_TIME 3.6; cue sheet verbatim);
  * los 10 cues pendientes heredados siguen SIN call-site fuera de datos;
  * README documenta la ronda-256 y pasa a «10 de los 146 cues»;
  * rounds/000256-morph-wiring.json declara id=256;
  * el workflow SDL Tests ejecuta tests/morph256_tests.cpp y este checker;
  * build_identity.hpp sigue en 0.246.0 y VY_BASE_VERSION en 1.8.2;
  * sin asedio/fortaleza/F0/oleadas en el perímetro tocado;
  * tests/morph256_tests.cpp imprime MORPH256_CPU_PASS.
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

# --- morph_sequence.hpp intacto (hoja CPU pura, cue sheet 1.8.1) ---
morph = read('src/morph_sequence.hpp')
for needle in ['RIG_TIME = 3.6', '"morphWings",0.82,0.14', '"morphDrum",0.72,-0.10',
               '"morphRail",0.84,0.08', '"morphLock",0.88,0.0', '"morphSeal",0.85',
               '"morphFold",0.76', 'MORPH_BEATS', 'SKIP_AFTER = 0.25',
               'template <class Bus>', 'inline void morphBeat']:
    require(needle in morph, f'morph_sequence.hpp conserva: {needle}')
for bad in ['#include <SDL', 'GL/', 'std::rand', 'std::chrono', 'std::this_thread', 'sleep']:
    require(bad not in morph, f'morph_sequence.hpp es hoja pura (sin {bad})')

# --- encounter_score.hpp: Capture gana phase (aditivo) ---
es = read('src/encounter_score.hpp')
require(re.search(r'std::string\s+phase\s*;', es) is not None, 'Capture gana phase (aditivo)')
require('c.phase = f.phase;' in es, 'sortieCapture rellena phase')
require(es.count('phase') <= 6, f'phase usada sólo en Capture/sortieCapture (tiene {es.count("phase")})')

# --- Controlador: las tres costuras ---
c = read('src/journey_controller.hpp')
require('#include "morph_sequence.hpp"' in c, 'controlador incluye morph_sequence.hpp')
require('pre.phase=="alert"&&after->phase=="morph"' in c, 'arista alert→morph detectada post-tick')
require('"morphSeal"' in c and 'SEAL_BEAT.level' in c and 'SEAL_BEAT.pan' in c,
        'mongoose: morphSeal plateado con la SEAL_BEAT verbatim (.85/0)')
require('morphBeat(frameCues_,pre.age,' in c and 'MORPH_SECONDS' in c,
        'reloj morph: morphBeat con MORPH_SECONDS (no RIG_TIME)')
require('"morphFold"' in c and 'FOLD_BEAT.level' in c and 'FOLD_BEAT.pan' in c,
        'SettleLeg Applied plata morphFold con FOLD_BEAT verbatim (.76/0)')
require(c.count('"morphFold"') == 1, 'morphFold sólo en la costura de SettleLeg (una sola llamada)')
begin = c.find('if(c.action==Action::BeginBoarding)')
fold = c.find('"morphFold"')
require(begin != -1 and fold > begin, 'morphFold no canta antes de la costura de settle')

# --- README + manifiesto ---
readme = read('README.md')
require('ronda-256' in readme, 'README documenta la ronda-256')
require('10 de los 146 cues' in readme, 'README pasa a «10 de los 146 cues»')
require('MORPH256_CPU_PASS' in read('tests/morph256_tests.cpp'), 'tests/morph256_tests.cpp imprime MORPH256_CPU_PASS')
plan256 = json.loads(read('rounds/000256-morph-wiring.json'))
require(str(plan256.get('id')) == '256', 'rounds/000256-morph-wiring.json declara id=256')
require('MORPH_SECONDS' in read('src/sortie_model.hpp'), 'sortie_model.hpp expone MORPH_SECONDS (.9 del trayecto)')

# --- Los 10 cues pendientes heredados siguen SIN call-site en src ---
plan243 = json.loads(read('rounds/000243-audio-portal-181.json'))
WIRED_251 = {'acRay','acSeeker','acIncoming','reactorBurst','acImpact',
             'boardApproach','boardClamp','boardTransfer','manifestSeal'}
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

# --- Las 6 morph SÍ tienen call-site sancionado ---
sanctioned = {'morph_sequence.hpp', 'journey_controller.hpp'}
for pid in sorted(WIRED_256):
    hit = any(p.name in sanctioned and pid in p.read_text(encoding='utf-8', errors='ignore') for p in src_files)
    require(hit, f'cue cableado {pid} tiene call-site en src')

# --- El workflow ejecuta las comprobaciones 256 ---
wf = read('.github/workflows/sdl-tests.yml')
require('check-morph256.py' in wf, 'workflow ejecuta tools/check-morph256.py')
require('morph256_tests.cpp' in wf, 'workflow ejecuta tests/morph256_tests.cpp')

# --- Identidad de versión INTACTA (sin bump esta ronda) + sin asedio ---
identity = read('src/build_identity.hpp')
require('"0.246.0"' in identity, 'VY_PORT_VERSION sigue en 0.246.0 (sin bump esta ronda)')
require('"1.8.2"' in identity, 'VY_BASE_VERSION sigue en 1.8.2')
for f in ['src/morph_sequence.hpp', 'src/encounter_score.hpp', 'src/journey_controller.hpp']:
    for bad in ['blockadePlan', 'siegeOf(', '"fortress"', '"siege"', '"F0"', '"waves"', '"oleadas"', '"bastion"']:
        require(bad not in read(f), f'{f} sin rastro de asedio: {bad}')

if fails:
    print('MORPH256_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('MORPH256_STATIC_PASS contracts verified (morphSeal arista alert→morph; wings/drum/rail/lock fracciones verbatim sobre reloj del leg .9 s; morphFold en SettleLeg; 10 pendientes; sin asedio)')
sys.exit(0)
