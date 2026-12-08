#!/bin/sh
#047 policy/physical core + negative runtime boundary, then full focused046..034 chain.
set -eu
cd "$(dirname "$0")/.."
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true
for arch in native i686;do
 suffix='';[ "$arch" != i686 ]||suffix='-i686'
 make -j1 ARCH="$arch" all "bin/meadow-watch-tests$suffix" "bin/meadow-watch-game-tests$suffix"
 "./bin/meadow-watch-tests$suffix"
 xvfb-run -a "./bin/meadow-watch-game-tests$suffix"
done
sh tools/check-pocket.sh
printf 'FOCUSED_47_PASS=1\n'
