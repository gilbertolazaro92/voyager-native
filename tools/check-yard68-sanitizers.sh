#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p qa/yard68-sanitizers
g++ -std=c++17 -O1 -g0 -Wall -Wextra -Wpedantic -ffp-contract=off -fsanitize=address,undefined -fno-omit-frame-pointer tests/yard68_tests.cpp -o qa/yard68-sanitizers/cpu -lz
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 ./qa/yard68-sanitizers/cpu
make -j1 ARCH=i686 bin/yard68-tests-i686
./bin/yard68-tests-i686
printf 'YARD68_SANITIZERS_CPU32_PASS=1\n'
