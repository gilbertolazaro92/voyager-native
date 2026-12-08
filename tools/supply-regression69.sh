#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/reactor67-tests bin/yard68-tests
./bin/reactor67-tests
./bin/yard68-tests
printf 'SUPPLY69_ADJACENT_CPU_REGRESSION_PASS=1\n'
