#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
make -j1 bin/supply69-tests bin/yard68-tests bin/reactor67-tests
./bin/supply69-tests
./bin/yard68-tests
./bin/reactor67-tests
printf 'SESSION70_ADJACENT_CPU_REGRESSION_PASS=1\n'
