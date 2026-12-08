#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/catalog-console-tests bin/catalog-console-game-tests
./bin/catalog-console-tests
MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true xvfb-run -a ./bin/catalog-console-game-tests
printf 'FOCUSED_59_PASS=1\n'
