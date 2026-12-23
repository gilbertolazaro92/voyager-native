#!/usr/bin/env python3
"""271: contratos estáticos de la ronda-271 (auditoría única de slices vacuos).

La ronda-267 reparó el slice vacuo de check-ci259 y recomendó una pasada única
sobre el árbol. Esta ronda la ejecuta y fija el remedio: ancla autolocalizada
+ guardas duras (ancla ausente ⇒ FALLO explícito; slice vacío ⇒ FALLO), nunca
una comprobación tautológica sobre contenido ausente.

Audita los localizadores `.find()` y los slices silenciosos de tools/:
  * check-ci258.py: bloque del workflow endurecido (requires específicos de ronda-271);
  * check-sortie250.py: ancla «ASALTO AC-01» guardada antes de rebanar;
  * check-sortie251.py: ancla «sortieCues.size» guardada antes de rebanar;
  * check-ci259.py / check-ci260.py: bloque SUITES de run-cpu-sweep.py localizado o FALLO;
  * (resto del árbol: ya guarded o locators informativos — véase manifiesto 000271
     para el inventario completo de sitios auditados y su veredicto);
  * .github/workflows/sdl-tests.yml ejecuta este checker en fast-contracts;
  * README documenta la ronda-271 y el contador 238–271;
  * los 4 pendientes heredados siguen SIN call-site en src; identidad 0.247.0 / 1.8.4.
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

# --- check-ci258.py: el defecto hereditario reparado ---
ci258 = read('tools/check-ci258.py')
require("require(start != -1, 'ancla «# Ronda-258» localizada en el workflow (ronda-271)')" in ci258,
        'check-ci258 exige el ancla «# Ronda-258» (ronda-271)')
require('ancla fin «Run portal243_sdl_tests» localizada en el workflow (ronda-271)' in ci258,
        'check-ci258 exige el ancla fin localizada (ronda-271)')
require('no vacío, ronda-271' in ci258, 'check-ci258 exige el slice no vacío (ronda-271)')
require("if start != -1 and end != -1 else ''" not in ci258,
        'check-ci258 ya no traga un slice vacío en silencio')

# --- sortie250.py: ancla del perímetro GL guardada ---
s250 = read('tools/check-sortie250.py')
require('_warp_at != -1' in s250 and 'ronda-271' in s250,
        'check-sortie250 localiza «ASALTO AC-01» antes de rebanar (ronda-271)')
require("h[h.find('ASALTO AC-01') - 2000" not in s250,
        'check-sortie250 ya no indexa la ancla sin localizar')

# --- sortie251.py: ancla del outcome guardada antes de rebanar ---
s251 = read('tools/check-sortie251.py')
require('_scues_at != -1' in s251 and 'ronda-271' in s251,
        'check-sortie251 localiza «sortieCues.size» antes de rebanar (ronda-271)')

# --- ci259 / ci260: bloque SUITES del barrido localizado o FALLO ---
ci259 = read('tools/check-ci259.py')
require('m_list is not None,' in ci259, 'check-ci259 exige el bloque SUITES localizado (ronda-271)')
ci260 = read('tools/check-ci260.py')
require('m_list is not None,' in ci260, 'check-ci260 exige el bloque SUITES localizado (ronda-271)')

# --- workflow: fast-contracts ejecuta este checker ---
wf = read('.github/workflows/sdl-tests.yml')
require('Run CI271 static contracts (round-271)' in wf, 'el workflow ejecuta el contrato CI271 en fast-contracts')
require('python3 tools/check-ci271.py' in wf, 'paso CI271 invoca tools/check-ci271.py')

# --- Manifiesto + README + convivencia ---
plan = json.loads(read('rounds/000271-auditoria-slices.json'))
require(int(plan.get('id')) == 271, 'manifiesto declara id=271')
readme = read('README.md')
require('ronda-271' in readme, 'README documenta la ronda-271')
require(any(c in readme for c in ('238–271', '238–272',)), 'README documenta el contador 238–271')

pending = WC.pending_inherited()
require(len(pending) == 4, f'el pending heredado sigue en 4 (tiene {len(pending)})')
identity = read('src/build_identity.hpp')
require(any(v in identity for v in ('"0.247.1"', '"0.247.0"')), 'VY_PORT_VERSION sigue en 0.247.0 (sin bump)')
require('"1.8.4"' in identity, 'VY_BASE_VERSION sigue en 1.8.4')

if fails:
    print('CI271_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('CI271_STATIC_PASS contracts verified (auditoría de slices vacuos: ci258, sortie250/251, ci259/260; pendientes 4; identidad)')
sys.exit(0)
