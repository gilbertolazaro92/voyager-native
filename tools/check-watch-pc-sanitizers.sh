#!/bin/sh
# Focused new CPU core only. No App/GL or game rebuild.
set -eu
cd "$(dirname "$0")/.."
mkdir -p qa/sanitizer55
g++ -std=c++17 -Wall -Wextra -Wpedantic -ffp-contract=off -O1 -g0 -fsanitize=address,undefined -fno-omit-frame-pointer tests/watch_pc_tests.cpp -o qa/sanitizer55/cpu -lz
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 ./qa/sanitizer55/cpu
printf 'SANITIZERS_55_PASS=1\n'
