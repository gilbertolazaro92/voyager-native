#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/catalog-console-tests bin/catalog-console-game-tests bin/pc-controls-game-tests bin/ship-access-save-tests
./bin/catalog-console-tests
./bin/ship-access-save-tests
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true
xvfb-run -a ./bin/catalog-console-game-tests
xvfb-run -a ./bin/pc-controls-game-tests
printf 'ORIGIN60_ADJACENT_REGRESSION_PASS=1\n'
