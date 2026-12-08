#!/bin/sh
# Focused render/settings/save smoke; not the full historical suite or EM250 FPS certification.
set -eu
cd "$(dirname "$0")/.."
mkdir -p qa
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy
make all bin/render-pipeline-tests bin/settings-tests bin/save-tests bin/landscape-cache-tests
make ARCH=i686 all bin/render-pipeline-tests-i686 bin/settings-tests-i686 bin/save-tests-i686 bin/ship-surface-tests-i686
./bin/settings-tests
./bin/settings-tests-i686
./bin/save-tests
./bin/save-tests-i686
xvfb-run -a ./bin/render-pipeline-tests
xvfb-run -a ./bin/render-pipeline-tests-i686
xvfb-run -a ./bin/landscape-cache-tests
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/resolution_interactive.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/settings_visual.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/ship_surface_interactive.py
