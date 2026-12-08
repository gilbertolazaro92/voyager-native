#!/bin/sh
# Focused seated cargo, access persistence and UI/render regression. No hardware FPS claim.
set -eu
cd "$(dirname "$0")/.."
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy
cpu='pack-cargo-tests cargo-tests inventory-tests ship-access-save-tests save-tests exchange-tests'
gl='cabin-cargo-game-tests cargo-gl-tests ship-access-game-tests render-pipeline-tests'
for arch in native i686; do
 suffix=''; [ "$arch" != i686 ] || suffix='-i686'
 targets="all bin/ship-access-demo$suffix bin/ship-surface-tests$suffix"
 for name in $cpu $gl; do targets="$targets bin/$name$suffix"; done
 make ARCH="$arch" $targets
 for name in $cpu; do "./bin/$name$suffix"; done
 for name in $gl; do xvfb-run -a "./bin/$name$suffix"; done
done
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/cabin_cargo_interactive.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/cargo_interactive.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/ship_access_game_interactive.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/resolution_interactive.py
