#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
sh tools/check-selection61.sh
sh tools/selection-regression61.sh
make -j1 bin/thermoxite-tests bin/thermoxite-game-tests bin/save-tests bin/exchange-tests
./bin/thermoxite-tests
if [ -f reference/save-policy-golden.txt ] && [ -f reference/import-policy-golden.txt ] && [ -f reference/web-save-valid.json ] && [ -f assets/world.bin ]; then
  ./bin/save-tests
  ./bin/exchange-tests
else
  printf 'LEGACY_SAVE_EXCHANGE_NOT_RUN_PRUNED_FIXTURES=1 (native27 slots/bank/import/export covered by focused62 App)\n'
fi
MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true xvfb-run -a ./bin/thermoxite-game-tests
printf 'IOLITE62_ADJACENT_REGRESSION_PASS=1\n'
