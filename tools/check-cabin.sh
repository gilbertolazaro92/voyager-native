#!/bin/sh
# Focused access art/renderer regression; no full historical suite or hardware FPS claim.
set -eu
cd "$(dirname "$0")/.."
mkdir -p qa
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy
make all bin/ship-cabin-tests bin/ship-cabin-gl-tests bin/ship-access-tests bin/ship-access-demo bin/eva-tests bin/eva-gl-tests bin/ship-surface-tests bin/ship-surface-gl-tests bin/render-pipeline-tests
make ARCH=i686 all bin/ship-cabin-tests-i686 bin/ship-cabin-gl-tests-i686 bin/ship-access-tests-i686 bin/ship-access-demo-i686 bin/eva-tests-i686 bin/eva-gl-tests-i686 bin/ship-surface-tests-i686 bin/ship-surface-gl-tests-i686 bin/render-pipeline-tests-i686
for suffix in '' '-i686'; do
 ./bin/ship-cabin-tests$suffix
 ./bin/ship-access-tests$suffix
 ./bin/eva-tests$suffix
 ./bin/ship-surface-tests$suffix
 xvfb-run -a ./bin/ship-cabin-gl-tests$suffix
 xvfb-run -a ./bin/ship-access-demo$suffix --self-test
 xvfb-run -a ./bin/eva-gl-tests$suffix
 xvfb-run -a ./bin/ship-surface-gl-tests$suffix
 xvfb-run -a ./bin/render-pipeline-tests$suffix
done
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/ship_access_interactive.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/ship_surface_interactive.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/resolution_interactive.py
