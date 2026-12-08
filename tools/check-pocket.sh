#!/bin/sh
#046 compact clearings/grounded ecology, then original focused045..034 chain; all builds serial.
set -eu
cd "$(dirname "$0")/.."
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true
for arch in native i686;do
 suffix='';[ "$arch" != i686 ]||suffix='-i686'
 make -j1 ARCH="$arch" all "bin/pocket-tests$suffix" "bin/pocket-game-tests$suffix"
 "./bin/pocket-tests$suffix"
 xvfb-run -a "./bin/pocket-game-tests$suffix"
done
xvfb-run -a -s '-screen 0 1024x768x24' python3 tools/check-pocket-interactive.py
sh tools/check-patrol.sh
printf 'FOCUSED_46_PASS=1\n'
