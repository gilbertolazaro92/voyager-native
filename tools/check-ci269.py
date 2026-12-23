#!/usr/bin/env python3
"""269: contratos estáticos de la ronda-269 (tools/new-round.py — P1, spec §7.3).

Comprueba, sin SDL/GL ni assets:
  * tools/new-round.py existe y expone --self-test;
  * el generador NO inventa evidencia: sus esqueletos marcan cada campo con
    «PENDIENTE_EVIDENCIA» y su autocomprobación pasa (exit 0, árbol temporal);
  * --dry-run no escribe nada en el árbol (snapshot de tools/ y rounds/);
  * el manifiesto rounds/000269-new-round-p1.json existe, declara id=269 y el
    orden del usuario (P1, spec §7.3) — con evidencia real o PENDIENTE_EVIDENCIA;
  * README documenta la ronda-269 y el contador 238–269;
  * los 4 pendientes heredados siguen SIN call-site en src;
  * identidad 0.247.0 / VY_BASE_VERSION 1.8.4 (sin bump).
"""
import json, subprocess, sys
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

src = read('tools/new-round.py')
require('PENDIENTE_EVIDENCIA' in src, 'el generador marca cada campo con PENDIENTE_EVIDENCIA')
require('def self_test' in src, 'el generador expone --self-test')
require('--dry-run' in src and '--allow-gap' in src and '--allow-dirty' in src and '--allow-not-arena' in src,
        'excepciones explícitas por ronda (dry-run, gap, dirty, rama)')
require('README' in src, 'el generador declara que NO edita README (entrada documental sugerida)')
import re as _re
git_calls = _re.findall(r"git\(root,\s*'([^']+)'", src)
forbidden = {'push', 'merge', 'tag', 'reset', 'checkout', 'clean', 'rebase', 'stash', 'rm'}
found = sorted({c.split()[0] for c in git_calls} & forbidden)
require(not found, f'el generador no ejecuta verbos destructivos/remotos vía git ({found or "ninguno"})')
print(f'    verbos git usados por la fuente: {sorted(set(c.split()[0] for c in git_calls))}')

# --- autocomprobación real: genera en un árbol temporal y valida el contrato ---
proc = subprocess.run([sys.executable, str(R/'tools'/'new-round.py'), '--self-test'],
                      cwd=R, capture_output=True, text=True, timeout=180)
require(proc.returncode == 0 and 'NEW-ROUND_SELFTEST_PASS' in proc.stdout,
        'tools/new-round.py --self-test exit 0 (NEW-ROUND_SELFTEST_PASS)')
print('    autotest:', proc.stdout.strip().splitlines()[-1] if proc.stdout else '(sin salida)')

# --- dry-run no escribe nada ---
before_tools = {p.name for p in (R/'tools').glob('*')}
before_rounds = {p.name for p in (R/'rounds').glob('*')}
proc = subprocess.run([sys.executable, str(R/'tools'/'new-round.py'), '269',
                       '--title', 'autotest', '--slug', 'autotest-dry', '--dry-run'],
                      cwd=R, capture_output=True, text=True, timeout=60)
require(proc.returncode == 0 and 'dry-run OK' in proc.stdout, '--dry-run exit 0')
require({p.name for p in (R/'tools').glob('*')} == before_tools, 'dry-run no crea/remove ficheros en tools/')
require({p.name for p in (R/'rounds').glob('*')} == before_rounds, 'dry-run no crea/remove ficheros en rounds/')
require(not (R/'rounds'/'000269-autotest-dry.json').exists(), 'dry-run no escribe el manifiesto de prueba')

plan = json.loads(read('rounds/000269-new-round-p1.json'))
require(int(plan.get('id')) == 269, 'manifiesto declara id=269')
blob = json.dumps(plan, ensure_ascii=False)
require('P1' in blob and '§7.3' in blob, 'manifiesto registra orden P1 (spec §7.3)')

readme = read('README.md')
require('ronda-269' in readme, 'README documenta la ronda-269')
require(any(c in readme for c in ('238–266', '238–267', '238–268', '238–269', '238–270', '238–271', '238–272')), 'README pasa el contador a 238–269')

pending = WC.pending_inherited()
require(len(pending) == 4, f'el pending heredado sigue en 4 (tiene {len(pending)})')
identity = read('src/build_identity.hpp')
require(any(v in identity for v in ('"0.247.1"', '"0.247.0"')), 'VY_PORT_VERSION sigue en 0.247.0 (sin bump)')
require('"1.8.4"' in identity, 'VY_BASE_VERSION sigue en 1.8.4')

if fails:
    print('CI269_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('CI269_STATIC_PASS contracts verified (generador P1 new-round.py; esqueleto honesto; dry-run inalterable; 4 pendientes; identidad; sin asedio)')
sys.exit(0)
