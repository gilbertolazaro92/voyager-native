#!/usr/bin/env python3
"""242: contratos estáticos del plumb drillBeam/robotBeam 1.8.1 en el port.

Comprueba, sin ejecutar el juego:
  * README.md declara la versión vigente 0.246.0 (bump v0.246.0) y documenta los 29 cues pendientes restantes;
  * src/build_identity.hpp declara VY_PORT_VERSION "0.246.0" (bump v0.246.0)
  * rounds/000242-audio-plumb-181.json declara id=242 y lista EXACTAMENTE los 29 cues
    pendientes (cada uno con ruta 1.8.1 + razón); drillBeam y robotBeam NO están en
    pending (cableados con call-site) y sí en el pending histórico de la ronda-241;
  * marcadores del wiring: foley_audio.hpp (bed driveDrill, voces 16/17, lease .19, drillGrains),
    surface_runtime.hpp (ToolResult progress/pan), journey_controller.hpp (GroundFeedback
    drillProgress/drillPan/wheelPulses/dronePulses), journey_soundscape.hpp (out.drill=.36 y
    robotBeam .16), journey_audio.hpp (driveDrill(ambient.drill, ...) junto a driveJet);
  * el wiring no toca simulación/textos/guardado: ninguno de los de arriba es fichero
    de simulación (drill.hpp, vegetation_tool.hpp, combat.hpp, patrol_logic.hpp intactos
    en esta ronda);
  * tests/audio242_tests.cpp existe y el workflow SDL Tests ejecuta los contratos 242;
  * la ronda-241 queda intacta (rounds/000241-audio-181.json sigue con id=241 y 31
    pendientes documentados).
"""
import json, re, sys
from pathlib import Path
R = Path(__file__).resolve().parents[1]
fails = []
def require(cond, msg):
    if cond:
        print('ok:', msg)
    else:
        print('FALLO:', msg); fails.append(msg)

readme = (R/'README.md').read_text()
require('0.246.0' in readme, 'README declara la versión vigente 0.246.0')
require('ronda-242' in readme.lower(), 'README documenta la ronda-242')
require('29 de los 146 cues' in readme or '29 pendientes' in readme, 'README documenta 29 cues pendientes (ronda-242)')

identity = (R/'src/build_identity.hpp').read_text()
require(re.search(r'VY_PORT_VERSION\s+"0\.246\.0"', identity) is not None,
        'build_identity.hpp declara VY_PORT_VERSION "0.246.0"')

# --- Wiring markers ---
foley = (R/'src/foley_audio.hpp').read_text()
for marker in ['std::array<Voice, 18> voices', 'bool drillCommand', 'driveDrill(double level, double rate, double pan)',
               'drillGrains', 'voices[16].id < 0 ? 16 : 17', 'drillOffset + .115 * drillRate >= dur',
               'usable(6)']:
    require(marker in foley, f'foley_audio.hpp contiene {marker!r}')
# voces 16/17 dedicadas: play() nunca itera más allá de 14
require('for (int i = 0; i < 14; ++i)' in foley, 'play() sigue reservando pool 14 (slots 14/15 jet, 16/17 drill)')
require('bool grain = false, burn = false, drill = false' in foley, 'Voice gana flag drill')

sr = (R/'src/surface_runtime.hpp').read_text()
for marker in ['double progress=0,pan=0;', 'out.progress=d.firing?d.progress:0',
               'wrapDelta(p.x,(double(d.target->x)+.5)*16,w.width())']:
    require(marker in sr, f'surface_runtime.hpp contiene {marker!r}')

ctl = (R/'src/journey_controller.hpp').read_text()
for marker in ['double drillProgress=0,drillPan=0;int wheelPulses=0,dronePulses=0;',
               'result.ground.drillProgress=out.tool.progress',
               'result.ground.wheelPulses=out.encounter.wheelPulses']:
    require(marker in ctl, f'journey_controller.hpp contiene {marker!r}')

sc = (R/'src/journey_soundscape.hpp').read_text()
for marker in ['out.drill=.36', 'out.drillRate=.90+.28*clamp(ground->drillProgress,0.,1.)',
               'if(ground->wheelPulses>0)out.play("robotBeam",.16)',
               'double drill=0,drillRate=1,drillPan=0']:
    require(marker in sc, f'journey_soundscape.hpp contiene {marker!r}')

ja = (R/'src/journey_audio.hpp').read_text()
require('ground_.driveDrill(ambient.drill,ambient.drillRate,ambient.drillPan)' in ja,
        'journey_audio.hpp llama a driveDrill junto a driveJet')
require('out.drill\n' not in ja, 'sanidad: el host no define drill local')

# La ronda-242 no toca simulación/textos/guardado: comprobación de que los ficheros sensibles no difieren de esta ronda
for sim in ['src/drill.hpp', 'src/vegetation_tool.hpp', 'src/combat.hpp', 'src/patrol_logic.hpp']:
    t = (R/sim).read_text()
    require('driveDrill' not in t and 'robotBeam' not in t and 'drillProgress' not in t,
            f'{sim} intacto (sin marcadores 242)')

