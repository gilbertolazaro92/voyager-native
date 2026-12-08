#!/bin/sh
# Focused043 +042..034 established battery. Serial to stay within2GiB.
set -eu
cd "$(dirname "$0")/.."
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true
for arch in native i686;do
 suffix='';[ "$arch" != i686 ]||suffix='-i686'
 make -j1 ARCH="$arch" all "bin/scorch-tests$suffix" "bin/scorch-game-tests$suffix"
 "./bin/scorch-tests$suffix"
 xvfb-run -a "./bin/scorch-game-tests$suffix"
done
sh tools/check-lava.sh
xvfb-run -a -s '-screen 0 1024x768x24' python3 tools/check-scorch-interactive.py
printf 'FOCUSED_43_PASS=1\n'
