#!/bin/sh
set -eu
BASE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
case "$(uname -m)" in
  x86_64|amd64)
    APP="$BASE/bin/voyager-native-x86_64"
    if [ ! -x "$APP" ]; then APP="$BASE/bin/voyager-native"; fi
    ;;
  i386|i486|i586|i686) APP="$BASE/bin/voyager-native-i686" ;;
  *) echo 'Este prototipo incluye ejecutables x86/x86-64. Compila para tu sistema.' >&2; exit 1 ;;
esac
exec "$APP" "$@"
