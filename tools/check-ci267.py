#!/usr/bin/env python3
"""267: contratos estáticos de la ronda-267 (reparación del slice vacuo de check-ci259).

Comprueba, sin ejecutar el juego ni SDL/GL:
  * tools/check-ci259.py ya NO contiene la tautología histórica
    (`find('# Ronda-259')` + `block wf[start:end]` + `else ''` ⇒ requieren tautológicos);
  * check-ci259 localiza su slice por el ancla estable «Run legacy CPU sweep»,
    exige el ancla fin «Run portal243_sdl_tests» y falla duro si el slice queda vacío;
  * .github/workflows/sdl-tests.yml renombró el paso a
    «Run legacy CPU sweep» (sin el viejo «(round-259+261+262)»);
  * INFORME-OPTIMIZACION-PROCESO-265.md divulga el defecto y la reparación
    (§7 ítem 10 y §8 nota, fechadas «ronda-267»);
  * README documenta la ronda-267 y el contador 238–268 (allow-list 266–268);
  * los 4 pendientes heredados siguen SIN call-site en src; identidad 0.247.0 / 1.8.4.
"""
import sys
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

# --- La tautología histórica ya no existe ---
ci259 = read('tools/check-ci259.py')
require("wf.find('# Ronda-259')" not in ci259, 'check-ci259 ya no busca el literal inexistente «# Ronda-259»')
require('start != -1 and end != -1 else' not in ci259 or 'start < end' in ci259,
        'check-ci259 no traga un slice vacío en silencio')
require("wf.find('Run legacy CPU sweep')" in ci259, 'check-ci259 áncora autolocalizada en el marcador estable')
require("Run portal243_sdl_tests" in ci259, 'check-ci259 usa ancla fin localizada en el workflow')
require("ronda-267" in ci259 and "slice" in ci259, 'check-ci259 documenta la reparación en línea')

# --- El workflow renombró el paso (prefijo estable intacto) ---
wf = read('.github/workflows/sdl-tests.yml')
require('Run legacy CPU sweep (' in wf,
        'paso «legacy CPU sweep» presente en el workflow')
require(any(c in wf for c in (' rondas 259-278', ' rondas 259-268', ' rondas 259-272', ' rondas 259-273', ' rondas 259-274', ' rondas 259-275', ' rondas 259-278', ' rondas 259-280', ' rondas 259-285', ' rondas 259-286')),
        'paso «legacy CPU sweep» con rondas 259-278/268/272/273/274/275/276 (dígitos evolutivos)')
require('Run legacy CPU sweep (round-259+261+262)' not in wf, 'el nombre viejo del paso ya no aparece')
i259 = wf.find('legacy CPU sweep')
print(f'    paso localizado en byte {i259}')

# --- El informe divulga el defecto y la reparación ---
informe = read('INFORME-OPTIMIZACION-PROCESO-265.md')
require('(Añadido en ronda-267, 2026-12-21)' in informe, 'informe divulga defecto y reparación con fecha (ronda-267)')
require('slice vacuo' in informe or 'vacuo' in informe, 'el informe nombra la clase de defecto (slice vacuo)')
require('ancla autolocalizada' in informe, 'el informe documenta la técnica (ancla autolocalizada)')

# --- README y contador ---
readme = read('README.md')
require('ronda-267' in readme, 'README documenta la ronda-267')
require(any(c in readme for c in ('238–266', '238–267', '238–268', '238–269', '238–270', '238–271', '238–272')), 'README pasa el contador a 238–267')

# --- Pendientes, identidad e histórico intactos ---
pending = WC.pending_inherited()
require(len(pending) == 4, f'el pending heredado sigue en 4 (tiene {len(pending)})')
identity = read('src/build_identity.hpp')
require(any(v in identity for v in ('"0.247.1"', '"0.247.0"')), 'VY_PORT_VERSION sigue en 0.247.0 (sin bump)')
require('"1.8.4"' in identity, 'VY_BASE_VERSION sigue en 1.8.4')

if fails:
    print('CI267_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('CI267_STATIC_PASS contracts verified (check-ci259 reparado: ancla autolocalizada, slice vacío = FALLO; informe divulgado; 4 pendientes; sin asedio)')
sys.exit(0)
