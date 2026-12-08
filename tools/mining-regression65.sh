#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
sh tools/check-probes64.sh
sh tools/probes-regression64.sh
make -j1 bin/thermoxite-tests bin/thermoxite-game-tests
./bin/thermoxite-tests
MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true xvfb-run -a ./bin/thermoxite-game-tests
printf 'MINING65_ADJACENT_REGRESSION_PASS=1\n'
