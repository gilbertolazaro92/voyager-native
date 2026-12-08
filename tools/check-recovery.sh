#!/bin/sh
# Focused041 plus040..034 regression. Always serial inside2GiB.
set -eu
cd "$(dirname "$0")/.."
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true
for arch in native i686;do
 suffix='';[ "$arch" != i686 ]||suffix='-i686'
 make -j1 ARCH="$arch" all "bin/recovery-tests$suffix" "bin/recovery-game-tests$suffix"
 "./bin/recovery-tests$suffix"
 xvfb-run -a "./bin/recovery-game-tests$suffix"
done
sh tools/check-frost.sh
xvfb-run -a -s '-screen 0 1024x768x24' python3 tools/check-recovery-interactive.py
printf 'FOCUSED_41_PASS=1\n'
