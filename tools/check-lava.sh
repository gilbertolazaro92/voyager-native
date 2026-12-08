#!/bin/sh
# Focused042 + established041..034 suite. Serial within2GiB; no Atom performance claim.
set -eu
cd "$(dirname "$0")/.."
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true
for arch in native i686;do
 suffix='';[ "$arch" != i686 ]||suffix='-i686'
 make -j1 ARCH="$arch" all "bin/lava-tests$suffix" "bin/lava-game-tests$suffix"
 "./bin/lava-tests$suffix"
 xvfb-run -a "./bin/lava-game-tests$suffix"
done
sh tools/check-recovery.sh
xvfb-run -a -s '-screen 0 1024x768x24' python3 tools/check-lava-interactive.py
printf 'FOCUSED_42_PASS=1\n'
