#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/iolite-tests bin/iolite-game-tests
./bin/iolite-tests
MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true xvfb-run -a ./bin/iolite-game-tests
printf 'FOCUSED_62_PASS=1\n'
