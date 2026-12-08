#!/usr/bin/env bash
# Nombre histórico: ahora produce AMBOS destinos salvo selección explícita.
set -euo pipefail
BASE=$(CDPATH= cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
exec bash "$BASE/recompilar.sh" "$@"
