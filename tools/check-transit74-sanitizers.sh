#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p qa/transit74-sanitizers
g++ -std=c++17 -O1 -g0 -Wall -Wextra -Wpedantic -ffp-contract=off -m32 -march=i686 -msse2 -mfpmath=sse -fsanitize=address,undefined -fno-omit-frame-pointer tests/transit74_tests.cpp -o qa/transit74-sanitizers/transit74 -lz
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 ./qa/transit74-sanitizers/transit74
printf 'TRANSIT74_SANITIZERS_I686_PASS=1\n'
