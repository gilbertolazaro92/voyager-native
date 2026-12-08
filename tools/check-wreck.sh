#!/bin/sh
# Source057: one focused CPU target, no game/SDL or historical rebuild.
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/wreck-tests
./bin/wreck-tests
printf 'FOCUSED_57_PASS=1\n'
