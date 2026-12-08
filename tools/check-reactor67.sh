#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
python3 - <<'PY'
from pathlib import Path
import json,hashlib
r=Path('reference/reactor-1.6.11');m=json.loads((r/'manifest.json').read_text())
for n,h in m['files'].items():assert hashlib.sha256((r/n).read_bytes()).hexdigest()==h,n
for n,h in m['source'].items():assert hashlib.sha256((Path('reference/original-1.6.11/src/game')/n).read_bytes()).hexdigest()==h,n
for section in m['transactionReasons'].values():assert section.get('',0)>0
assert all(m['jumpReasons'].get(k,0)>0 for k in ['', 'range','orbit','core','closed','here','short'])
PY
make -j1 bin/reactor67-tests
./bin/reactor67-tests
printf 'FOCUSED_67_PASS=1\n'
