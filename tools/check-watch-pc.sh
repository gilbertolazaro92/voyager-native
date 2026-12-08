#!/bin/sh
# Source055: one focused CPU target, no game/SDL or historical rebuild.
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/watch-pc-tests
./bin/watch-pc-tests
printf 'FOCUSED_55_PASS=1\n'
