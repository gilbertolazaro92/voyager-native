#!/bin/sh
# Focused034, not a claim of the entire historical validate.sh. See WORKSPACE.md for pruned corpora.
set -eu
cd "$(dirname "$0")/.."
export MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true
cpu='field-book-tests action-sound-tests sails-tests prairie-tests relief-tests lighting-tests feedback-tests weather-tests cultivation-tests ecology-tests ship-access-save-tests pack-cargo-tests eva-tests planet-save-tests save-tests exchange-tests settings-tests startup-tests'
gl='field-book-game-tests action-sound-game-tests sails-game-tests prairie-game-tests relief-game-tests lighting-game-tests feedback-game-tests weather-game-tests cultivation-game-tests ecology-game-tests drill-gl-tests cabin-cargo-game-tests ship-access-game-tests render-pipeline-tests eva-gl-tests'
for arch in native i686;do
 suffix='';[ "$arch" != i686 ]||suffix='-i686'
 targets="all bin/ship-surface-tests$suffix"
 for name in $cpu $gl;do targets="$targets bin/$name$suffix";done
 make -j1 ARCH="$arch" $targets
 for name in $cpu;do "./bin/$name$suffix";done
 for name in $gl;do xvfb-run -a "./bin/$name$suffix";done
done
for name in field_book action_sound sails prairie relief lighting feedback weather cultivation ecology drill cabin_cargo ship_access_game resolution eva settings;do
 xvfb-run -a -s '-screen 0 1024x600x24' python3 "tests/${name}_interactive.py"
done
printf 'FOCUSED_34_PASS=1\n'
