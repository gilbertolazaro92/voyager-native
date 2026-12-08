#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/reactor67-tests bin/stellar66-tests
./bin/reactor67-tests
./bin/stellar66-tests
printf 'YARD68_ADJACENT_CPU_REGRESSION_PASS=1\n'
