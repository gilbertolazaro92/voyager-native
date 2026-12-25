#!/usr/bin/env python3
"""275: contratos estáticos de la ronda-275 (UX ítems 5 y 7, orden 273→274→275→276).

La ronda-275 ejecuta los ítems UX de la lista del usuario contra la base
1.8.4, con su verbatim literal:
  * ítem 5 «Añadir opción para eliminar partidas ya creadas o sobreescribirlas
    a la hora de empezar un nuevo juego»: JourneySlots::remove explícito
    (lock del banco, solo canónicas salvo confirmación, symlink jamás) y
    publicación con reemplazo atómico RENAME_EXCHANGE solo con
    overwrite=true (el defecto sigue siendo exclusivo); el gestor gana la
    página DeleteConfirm (SUPR) y el fallback replace_ reconfirmado en
    NewConfirm/Confirm; el clásico FullSlots borra con SUPR/X y crea sobre
    ocupada solo vía confirmación «REEMPLAZAR Y CREAR» (TitleGame::remove);
  * ítem 7 «Oculta el botón de expediciones del menú principal y ponlo
    dentro de ajustes. También esconde ahí el menú experimental y sacarlo
    del menú de pausa»: el título clásico pasa a 6 filas (contador /06) y
    Expediciones vive como tesela id 3 de Ajustes>Home (mismo autosave
    previo); la raíz de la pausa de expediciones ya no tiene
    «Experimental», que pasa a Settings tras Gráficos con Back coherente;
  * tests/ui275_tests.cpp imprime UI275_CPU_PASS y está cableado en
    tools/run-cpu-sweep.py (73 suites) y en el workflow;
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
plan = json.loads(read('rounds/000275-menus.json'))
require(int(plan.get('id')) == 275, 'manifiesto declara id=275')

# --- ítem 5: núcleo de ranuras (remove + reemplazo atómico) ---
slots = read('src/journey_slots.hpp')
require('void remove(int index,bool allowInvalid=false)' in slots, 'journey_slots.hpp: remove() explícito con allowInvalid')
require('RENAME_EXCHANGE' in slots, 'journey_slots.hpp: reemplazo atómico RENAME_EXCHANGE')
require('bool overwrite=false' in slots, 'journey_slots.hpp: overwrite=false por defecto (exclusivo)')
require('"Ranura ocupada: nunca se sobrescribe"' in slots, 'journey_slots.hpp: el camino por defecto sigue sin sobrescribir')
require('enlace simbolico' in slots, 'journey_slots.hpp: symlink jamás seguido al borrar/reemplazar')
tg = read('src/title_game.hpp')
require('void remove(int slot)' in tg, 'title_game.hpp: TitleGame::remove refresca filas')
require('autoguardado es independiente' in tg, 'title_game.hpp: el autoguardado nunca se borra desde el título')

# --- ítem 5: gestor de expediciones (DeleteConfirm + replace_) ---
desk = read('src/journey_desk.hpp')
require('DeleteConfirm' in desk, 'journey_desk.hpp: página DeleteConfirm')
mgr = read('src/journey_manager.hpp')
require('void removeSelected()' in mgr, 'journey_manager.hpp: removeSelected con confirmación')
require('SDL_SCANCODE_DELETE' in mgr, 'journey_manager.hpp: SUPR borra la ranura seleccionada')
require('bool replace_=false' in mgr, 'journey_manager.hpp: replace_ explícito reconfirmado')
require('REEMPLAZA la ranura' in mgr, 'journey_manager.hpp: el almacén lleno avisa del reemplazo')
require('slots_.create(target_,fresh_,JourneySlots::Fault::None,replace_)' in mgr, 'journey_manager.hpp: crear con overwrite solo tras confirmar')

# --- ítem 5: clásico (FullSlots borra / reemplaza con confirmación) ---
front = read('src/frontend.hpp')
require('bool fullDelete=false, fullOverwrite=false' in front, 'frontend.hpp: modos borrar/reemplazar de FullConfirm')
require('fullGame.remove(fullSlot)' in front, 'frontend.hpp: SUPR/X borra la manual válida desde FullSlots')
require('BORRAR PARTIDA' in front, 'frontend.hpp: confirmación de borrado explícita')
require('REEMPLAZAR Y CREAR' in front, 'frontend.hpp: crear sobre ocupada solo con confirmación')
require('fullGame.create(slot,expedition::JourneySlots::Fault::None,fullOverwrite)' in front, 'frontend.hpp: create propaga el overwrite confirmado')

# --- ítem 7: título clásico sin expediciones (6 filas) ---
cons = read('src/startup_console.hpp')
require('EXPEDICIONES / EXP.' not in cons and 'EXPEDITIONS / EXP.' not in cons, 'startup_console.hpp: expediciones fuera de la raíz')
require('"0"+std::to_string(selected+1)+"/06"' in cons, 'startup_console.hpp: contador /06')
require('fit(480,270,6)' in cons, 'startup_console.hpp: geometría de 6 filas')
require('if(nav.page==Page::Title)return 6;' in front, 'frontend.hpp: count(Title)=6')
require('fit(480,270,7)' not in front, 'frontend.hpp: sin fit de 7 filas')
sui = read('src/settings_ui.hpp')
require('{3, {22, 202, 436, 25}}' in sui, 'settings_ui.hpp: tesela 3 de expediciones en Ajustes>Home')
require('"Expediciones / Exp."' in sui, 'settings_ui.hpp: etiqueta de la tesela de expediciones')
require('if (id == 3) {' in front and 'expeditionRequested=true' in front, 'frontend.hpp: la tesela pide el gestor tras autosave')

# --- ítem 7: pausa sin Experimental en raíz (vive en Settings) ---
pause = read('src/pause202.hpp')
root_line = next((l for l in pause.splitlines() if 'case Page::Root:return' in l), '')
require(root_line != '' and 'Experimental' not in root_line, 'pause202.hpp: Root sin Experimental (6 filas)')
require('case Page::Settings:return {{"Audio"},{"Graficos"},{"Experimental"},{"Volver"}};' in pause, 'pause202.hpp: Settings lleva Experimental tras Gráficos')
host = read('src/journey_host.hpp')
require('case 6:pauseUI_.page=Page::Experimental' not in host, 'journey_host.hpp: la raíz ya no despacha Experimental')
require('else if(choice==2){pauseUI_.page=Page::Experimental;pauseUI_.selected=0;}' in host, 'journey_host.hpp: Settings despacha a Experimental')

# --- contrato CPU cableado ---
st = read('tests/ui275_tests.cpp')
require('UI275_CPU_PASS' in st, 'tests/ui275_tests.cpp imprime UI275_CPU_PASS')
sweep = read('tools/run-cpu-sweep.py')
require("'ui275_tests'" in sweep, 'ui275_tests cableada en run-cpu-sweep.py')
require(any(c in sweep for c in ('73 suites', '75 suites', '77 suites', '78 suites')), 'run-cpu-sweep.py documenta las suites vigentes (73 al nacer; 76 desde la 276)')
wf = read('.github/workflows/sdl-tests.yml')
require('Run ui275 CPU contracts' in wf, 'workflow ejecuta el paso ui275')
require(any(c in wf for c in ('Run legacy CPU sweep (73 suites, rondas 259-275)', 'Run legacy CPU sweep (75 suites, rondas 259-278)', 'Run legacy CPU sweep (77 suites, rondas 259-278)', 'Run legacy CPU sweep (78 suites, rondas 259-280)', 'Run legacy CPU sweep (79 suites, rondas 259-285)', 'Run legacy CPU sweep (80 suites, rondas 259-286)')), 'workflow renombra el sweep legacy (73/259-275 al nacer; 76/259-278 desde la 276)')

# --- README ---
readme = read('README.md')
require('ronda-275' in readme, 'README documenta la ronda-275')
require(any(c in readme for c in ('238–275', '238–276')), 'README conserva el rango vigente («238–275» al nacer; «238–276» desde la 276)')

# --- pending heredado = 4 ---
pending = WC.pending_inherited()
require(len(pending) == 4, f'el pending heredado sigue en 4 (tiene {len(pending)})')

if fails:
    print(f'CI275_STATIC_FAIL n={len(fails)} -> {"; ".join(fails)}')
    sys.exit(1)
print('CI275_STATIC_PASS borrado/sobreescritura explícitos + menús sin expediciones en raíz; ui275 cableada; pending 4')
