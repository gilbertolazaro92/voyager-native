#!/bin/sh
#048 original systems/yard/fortress/projection/surface bridge + query boundary, then047..034.
set -eu
cd "$(dirname "$0")/.."
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true
for arch in native i686;do
 suffix='';[ "$arch" != i686 ]||suffix='-i686'
 make -j1 ARCH="$arch" all "bin/catalog-tests$suffix" "bin/catalog-game-tests$suffix"
 "./bin/catalog-tests$suffix"
 xvfb-run -a "./bin/catalog-game-tests$suffix"
done
python3 tools/check-catalog-cli.py
sh tools/check-meadow-watch.sh
printf 'FOCUSED_48_PASS=1\n'
