#!/bin/sh
# Source054: one focused CPU target, no game/SDL or historical rebuild.
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/watch-tests
./bin/watch-tests
printf 'FOCUSED_54_PASS=1\n'
