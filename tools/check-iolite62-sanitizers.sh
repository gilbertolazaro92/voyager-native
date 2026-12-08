#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p qa/iolite62-sanitizers
g++ -std=c++17 -O1 -g0 -Wall -Wextra -Wpedantic -ffp-contract=off -fsanitize=address,undefined -fno-omit-frame-pointer tests/iolite_tests.cpp -o qa/iolite62-sanitizers/cpu
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 ./qa/iolite62-sanitizers/cpu
printf 'IOLITE62_SANITIZERS_PASS=1\n'
