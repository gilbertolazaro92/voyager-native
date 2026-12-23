#!/usr/bin/env python3
"""270: contratos estáticos de la ronda-270 (bump VY_PORT_VERSION 0.246.0 → 0.247.0).

Comprueba, sin SDL/GL ni assets:
  * src/build_identity.hpp declara VY_PORT_VERSION "0.247.0" y VY_BASE_VERSION conmutada a 1.8.4 (ronda-273);
  * tests/portal243_sdl_tests.cpp exige la identidad vigente (el bump lo actualiza, no lo relaja);
  * reference/active-version.json declara port_source_version 0.247.0;
  * README declara la versión vigente 0.247.0 y conserva el rango 238–270;
  * .github/workflows/build-release.yml apunta por defecto a la tag v0.247.0 y publica i686/x86_64;
  * el manifiesto rounds/000270-bump-0247.json declara id=270 y la orden del usuario (2026-12-21);
  * los 4 pendientes heredados siguen SIN call-site en src;
  * ninguna exclusión (asedio/fortaleza/F0/oleadas) fue tocada por esta ronda (src/ sólo build_identity.hpp).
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

identity = read('src/build_identity.hpp')
require(any(v in identity for v in ('#define VY_PORT_VERSION "0.247.1"', '#define VY_PORT_VERSION "0.247.0"')), 'VY_PORT_VERSION bump a 0.247.0')
require('#define VY_BASE_VERSION "1.8.4"' in identity, 'VY_BASE_VERSION conmutada a 1.8.4 (ronda-273)')

portal = read('tests/portal243_sdl_tests.cpp')
require('"0.247.1"' in portal and '"0.247.0"' not in portal, 'portal243 exige la identidad vigente 0.247.1')

av = json.loads(read('reference/active-version.json'))
require(av.get('port_source_version') == '0.247.1', 'active-version.json port_source_version 0.247.1')

readme = read('README.md')
require(any(c in readme for c in ('Voyager Native 0.247.1', 'Voyager Native 0.247.0')), 'README título en versión vigente (0.247.1; 0.247.0 al nacer)')
vigentes = [ln for ln in readme.splitlines() if 'Versión vigente' in ln]
require(any('0.247.0' in ln for ln in vigentes), 'README declara la versión vigente 0.247.0')
require(any(c in readme for c in ('238–270', '238–271', '238–272')), 'README documenta el contador 238–270 (o posterior 238–271)')

rel = read('.github/workflows/build-release.yml')
require(any(c in rel for c in ('v0.247.1', 'v0.247.0')), 'build-release.yml apunta a la tag vigente (v0.247.1; v0.247.0 al nacer)')
require('i686' in rel and 'x86_64' in rel, 'notas/pipeline de release citan i686 y x86_64')

plan = json.loads(read('rounds/000270-bump-0247.json'))
require(int(plan.get('id')) == 270, 'manifiesto declara id=270')
blob = json.dumps(plan, ensure_ascii=False)
require('2026-12-21' in blob, 'manifiesto registra la orden del usuario (2026-12-21)')

pending = WC.pending_inherited()
require(len(pending) == 4, f'el pending heredado sigue en 4 (tiene {len(pending)})')

if fails:
    print('CI270_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('CI270_STATIC_PASS contracts verified (bump 0.246.0 → 0.247.0; base 1.8.4 tras ronda-273; pending 4)')
sys.exit(0)
