#!/usr/bin/env python3
"""Núcleo compartido del inventario central de cues (ronda-265).

Antes de la ronda-265, cada checker estático mantenía sus propias copias del
mismo estado (WIRED_251/WIRED_256/WIRED_263/WIRED_264, SANCTIONED_*, umbrales
«el pending heredado queda en N»). Esta es ahora la única fuente de verdad:

  tools/wired-cues.json   — inventario de los 146 cues (wired/pending, evidencia).

Este módulo NO reemplaza los contratos heredados de cada checker (quedan
intactos: identidad, licencia, manifiestos, workflow, cabeceras); sólo
provee el estado compartido y los escaneos de call-site de los 4 pendientes.
"""
import json, re
from pathlib import Path

R = Path(__file__).resolve().parents[1]
WIRED_CUES = R / 'tools/wired-cues.json'

def _w(root):
    return (root or R) / 'tools/wired-cues.json'

def load(root=None):
    return json.loads(_w(root).read_text())

def entries(root=None):
    return load(root)['cues']

def ids(root=None):
    return [e['id'] for e in entries(root)]

def by_state(state, root=None):
    return [e for e in entries(root) if e['state'] == state]

def wired_ids(root=None):
    return {e['id'] for e in by_state('wired', root)}

def pending_ids(root=None):
    return [e['id'] for e in by_state('pending', root)]

# --- Candidato histórico heredado (manifest 000243 lista 25 pendientes) ---
LEGACY_SEED_MANIFEST = 'rounds/000243-audio-portal-181.json'

def seed_pending(root=None):
    return [e['id'] for e in json.loads(((root or R)/LEGACY_SEED_MANIFEST).read_text())['pending']]

def tracked_wired_ids(root=None):
    return {e['id'] for e in entries(root) if e['state']=='wired' and e['tier']=='tracked'}

def tracked_ids(root=None, min_round=244, upto=None):
    """IDs cableados con tier=tracked en [min_round, upto] (00-243 snapshot semantics)."""
    s = set()
    for e in entries(root):
        if e['state'] == 'wired' and e['tier'] == 'tracked' and e.get('round') is not None:
            r = e['round']
            if r >= min_round and (upto is None or r <= upto):
                s.add(e['id'])
    return s

def pending_at(upto, root=None):
    """Pending heredado tras la ronda `upto` (snapshot post-243 menos los cableados hasta `upto`)."""
    return [pid for pid in seed_pending(root) if pid not in tracked_ids(root, 244, upto)]

def pending_inherited(root=None):
    """Semántica histórica (checkers 258–275): pending tras la 264 (=4).

    La ronda-276 cableó los 4 pendientes (tracked rnd 276), así que el estado
    ACTUAL se lee con pending_at(10**9) == []. Los checkers históricos fijan
    su propia época, por eso el defecto se congela en 264."""
    return pending_at(264, root)

# --- Escaneo compartido de call-sites (mismos patrones que los checkers heredados) ---
ALLOWED_NAMES = {'recorded_data.hpp', 'audio241.hpp', 'foley_audio.hpp',
                 'journey_audio_data.hpp', 'mineral_cue.hpp', 'flora_columns.hpp',
                 'inventory_data.hpp', 'morph_sequence.hpp'}

def game_src_files(root=None):
    root = root or R
    import glob
    files = [Path(p) for p in glob.glob(str(root/'src'/'*.hpp')) + glob.glob(str(root/'src'/'*.cpp'))]
    return [p for p in files if p.name not in ALLOWED_NAMES and not p.name.endswith('_data.hpp')]

PRECISE = lambda pid: re.compile(r'(\.play|oneShot|recorded::find|foley::find)\(\s*"' + re.escape(pid) + r'"')
ANYREF  = lambda pid: re.compile(r'"' + re.escape(pid) + r'"')

def callsite_hits(root=None, ids=None):
    root = root or R
    ids = ids if ids is not None else pending_ids()
    src = game_src_files(root)
    out = {}
    for pid in ids:
        pat = PRECISE(pid)
        out[pid] = [p.name for p in src if pat.search(p.read_text(errors='ignore'))]
    return out

def identity_problems(root=None):
    root = root or R
    probs = []
    bi = (root/'src/build_identity.hpp').read_text()
    if not re.search(r'VY_PORT_VERSION\s+"0\.247\.1"', bi):
        probs.append('build_identity.hpp: VY_PORT_VERSION != "0.247.1"')
    if not re.search(r'VY_BASE_VERSION\s+"1\.8\.4"', bi):
        probs.append('build_identity.hpp: VY_BASE_VERSION != "1.8.4"')
    return probs
