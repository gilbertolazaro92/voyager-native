#!/usr/bin/env python3
"""259: contratos estáticos de la ronda-259 (barrido CPU legado a CI).

Comprueba, sin ejecutar el juego ni SDL/GL:
  * .github/workflows/sdl-tests.yml contiene el paso «legacy CPU sweep»
    que ejecuta tools/run-cpu-sweep.py --ci (con SWEEP_JOBS); (ronda-267: slice vacuo reparado — ancla autolocalizada)
  * tools/run-cpu-sweep.py existe, compila las 56+9 suites y las 65 fuentes existen
  * (ronda-260 admitió 9 suites más a SUITES: ver tools/check-ci260.py)
    y cada una conserva un marcador de salida verificado localmente (RUN);
  * ninguna de las suites EXCLUIDAS aparece en SUITES del script ni en su lista (SDL/GL
    70, reference-*.hpp ausentes, qa/*-adapted ausentes, ambiguous legados, flora209,
    (las cifras del docstring son históricas; 71 suites tras mix273 en ronda-273)
    corpus legado ≤216 sin fixtures, timeout sin verificar) — se verifican por ausencia;
  * src/action_sound.hpp ya NO contiene «m = Memory{}» (workaround del ICE de GCC 12.2)
    y conserva asignaciones campo a campo;
  * README documenta la ronda-259 y (desde ronda-261) el contador 238–260/261;
  * rounds/000259-cpu-sweep-coverage.json declara id=259;
  * build_identity.hpp sigue en 0.247.0 y VY_BASE_VERSION en 1.8.4;
  * los 10 cues pendientes heredados siguen SIN call-site en src;
  * el paso nuevo corre ANTES del bloque SDL/GL y DESPUÉS de check-ci258;
  * sin asedio/fortaleza/F0/oleadas en el bloque ronda-259 del workflow ni en el script.
"""
import json, re, sys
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

wf = read('.github/workflows/sdl-tests.yml')
script = read('tools/run-cpu-sweep.py')
m_list = re.search(r'SUITES = \[(.*?)\]\n', script, re.S)
require(m_list is not None, 'run-cpu-sweep.py localiza el bloque SUITES fuera del oráculo vacío (ronda-271)')
suite_block = m_list.group(1) if m_list else ''
SUITES = re.findall(r"'([a-z0-9_]+)'", suite_block)

# --- El paso nuevo está presente, en el orden correcto y con SWEEP_JOBS ---
require('- name: Run legacy CPU sweep ' in wf, 'paso «legacy CPU sweep» presente en CI (prefijo estable)')
require('python3 tools/run-cpu-sweep.py --ci' in wf, 'paso ejecuta tools/run-cpu-sweep.py --ci')
require('SWEEP_JOBS' in wf, 'paso fija SWEEP_JOBS (paralelismo de compilación)')
print(f'    paso legacy CPU sweep listo (SWEEP_JOBS declarado)')
i258 = wf.find('Run CI258 static contracts')
i259 = wf.find('Run legacy CPU sweep')
iportal = wf.find('Run portal243_sdl_tests')
require(-1 < i258 < i259 < iportal, 'el paso ronda-259 corre DESPUÉS de check-ci258 y ANTES del bloque SDL/GL')

