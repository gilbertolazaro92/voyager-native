#!/bin/sh
# Approved fast-source round: one focused CPU target, no game build/SDL/historical chain.
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/galaxy-tests
./bin/galaxy-tests
printf 'FOCUSED_49_PASS=1\n'
