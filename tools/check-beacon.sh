#!/bin/sh
# Source052: one focused CPU target, no game/SDL or historical rebuild.
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/beacon-tests
./bin/beacon-tests
printf 'FOCUSED_52_PASS=1\n'
