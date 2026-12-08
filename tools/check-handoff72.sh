#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
python3 - <<'PY'
from pathlib import Path
import hashlib,json
r=Path('reference/handoff-native-072');m=json.loads((r/'manifest.json').read_text());sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
for n,h in m['files'].items():assert sha(r/n)==h,n
for n,h in m['source'].items():assert sha(Path(n))==h,n
assert m['versions']==[24,25,26,27,28,29]
PY
make -j1 bin/handoff72-tests
./bin/handoff72-tests
printf 'FOCUSED_72_PASS=1\n'