# --- rounds/000242 inventario de pendientes ---
plan = json.loads((R/'rounds/000242-audio-plumb-181.json').read_text())
require(plan['id'] == '242', 'rounds/000242 declara id=242')
EXPECTED_PENDING_241 = json.loads((R/'rounds/000241-audio-181.json').read_text())['pending']
require(len(EXPECTED_PENDING_241) == 31, 'ronda-241 conserva 31 pendientes (histórico intacto)')
p241_ids = {e['id'] for e in EXPECTED_PENDING_241}
require({'drillBeam', 'robotBeam'} <= p241_ids, 'ronda-241 documenta drillBeam y robotBeam como pendientes')

removed = {'drillBeam', 'robotBeam'}
EXPECTED_PENDING = sorted(p241_ids - removed)
pending = plan.get('pending') or []
ids = [e.get('id') for e in pending]
require(len(ids) == 29 and sorted(ids) == EXPECTED_PENDING,
        f'pending de la ronda == 29 cues exactos (tiene {len(ids)})')
require(not ({'drillBeam', 'robotBeam'} & set(ids)), 'drillBeam/robotBeam ya no son pending (cableados)')
require(len(set(ids)) == len(ids), 'pending sin duplicados')
for e in pending:
    ok = isinstance(e.get('path'), str) and e['path'].strip() and isinstance(e.get('reason'), str) and len(e['reason'].strip()) >= 12
    require(ok, f'pending {e.get("id")} lleva ruta 1.8.1 y razón concreta')

# Ningún pendiente puede tener call-site en src fuera de tablas/familias permitidas
import glob, os
allowed_names = {'recorded_data.hpp', 'audio241.hpp', 'foley_audio.hpp', 'journey_audio_data.hpp',
                 'mineral_cue.hpp', 'flora_columns.hpp', 'inventory_data.hpp'}
src_files = [p for p in glob.glob(str(R/'src'/'*.hpp')) + glob.glob(str(R/'src'/'*.cpp'))
             if Path(p).name not in allowed_names and not Path(p).name.endswith('_data.hpp')]
bad_sites = []
# La ronda-243 cablea reentryRumble (reentrada del descenso desde órbita) y
# portalLatch (latch del ExpeditionPortal título↔expedición): su presencia con
# call-site es intencional y no viola este contrato histórico.
# La ronda-245 porta la secuencia morph como módulo CPU puro sin wiring de juego:
# morphLock lleva un bus.play literal dentro de morph_sequence.hpp (skip); intencional,
# pineado por tools/check-alcaudon245.py (ningún fichero de producción incluye el módulo).
EXPECTED_PENDING = [pid for pid in EXPECTED_PENDING if pid not in ('reentryRumble', 'portalLatch')]
EXPECTED_PENDING = [pid for pid in EXPECTED_PENDING if pid not in ('morphLock',)]
# ronda-251: encuentro del asalto/abordaje cableado (encounter_score.hpp + controlador),
# pineado por tools/check-sortie251.py.
WIRED_251 = ('acRay','acSeeker','acIncoming','reactorBurst','acImpact',
             'boardApproach','boardClamp','boardTransfer','manifestSeal')
EXPECTED_PENDING = [pid for pid in EXPECTED_PENDING if pid not in WIRED_251]
# ronda-256: suite morph cableada al asalto del trayecto (controlador),
# pineado por tools/check-morph256.py.
WIRED_256 = ('morphWings','morphDrum','morphRail','morphLock','morphSeal','morphFold')
EXPECTED_PENDING = [pid for pid in EXPECTED_PENDING if pid not in WIRED_256]
# ronda-263: beaconPing/jumpCharge/uiCancel/uiConfirm/uiTick cableados con call-sites reales, pineado por tools/check-ci263.py.
WIRED_263 = ('beaconPing','jumpCharge','uiCancel','uiConfirm','uiTick')
EXPECTED_PENDING = [pid for pid in EXPECTED_PENDING if pid not in WIRED_263]
# ronda-264: uiOpen cableado con analog mapping (NO 1:1), pineado por tools/check-ci264.py.
WIRED_264 = ('uiOpen',)
EXPECTED_PENDING = [pid for pid in EXPECTED_PENDING if pid not in WIRED_264]
for e in pending:
    pid = e['id']
    if pid in ('reentryRumble', 'portalLatch', 'morphLock') or pid in WIRED_251 or pid in WIRED_256 or pid in WIRED_263 or pid in WIRED_264:
        continue
    pat = re.compile(r'(\.play|oneShot|recorded::find|foley::find)\(\s*"' + re.escape(pid) + r'"')
    for p in src_files:
        t = Path(p).read_text(errors='ignore')
        if pat.search(t):
            bad_sites.append(f'{pid} → {Path(p).name}')
require(not bad_sites, f'ningún pending tiene call-site en src ({bad_sites})')

# Ficheros de la ronda-242 existen y el workflow los ejecuta
require((R/'tests/audio242_tests.cpp').is_file(), 'tests/audio242_tests.cpp presente')
wf = (R/'.github/workflows/sdl-tests.yml').read_text()
require('check-audio242.py' in wf, 'workflow ejecuta tools/check-audio242.py')
require('audio242_tests.cpp' in wf, 'workflow ejecuta tests/audio242_tests.cpp')
require('AUDIO242_CPU_PASS' in Path(R/'tests/audio242_tests.cpp').read_text(), 'tests/audio242_tests.cpp imprime AUDIO242_CPU_PASS')

if fails:
    sys.exit('AUDIO242_STATIC_FAIL ' + str(len(fails)))
print('AUDIO242_STATIC_PASS manifest=146 pending=29 wires=2')
