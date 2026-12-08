#!/bin/sh
# Cross-cutting stride/save/audio change: full historical CPU suite + affected GL/SDL paths.
set -eu
cd "$(dirname "$0")/.."
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy
for arch in native i686; do
 suffix=''; [ "$arch" != i686 ] || suffix='-i686'
 make ARCH="$arch" -j2 all test "bin/ship-access-demo$suffix"
 gl='feedback-game-tests weather-game-tests cultivation-game-tests ecology-game-tests drill-gl-tests cabin-cargo-game-tests ship-access-game-tests render-pipeline-tests eva-gl-tests'
 for name in $gl;do make ARCH="$arch" "bin/$name$suffix";xvfb-run -a "./bin/$name$suffix";done
done
for name in feedback weather cultivation ecology drill cabin_cargo ship_access_game resolution eva settings;do
 xvfb-run -a -s '-screen 0 1024x600x24' python3 "tests/${name}_interactive.py"
done
printf 'FOCUSED_28_PASS=1\n'
