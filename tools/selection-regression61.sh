#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/catalog-origin-tests bin/catalog-origin-game-tests bin/pc-controls-game-tests bin/patrol-game-tests
./bin/catalog-origin-tests
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true
xvfb-run -a ./bin/catalog-origin-game-tests
xvfb-run -a ./bin/pc-controls-game-tests
xvfb-run -a ./bin/patrol-game-tests
printf 'SELECTION61_ADJACENT_REGRESSION_PASS=1\n'
