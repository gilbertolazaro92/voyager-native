#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
# Native surface/yard boundary is the immediate neighbor of this new owner.
sh tools/check-handoff72.sh
# No false PASS for the pruned older access-art/motion corpus.
python3 - <<'PY'
from pathlib import Path
import json
p=Path('reference/ship-access-1.6.7');missing=[n for n in ['motion.gz','ramp.txt','ramp-rgba.gz']if not(p/n).is_file()]
print('HISTORICAL_ACCESS_1_6_7_NOT_RUN missing='+','.join(missing)+' NO_REGENERATION=1')
PY
printf 'FLIGHT73_ADJACENT_CPU_REGRESSION_PASS=1\n'
