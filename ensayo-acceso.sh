#!/bin/sh
set -eu
BASE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
case "$(uname -m)" in
 x86_64|amd64) APP="$BASE/bin/ship-access-demo" ;;
 i386|i486|i586|i686) APP="$BASE/bin/ship-access-demo-i686" ;;
 *) echo 'Compila el ensayo para tu sistema.' >&2; exit 1 ;;
esac
exec "$APP" "$@"
