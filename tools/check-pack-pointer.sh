#!/bin/sh
# Focused036 and the complete035 focused regression set (not full historical validate.sh).
set -eu
cd "$(dirname "$0")/.."
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true
for arch in native i686;do
 suffix='';[ "$arch" != i686 ]||suffix='-i686'
 make -j1 ARCH="$arch" all "bin/pack-pointer-tests$suffix" "bin/pack-pointer-game-tests$suffix"
 "./bin/pack-pointer-tests$suffix"
 xvfb-run -a "./bin/pack-pointer-game-tests$suffix"
done
xvfb-run -a -s '-screen 0 1024x768x24' python3 tests/pack_pointer_interactive.py
sh tools/check-pc-controls.sh
printf 'FOCUSED_36_PASS=1\n'
