#!/bin/sh
# Focused035 plus the 034 regression set, not the entire historical validate.sh.
set -eu
cd "$(dirname "$0")/.."
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true
for arch in native i686;do
 suffix='';[ "$arch" != i686 ]||suffix='-i686'
 make -j1 ARCH="$arch" all "bin/pc-controls-tests$suffix" "bin/pc-controls-game-tests$suffix"
 "./bin/pc-controls-tests$suffix"
 xvfb-run -a "./bin/pc-controls-game-tests$suffix"
done
sh tools/check-field-book.sh
printf 'FOCUSED_35_PASS=1\n'
