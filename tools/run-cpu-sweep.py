#!/usr/bin/env python3
"""257→268/272: barrido CPU. Compila y ejecuta las 80 suites CPU (antes 56→68, +banco272 en 272, +mix273 en 273, +space274 en 274, +ui275 en 275,  +flora276/cues276/relief276 en 276, +fort278 en 278, +fort280 en 280 (78 suites), +fort285 en 285 (79 suites), +fort286 en 286) que la
ronda-259 verificó EN VERDE localmente (build -O2 + exit 0, repo root) y que el
árbol contiene desde rondas anteriores pero CI nunca ejecutaba.

Sólo entran suites runtime-verificadas en este árbol. Quedan FUERA con razón:
  * SDL/GL (70 + suit98*_app*, materialize100_app, cache206, graphics210,
    restore99_app, startup_audio (3), journey_world_target_gl*): requieren
    SDL2/GL — viven en los pasos SDL/GL del workflow o fuera de alcance;
  * oráculos/corpus ausentes (reference/*-1.6.7/*.jsonl.gz, scratch args,
    baselines frozen): ~190 suites — sin fixtures, no son regresión;
  * reference-*.hpp ausentes (suit217/218/219/cache206/flora207/graphics210/
    proximity216 y sus hermanos): no compilan;
  * qa/mining*-adapted.cpp ausentes: materialize100_app/mining97_game/
    restore99_app/suit98_app;
  * timeout/pesadas sin verificar runtime (journey78/81, station75/76/77,
    ground_cargo112, handoff72, return90/96/..., interior162, local118/120,
    meadow_surface, background121, catalog_selection, fresh117, initial_*,
    owner_staging109_regression, ship_access_save_tests, surface_state102):
    no se cablean sin verlas en verde;
  * flora209_tests (stale vs headers: falta <vector>, trees207 no declarado);
  * station75/76/77, gate_tests: DISAMBIGUADAS para compilar (::tool,
    vy::watchroom::Drop) — siguen excluidas por runtime (timeout/fixture).

Uso: `python3 tools/run-cpu-sweep.py list`   imprime las 71
     `python3 tools/run-cpu-sweep.py --ci`   compila+ejecuta; exit 1 si alguna falla
ZLIB_INCLUDE fija el -I de zlib (por defecto /tmp/zlib-fresh si existe; en CI,
el zlib del sistema — zlib1g-dev — y zinc queda vacío). SWEEP_JOBS controla el
paralelismo del paso CI (por defecto 1; el workflow usa SWEEP_JOBS=4). Timeout por suite:
SUITE_TIMEOUTS (283: fort280_tests 1200 s, generación pesada; 285: fort285_tests 1200 s, viaje real completo; 286: fort286_tests 1200 s, cadena de oleadas completa; el workflow además la corre
en su paso dedicado sin ese tope).
"""
import os, subprocess, sys, glob
from pathlib import Path

R = Path(__file__).resolve().parents[1]
SUITES = [
    'archive71_tests', 'autosave91_policy_tests', 'autosave91_tests', 'canopy135_tests',
    'catalog_console_tests', 'classic213_tests', 'clip195_tests', 'cloud132_tests',
    'deck139_tests', 'diagnostics208_tests', 'encounter101_tests', 'engineering148_tests',
    'environment123_tests', 'eva220_tests', 'flight73_tests', 'flight_art95_tests',
    'fps196_tests', 'hardware108_tests', 'interior162_audio_tests', 'iolite_tests',
    'materialize100_cargo_tests', 'materialize100_tests', 'music134_tests',
    'pack_pointer_tests', 'pc_guide_tests', 'probe_surface_tests', 'reactor67_tests',
    'reactor89_tests', 'record_copy92_tests', 'relief_tests', 'render193_tests',
    'restore99_current_tests', 'restore99_tests', 'rig136_tests', 'services140_tests',
    'services142_tests', 'session70_tests', 'solar128_tests', 'station138_tests',
    'station88_tests', 'stellar66_tests', 'suit125_tests', 'suit98_tests',
    'supply69_tests', 'surface97_tests', 'surface_flight73_tests', 'surface_fx124_tests',
    'surface_tick105_tests', 'survey163_kernel_tests', 'terrain194_tests', 'text170_tests',
    'thermoxite_tests', 'transit74_tests', 'water_tests', 'window169_tests', 'yard68_tests',
    # ronda-260: candidatos no-SDL del censo verificados verdes en local Y en CI
    'catalog_selection_tests', 'journey81_tests', 'meadow_surface_tests',
    'ship_access_save_tests', 'sky131_tests', 'station75_tests', 'station77_tests',
    'surface_state102_tests', 'terrain122_tests',
    # ronda-261: «Continuar» ORDER2 con oráculo 1.8.2 (1500 vectores, 275 empates exactos)
    'save_order261_tests',
    # ronda-262: edición de guardados (edition.js) — kernel + camino web + .vyn real
    'edition262_tests',
    # ronda-266: inventario vs oráculo inventory.js 1.8.2 (canAddAll/addAll compartidos, move/organize/remove/transfer)
    'inventory266_tests',
    # ronda-268: ecología/flora vs oráculo 1.8.2 (floraPlan/applyFloraPlan/derribarSinSuelo/chop/recogerPlanta)
    'flora268_tests',
    # ronda-272: banco de pruebas DEV (banco.js 1.8.2): flags/avisos/semilla/archivo voyager.banco.v1/concesión de taller
    'banco272_tests',
    # ronda-273: biomeBlend 1.8.4 (commit 97433c2f) — Strata::mixAt y JourneyBiomeContext::calculate bit-a-bit
    'mix273_tests',
    # ronda-274: ítems visuales 1–4 — drawSpace orbital, haz con disco de contacto, quarry en journey, sesión de relieve
    'space274_tests',
    # ronda-275: ítems UX 5 y 7 — borrado/sobreescritura explícitos de ranuras y menús (título sin expediciones, experimental en ajustes)
    'ui275_tests',
    # ronda-276: flora por alcance (plantInReach/treeInReach + gesto tap sin puntero en surface::tool)
    'flora276_tests',
    # ronda-276: los 4 cues pendientes cableados (chartStamp/drillTick/hazardBurn/mineOre)
    'cues276_tests',
    # ronda-276: relieve de cueva en expedición (Field/atlas compartidos con el clásico; flag en meta)
    'relief276_tests',
    # ronda-278: capas puras de fortaleza 1.8.4 (interior + bloqueo orbital + cuotas) vs oráculo JS real (1820 casos)
    'fort278_tests',
    # ronda-280: visitabilidad planetaria + asedio orbital en flujo (pierna pagada real a fortaleza, aterrizaje en estación, persistencia siegeProgress, roster danger-0)
    'fort280_tests',
    # ronda-285: interior F0 jugable en flujo (sesión de prueba P1: combate/botín/cofre/roundtrip, eyección por derrota, viaje real desde el Banco)
    'fort285_tests',
    # ronda-286: oleadas encadenadas (continueSiege) en flujo real con humo de oleada por fase (ships/sats/guns)
    'fort286_tests',
]

