#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/meadow-surface-tests bin/meadow-surface-game-tests
./bin/meadow-surface-tests
MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true xvfb-run -a ./bin/meadow-surface-game-tests
printf 'FOCUSED_63_PASS=1\n'
