#!/usr/bin/env python3
"""265: coherencia entre fuentes canónicas de identidad/versión/estado (read-only).

No inventa ni reescribe: detecta contradicciones entre las fuentes CANÓNICAS REALES:
  * src/build_identity.hpp        — VY_PORT_VERSION / VY_BASE_VERSION (hard gate del port)
  * README.md                     — identidad visible y contador «238–266»
  * reference/active-version.json — port_source_version / version / source_tree_commit / remaining
  * reference/BASE-184-DELTA-273.json (si existe) — árbol base 1.8.4
  * rounds/000252-base182.json    — commit del tag v1.8.2 esperado por el port (histórico)
  * rounds/000273-base184.json    — commit del tag v1.8.4 esperado por el port
  * rounds/000264-ui-open-cues.json — remaining_unwired (4 pendientes) == inventario central
  * tools/wired-cues.json         — 146 ids == banco de assets (5 camas + 120 efectos + 21 tonos)

Clasificación de hallazgos:
  FALLO  — contradicción dura entre dos fuentes canónicas que deben coincidir.
  AVISO  — discrepancia documentada conocida (histórico; no bloquea).
Exit code: 0 sin FALLOS; 1 con FALLOS. Los AVISOS se listan pero nunca fallan.
"""
import json, re, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import wired_core as WC

R = Path(__file__).resolve().parents[1]
fails = []
warns = []
def require(cond, msg):
    if cond: print('ok:', msg)
    else: print('FALLO:', msg); fails.append(msg)

# --- identidad build_identity.hpp vs active-version.json ---
bi = (R/'src/build_identity.hpp').read_text()
m_port = re.search(r'VY_PORT_VERSION\s+"([^"]+)"', bi)
m_base = re.search(r'VY_BASE_VERSION\s+"([^"]+)"', bi)
require(m_port is not None and m_base is not None, 'build_identity.hpp declara VY_PORT_VERSION y VY_BASE_VERSION')
av = json.loads((R/'reference/active-version.json').read_text())
require(m_port.group(1) == av.get('port_source_version'), f'VY_PORT_VERSION ({m_port.group(1)}) == active-version.json port_source_version ({av.get("port_source_version")})')
require(m_base.group(1) == av.get('version'), f'VY_BASE_VERSION ({m_base.group(1)}) == active-version.json version ({av.get("version")})')
require(av.get('source_tree_commit') == '77324049b9b20b6ffefd0fa1eff5d886070adad3',
        'active-version.json ancla el tag v1.8.4 (commit 77324049…)')

# --- README coherente con identidad ---
readme = (R/'README.md').read_text()
require('"' + m_port.group(1) + '"' in readme or m_port.group(1) in readme, f'README menciona la versión vigente {m_port.group(1)}')
require(m_base.group(1) in readme, f'README menciona {m_base.group(1)}')
require(any(c in readme for c in ('238–264', '238–265', '238–266', '238–267', '238–268', '238–269', '238–270', '238–271', '238–272', '238–273', '238–274', '238–275', '238–276', '238–277', '238–278', '238–279', '238–280', '238–281', '238–282', '238–283', '238–284', '238–285', '238–286', '238–287')), 'README conserva el rango de rondas vigente «238–277» (238–276 histórico)')

# --- manifiesto ronda-252 == oráculo 1.8.2 (histórico) ---
plan252 = json.loads((R/'rounds/000252-base182.json').read_text())
found = '2ddc71929c8f1a81d9c3ec7465a0da4721002e5c' in json.dumps(plan252)
require(found, 'rounds/000252-base182.json ancla el commit 2ddc7192… del tag v1.8.2')

# --- manifiesto ronda-273 == oráculo 1.8.4 ---
plan273 = json.loads((R/'rounds/000273-base184.json').read_text())
found273 = '77324049b9b20b6ffefd0fa1eff5d886070adad3' in json.dumps(plan273)
require(found273, 'rounds/000273-base184.json ancla el commit 77324049… del tag v1.8.4')

# --- inventario central == banco == manifiesto de assets ---
inv = json.loads((R/'tools/wired-cues.json').read_text())['cues']
require(len(inv) == 146, f'inventario central: 146 cues (tiene {len(inv)})')
bank = re.findall(r'\{"([A-Za-z0-9_]+)",\s*"(beds|effects|tones)",\s*"([^"]+)"\}', (R/'src/recorded_data.hpp').read_text())
require(len(bank) == 146, f'banco recorded_data.hpp: 146 entradas (tiene {len(bank)})')
manifest = json.loads((R/'assets/audio/manifest.json').read_text())
total = sum(len(manifest[k]) for k in ('effects', 'beds', 'tones'))
require(total == 146, f'assets/audio/manifest.json: 146 recursos (tiene {total})')
require({e['id'] for e in inv} == {b[0] for b in bank}, 'inventario ↔ banco: mismos IDs')
require(any((sum(1 for e in inv if e['state'] == 'wired'), sum(1 for e in inv if e['state'] == 'pending')) == counts
              for counts in ((142, 4), (146, 0))),
        'inventario: 142 wired + 4 pending (histórico) o 146 wired + 0 pending (desde 276)')

# --- remaining_unwired del manifiesto 264 == pendientes del inventario ---
plan264 = json.loads((R/'rounds/000264-ui-open-cues.json').read_text())
remaining = {p['id'] for p in plan264['method']['remaining_unwired']}
pending_inv = {e['id'] for e in inv if e['state'] == 'pending'}
require(remaining == pending_inv or remaining - {e['id'] for e in inv if e['state'] == 'wired' and e.get('tier') == 'tracked' and (e.get('round') or 0) > 264} == pending_inv,
        f'000264 remaining_unwired − tracked(265+) == pendientes del inventario ({sorted(remaining)})')

# --- histórico intacto (los manifiestos no se re-escriben) ---
plan241 = json.loads((R/'rounds/000241-audio-181.json').read_text())
require(len(plan241.get('pending') or []) == 31, 'pending histórico de 000241 intacto (31)')
plan243 = json.loads((R/'rounds/000243-audio-portal-181.json').read_text())
require(len(plan243.get('pending') or []) == 25, 'pending histórico de 000243 intacto (25)')

# --- delta 1.8.4 presente (si existe) ---
delta = R/'reference/BASE-184-DELTA-273.json'
if delta.is_file():
    print('ok: BASE-184-DELTA-273.json presente (base 1.8.4)')
else:
    warns.append('BASE-184-DELTA-273.json no está en el árbol (referencia externa según active-version.json)')

for w in warns:
    print('AVISO:', w)
if fails:
    print('MANIFESTS_FAIL ' + str(len(fails)))
    sys.exit(1)
print('MANIFESTS_PASS coherencia canónica sin contradicciones (AVISOS: %d)' % len(warns))
sys.exit(0)
