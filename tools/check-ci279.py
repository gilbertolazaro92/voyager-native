#!/usr/bin/env python3
"""279: contratos estáticos de la ronda-279 (documentación al día con la 1.8.4).

La ronda-279 es solo documental (src/ intacto) y fija tres cosas:
  * informe de progreso nuevo INFORME-PARIDAD-1.8.4-2026-12-23.md (ejecutivo,
    por subsistemas, con evidencia y pendientes; «PARCIAL» explícito);
  * documentación vigente solo con base 1.8.4: README (Licencias al árbol
    v1.8.4, cues cableados), reference/active-version.json (sin «pendiente de
    decisión»), reference/README.md (base vigente 1.8.4) e instrucciones de
    proceso en docs/ (identidad 0.247.1 / 1.8.4). La historia fechada
    (manifiestos, informes 2026-12-22, reference/) NO se reescribe;
  * regla de cierre documental por ronda escrita en el README («Reglas al
    continuar») y reflejada en el manifiesto de esta ronda.
Sin bump de versión; pending_actual = 0.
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
require('#define VY_PORT_VERSION "0.247.1"' in bi, 'VY_PORT_VERSION sigue en 0.247.1 (sin bump)')
require('#define VY_BASE_VERSION "1.8.4"' in bi, 'VY_BASE_VERSION sigue en 1.8.4')

# --- manifiesto de ronda ---
plan = json.loads(read('rounds/000279-documentacion-184.json'))
require(int(plan.get('id')) == 279, 'manifiesto declara id=279')

# --- informe de progreso 1.8.4 ---
report = read('INFORME-PARIDAD-1.8.4-2026-12-23.md')
require('1.8.4 PARCIAL' in report, 'informe: referencia 1.8.4 PARCIAL declarada')
require(any(c in report for c in ('77 suites', '78 suites')), 'informe: cobertura CI real (77 suites al nacer; 78 desde la 281)')
require('sub-bloque' in report.lower() and 'visitabilidad' in report.lower(), 'informe: pendientes de fortaleza por sub-bloques')
require('no' in report.lower() and 'inventa' in report.lower(), 'informe: declara qué NO afirma (límites)')

# --- README: informe enlazado, regla de cierre y vigentes al día ---
readme = read('README.md')
require('ronda-279' in readme, 'README documenta la ronda-279')
require('238–279' in readme, 'README conserva el rango «238–279»')
require('INFORME-PARIDAD-1.8.4-2026-12-23.md' in readme, 'README enlaza el informe de paridad 1.8.4')
require('Cierre documental por ronda' in readme, 'README: regla de cierre documental por ronda')
require('tag público `v1.8.4`' in readme, 'README Licencias: árbol fuente vigente v1.8.4')
require('quedan sin cablear en el port' not in readme, 'README Licencias: sin la afirmación obsoleta de cues sin cablear')
require('pending = 0 desde la ronda-276' in readme, 'README Licencias: 146 cues cableados (pending = 0)')

# --- active-version.json al día (sin romper los pins de la 277) ---
av = json.loads(read('reference/active-version.json'))
require(av.get('version') == '1.8.4' and av.get('port_source_version') == '0.247.1', 'active-version: identidad 0.247.1 / 1.8.4 intacta')
require(any(v in (av.get('current_priority') or '') for v in ('279', '280', '281')), 'active-version: prioridad al día (279 al nacer; 280 desde la 280; 281 desde la 281)')
require('pendiente de decisión' not in (av.get('current_priority') or ''), 'active-version: ya no dice «pendiente de decisión»')
require('fortress planets' not in (av.get('deferred') or []), 'active-version: sin «fortress planets» diferida')
fa = av.get('fortress_authorization') or {}
require(fa.get('status') == 'authorized' and fa.get('authorized_on') == '2026-12-23' and fa.get('round') == 277,
        'active-version: autorización de fortaleza intacta (pins de la 277)')

# --- reference/README.md: base vigente correcta ---
rref = read('reference/README.md')
require('base vigente (**1.8.4**' in rref, 'reference/README: base vigente 1.8.4')
require('base vigente (1.8.2' not in rref, 'reference/README: ya no presenta la 1.8.2 como vigente')

# --- instrucciones de proceso: identidad y oráculo vigentes ---
inst = read('docs/instrucciones-ia-optimizacion-proceso-voyager.md')
require('VY_BASE_VERSION 1.8.4' in inst and '0.247.1' in inst, 'instrucciones-ia: identidad 0.247.1 / 1.8.4')
require('autorizada desde la ronda-277' in inst, 'instrucciones-ia: fortaleza autorizada (no excluida vigente)')

# --- cableado ---
require('"ci279"' in read('tools/check-all.py'), 'check-all.py registra ci279')
require("'238–279'" in read('tools/check-manifests.py'), 'check-manifests admite el rango 238–279')
require('Run CI279 static contracts' in read('.github/workflows/sdl-tests.yml'), 'workflow ejecuta CI279 en fast-contracts')

if fails:
    print(f'CI279_STATIC_FAIL n={len(fails)} -> {"; ".join(fails)}')
    sys.exit(1)
print('CI279_STATIC_PASS informe de paridad 1.8.4 publicado; documentación vigente solo-1.8.4; regla de cierre documental por ronda fijada')
