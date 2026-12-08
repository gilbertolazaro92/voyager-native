#!/bin/sh
# Periodic control, separate executable paths. Does NOT replace retained048 or activate new App systems.
set -eu
cd "$(dirname "$0")/.."
mkdir -p qa/control58
cxx="${CXX:-g++}"
$cxx -O2 -std=c++17 -Wall -Wextra -Wpedantic -ffp-contract=off $(pkg-config --cflags sdl2) src/main.cpp -o qa/control58/game64 $(pkg-config --libs sdl2 gl) -lz 2>qa/game-build58.log
./qa/control58/game64 --catalog-seed 4 >qa/control58/query.json
$cxx -O2 -std=c++17 -Wall -Wextra -Wpedantic -ffp-contract=off $(pkg-config --cflags sdl2) tests/catalog_game_tests.cpp -o qa/control58/app-boundary64 $(pkg-config --libs sdl2 gl) -lz 2>qa/app-build58.log
MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true xvfb-run -a ./qa/control58/app-boundary64
printf 'FULL_GAME64_CONTROL58_PASS=1\n'
