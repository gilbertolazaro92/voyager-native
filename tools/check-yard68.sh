#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
python3 - <<'PY'
from pathlib import Path
import json,hashlib
r=Path('reference/yard-visit-1.6.11');m=json.loads((r/'manifest.json').read_text())
for n,h in m['files'].items():assert hashlib.sha256((r/n).read_bytes()).hexdigest()==h,n
for n,h in m['source'].items():assert hashlib.sha256((Path('reference/original-1.6.11/src/game')/n).read_bytes()).hexdigest()==h,n
assert m['rows']==12448 and m['counts']=={'plan':128,'construct':512,'restore':4096,'trace':7712}
assert all(m['stages'].get(k,0)>0 for k in ['hold','capture','berth','exit','walk','board','release'])
assert all(m['panels'].get(k,0)>0 for k in ['shop','workbench','mineralMill','shipyard','armory'])
PY
make -j1 bin/yard68-tests
./bin/yard68-tests
printf 'FOCUSED_68_PASS=1\n'
