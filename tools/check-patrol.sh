#!/bin/sh
# Original patrol + whole focused044..034 chain, serial for2GiB build host.
set -eu
cd "$(dirname "$0")/.."
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true
for arch in native i686;do
 suffix='';[ "$arch" != i686 ]||suffix='-i686'
 make -j1 ARCH="$arch" all "bin/patrol-tests$suffix" "bin/patrol-game-tests$suffix"
 "./bin/patrol-tests$suffix"
 xvfb-run -a "./bin/patrol-game-tests$suffix"
done
xvfb-run -a -s '-screen 0 1024x768x24' python3 tools/check-patrol-interactive.py
sh tools/check-combat.sh
printf 'FOCUSED_45_PASS=1\n'
