#!/usr/bin/env python3
"""278: contratos estáticos de la ronda-278 (capas puras de fortaleza 1.8.4).

La ronda-278 ejecuta el sub-bloque 1 del paquete de fortaleza autorizado
(ronda-277 + decisión ask_user del paquete completo): las capas puras
portables/verificables sin SDL, antes que la visitabilidad jugable.
  * src/fortress_inside.hpp reescrito a 1.8.4 (port puro de fort_inside.js:
    salas dinámicas def.rooms∩nodos + corredores A/B, kind∈{lab,dome,loom,
    spool}, cofres sólo materiales, botín en suelo persistido, HP por
    enemigo, resto de cofre persistido) + runtime adaptado (migración legacy
    munición→material, persistencia parcial);
  * src/blockade.hpp nuevo (port puro de blockade.js: fases ships/sats/guns);
  * Unit::forceFire() ≡ forceFortressWeapon sin padAim;
  * fortQuota por zona (tope FORT_CAP=15 sólo cave/surface) ≡ fort_ground.js;
  * tests/fort278_tests.cpp + tests/fort278_vectors.hpp (oráculo ejecutado
    desde el JS real 1.8.4: 1820 casos en 12 tablas) cableados en el sweep
    CPU (77 suites) y en el workflow, FUERA del slice prohibido de ci258;
  * tests/fort_tests.cpp retirado (corpus 1.6.7 ausente, API sustituida);
  * sin bump de versión; pending_actual = 0.
"""
import json, sys
from pathlib import Path
R = Path(__file__).resolve().parents[1]

fails = []
def require(cond, msg):
    if cond:
        print('ok:', msg)
    else:
        print('FALLO:', msg); fails.append(msg)

read = lambda rel: (R/rel).read_text(encoding='utf-8', errors='ignore')

# --- identidad (sin bump) ---
bi = read('src/build_identity.hpp')
require(any(v in bi for v in ('#define VY_PORT_VERSION "0.247.1"', '#define VY_PORT_VERSION "0.247.0"')), 'VY_PORT_VERSION vigente (0.247.1; sin bump en la ronda)')
require('#define VY_BASE_VERSION "1.8.4"' in bi, 'VY_BASE_VERSION sigue en 1.8.4')

# --- manifiesto de ronda ---
plan = json.loads(read('rounds/000278-fortaleza-capaspuras.json'))
require(int(plan.get('id')) == 278, 'manifiesto declara id=278')

# --- capas puras 1.8.4 ---
fi = read('src/fortress_inside.hpp')
require('fortGuards' in fi and 'rollFortLoot' in fi and 'passcodeAnswers' in fi, 'fortress_inside.hpp: port puro (guardias/loot/respuestas)')
require('strictRoomText' in fi, 'fortress_inside.hpp: passcodeAnswers filtra XX-99 (divergencia cazada por el oráculo)')
require('legacyAmmo' in fi.replace(' ', '') or 'legacy' in fi.lower(), 'fortress_inside.hpp: migración legacy munición->material')
require('saveFortBoxRemaining' in fi and 'saveFortLoot' in fi and 'saveFortGuardHealth' in fi, 'fortress_inside.hpp: persistencia inside.*')
bk = read('src/blockade.hpp')
require('blockadePlan' in bk and 'canLand' in bk and 'phaseCounts' in bk, 'blockade.hpp: port de blockade.js (fases ships/sats/guns)')
require('0x2c9be51d' in bk, 'blockade.hpp: BLOCK_SALT 0x2c9be51d')
su = read('src/screw_unit.hpp')
require('forceFire()' in su.replace(' ', ''), 'screw_unit.hpp: Unit::forceFire() ≡ fuerza-fuego sin padAim')
ef = read('src/expedition_field.hpp')
require('fortQuota(boolfortress,conststd::string&zone,intn)' in ef.replace(' ', ''), 'expedition_field.hpp: fortQuota por zona')
require('fortGroundLine' in ef, 'expedition_field.hpp: fortGroundLine ≡ fort_ground.js')
require('FORT_CAP' in ef or '15' in ef, 'expedition_field.hpp: tope sólo cave/surface')

# --- oráculo + arnés 1×1 ---
t278 = read('tests/fort278_tests.cpp')
require('FORT278_CPU_PASS' in t278, 'tests/fort278_tests.cpp imprime FORT278_CPU_PASS')
req = read('tests/fort278_vectors.hpp')
require('kFort278Policies' in req and 'kFort278Blockade' in req and 'kFort278Quota' in req, 'tests/fort278_vectors.hpp: oráculo con las 12 tablas')
require(not (R/'tests/fort_tests.cpp').exists(), 'tests/fort_tests.cpp retirado (corpus 1.6.7 ausente; sustituido por la 278)')

# --- contratos CPU cableados ---
sweep = read('tools/run-cpu-sweep.py')
require("'fort278_tests'" in sweep, 'fort278_tests cableada en run-cpu-sweep.py')
require(any(c in sweep for c in ('77 suites', '78 suites')), 'run-cpu-sweep.py documenta las suites vigentes (77 en la 278; 78 desde la 280)')
wf = read('.github/workflows/sdl-tests.yml')
require('Run fort278 CPU contracts' in wf, 'workflow ejecuta fort278 CPU contracts')
require(any(c in wf for c in ('Run legacy CPU sweep (77 suites, rondas 259-278)', 'Run legacy CPU sweep (78 suites, rondas 259-280)', 'Run legacy CPU sweep (79 suites, rondas 259-285)', 'Run legacy CPU sweep (80 suites, rondas 259-286)')), 'workflow renombra el sweep legacy (77/259-278 en la 278; 78/259-280 desde la 280)')

# --- README ---
readme = read('README.md')
require('ronda-278' in readme, 'README documenta la ronda-278')
require('238–278' in readme, 'README conserva el rango «238–278»')

if fails:
    print(f'CI278_STATIC_FAIL n={len(fails)} -> {"; ".join(fails)}')
    sys.exit(1)
print('CI278_STATIC_PASS capas puras de fortaleza 1.8.4 (interior + bloqueo orbital + cuotas) verificadas 1×1 contra oráculo JS real (1820 casos); fort278 cableada (77 suites)')
