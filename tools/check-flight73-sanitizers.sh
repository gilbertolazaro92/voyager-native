#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p qa/flight73-sanitizers
for name in flight73 surface_flight73; do
 g++ -std=c++17 -O1 -g0 -Wall -Wextra -Wpedantic -ffp-contract=off -fsanitize=address,undefined -fno-omit-frame-pointer tests/${name}_tests.cpp -o qa/flight73-sanitizers/$name -lz
 ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 ./qa/flight73-sanitizers/$name
done
make -j1 ARCH=i686 bin/flight73-tests-i686 bin/surface-flight73-tests-i686
./bin/flight73-tests-i686
./bin/surface-flight73-tests-i686
printf 'FLIGHT73_SANITIZERS_CPU32_PASS=1\n'
