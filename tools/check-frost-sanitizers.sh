#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p qa/sanitizer40
FLAGS='-std=c++17 -ffp-contract=off -fsanitize=address,undefined -fno-omit-frame-pointer'
g++ $FLAGS -O1 -g0 tests/frost_tests.cpp -o qa/sanitizer40/cpu -lz
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 ./qa/sanitizer40/cpu
(ulimit -v 1200000; g++ $FLAGS -O0 -g0 $(pkg-config --cflags sdl2) tests/frost_game_tests.cpp -o qa/sanitizer40/app $(pkg-config --libs sdl2 gl) -lz)
ASAN_OPTIONS=detect_leaks=0 UBSAN_OPTIONS=halt_on_error=1 MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy xvfb-run -a ./qa/sanitizer40/app
printf 'FROST_SANITIZERS40_PASS=1\n'
