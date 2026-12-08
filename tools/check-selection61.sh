#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/catalog-selection-tests bin/catalog-selection-game-tests
./bin/catalog-selection-tests
MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true xvfb-run -a ./bin/catalog-selection-game-tests
printf 'FOCUSED_61_PASS=1\n'
