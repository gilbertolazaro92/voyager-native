#!/bin/sh
# Focused new CPU core only. No App/GL or game rebuild.
set -eu
cd "$(dirname "$0")/.."
mkdir -p qa/sanitizer57
g++ -std=c++17 -Wall -Wextra -Wpedantic -ffp-contract=off -O1 -g0 -fsanitize=address,undefined -fno-omit-frame-pointer tests/wreck_tests.cpp -o qa/sanitizer57/cpu -lz
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 ./qa/sanitizer57/cpu
printf 'SANITIZERS_57_PASS=1\n'
