#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p qa/stellar66-sanitizers
g++ -std=c++17 -O1 -g0 -Wall -Wextra -Wpedantic -ffp-contract=off -fsanitize=address,undefined -fno-omit-frame-pointer tests/stellar66_tests.cpp -o qa/stellar66-sanitizers/cpu -lz
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 ./qa/stellar66-sanitizers/cpu
make -j1 ARCH=i686 bin/stellar66-tests-i686
./bin/stellar66-tests-i686
printf 'STELLAR66_SANITIZERS_CPU32_PASS=1\n'
