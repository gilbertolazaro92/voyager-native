#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
python3 - <<'PY'
from pathlib import Path
import json,hashlib
r=Path('reference/stellar-1.6.11');m=json.loads((r/'manifest.json').read_text())
for n,h in m['files'].items():assert hashlib.sha256((r/n).read_bytes()).hexdigest()==h,n
for n,h in m['source'].items():assert hashlib.sha256((Path('reference/original-1.6.11/src/game')/n).read_bytes()).hexdigest()==h,n
PY
make -j1 bin/stellar66-tests bin/stellar66-game-tests
./bin/stellar66-tests
MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true xvfb-run -a ./bin/stellar66-game-tests
printf 'FOCUSED_66_PASS=1\n'
