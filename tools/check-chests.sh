#!/bin/sh
# Source053: one focused CPU target, no game/SDL or historical rebuild.
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/chest-tests
./bin/chest-tests
printf 'FOCUSED_53_PASS=1\n'