if sys.argv[1:] == ['list']:
    print('\n'.join(SUITES))
    sys.exit(0)

only = os.environ.get('SWEEP_ONLY')
if only:  # subconjunto explícito para depurar en CI (coma-separado)
    keep = [n.strip() for n in only.split(',') if n.strip()]
    unknown = [n for n in keep if n not in SUITES]
    assert not unknown, f'SWEEP_ONLY con nombres no admitidos: {unknown}'
    SUITES = [n for n in SUITES if n in set(keep)]

assert sys.argv[1:] == ['--ci'], 'uso: run-cpu-sweep.py list|--ci'
zinc = os.environ.get('ZLIB_INCLUDE')
if zinc is None and os.path.isdir('/tmp/zlib-fresh'):
    zinc = '/tmp/zlib-fresh'
# En CI: zlib del sistema (/usr/include) => zinc='' => sin -I extra.
if zinc == '':
    zinc = None
incs = ['-I', 'src', '-I', 'tests'] + (['-I', zinc] if zinc else [])
libs = (['-L', zinc] if zinc else [])
# En CI, paralelizar con hasta JOBS compilaciones simultáneas (paralelismo:
# cada suite en su propio binario; el listado sale en orden determinístico
# porque imprimimos resultados al final). Bucle seguro serial si JOBS=1.
import concurrent.futures, shutil
JOBS = max(1, int(os.environ.get('SWEEP_JOBS', '1')))
SUITE_TIMEOUT = max(10, int(os.environ.get('SWEEP_TIMEOUT', '60')))
#283 Suites cuya ejecución excede el tope general del paso CI (180 s): timeout propio.
SUITE_TIMEOUTS = {'fort280_tests': 1200, 'fort285_tests': 1200, 'fort286_tests': 1200}

def one(n):
    binary = f'/tmp/cpu-sweep-{n}'
    src = R / 'tests' / f'{n}.cpp'
    if not src.exists():
        return (f'FAIL {n} :: falta tests/{n}.cpp', n)
    build = subprocess.run(['g++', '-std=c++17', '-O2', '-ffp-contract=off', *incs,
                            str(src), '-o', binary, *libs, '-lz'],
                           cwd=R, capture_output=True, text=True)
    if build.returncode != 0:
        return (f'FAIL {n} :: BUILD\n{build.stderr[-800:]}', n)
    limit = SUITE_TIMEOUTS.get(n, SUITE_TIMEOUT)
    try:
        out = subprocess.run([binary], cwd=R, capture_output=True, text=True, timeout=limit)
    except subprocess.TimeoutExpired:
        return (f'FAIL {n} :: TIMEOUT {limit}s', n)
    if out.returncode == 0:
        tail = (out.stdout.strip().splitlines() or [''])[-1][:110]
        return (f'PASS {n} :: {tail}', None)
    tail = (out.stdout + out.stderr).strip().splitlines()
    return (f'FAIL {n} :: rc={out.returncode} :: {(tail or [""])[-1][:110]}', n)

fails = []
results = []
if JOBS == 1:
    for n in SUITES:
        results.append(one(n))
else:
    with concurrent.futures.ThreadPoolExecutor(max_workers=JOBS) as ex:
        futures = {ex.submit(one, n): n for n in SUITES}
        for fut in concurrent.futures.as_completed(futures):
            results.append(fut.result())
    results.sort(key=lambda r: SUITES.index(r[0].split()[1]))
for line, failed in results:
    print(line)
    if failed: fails.append(failed)

if fails:
    for n in fails:
        print(f'::error file=tests/{n}.cpp,title=cpu-sweep {n} falló::{n} no compiló o salió distinto de 0 (ver log del paso)')
    print(f'CPU_SWEEP_FAIL n={len(fails)} -> {" ".join(fails)}')
    sys.exit(1)
print(f'CPU_SWEEP_PASS n={len(SUITES)} (barrido CPU legado verificado)')
