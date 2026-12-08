#!/bin/sh
# Focused source050 only; do not invoke game builds or the historical chain.
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/field-tests
./bin/field-tests
printf 'FOCUSED_50_PASS=1\n'
