#!/bin/sh
# Development-only headless QA. Not needed to play or compile on Void.
set -eu
cd "$(dirname "$0")/.."
mkdir -p qa
make all test bin/ship-access-demo bin/cargo-gl-tests bin/ship-surface-gl-tests
make ARCH=i686 all test bin/ship-access-demo-i686 bin/landscape-cache-tests-i686 bin/eva-gl-tests-i686 bin/drill-gl-tests-i686 bin/inventory-gl-tests-i686 bin/cargo-gl-tests-i686 bin/ship-surface-gl-tests-i686
export XDG_CONFIG_HOME="$PWD/qa/config"
export XDG_DATA_HOME="$PWD/qa/data"
export MESA_GL_VERSION_OVERRIDE=1.4
export SDL_AUDIODRIVER=dummy
: > qa/graphics.log
for q in 1 2 3 4 5 6; do
  echo "QUALITY=$q" >> qa/graphics.log
  xvfb-run -a -s '-screen 0 1024x600x24' ./bin/voyager-native-i686 --quality "$q" --frames 30 --capture "qa/quality-$q.bmp" >> qa/graphics.log 2>&1
done
xvfb-run -a -s '-screen 0 1024x600x24' ./bin/voyager-native-i686 --night --quality 3 --frames 30 --capture qa/night.bmp >> qa/graphics.log 2>&1
xvfb-run -a -s '-screen 0 1024x600x24' ./bin/voyager-native-i686 --show-settings --frames 2 --capture qa/settings.bmp >> qa/graphics.log 2>&1
xvfb-run -a -s '-screen 0 1024x600x24' ./bin/voyager-native-i686 --show-help --frames 2 --capture qa/help.bmp >> qa/graphics.log 2>&1
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/interactive.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/compare_environment.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/startup_interactive.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/compare_startup.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/slots_interactive.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/compare_slots.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/settings_interactive.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/settings_visual.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/zoom_interactive.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/exchange_interactive.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/exchange_visual.py
python3 - <<'PY'
from PIL import Image
from pathlib import Path
for p in Path('qa').glob('*.bmp'):
    Image.open(p).save(p.with_suffix('.png'))
PY
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/web_save_interactive.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/generation_interactive.py
python3 tests/generation_visual.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/landscape_interactive.py
xvfb-run -a -s '-screen 0 1024x600x24' ./bin/landscape-cache-tests-i686
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/resolution_interactive.py
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/atmosphere_interactive.py

xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/planet_interactive.py

xvfb-run -a -s '-screen 0 1024x600x24' ./bin/eva-gl-tests-i686
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/eva_interactive.py

xvfb-run -a -s '-screen 0 1024x600x24' ./bin/drill-gl-tests-i686
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/drill_interactive.py

xvfb-run -a -s '-screen 0 1024x600x24' ./bin/inventory-gl-tests-i686
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/inventory_interactive.py

xvfb-run -a -s '-screen 0 1024x600x24' ./bin/cargo-gl-tests
xvfb-run -a -s '-screen 0 1024x600x24' ./bin/cargo-gl-tests-i686
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/cargo_interactive.py

xvfb-run -a -s '-screen 0 1024x768x24' ./bin/ship-surface-gl-tests
xvfb-run -a -s '-screen 0 1024x768x24' ./bin/ship-surface-gl-tests-i686
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/ship_surface_interactive.py

printf '\nNative headless QA complete. No real GMA 950 performance claim.\n'

xvfb-run -a ./bin/ship-access-demo --self-test
xvfb-run -a ./bin/ship-access-demo-i686 --self-test
xvfb-run -a python3 tests/ship_access_interactive.py

make ARCH=i686 bin/render-pipeline-tests-i686
make bin/render-pipeline-tests
xvfb-run -a ./bin/render-pipeline-tests
xvfb-run -a ./bin/render-pipeline-tests-i686

# New isolated cabin art corpus/GL pipeline (development only).
make bin/ship-cabin-tests bin/ship-cabin-gl-tests
make ARCH=i686 bin/ship-cabin-tests-i686 bin/ship-cabin-gl-tests-i686
./bin/ship-cabin-tests
./bin/ship-cabin-tests-i686
xvfb-run -a ./bin/ship-cabin-gl-tests
xvfb-run -a ./bin/ship-cabin-gl-tests-i686

