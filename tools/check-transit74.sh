#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
python3 - <<'PY'
from pathlib import Path
import hashlib,json
for folder in ['ship-flight-1.6.11','handoff-native-072','transit-1.6.11']:
 p=Path('reference')/folder;m=json.loads((p/'manifest.json').read_text())
 for n,h in m['files'].items():assert hashlib.sha256((p/n).read_bytes()).hexdigest()==h,n
 for n,h in m['source'].items():
  f=Path('reference/original-1.6.11/src/game')/n if folder=='ship-flight-1.6.11' else Path(n)
  assert hashlib.sha256(f.read_bytes()).hexdigest()==h,n
PY
make -j1 ARCH=i686 bin/transit74-tests-i686
./bin/transit74-tests-i686
printf 'FOCUSED_74_I686_PASS=1\n'
