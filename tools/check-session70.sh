#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
python3 - <<'PY'
from pathlib import Path
import json,hashlib
r=Path('reference/screw-unit-1.6.11');m=json.loads((r/'manifest.json').read_text())
for n,h in m['files'].items():assert hashlib.sha256((r/n).read_bytes()).hexdigest()==h,n
for n,h in m['source'].items():assert hashlib.sha256((Path('reference/original-1.6.11/src/game')/n).read_bytes()).hexdigest()==h,n
assert m['rows']==8464 and m['ticks']==76288 and m['fits']==1536 and m['fires']==12303
assert m['counts']=={'construct':8192,'trace':256,'fitSave':16}
PY
make -j1 bin/session70-tests
./bin/session70-tests
printf 'FOCUSED_70_PASS=1\n'
