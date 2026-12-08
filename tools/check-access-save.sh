#!/bin/sh
# Focused native ground-access continuation and relevant persistence/render regression.
set -eu
cd "$(dirname "$0")/.."
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy
cpu='ship-access-save-tests ship-access-tests save-tests planet-save-tests exchange-tests inventory-tests cargo-tests ship-surface-tests'
gl='ship-access-game-tests ship-surface-gl-tests cargo-gl-tests render-pipeline-tests ship-cabin-gl-tests'
for arch in native i686; do
 suffix=''; [ "$arch" != i686 ] || suffix='-i686'
 targets="all bin/ship-access-demo$suffix"
 for name in $cpu $gl; do targets="$targets bin/$name$suffix"; done
 make ARCH="$arch" $targets
 for name in $cpu; do "./bin/$name$suffix"; done
 for name in $gl; do xvfb-run -a "./bin/$name$suffix"; done
done
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/ship_access_game_interactive.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/ship_surface_interactive.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/cargo_interactive.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/eva_interactive.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/resolution_interactive.py
