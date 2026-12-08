#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p qa/mining65-sanitizers
g++ -std=c++17 -O1 -g0 -Wall -Wextra -Wpedantic -ffp-contract=off -fsanitize=address,undefined -fno-omit-frame-pointer tests/mining65_tests.cpp -o qa/mining65-sanitizers/cpu
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 ./qa/mining65-sanitizers/cpu
make -j1 ARCH=i686 bin/mining65-tests-i686
./bin/mining65-tests-i686
printf 'MINING65_SANITIZERS_AND_CPU32_PASS=1\n'
