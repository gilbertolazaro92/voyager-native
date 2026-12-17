#!/usr/bin/env python3
"""Regenerate src/recorded_data.hpp from assets/audio/manifest.json.

The port embeds this table so the runtime can resolve the 1.8.1 audio assets
without a JSON parser on the audio path. Run after changing the manifest:
  python3 tools/gen-recorded-data.py [--check]
--check exits 1 if src/recorded_data.hpp is stale (used by tools/check-audio240.py).
"""
import json, sys, difflib
from pathlib import Path
R = Path(__file__).resolve().parents[1]
manifest = json.loads((R/'assets/audio/manifest.json').read_text())
rows = []
for sec, items in sorted(manifest.items()):
    for cid, info in sorted(items.items()):
        path = info['path']
        assert path.startswith('assets/audio/runtime/')
        rows.append((cid, sec, path[len('assets/audio/'):]))
out = ['#pragma once',
 '// Generated from assets/audio/manifest.json by tools/gen-recorded-data.py. DO NOT EDIT.',
 '// Lists every 1.8.1 licensed asset: 146 clips (120 effects + 21 tones + 5 beds).',
 '#include <string>', '#include <vector>', 'namespace vy::recorded {',
 'struct ManifestEntry { const char* id; const char* category; const char* relpath; };',
 'inline const std::vector<ManifestEntry>& manifest() {',
 '  static const std::vector<ManifestEntry> entries = {']
for cid, sec, rel in rows:
    out.append(f'    {{"{cid}", "{sec}", "{rel}"}},')
out += ['  };', '  return entries;', '}', '} // namespace vy::recorded']
text = '\n'.join(out) + '\n'
if '--check' in sys.argv:
    current = (R/'src/recorded_data.hpp').read_text()
    if current != text:
        sys.stderr.write('src/recorded_data.hpp está desactualizado; ejecuta tools/gen-recorded-data.py\n')
        sys.exit(1)
    print('recorded_data.hpp al día')
    sys.exit(0)
(R/'src/recorded_data.hpp').write_text(text)
print('src/recorded_data.hpp generado:', len(rows), 'entradas')
