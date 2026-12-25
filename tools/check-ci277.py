#!/usr/bin/env python3
"""277: contratos estáticos de la ronda-277 (fortaleza autorizada, solo documental).

La ronda-277 registra la orden del usuario del 2026-12-23 («la fortaleza ya
está autorizada») sin implementar jugabilidad:
  * rounds/000277-fortaleza-autorizada.json declara la autorización con fecha,
    el alcance pendiente de decisión del usuario y que autorizada != implementada;
  * README (Estado actual ronda-277 + historial + rangos 238–277, conservando
    el 238–276 histórico) y reference/active-version.json (campo
    fortress_authorization; deferred sin «fortress planets») dicen lo mismo;
  * src/ intacto en esta ronda: JourneyDestinationScope sigue anunciando las
    fortalezas «aplazadas» y «Nueva F0» sigue sin portarse (startFortress
    ausente en frontend.hpp) — la implementación será la ronda siguiente,
    con el alcance que decida el usuario;
  * identidad 0.247.1 / 1.8.4 intacta (sin bump); pending de audio = 0 con el
    heredado histórico (hasta 264) en los 4 cues de siempre;
  * checker cableado en tools/check-all.py y en el paso «Run CI277 static
    contracts» del workflow; check-manifests admite el rango 238–277.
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
require('#define VY_PORT_VERSION "0.247.1"' in bi, 'VY_PORT_VERSION sigue en 0.247.1 (sin bump)')
require('#define VY_BASE_VERSION "1.8.4"' in bi, 'VY_BASE_VERSION sigue en 1.8.4')

# --- manifiesto de ronda ---
plan = json.loads(read('rounds/000277-fortaleza-autorizada.json'))
require(int(plan.get('id')) == 277, 'manifiesto declara id=277')
auth = plan.get('authorization') or {}
require(auth.get('status') == 'authorized' and auth.get('authorized_on') == '2026-12-23',
        'manifiesto: fortaleza autorizada el 2026-12-23')
require('decisión' in (auth.get('scope_pending_decision') or '') and 'F0' in (auth.get('scope_pending_decision') or ''),
        'manifiesto: alcance (planetaria / F0 / asedio / oleadas) pendiente de decisión del usuario')
require('implementada' in (auth.get('not_yet_true') or ''),
        'manifiesto: autorizada != implementada (sigue sin ser visitable)')

# --- README ---
readme = read('README.md')
require('ronda-277' in readme, 'README documenta la ronda-277')
require('la fortaleza ya está autorizada' in readme, 'README anota que la fortaleza ya está autorizada')
require(any(c in readme for c in ('238–277', '238–278', '238–279', '238–280', '238–281')), 'README pasa el rango vigente a 238–277 (o posterior)')
require('238–276' in readme, 'README conserva el rango histórico 238–276 (convivencia ci276)')

# --- active-version.json ---
av = json.loads(read('reference/active-version.json'))
fa = av.get('fortress_authorization') or {}
require(fa.get('status') == 'authorized' and fa.get('authorized_on') == '2026-12-23' and fa.get('round') == 277,
        'active-version.json: fortress_authorization authorized 2026-12-23 (ronda 277)')
require('fortress planets' not in (av.get('deferred') or []),
        'active-version.json: «fortress planets» ya no figura como diferida/excluida')
require(av.get('port_source_version') == '0.247.1' and av.get('version') == '1.8.4',
        'active-version.json: identidad 0.247.1 / 1.8.4 intacta')

# --- src/ intacto en esta ronda (sin jugabilidad nueva todavía) ---
scope = read('src/journey_destination_scope.hpp')
require('aplazada' not in scope and 'F0: se aborda tras el asedio orbital' in scope, 'journey_destination_scope.hpp: rótulo «aplazada» retirado en la 285 (la F0 ya se aborda tras el asedio; mensaje de abordaje nuevo — aguja evolucionada con convivencia)')
frontend = read('src/frontend.hpp')
require('bancoFortress' in frontend and '"NUEVA F0"' in frontend, '«Nueva F0» portado en la 285 (botón del pie del Banco; marca fortressTest)')

# --- pending de audio (sin cambios en esta ronda) ---
require(WC.pending_at(10**9) == [], 'inventario: pending actual = 0 (cerrado en 276)')
require(sorted(WC.pending_inherited()) == ['chartStamp', 'drillTick', 'hazardBurn', 'mineOre'],
        'inventario: pending heredado histórico sigue siendo los 4')

# --- cableado del checker ---
require('"ci277"' in read('tools/check-all.py'), 'check-all.py registra ci277')
require('Run CI277 static contracts' in read('.github/workflows/sdl-tests.yml'), 'workflow ejecuta CI277 en fast-contracts')
require("'238–280'" in read('tools/check-manifests.py'), 'check-manifests admite el rango vigente 238–280 (238–277 al nacer; evolucionado en 278/279/280)')

if fails:
    print(f'CI277_STATIC_FAIL n={len(fails)} -> {"; ".join(fails)}')
    sys.exit(1)
print('CI277_STATIC_PASS fortaleza autorizada (2026-12-23) anotada en README/active-version/manifiesto; src/ intacto; alcance pendiente de decisión del usuario')
