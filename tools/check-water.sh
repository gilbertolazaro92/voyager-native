#!/bin/sh
# Focused039 plus 038..034 regression, not all historical validate.sh.
set -eu
cd "$(dirname "$0")/.."
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true
for arch in native i686;do
 suffix='';[ "$arch" != i686 ]||suffix='-i686'
 make -j1 ARCH="$arch" all "bin/water-tests$suffix" "bin/water-game-tests$suffix"
 "./bin/water-tests$suffix"
 xvfb-run -a "./bin/water-game-tests$suffix"
done
sh tools/check-thermoxite.sh
xvfb-run -a -s "-screen 0 1024x768x24" python3 tools/check-water-interactive.py
printf 'FOCUSED_39_PASS=1\n'
