#!/bin/sh
# Source058: one focused CPU target, no game/SDL or historical rebuild.
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/fort-tests
./bin/fort-tests
printf 'FOCUSED_58_PASS=1\n'