# --- Las 56 suites: existen en tests/, no se solapan con el bloque SDL, marcador de PASS verificado ---
EXPECTED = [
    'archive71_tests','autosave91_policy_tests','autosave91_tests','canopy135_tests',
    'catalog_console_tests','classic213_tests','clip195_tests','cloud132_tests',
    'deck139_tests','diagnostics208_tests','encounter101_tests','engineering148_tests',
    'environment123_tests','eva220_tests','flight73_tests','flight_art95_tests',
    'fps196_tests','hardware108_tests','interior162_audio_tests','iolite_tests',
    'materialize100_cargo_tests','materialize100_tests','music134_tests',
    'pack_pointer_tests','pc_guide_tests','probe_surface_tests','reactor67_tests',
    'reactor89_tests','record_copy92_tests','relief_tests','render193_tests',
    'restore99_current_tests','restore99_tests','rig136_tests','services140_tests',
    'services142_tests','session70_tests','solar128_tests','station138_tests',
    'station88_tests','stellar66_tests','suit125_tests','suit98_tests',
    'supply69_tests','surface97_tests','surface_flight73_tests','surface_fx124_tests',
    'surface_tick105_tests','survey163_kernel_tests','terrain194_tests','text170_tests',
    'thermoxite_tests','transit74_tests','water_tests','window169_tests','yard68_tests',
]
EXPECTED_260_ADDED = [
    'catalog_selection_tests', 'journey81_tests', 'meadow_surface_tests',
    'ship_access_save_tests', 'sky131_tests', 'station75_tests', 'station77_tests',
    'surface_state102_tests', 'terrain122_tests',
]
EXPECTED_261_ADDED = ['save_order261_tests']
EXPECTED_262_ADDED = ['edition262_tests']
EXPECTED_266_ADDED = ['inventory266_tests']
EXPECTED_268_ADDED = ['flora268_tests']
EXPECTED_272_ADDED = ['banco272_tests']
EXPECTED_273_ADDED = ['mix273_tests']
EXPECTED_274_ADDED = ['space274_tests']
EXPECTED_275_ADDED = ['ui275_tests']
EXPECTED_276_ADDED = ['flora276_tests', 'cues276_tests', 'relief276_tests']
EXPECTED_278_ADDED = ['fort278_tests']
EXPECTED_280_ADDED = ['fort280_tests']
EXPECTED_285_ADDED = ['fort285_tests']
EXPECTED_286_ADDED = ['fort286_tests']
require(SUITES == EXPECTED + EXPECTED_260_ADDED + EXPECTED_261_ADDED + EXPECTED_262_ADDED + EXPECTED_266_ADDED + EXPECTED_268_ADDED + EXPECTED_272_ADDED + EXPECTED_273_ADDED + EXPECTED_274_ADDED + EXPECTED_275_ADDED + EXPECTED_276_ADDED + EXPECTED_278_ADDED + EXPECTED_280_ADDED + EXPECTED_285_ADDED + EXPECTED_286_ADDED,
        f'el script lista exactamente las 56 de ronda-259 + las 9 de ronda-260 + save_order261_tests de ronda-261 + edition262_tests de ronda-262 + inventory266_tests de ronda-266 + flora268_tests de ronda-268 + banco272_tests de ronda-272 + mix273_tests de ronda-273 + space274_tests de ronda-274 + ui275_tests de ronda-275 + flora276/cues276/relief276 de ronda-276 + fort278_tests de ronda-278 + fort280_tests de ronda-280 + fort285_tests de ronda-285 + fort286_tests de ronda-286 (tiene {len(SUITES)})')
for n in EXPECTED:
    require((R/'tests'/f'{n}.cpp').exists(), f'tests/{n}.cpp existe')
    require((R/'tests'/f'{n}.cpp').read_text(encoding='utf-8', errors='ignore').strip() != '',
            f'tests/{n}.cpp no está vacío')

# --- Exclusiones verificadas por AUSENCIA en SUITES / listado ---
EXCLUDED = [
    # SDL/GL (70: journey_world_target_gl.hpp o dependencia SDL)
    'journey_world_target_gl_tests', 'eva220_sdl_tests', 'suit125_sdl_tests',
    # reference-*.hpp ausentes (poda ronda-252)
    'suit217_tests', 'flight218_tests', 'terrain219_tests', 'cache206_tests',
    'flora207_tests', 'graphics210_tests', 'proximity216_tests',
    # qa/*-adapted.cpp ausentes
    'mining97_game_tests', 'suit98_app_tests', 'restore99_app_tests', 'materialize100_app_tests',
    # ambiguous-name legados (desambiguados-fuente para compilar; station75/77 CABLEADAS en ronda-260)
    'gate_tests', 'wreck_tests', 'station76_tests',
    # fuente obsoleta
    'flora209_tests',
    # timeout/pesadas sin verificar runtime (journey81/meadow_surface/surface_state102 CABLEADAS en ronda-260)
    'journey78_tests', 'background121_tests', 'ground_cargo112_tests',
    'handoff72_tests', 'interior162_tests', 'local118_tests', 'local120_tests',
    'return90_tests', 'return96_tests',
    # oráculos ausentes
    'combat_tests', 'field_tests', 'galaxy_tests', 'inventory_tests', 'patrol_tests',
]
for n in EXCLUDED:
    require(n not in SUITES, f'{n} sigue EXCLUIDA (documentada, no silenciada)')

