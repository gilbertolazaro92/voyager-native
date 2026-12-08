#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/catalog-origin-tests bin/catalog-origin-game-tests
./bin/catalog-origin-tests
MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true xvfb-run -a ./bin/catalog-origin-game-tests
printf 'FOCUSED_60_PASS=1\n'
