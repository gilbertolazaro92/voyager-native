#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
python3 - <<'PY'
from pathlib import Path
import json,hashlib
r=Path('reference/supply-1.6.11');m=json.loads((r/'manifest.json').read_text())
for n,h in m['files'].items():assert hashlib.sha256((r/n).read_bytes()).hexdigest()==h,n
for n,h in m['source'].items():assert hashlib.sha256((Path('reference/original-1.6.11/src/game')/n).read_bytes()).hexdigest()==h,n
assert m['rows']==19016 and m['counts']=={'record':4096,'exposure':2560,'transaction':12360}
for op,why in {'kit':['SUCCESS','ioShort','ioFull','ioNoSale'],'upgrade':['SUCCESS','evaShort','evaDone','ioNoSale'],'liner':['SUCCESS','evaShort','eqAlready','ioNoSale'],'mill':['SUCCESS','station','short','space'],'recycle':['SUCCESS','DENIED'],'core':['SUCCESS','corePrice','coreFull','coreAtLab']}.items():
 for k in why:assert m['reasons'][op].get(k,0)>0,(op,k)
PY
make -j1 bin/supply69-tests
./bin/supply69-tests
printf 'FOCUSED_69_PASS=1\n'
