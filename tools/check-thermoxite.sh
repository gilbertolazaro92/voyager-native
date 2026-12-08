#!/bin/sh
# Focused038 plus prior037 focused suite; not all historical validate.sh.
set -eu
cd "$(dirname "$0")/.."
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true
for arch in native i686;do
 suffix='';[ "$arch" != i686 ]||suffix='-i686'
 make -j1 ARCH="$arch" all "bin/thermoxite-tests$suffix" "bin/thermoxite-game-tests$suffix"
 "./bin/thermoxite-tests$suffix"
 xvfb-run -a "./bin/thermoxite-game-tests$suffix"
done
sh tools/check-pc-guide.sh
printf 'FOCUSED_38_PASS=1\n'
