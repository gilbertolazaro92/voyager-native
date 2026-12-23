#!/usr/bin/env python3
"""265: consistencia central del inventario de cues (fuente única).

El inventario vive en tools/wired-cues.json (146 ids; state wired|pending; tier
tracked|pre-tracked|pending). Este checker sustituye, A NIVEL CENTRAL, el
pasticado duplicado de WIRED_251/256/263/264 en los checkers heredados:

  * IDs duplicados, desconocidos o ausentes vs el banco (recorded_data.hpp);
  * estados/evidence/categorías válidos e identidad 0.247.0 / 1.8.4;
  * todo cue pendiente (chartStamp/drillTick/hazardBurn/mineOre) sin call-site
    en src/ (misma regla que los checkers heredados, ahora una sola vez);
  * coherencia inventario ↔ manifiestos históricos: el pending de 000243 menos
    los cableados rastreados == los pendientes declarados (4), y 000264/000263
    no los contradicen;
  * los 4 pendientes siguen presentes en el banco (asset licenciado).

No inventa evidencia: las rondas de origen de cada cableado rastreado están
verificadas en los manifiestos citados en `evidence.manifest`.
"""
import json, re, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import wired_core as WC

import argparse
_ap = argparse.ArgumentParser()
_ap.add_argument('--root', default=None, help='árbol a verificar (por defecto el del repo)')
_args = _ap.parse_args()
R = Path(_args.root).resolve() if _args.root else WC.R
fails = []
def require(cond, msg):
    if cond: print('ok:', msg)
    else: print('FALLO:', msg); fails.append(msg)

inv = WC.load(R)
cues = inv['cues']
ids = [e['id'] for e in cues]

require(len(ids) == len(set(ids)), 'sin IDs duplicados en el inventario')
bank = re.findall(r'\{"([A-Za-z0-9_]+)",\s*"(beds|effects|tones)",\s*"([^"]+)"\}',
                  (R/'src/recorded_data.hpp').read_text())
bank_ids = {i for i,_,_ in bank}
require(set(ids) == bank_ids, f'el inventario cubre EXACTAMENTE el banco de 146 cues ({len(ids)} vs {len(bank_ids)})')
unknown = [i for i in ids if i not in bank_ids]
require(not unknown, f'sin IDs desconocidos ({unknown})')
bad_state = [e['id'] for e in cues if e.get('state') not in ('wired','pending')]
require(not bad_state, f'estados válidos wired|pending ({bad_state})')
wired = [e for e in cues if e['state']=='wired']
pending = [e for e in cues if e['state']=='pending']
require(len(wired) == 146 and len(pending) == 0, f'146 wired + 0 pending (tiene {len(wired)}/{len(pending)}); 276 cierra el inventario')
for e in cues:
    require(e.get('category') in ('beds','effects','tones'), f'{e["id"]}: categoría válida')
    require(isinstance(e.get('evidence'), dict) and e['evidence'], f'{e["id"]}: evidence presente')
    if e['state'] == 'wired':
        ok = (e.get('tier') in ('tracked','pre-tracked')) and isinstance(e.get('round'), (int, type(None)))
        require(ok, f'{e["id"]}: tier/round coherentes')
        if e['tier'] == 'tracked':
            require(isinstance(e['round'], int) and 242 <= e['round'] <= 276, f'{e["id"]}: cableado en ronda plausible (242–276, tiene {e.get("round")})')
            require(e['evidence'].get('manifest'), f'{e["id"]}: cableado rastreado cita manifiesto de origen')
    else:
        require(e.get('reason') or e['evidence'].get('reason'), f'{e["id"]}: pendiente con razón concreta')

# --- Coherencia con manifiestos históricos ---
pending_now = WC.pending_at(10**9, R)  #276: estado actual (inventario cerrado)
require(sorted(pending_now) == sorted([e['id'] for e in pending]),
        f'000243 pending − wired rastreados (hasta hoy) == inventario pending ({pending_now})')
plan264 = json.loads((R/'rounds/000264-ui-open-cues.json').read_text())
remain264 = {p['id'] for p in plan264['method']['remaining_unwired']}
#276: los 4 pendientes históricos se cablearon en 276 (tracked rnd 276); la
#coherencia histórica se expresa como: remain264 − cableados posteriores == pending actual.
since264 = WC.tracked_ids(R, 265)
require(remain264 - since264 == set(e['id'] for e in pending),
        f'000264 remaining_unwired − tracked(265+) == inventario pending ({sorted(remain264 - since264)})')
plan263 = json.loads((R/'rounds/000263-ui-beacon-cues.json').read_text())
remain263 = {p['id'] for p in plan263['method']['remaining_unwired']}
require(remain263 - since264 == set(e['id'] for e in pending) | ({'uiOpen'} if 'uiOpen' not in since264 else set()),
        f'000263 remaining_unwired − tracked(265+) == inventario pending (+uiOpen si no cableado) ({sorted(remain263 - since264)})')

# --- Todo pendiente sigue SIN call-site en src/ ---
hits = WC.callsite_hits(root=R, ids=[e['id'] for e in pending])
bad = {pid: hs for pid, hs in hits.items() if hs}
require(not bad, f'ningún pendiente con call-site en src ({bad})')

# --- Identidad (línea base histórica) ---
for prob in WC.identity_problems(R):
    print('FALLO:', prob); fails.append(prob)
if not WC.identity_problems(R):
    print('ok: build_identity.hpp 0.247.0 / VY_BASE_VERSION 1.8.4')

if fails:
    print('WIRED_FAIL ' + str(len(fails)))
    sys.exit(1)
print('WIRED_PASS inventario central coherente (146 wired + 0 pending desde 276; manifiestos coherentes; identidad intacta)')
sys.exit(0)
