#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p qa/supply69-sanitizers
g++ -std=c++17 -O1 -g0 -Wall -Wextra -Wpedantic -ffp-contract=off -fsanitize=address,undefined -fno-omit-frame-pointer tests/supply69_tests.cpp -o qa/supply69-sanitizers/cpu -lz
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 ./qa/supply69-sanitizers/cpu
make -j1 ARCH=i686 bin/supply69-tests-i686
./bin/supply69-tests-i686
printf 'SUPPLY69_SANITIZERS_CPU32_PASS=1\n'
