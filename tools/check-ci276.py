#!/usr/bin/env python3
"""276: contratos estáticos de la ronda-276 (remanente flora_first).

La ronda-276 ejecuta el remanente acordado tras 275, en orden flora→haz→cues:
  * flora por alcance (vegetation.js:426 plantInReach / world.js treeNear):
    ecology::Tool::plantInReach (recogible más cercana, borde inclusivo,
    empate último) y treeInReach (en pie, borde estricto, empate índice menor)
    sobre FloraSpatialIndex::tryCandidates con fallback lineal; gesto tap sin
    puntero en surface::tool (árbol rango 20 → planta 20; cosecha ⇒
    drill.stopped; denegado ⇒ se devuelve sin encadenar), propagado
    ToolInput.tap ← TickInput.toolTap ← flanco de la tecla E en main.cpp;
  * haz completo en la expedición (drawToolAim de scene_game): journey_host
    pinta drillBeam tile (fisura) / flora (disco + cruz fuera de alcance),
    marco al señalar flora y quarryMark, con puntera tool::tip y vista flora();
  * los 4 cues pendientes cableados (inventario cerrado 146+0): chartStamp
    (LandfallStamp audio241, landfall web una vez por vuelo), drillTick
    (pulso grabado en soundscape y ToolSounds clásico con respaldo tone),
    hazardBurn (gemelo de lavaBurn en reburn/entrada) y mineOre (tile 3);
    AccessSounds conserva su pin dorado;
  * relieve de cueva en expedición (ítem 4): mismo relief::Field/atlas que el
    clásico, sprites CPU por slot en journey_host (eyeFor solo en cueva,
    degradación sin relieve ante atlas/build imposibles); el flag viaja en
    meta (State::reliefEnabled proyectado en assemble, vista reliefEnabled());
  * tests/flora276_tests.cpp (FLORA276_CPU_PASS), tests/cues276_tests.cpp
    (CUES276_CPU_PASS) y tests/relief276_tests.cpp (RELIEF276_CPU_PASS)
    cableados en tools/run-cpu-sweep.py (77 suites) y en el workflow;
  * VY_PORT_VERSION 0.247.0 y VY_BASE_VERSION 1.8.4 intactas (sin bump);
    pending actual = 0 (pending_inherited histórico sigue siendo 4).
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
require(any(v in bi for v in ('#define VY_PORT_VERSION "0.247.1"', '#define VY_PORT_VERSION "0.247.0"')), 'VY_PORT_VERSION vigente (0.247.0 en la ronda; 0.247.1 tras el bump de release)')
require('#define VY_BASE_VERSION "1.8.4"' in bi, 'VY_BASE_VERSION sigue en 1.8.4')

# --- manifiesto de ronda ---
plan = json.loads(read('rounds/000276-flora-beam-cues.json'))
require(int(plan.get('id')) == 276, 'manifiesto declara id=276')

# --- flora por alcance ---
veg = read('src/vegetation_tool.hpp')
require('plantInReach' in veg and 'treeInReach' in veg, 'vegetation_tool.hpp: plantInReach/treeInReach presentes')
require('tryCandidates' in veg, 'vegetation_tool.hpp: búsqueda por índice con fallback')
rt = read('src/surface_runtime.hpp')
require('booltap=false' in rt.replace(' ', ''), 'surface_runtime.hpp: ToolInput.tap')
require('treeInReach' in rt and 'plantInReach' in rt, 'surface_runtime.hpp: bloque tap árbol→planta')
st = read('src/surface_tick.hpp')
require('toolTap' in st, 'surface_tick.hpp: TickInput.toolTap propagado')
main = read('src/main.cpp')
require('toolKeyPrev' in main and 'input.toolTap' in main, 'main.cpp: flanco de tecla E → toolTap')

# --- haz completo en expedición ---
host = read('src/journey_host.hpp')
require('drillBeam(tip[0],tip[1]' in host.replace(' ', ''), 'journey_host.hpp: haz desde la puntera (drawToolAim)')
require(host.count('drillBeam(') >= 2, 'journey_host.hpp: haz de tile y de flora')
require('0xff8f6b' in host, 'journey_host.hpp: cruz apagada fuera de alcance')
gsv = read('src/ground_surface_view.hpp')
require('constecology::Tool&flora()const' in gsv.replace(' ', ''), 'ground_surface_view.hpp: vista flora()')

# --- 4 cues cableados (inventario cerrado) ---
ss = read('src/journey_soundscape.hpp')
require('play("chartStamp",.36)' in ss.replace(' ', ''), 'journey_soundscape.hpp: chartStamp .36')
require('play("drillTick",.18' in ss.replace(' ', ''), 'journey_soundscape.hpp: drillTick .18')
require('play("hazardBurn",.4' in ss.replace(' ', ''), 'journey_soundscape.hpp: hazardBurn .4')
require('play("mineOre",.5)' in ss.replace(' ', ''), 'journey_soundscape.hpp: mineOre .5 (tile 3)')
require('play("chartStamp",.36)' in main.replace(' ', ''), 'main.cpp: chartStamp clásico (landfall)')
require('play("hazardBurn",.4' in main.replace(' ', ''), 'main.cpp: hazardBurn en lavaEntry')
require('play("mineOre",.5)' in main.replace(' ', ''), 'main.cpp: mineOre en tile 3')
acts = read('src/action_sound.hpp')
require('bus.play("drillTick", .18)' in acts, 'action_sound.hpp: ToolSounds intenta el clip drillTick')
require('chartStamp' not in acts, 'action_sound.hpp: AccessSounds conserva su pin (sin chartStamp)')
a241 = read('src/audio241.hpp')
require('struct LandfallStamp' in a241, 'audio241.hpp: observador LandfallStamp (landfall web)')
inv = {e['id']: e for e in WC.entries()}
for cid in ('chartStamp', 'drillTick', 'hazardBurn', 'mineOre'):
    e = inv[cid]
    require(e['state'] == 'wired' and e.get('round') == 276 and e.get('tier') == 'tracked',
            f'inventario: {cid} wired/tracked en 276')
require(WC.pending_at(10**9) == [], 'inventario: pending actual = 0 (cerrado en 276)')
require(sorted(WC.pending_inherited()) == ['chartStamp', 'drillTick', 'hazardBurn', 'mineOre'],
        'inventario: pending histórico (hasta 264) sigue siendo los 4')
hits = WC.callsite_hits(ids=['chartStamp', 'drillTick', 'hazardBurn', 'mineOre'])
require(all(hits[c] for c in hits), f'los 4 cues tienen call-site en src ({hits})')

# --- relieve de cueva en expedición (ítem 4, cerrando el remanente en 276) ---
sst = read('src/surface_state.hpp')
require('reliefEnabled' in sst and 'meta.relief.value_or(false)' in sst.replace(' ', ''), 'surface_state.hpp: State::reliefEnabled proyecta meta.relief en assemble')
require('boolreliefEnabled()const' in gsv.replace(' ', ''), 'ground_surface_view.hpp: vista reliefEnabled()')
require('ensureRelief276' in host and 'reliefCell276' in host, 'journey_host.hpp: ensureRelief276/reliefCell276 (Field+atlas CPU)')
require('relief_.eyeFor(' in host and 'atlasSlot' in host, 'journey_host.hpp: ojo de sesión + slots de atlas compartidos')
require('relief.rgba.gz' in host, 'journey_host.hpp: atlas relief.rgba.gz (misma ruta ../assets que el clásico)')
r276 = read('tests/relief276_tests.cpp')
require('RELIEF276_CPU_PASS' in r276, 'tests/relief276_tests.cpp imprime RELIEF276_CPU_PASS')

# --- contratos CPU cableados ---
f276 = read('tests/flora276_tests.cpp')
require('FLORA276_CPU_PASS' in f276, 'tests/flora276_tests.cpp imprime FLORA276_CPU_PASS')
c276 = read('tests/cues276_tests.cpp')
require('CUES276_CPU_PASS' in c276, 'tests/cues276_tests.cpp imprime CUES276_CPU_PASS')
sweep = read('tools/run-cpu-sweep.py')
require("'flora276_tests'" in sweep and "'cues276_tests'" in sweep and "'relief276_tests'" in sweep, 'flora276/cues276/relief276 cableadas en run-cpu-sweep.py')
require(any(c in sweep for c in ('77 suites', '78 suites')), 'run-cpu-sweep.py documenta las suites vigentes (77 en la 276; 78 desde la 280)')
wf = read('.github/workflows/sdl-tests.yml')
require('Run flora276 CPU contracts' in wf and 'Run cues276 CPU contracts' in wf and 'Run relief276 CPU contracts' in wf, 'workflow ejecuta flora276/cues276/relief276')
require(any(c in wf for c in ('Run legacy CPU sweep (77 suites, rondas 259-278)', 'Run legacy CPU sweep (78 suites, rondas 259-280)', 'Run legacy CPU sweep (79 suites, rondas 259-285)', 'Run legacy CPU sweep (80 suites, rondas 259-286)')), 'workflow renombra el sweep legacy (77/259-278 en la 276; 78/259-280 desde la 280)')

# --- README ---
readme = read('README.md')
require('ronda-276' in readme, 'README documenta la ronda-276')
require('238–276' in readme, 'README conserva el rango «238–276»')

if fails:
    print(f'CI276_STATIC_FAIL n={len(fails)} -> {"; ".join(fails)}')
    sys.exit(1)
print('CI276_STATIC_PASS flora por alcance + haz en expedición + relieve en expedición + 4 cues cableados (146+0); flora276/cues276/relief276 cableadas; pending 0')
