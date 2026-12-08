#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p qa/handoff72-sanitizers
g++ -std=c++17 -O1 -g0 -Wall -Wextra -Wpedantic -ffp-contract=off -fsanitize=address,undefined -fno-omit-frame-pointer tests/handoff72_tests.cpp -o qa/handoff72-sanitizers/cpu -lz
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 ./qa/handoff72-sanitizers/cpu
make -j1 ARCH=i686 bin/handoff72-tests-i686
./bin/handoff72-tests-i686
printf 'HANDOFF72_SANITIZERS_CPU32_PASS=1\n'
