#!/bin/sh
# Original-oracle combat044 and unchanged behavioral regression043..034; serial2GiB.
set -eu
cd "$(dirname "$0")/.."
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true
for arch in native i686;do
 suffix='';[ "$arch" != i686 ]||suffix='-i686'
 make -j1 ARCH="$arch" all "bin/combat-tests$suffix" "bin/combat-game-tests$suffix"
 "./bin/combat-tests$suffix"
 xvfb-run -a "./bin/combat-game-tests$suffix"
done
xvfb-run -a -s '-screen 0 1024x768x24' python3 tools/check-combat-interactive.py
sh tools/check-scorch.sh
printf 'FOCUSED_44_PASS=1\n'
