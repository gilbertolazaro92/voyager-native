#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
sh tools/check-iolite62.sh
sh tools/check-selection61.sh
make -j1 bin/catalog-origin-tests bin/catalog-origin-game-tests bin/pc-controls-game-tests bin/patrol-game-tests bin/catalog-console-tests bin/catalog-console-game-tests
./bin/catalog-origin-tests
./bin/catalog-console-tests
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true
xvfb-run -a ./bin/catalog-origin-game-tests
xvfb-run -a ./bin/pc-controls-game-tests
xvfb-run -a ./bin/patrol-game-tests
xvfb-run -a ./bin/catalog-console-game-tests
printf 'MEADOW63_ADJACENT_REGRESSION_PASS=1\n'
