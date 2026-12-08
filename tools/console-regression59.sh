#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/catalog-game-tests bin/pc-controls-game-tests
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true
xvfb-run -a ./bin/catalog-game-tests
xvfb-run -a ./bin/pc-controls-game-tests
printf 'CONSOLE59_ADJACENT_REGRESSION_PASS=1\n'
