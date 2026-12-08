#!/bin/sh
# Source051: one focused CPU target, no game/SDL or historical rebuild.
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/vestige-tests
./bin/vestige-tests
printf 'FOCUSED_51_PASS=1\n'
