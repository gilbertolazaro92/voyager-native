#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
# Shared IO extraction directly affects071; its complete fault/concurrency suite must pass.
sh tools/check-archive71.sh
# Exercise original1.6.11 mechanical oracles behind the new service bridge.
sh tools/archive-regression71.sh
printf 'HANDOFF72_ADJACENT_CPU_REGRESSION_PASS=1\n'
