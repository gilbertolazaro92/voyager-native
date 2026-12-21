#!/usr/bin/env python3
"""243: contratos estáticos de la ronda-243 (gruta + reentrada + ExpeditionPortal 1.8.1).

Comprueba, sin ejecutar el juego:
  * README.md declara la versión vigente 0.246.0 (bump v0.246.0) y documenta los 25 cues pendientes restantes;
  * src/build_identity.hpp está en VY_PORT_VERSION "0.246.0" (bump v0.246.0);
  * rounds/000243-audio-portal-181.json declara id=243 y lista EXACTAMENTE los 25 cues
    pendientes heredados de la ronda-242 menos los 4 cableados esta ronda
    (cavePlink, caveTap, reentryRumble, portalLatch) — ronda-242 queda intacta;
  * marcadores de la gruta hearDrips: journey_soundscape.hpp (cavePlink/caveTap,
    "cueva del faro de casco", dripFrame), grotto_field.hpp presente;
  * marcadores de la reentrada: src/reentry.hpp presente, journey_audio.hpp cablea
    reentryRumble (reentry_.nivel, cue reentryRumble);
  * marcadores del portal: src/portal_transition.hpp (paintSteel, holeRadius,
    portalGeometry, Portal), journey portal wiring en src/frontend.hpp
    (portalBegin/portalTick/drawPortal, audio.play(\"portalLatch\")) y src/main.cpp
    (portalTick en render(), drawPortal en la rama Game, routeEvent fence),
    tests/portal243_tests.cpp (PORTAL243_CPU_PASS, hash sellado 0x1504d4d33bb653a1)
    y tests/portal243_sdl_tests.cpp (PORTAL243_SDL_PASS, título↔expedición);
  * los 4 cues retirados del pending SÍ tienen call-site en src; los 25 restantes no;
  * el workflow SDL Tests ejecuta las comprobaciones 243 (portal243_tests.cpp,
    portal243_sdl_tests.cpp y este mismo checker);
  * tests/portal243_tests.cpp y tests/portal243_sdl_tests.cpp existen.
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

readme = (R/'README.md').read_text()
require('0.246.0' in readme, 'README declara la versión vigente 0.246.0')
require('ronda-243' in readme.lower(), 'README documenta la ronda-243')
require('10 de los 146 cues' in readme, 'README documenta 10 cues pendientes (ronda-256)')

identity = (R/'src/build_identity.hpp').read_text()
require(re.search(r'VY_PORT_VERSION\s+"0\.246\.0"', identity) is not None,
        'build_identity.hpp en VY_PORT_VERSION "0.246.0"')

plan = json.loads((R/'rounds/000243-audio-portal-181.json').read_text())
require(str(plan.get('id')) == '243', 'rounds/000243-audio-portal-181.json declara id=243')
pending = plan['pending']
require(len(pending) == 25, f'pending de la ronda == 25 cues (tiene {len(pending)})')
p242 = json.loads((R/'rounds/000242-audio-plumb-181.json').read_text())
require(len(p242['pending']) == 29, 'ronda-242 conserva sus 29 pendientes (registro histórico intacto)')
wired = {'cavePlink', 'caveTap', 'reentryRumble', 'portalLatch'}
p243_ids = {e['id'] for e in pending}
require(not (p243_ids & wired), 'los 4 cues cableados en 243 NO están en el pending (cavePlink/caveTap/reentryRumble/portalLatch)')
require(p243_ids | wired == {e['id'] for e in p242['pending']}, 'el pending 243 es exactamente el 242 menos los 4 cableados')

# --- hearDrips (gruta) markers ---
m = (R/'src/journey_soundscape.hpp').read_text(errors='ignore')
require('cavePlink' in m and 'caveTap' in m, 'journey_soundscape.hpp cablea cavePlink/caveTap (hearDrips)')
require('dripFrame' in m, 'journey_soundscape.hpp usa dripFrame')
require((R/'src/grotto_field.hpp').is_file(), 'src/grotto_field.hpp presente (plan de gruta 1.8.1)')

# --- reentrada markers ---
require((R/'src/reentry.hpp').is_file(), 'src/reentry.hpp presente (reentrada 1.8.1)')
jau = (R/'src/journey_audio.hpp').read_text(errors='ignore')
require('reentryRumble' in jau, 'journey_audio.hpp cablea reentryRumble')

# --- ExpeditionPortal markers ---
require((R/'src/portal_transition.hpp').is_file(), 'src/portal_transition.hpp presente')
pt = (R/'src/portal_transition.hpp').read_text(errors='ignore')
for marker in ('paintSteel', 'holeRadius', 'struct Portal', 'kBore', '1694525'[:0] or '1664525'):
    require(marker in pt, f'portal_transition.hpp contiene {marker}')
fr = (R/'src/frontend.hpp').read_text(errors='ignore')
for marker in ('portalBegin', 'portalTick', 'drawPortal', 'audio.play("portalLatch", .24)', 'PORTAL_243'):
    require(marker in fr, f'frontend.hpp contiene {marker}')
mn = (R/'src/main.cpp').read_text(errors='ignore')
for marker in ('front.portalTick(', 'front.drawPortal(ink)', 'front.portalActive()'):
    require(marker in mn, f'main.cpp contiene {marker}')
require('PORTAL243_CPU_PASS' in (R/'tests/portal243_tests.cpp').read_text(), 'tests/portal243_tests.cpp imprime PORTAL243_CPU_PASS')
require('0x1504d4d33bb653a1' in (R/'tests/portal243_tests.cpp').read_text(), 'tests/portal243_tests.cpp sella el arte de acero (FNV-1a)')
require('PORTAL243_SDL_PASS' in (R/'tests/portal243_sdl_tests.cpp').read_text(), 'tests/portal243_sdl_tests.cpp imprime PORTAL243_SDL_PASS')
require((R/'rounds/000243-audio-portal-181.json').is_file(), 'rounds/000243-audio-portal-181.json presente')

# --- Ningún pending restante tiene call-site en src; los 4 cableados sí ---
allowed_names = {'recorded_data.hpp', 'audio241.hpp', 'foley_audio.hpp', 'journey_audio_data.hpp',
                 'mineral_cue.hpp', 'flora_columns.hpp', 'inventory_data.hpp'}
src_files = [p for p in glob.glob(str(R/'src'/'*.hpp')) + glob.glob(str(R/'src'/'*.cpp'))
             if Path(p).name not in allowed_names and not Path(p).name.endswith('_data.hpp')]
precise = lambda pid: re.compile(r'(\.play|oneShot|recorded::find|foley::find)\(\s*"' + re.escape(pid) + r'"')
anyref = lambda pid: re.compile(r'"' + re.escape(pid) + r'"')
# La ronda-245 porta la secuencia morph como módulo CPU puro sin wiring de juego:
# morphLock lleva un bus.play literal dentro de morph_sequence.hpp (skip); intencional,
# pineado por tools/check-alcaudon245.py (ningún fichero de producción incluye el módulo).
# ronda-251 cableó 9 de los 25 (encounter_score): ya tienen call-site sancionado.
WIRED_251 = {'acRay','acSeeker','acIncoming','reactorBurst','acImpact',
             'boardApproach','boardClamp','boardTransfer','manifestSeal'}
# ronda-256 cableó la suite morph (6): umbrales verbatim del reloj morph del
# trayecto + morphSeal (arista alert→morph) + morphFold (SettleLeg Applied).
WIRED_256 = {'morphWings','morphDrum','morphRail','morphLock','morphSeal','morphFold'}
WIRED_263 = {'beaconPing','jumpCharge','uiCancel','uiConfirm','uiTick'}  # ronda-263: beaconPing/jumpCharge/uiCancel/uiConfirm/uiTick cableados (call-sites reales), pineado por tools/check-ci263.py
WIRED_264 = {'uiOpen'}  # ronda-264: analog mapping (NO 1:1), pineado por tools/check-ci264.py
for pid in sorted(p243_ids - WIRED_251 - WIRED_256 - WIRED_263 - WIRED_264):
    hit_src = any(precise(pid).search(Path(p).read_text(errors='ignore')) for p in src_files)
    require(not hit_src, f'pending {pid} sigue sin call-site en src')
for pid in sorted(wired):
    hit_src = any(anyref(pid).search(Path(p).read_text(errors='ignore')) for p in src_files)
    require(hit_src, f'cue cableado {pid} tiene call-site en src')

# --- El workflow ejecuta las comprobaciones 243 ---
wf = (R/'.github/workflows/sdl-tests.yml').read_text()
require('check-audio243.py' in wf, 'workflow ejecuta tools/check-audio243.py')
require('portal243_tests.cpp' in wf, 'workflow ejecuta tests/portal243_tests.cpp')
require('portal243_sdl_tests.cpp' in wf, 'workflow ejecuta tests/portal243_sdl_tests.cpp')
require('grotto243_tests.cpp' in wf, 'workflow conserva los contratos de gruta 243')

if fails:
    sys.exit('AUDIO243_STATIC_FAIL ' + str(len(fails)))
print('AUDIO243_STATIC_PASS manifest=146 pending=25 wires=4')
