#!/bin/sh
# Focused040 plus039..034 regression. Serial builds within2GiB; not all historical validate.sh.
set -eu
cd "$(dirname "$0")/.."
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true
for arch in native i686;do
 suffix='';[ "$arch" != i686 ]||suffix='-i686'
 make -j1 ARCH="$arch" all "bin/frost-tests$suffix" "bin/frost-game-tests$suffix"
 "./bin/frost-tests$suffix"
 xvfb-run -a "./bin/frost-game-tests$suffix"
done
sh tools/check-water.sh
xvfb-run -a -s "-screen 0 1024x768x24" python3 tools/check-frost-interactive.py
printf 'FOCUSED_40_PASS=1\n'