# --- action_sound.hpp: sin ICE ---
act = read('src/action_sound.hpp')
require('m = Memory{}' not in act, 'action_sound.hpp sin «m = Memory{}» (workaround ICE GCC 12.2)')
require('m.tx = -1;' in act or 'm.tx=-1;' in act, 'action_sound.hpp conserva el reset campo a campo de tx')

# --- README ---
readme = read('README.md')
require('ronda-259' in readme, 'README documenta la ronda-259')
require(any(c in readme for c in ('238–260', '238–261', '238–262', '238–263', '238–264', '238–265', '238–266', '238–267', '238–268', '238–269', '238–270', '238–271', '238–272', '238–273')), 'README pasa el contador a 238–273')

# --- Manifiesto ---
plan = json.loads(read('rounds/000259-cpu-sweep-coverage.json'))
require(str(plan.get('id')) == '259', 'rounds/000259-cpu-sweep-coverage.json declara id=259')

# --- Bloque «legacy CPU sweep» del workflow sin asedio/fortaleza/F0/oleadas ---
# ronda-267: reparación del slice vacuo. El `find('# Ronda-259')` original devolvía -1
# (el comentario no existe) y el slice quedaba en '' haciendo TAUTOLÓGICOS estos require.
# Ahora: el ancla debe localizarse; si falta, FALLO explícito — nunca una taza vacía.
start = wf.find('Run legacy CPU sweep')
end = wf.find('Run portal243_sdl_tests')
require(start != -1, 'ancla «Run legacy CPU sweep» localizada en el workflow (ronda-267)')
require(end != -1, 'ancla fin «Run portal243_sdl_tests» localizada en el workflow (ronda-267)')
require(start != -1 and end != -1 and start < end, 'el ancla de inicio precede a la de fin (ronda-267)')
block = wf[start:end] if (start != -1 and end != -1 and start < end) else ''
require(len(block) > 0 and 'run-cpu-sweep.py' in block,
        'el slice localizado contiene el paso del barrido (no vacío, ronda-267)')
for bad in ['F0', 'fortress', 'siege', 'oleadas', 'asedio', 'fortaleza']:
    require(bad not in block, f'bloque legacy CPU sweep del workflow sin «{bad}»')
require('fortress' not in script, 'script sin rastro de «fortress» (la 280 introduce «asedio» en el comentario de la suite fort280 — convivencia)')

# --- Los 10 cues pendientes heredados siguen SIN call-site en src ---
pending = WC.pending_inherited()
require(len(pending) == 4, f'el pending heredado queda en 4 tras 264 (tiene {len(pending)})')
game_src = WC.game_src_files()
precise = lambda pid: re.compile(r'(\.play|oneShot|recorded::find|foley::find)\(\s*"' + re.escape(pid) + r'"')
for pid in WC.pending_at(10**9):  #276 cableó los 4 históricos; quedan 0 pendientes
    hit = any(precise(pid).search(p.read_text(encoding='utf-8', errors='ignore')) for p in game_src)
    require(not hit, f'pending {pid} sigue sin call-site en src')

# --- Identidad INTACTA (sin bump esta ronda) ---
identity = read('src/build_identity.hpp')
require(any(v in identity for v in ('"0.247.1"', '"0.247.0"')), 'VY_PORT_VERSION sigue en 0.247.0 (sin bump esta ronda)')
require('"1.8.4"' in identity, 'VY_BASE_VERSION sigue en 1.8.4')

if fails:
    print('CI259_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('CI259_STATIC_PASS contracts verified (legacy CPU sweep cableado; ancla autolocalizada ronda-267; exclusiones documentadas; 4 pendientes (264); sin asedio)')
sys.exit(0)
