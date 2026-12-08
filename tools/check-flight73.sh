#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
python3 - <<'PY'
from pathlib import Path
import json,hashlib
for folder,original in [('ship-flight-1.6.11',True),('handoff-native-072',False)]:
 r=Path('reference')/folder;m=json.loads((r/'manifest.json').read_text())
 for n,h in m['files'].items():assert hashlib.sha256((r/n).read_bytes()).hexdigest()==h,n
 for n,h in m['source'].items():
  p=Path('reference/original-1.6.11/src/game')/n if original else Path(n)
  assert hashlib.sha256(p.read_bytes()).hexdigest()==h,n
 if original:assert m['cases']==36 and m['ticks']==79200 and m['orbitTicks']==10455 and m['emergencyTicks']==11177 and len(m['phases'])==14
PY
make -j1 bin/flight73-tests bin/surface-flight73-tests
./bin/flight73-tests
./bin/surface-flight73-tests
printf 'FOCUSED_73_PASS=1\n'
