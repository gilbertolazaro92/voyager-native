#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/probe-surface-tests bin/probe-surface-game-tests
./bin/probe-surface-tests
MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true xvfb-run -a ./bin/probe-surface-game-tests
printf 'FOCUSED_64_PASS=1\n'
