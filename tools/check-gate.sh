#!/bin/sh
# Source056: one focused CPU target, no game/SDL or historical rebuild.
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/gate-tests
./bin/gate-tests
printf 'FOCUSED_56_PASS=1\n'
