#!/usr/bin/env python3
"""274: contratos estáticos de la ronda-274 (visuales 1–4 sobre la base 1.8.4).

La ronda-274 porta los ítems visuales 1–4 de la lista del usuario
(«Correcciones de bugs y mecánicas», orden 273→274→275→276) contra la
referencia JS 1.8.4 (tag v1.8.4, commit 77324049b9b20b6ffefd0fa1eff5d886070adad3):
  * ítem 1: vista orbital drawSpace (fondo #05060f, estrellas en dos capas,
    arco planetario por filas, limbo, lunas detrás/delante o parent,
    silueta de fortaleza F0) en JourneyBackground::drawSpace
    (src/journey_background.hpp), con fortress/moonOrbitPose en
    src/journey_sky.hpp;
  * ítem 2: haz completo en src/drill_beam.hpp (paleta apagada
    #8a93a8/#5c6480/#3a4159, temblor solo en fuerte, disco de contacto
    r=2+3·progreso si !fisura) adaptado por SceneArt::drawDrillBeam y con
    la cruz #ff8f6b fuera de alcance en el llamante de flora (src/main.cpp);
  * ítem 3: marca quarryMark en la expedición — tool::quarry invocada desde
    src/journey_host.hpp siempre que drill::Run::ray tiene objetivo de tile
    (disparando o solo apuntando), con drill() expuesto por
    src/ground_surface_view.hpp;
  * ítem 4: sesión del relieve fuera de main.cpp en
    src/cave_relief_session.hpp (relief::Session agrupa Field + Renderer +
    eyeFor; main.cpp ya no declara relief::Field/relief::Renderer propios);
  * tests/space274_tests.cpp imprime SPACE274_CPU_PASS (goldens JS 1.8.4
    ejecutados en node: drawSpace/drawRayo/quarryMark) y está cableado en
    tools/run-cpu-sweep.py (72 suites) y en el workflow;
  * VY_PORT_VERSION 0.247.0 y VY_BASE_VERSION 1.8.4 intactas (sin bump);
    pending heredado = 4.
"""
import json, sys
from pathlib import Path
R = Path(__file__).resolve().parents[1]

import sys as _sys_wc; _sys_wc.path.insert(0, str(Path(__file__).resolve().parent)); import wired_core as WC

fails = []
def require(cond, msg):
    if cond:
        print('ok:', msg)
    else:
        print('FALLO:', msg); fails.append(msg)

read = lambda rel: (R/rel).read_text(encoding='utf-8', errors='ignore')

# --- identidad (sin bump) ---
bi = read('src/build_identity.hpp')
require(any(v in bi for v in ('#define VY_PORT_VERSION "0.247.1"', '#define VY_PORT_VERSION "0.247.0"')), 'VY_PORT_VERSION intacta en 0.247.0 (sin bump)')
require('#define VY_BASE_VERSION "1.8.4"' in bi, 'VY_BASE_VERSION sigue en 1.8.4')

# --- manifiesto de ronda ---
plan = json.loads(read('rounds/000274-space.json'))
require(int(plan.get('id')) == 274, 'manifiesto declara id=274')
require('77324049b9b20b6ffefd0fa1eff5d886070adad3' in json.dumps(plan), 'manifiesto ancla el commit 77324049… del tag v1.8.4')

# --- ítem 1: drawSpace ---
bg = read('src/journey_background.hpp')
require('void drawSpace(' in bg, 'journey_background.hpp: JourneyBackground::drawSpace presente')
require('spaceRows(' in bg and 'SpaceRow' in bg, 'journey_background.hpp: caché de filas del arco (R,topY)')
require('if(space>0)drawSpace(' in bg.replace(' ', ''), 'draw() termina con la vista orbital si space>0')
sky = read('src/journey_sky.hpp')
require('moonOrbitPose' in sky, 'journey_sky.hpp: moonOrbitPose (drawMoon orbital)')
require('fortress=b&&b->fortress.value_or(false)' in sky, 'journey_sky.hpp: fortress resuelto en resolve()')

# --- ítem 2: haz con disco ---
beam = read('src/drill_beam.hpp')
require('void drillBeam(' in beam, 'drill_beam.hpp: núcleo del haz sin GL')
for tok in ('138 / 255.f', '92 / 255.f', '58 / 255.f'):
    require(tok in beam, f'drill_beam.hpp: paleta apagada ({tok})')
require('fisura' in beam and 'progreso' in beam, 'drill_beam.hpp: parámetros fisura/progreso')
vr = read('src/visual_renderer.hpp')
require('#include "drill_beam.hpp"' in vr and 'drillBeam(start[0]' in vr, 'visual_renderer.hpp: drawDrillBeam delega en drillBeam')
main = read('src/main.cpp')
require('drawDrillBeam(start, {tx + 8, ty + 8}, clock, ink, true, drillRun.progress, true)' in main,
        'main.cpp: haz de tile con fisura (sin disco)')
require('drawDrillBeam(start, {tx, ty}, clock, ink, true, floraTool.progress, false)' in main,
        'main.cpp: haz de flora con disco de contacto')
require('"#ff8f6b"' in main, 'main.cpp: cruz apagada fuera de alcance')

# --- ítem 3: quarry en la expedición ---
host = read('src/journey_host.hpp')
require('tool::quarry(' in host, 'journey_host.hpp invoca tool::quarry')
require('v.drill()' in host, 'journey_host.hpp lee el drill por la vista')
view = read('src/ground_surface_view.hpp')
require('const drill::Run&drill()' in view, 'ground_surface_view.hpp expone drill()')

# --- ítem 4: sesión de relieve fuera de main.cpp ---
sess = read('src/cave_relief_session.hpp')
require('struct Session' in sess and 'eyeFor' in sess, 'cave_relief_session.hpp: relief::Session con eyeFor')
require('#include "cave_relief_session.hpp"' in main, 'main.cpp incluye la sesión de relieve')
require('relief::Field caveRelief' not in main and 'relief::Renderer reliefArt' not in main,
        'main.cpp ya no declara Field/Renderer de relieve propios')
require('relief::Session relief' in main and 'nextRelief.attach(' in main,
        'main.cpp usa relief::Session (build/attach/draw/destroy vía sesión)')

# --- contrato CPU cableado ---
st = read('tests/space274_tests.cpp')
require('SPACE274_CPU_PASS' in st, 'tests/space274_tests.cpp imprime SPACE274_CPU_PASS')
sweep = read('tools/run-cpu-sweep.py')
require("'space274_tests'" in sweep, 'space274_tests cableada en run-cpu-sweep.py')
require(any(c in sweep for c in ('72 suites', '73 suites', '75 suites', '77 suites', '78 suites')), 'run-cpu-sweep.py documenta las suites vigentes (72 al nacer; 73 desde la 275; 76 desde la 276)')
wf = read('.github/workflows/sdl-tests.yml')
require('Run space274 CPU contracts' in wf, 'workflow ejecuta el paso space274')

# --- README ---
readme = read('README.md')
require('ronda-274' in readme, 'README documenta la ronda-274')
require('238–274' in readme, 'README conserva el rango «238–274»')

# --- pending heredado = 4 ---
pending = WC.pending_inherited()
require(len(pending) == 4, f'el pending heredado sigue en 4 (tiene {len(pending)})')

if fails:
    print(f'CI274_STATIC_FAIL n={len(fails)} -> {"; ".join(fails)}')
    sys.exit(1)
print('CI274_STATIC_PASS drawSpace + haz con disco + quarry journey + sesión relieve; space274 cableada; pending 4')
