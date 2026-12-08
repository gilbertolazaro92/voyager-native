#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/archive71-tests
./bin/archive71-tests
printf 'FOCUSED_71_PASS=1\n'
