#!/bin/sh
# Focused037 + full036 focused regression. Not all historical validate.sh.
set -eu
cd "$(dirname "$0")/.."
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true
for arch in native i686;do
 suffix='';[ "$arch" != i686 ]||suffix='-i686'
 make -j1 ARCH="$arch" all "bin/pc-guide-tests$suffix" "bin/pc-guide-game-tests$suffix"
 "./bin/pc-guide-tests$suffix"
 xvfb-run -a "./bin/pc-guide-game-tests$suffix"
done
xvfb-run -a -s '-screen 0 1280x800x24' python3 tests/pc_guide_interactive.py
sh tools/check-pack-pointer.sh
printf 'FOCUSED_37_PASS=1\n'
