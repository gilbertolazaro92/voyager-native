#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
sh tools/check-session70.sh
sh tools/check-supply69.sh
printf 'ARCHIVE71_ADJACENT_CPU_REGRESSION_PASS=1\n'
