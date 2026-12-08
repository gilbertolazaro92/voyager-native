#!/bin/sh
# Focused two-architecture control of fortress058 and direct dependency pecio057, not historical chain.
set -eu
cd "$(dirname "$0")/.."
mkdir -p qa/control58
node --experimental-vm-modules tools/export_wreck.cjs >qa/reexport57-control58.log 2>&1
python3 - <<'PY'
from pathlib import Path
import hashlib,json
b=json.loads(Path('qa/baseline58.json').read_text());p=Path('reference/wreck-1.6.7/manifest.json');assert hashlib.sha256(p.read_bytes()).hexdigest()==b[str(p)]
for a in json.loads(Path('qa/pruned57.json').read_text())['recoverable']:assert hashlib.sha256(Path(a['path']).read_bytes()).hexdigest()==a['sha256']
PY
for bits in 64 32;do
 flags=''; [ "$bits" != 32 ] || flags='-m32 -march=i686 -mtune=atom -msse2 -mfpmath=sse'
 for block in fort wreck;do
  g++ -O2 -std=c++17 -Wall -Wextra -Wpedantic -ffp-contract=off $flags "tests/${block}_tests.cpp" -o "qa/control58/${block}-cpu${bits}" -lz 2>"qa/${block}-${bits}-build58.log"
  "./qa/control58/${block}-cpu${bits}"
 done
done
python3 - <<'PY'
from pathlib import Path
import hashlib,json
for a in json.loads(Path('qa/pruned57.json').read_text())['recoverable']:
 p=Path(a['path']);assert hashlib.sha256(p.read_bytes()).hexdigest()==a['sha256'];p.unlink()
PY
printf 'FOCUSED_BOTH_ARCH_CONTROL58_PASS=1\n'
