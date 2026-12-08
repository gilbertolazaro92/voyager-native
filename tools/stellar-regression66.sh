#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
# Focused affected integrations; do not invoke historical all/game-binary targets.
# The new App suite above uses O2; adjacent App harnesses use O0 to reduce turnaround.
make -j1 CXXFLAGS='-O0 -std=c++17' bin/catalog-console-tests bin/catalog-console-game-tests bin/pc-controls-game-tests bin/mining65-tests bin/mining65-game-tests bin/probe-surface-tests bin/probe-surface-game-tests
./bin/catalog-console-tests
./bin/mining65-tests
./bin/probe-surface-tests
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true
xvfb-run -a ./bin/catalog-console-game-tests
xvfb-run -a ./bin/pc-controls-game-tests
xvfb-run -a ./bin/mining65-game-tests
xvfb-run -a ./bin/probe-surface-game-tests
printf 'STELLAR66_ADJACENT_REGRESSION_PASS=1\n'
