#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
sh tools/check-meadow63.sh
sh tools/meadow-regression63.sh
make -j1 bin/combat-game-tests
MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true xvfb-run -a ./bin/combat-game-tests
printf 'PROBES64_ADJACENT_REGRESSION_PASS=1\n'
