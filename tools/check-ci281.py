#!/usr/bin/env python3
"""281: contratos estáticos de la ronda-281 (informe «Por partes» del estado del port).

La ronda-281 es solo documental (src/ intacto) y fija tres cosas:
  * la foto «Por partes» (13 áreas con su % (est.) y su situación) vive en
    INFORME-PARIDAD-1.8.4-2026-12-23.md (§2 bis) y se refresca en cada cierre;
    actualizada solo donde 278/280 cambiaron el estado demostrable (Fortalezas:
    «70 % escrito (est.), jugable parcial»; Mapas y viajes: planetas fortaleza
    ya destino natural); el resto de la foto del usuario se conserva tal cual;
  * el informe refresca lo que la 280 dejó obsoleto (78 suites, 43 entradas,
    fortaleza visitable en órbita) en resumen, §2, §3, §5 y §6;
  * el merge de la rama a main queda autorizado por orden expresa del usuario
    (2026-12-23) y se ejecuta solo con CI verde observado; tag/release no.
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
plan = json.loads(read('rounds/000281-informe-por-partes.json'))
require(int(plan.get('id')) == 281, 'manifiesto declara id=281')

# --- informe: foto por partes vigente ---
report = read('INFORME-PARIDAD-1.8.4-2026-12-23.md')
require('Estado por partes' in report, 'informe: sección «Estado por partes» (§2 bis) presente')
require('§2 bis' in report, 'informe: el cierre documental cita la foto «Por partes» (§2 bis)')
require('Multijugador (chat, grupos, flotas)' in report, 'informe: fila Multijugador presente (0 %, excluido)')
require('interior F0 jugable' in report, 'informe: Fortalezas con interior F0 jugable (285; quedan las oleadas)')
require('92 % escrito' in report, 'informe: Fortalezas «92 % escrito (est.)» tras la 286 (antes 85 % en la 285; 70 % tras 278/280)')
require('78 suites' in report, 'informe: cobertura CI real (78 suites desde la 280)')
require('ya es visitable en órbita' in report, 'informe: fortaleza visitable en órbita desde la 280 (ya no «sigue sin ser visitable»)')

# --- README: ronda-281 y rango vigente ---
readme = read('README.md')
require('ronda-281' in readme, 'README documenta la ronda-281')
require('238–281' in readme, 'README pasa el rango vigente a 238–281')
require('§2 bis' in readme, 'README: la foto «Por partes» vive en el informe (§2 bis)')

# --- active-version.json: prioridad a la 281 ---
av = json.loads(read('reference/active-version.json'))
require(av.get('version') == '1.8.4' and av.get('port_source_version') == '0.247.1', 'active-version: identidad 0.247.1 / 1.8.4 intacta')
require(any(x in (av.get('current_priority') or '') for x in ('Ronda-281', 'Ronda-286', 'Ronda-287')), 'active-version: prioridad a la ronda vigente (281→287)')
require('fortress planets' not in (av.get('deferred') or []), 'active-version: sin «fortress planets» diferida')

# --- cableado ---
require('"ci281"' in read('tools/check-all.py'), 'check-all.py registra ci281')
require("'238–281'" in read('tools/check-manifests.py'), 'check-manifests admite el rango 238–281')
require('Run CI281 static contracts' in read('.github/workflows/sdl-tests.yml'), 'workflow ejecuta CI281 en fast-contracts')
require('78 suites' in read('tools/run-cpu-sweep.py'), 'run-cpu-sweep.py sigue en 78 suites (la 281 no añade suites)')

if fails:
    print(f'CI281_STATIC_FAIL n={len(fails)} -> {"; ".join(fails)}')
    sys.exit(1)
print('CI281_STATIC_PASS informe por partes publicado en el informe de paridad (§2 bis); foto refrescada tras 280; merge autorizado solo con CI verde observado')