# Ground-access persistence and normal controls (v8).
make bin/ship-access-save-tests bin/ship-access-game-tests
make ARCH=i686 bin/ship-access-save-tests-i686 bin/ship-access-game-tests-i686
./bin/ship-access-save-tests
./bin/ship-access-save-tests-i686
xvfb-run -a ./bin/ship-access-game-tests
xvfb-run -a ./bin/ship-access-game-tests-i686
xvfb-run -a python3 tests/ship_access_game_interactive.py

# Stable seated cargo, cross-page transactional UI and original pack-operations replay.
make bin/pack-cargo-tests bin/cabin-cargo-game-tests
make ARCH=i686 bin/pack-cargo-tests-i686 bin/cabin-cargo-game-tests-i686
./bin/pack-cargo-tests
./bin/pack-cargo-tests-i686
xvfb-run -a ./bin/cabin-cargo-game-tests
xvfb-run -a ./bin/cabin-cargo-game-tests-i686
xvfb-run -a python3 tests/cabin_cargo_interactive.py

# Generated flora harvesting/support collapse and v9 cut/RNG persistence.
make bin/ecology-tests bin/ecology-game-tests
make ARCH=i686 bin/ecology-tests-i686 bin/ecology-game-tests-i686
./bin/ecology-tests
./bin/ecology-tests-i686
xvfb-run -a ./bin/ecology-game-tests
xvfb-run -a ./bin/ecology-game-tests-i686
xvfb-run -a python3 tests/ecology_interactive.py

# Seed planting, original growth timing, stage image invalidation and v10 exact continuation.
make bin/cultivation-tests bin/cultivation-game-tests
make ARCH=i686 bin/cultivation-tests-i686 bin/cultivation-game-tests-i686
./bin/cultivation-tests
./bin/cultivation-tests-i686
xvfb-run -a ./bin/cultivation-game-tests
xvfb-run -a ./bin/cultivation-game-tests-i686
xvfb-run -a python3 tests/cultivation_interactive.py

# Original dynamic weather/exposure, bounded pool, UI/GL and nonpersistent climate reset.
make bin/weather-tests bin/weather-game-tests
make ARCH=i686 bin/weather-tests-i686 bin/weather-game-tests-i686
./bin/weather-tests
./bin/weather-tests-i686
xvfb-run -a ./bin/weather-game-tests
xvfb-run -a ./bin/weather-game-tests-i686
xvfb-run -a python3 tests/weather_interactive.py

# Original boot marks / actor FX, original PCM and independent field acoustic clocks; v11 continuation.
make bin/feedback-tests bin/feedback-game-tests
make ARCH=i686 bin/feedback-tests-i686 bin/feedback-game-tests-i686
./bin/feedback-tests
./bin/feedback-tests-i686
xvfb-run -a ./bin/feedback-game-tests
xvfb-run -a ./bin/feedback-game-tests-i686
xvfb-run -a python3 tests/feedback_interactive.py

# Terrain-occluded helmet / ship work lights, original aperture/masks/servo and fixed GL1.4 screen transport.
make bin/lighting-tests bin/lighting-game-tests
make ARCH=i686 bin/lighting-tests-i686 bin/lighting-game-tests-i686
./bin/lighting-tests
./bin/lighting-tests-i686
xvfb-run -a ./bin/lighting-game-tests
xvfb-run -a ./bin/lighting-game-tests-i686
xvfb-run -a python3 tests/lighting_interactive.py

# Original natural cave relief; source-map stamp v12 and historical opt-out.
make bin/relief-tests bin/relief-game-tests
make ARCH=i686 bin/relief-tests-i686 bin/relief-game-tests-i686
./bin/relief-tests
./bin/relief-tests-i686
xvfb-run -a ./bin/relief-game-tests
xvfb-run -a ./bin/relief-game-tests-i686
xvfb-run -a python3 tests/relief_interactive.py
