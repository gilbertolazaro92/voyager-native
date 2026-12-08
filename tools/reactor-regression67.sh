#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/stellar66-tests bin/mining65-tests
./bin/stellar66-tests
./bin/mining65-tests
printf 'REACTOR67_ADJACENT_CPU_REGRESSION_PASS=1\n'
