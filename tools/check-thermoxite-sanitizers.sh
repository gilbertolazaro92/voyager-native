#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p qa/sanitizer38
FLAGS='-std=c++17 -ffp-contract=off -fsanitize=address,undefined -fno-omit-frame-pointer'
g++ $FLAGS -O1 -g0 tests/thermoxite_tests.cpp -o qa/sanitizer38/cpu
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 ./qa/sanitizer38/cpu
# Serial compilation, memory limit for the full application translation unit.
(ulimit -v 1200000; g++ $FLAGS -O0 -g0 $(pkg-config --cflags sdl2) tests/thermoxite_game_tests.cpp -o qa/sanitizer38/app $(pkg-config --libs sdl2 gl) -lz)
ASAN_OPTIONS=detect_leaks=0 UBSAN_OPTIONS=halt_on_error=1 MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy xvfb-run -a ./qa/sanitizer38/app
printf 'HEAT_SANITIZERS38_PASS=1\n'
