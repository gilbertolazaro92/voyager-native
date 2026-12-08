#!/usr/bin/env bash
#108 Explicit opt-in, local only. Never opens the user's profile or personal saves.
set -uo pipefail
BASE=$(CDPATH= cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
usage() {
 cat <<'EOF'
Uso: bash probar-hardware.sh CARPETA_NUEVA [SEGUNDOS_POR_ESCENA]
  Segundos: entero2..60; predeterminado4. Requiere escritorio SDL/OpenGL real.
  Ejecuta SÓLO bin/voyager-native-i686 de este paquete, sin sudo ni descargas.
  Crea perfiles aislados, JSON y logs locales; no toca tus partidas/preferencias.
  Superficie: actualización real con demo, calidad1 y comparación calidad3.
  Journey/gestor: pruebas de render sin avanzar la partida ni guardar.
  No mide toda la campaña, no comprueba sonido físico ni certifica estabilidad.
  Para jugar normalmente: ./jugar.sh. Nada se sube automáticamente.
EOF
}
if [[ ${1:-} == --help || ${1:-} == -h ]]; then usage; exit 0; fi
if (( $# < 1 || $# > 2 )); then usage >&2; exit 64; fi
seconds=${2:-4}
case "$seconds" in ''|*[!0-9]*) echo 'Segundos debe ser un entero2..60.' >&2; exit 64;; esac
# Bound length before arithmetic; reject leading-zero/octal surprises.
if (( ${#seconds} > 2 )) || [[ "$seconds" == 0* ]] || (( 10#$seconds < 2 || 10#$seconds > 60 )); then echo 'Segundos debe ser un entero2..60.' >&2; exit 64; fi
binary="$BASE/bin/voyager-native-i686"
[[ -x "$binary" ]] || { echo 'Falta el ejecutable i686. Recompila con: bash recompilar.sh --i686' >&2; exit 2; }
[[ -d "$BASE/assets" ]] || { echo 'Faltan assets del mismo paquete.' >&2; exit 2; }
help=$("$binary" --help) || { echo 'No se pudo ejecutar i686. Revisa las bibliotecas32bits del README.' >&2; exit 2; }
[[ "$help" == *'--hardware-report'* && "$help" == *'--probe-seconds'* ]] || { echo 'Binario antiguo: no corresponde a estas fuentes. Recompila i686 primero.' >&2; exit 2; }
# mkdir without -p must fail for ANY existing target, including links.
mkdir -- "$1" || { echo 'Elige una carpeta NUEVA, con padre existente; no se ha sobrescrito nada.' >&2; exit 2; }
DEST=$(CDPATH= cd -- "$1" && pwd -P)
mkdir -- "$DEST/profile" "$DEST/profile/home" "$DEST/profile/data" "$DEST/profile/config" "$DEST/profile/cache" "$DEST/profile/runtime" || exit 2
chmod 700 "$DEST/profile/runtime"
export HOME="$DEST/profile/home" XDG_DATA_HOME="$DEST/profile/data" XDG_CONFIG_HOME="$DEST/profile/config" XDG_CACHE_HOME="$DEST/profile/cache" XDG_RUNTIME_DIR="$DEST/profile/runtime"
# Do NOT force software GL, a GL version, or dummy audio on the user's hardware.
printf '%s\n' "$help" > "$DEST/ayuda-binario.txt"
printf 'Voyager108: prueba local aislada. Duracion por escena: %ss\nNo se suben informes. Journey render-only. No son FPS de campaña completa.\n' "$seconds" > "$DEST/RESULTADOS.txt"
trap 'printf "\nINTERRUMPIDO; se conservan los resultados parciales.\n" >> "$DEST/RESULTADOS.txt"; exit 130' INT
trap 'printf "\nTERMINADO; se conservan los resultados parciales.\n" >> "$DEST/RESULTADOS.txt"; exit 143' TERM
failures=0
run_case() {
 local name=$1; shift
 printf 'Probando %s...\n' "$name"
 "$binary" "$@" --hardware-report "$DEST/$name.json" --probe-seconds "$seconds" > "$DEST/$name.log" 2> "$DEST/$name-stderr.log"
 local code=$?
 if (( code != 0 )) || [[ ! -s "$DEST/$name.json" ]]; then
  printf 'FALLO %s codigo=%s (ver log/stderr)\n' "$name" "$code" >> "$DEST/RESULTADOS.txt"; failures=$((failures+1))
 else
  printf 'OK %s (JSON disponible; revisar rendimiento, no certificacion)\n' "$name" >> "$DEST/RESULTADOS.txt"
 fi
}
run_case portada --assets "$BASE/assets" --start-page title
for type in normal garden desert barren scorched frozen regolith; do
 run_case "superficie-$type-baja" --assets "$BASE/assets" --game --demo --planet-seed 27 --planet-type "$type" --quality 1
 done
run_case superficie-normal-media --assets "$BASE/assets" --game --demo --planet-seed 27 --planet-type normal --quality 3
run_case gestor --journey-menu --journey-slots "$DEST/slots" --journey-browse "$BASE/demo"
for demo in journey regreso estacion; do
 if [[ -f "$BASE/demo/$demo.vyjourney" ]]; then
  mkdir -- "$DEST/demo-$demo" || exit 2
  cp -- "$BASE/demo/$demo.vyjourney" "$DEST/demo-$demo/journey.vyjourney" || exit 2
  run_case "expedicion-$demo" --journey-resume "$DEST/demo-$demo"
 else
  printf 'NO_EJECUTADO expedicion-%s: demo ausente\n' "$demo" >> "$DEST/RESULTADOS.txt"
 fi
 done
printf 'Fallos: %s. Informe local: %s/RESULTADOS.txt\n' "$failures" "$DEST" | tee -a "$DEST/RESULTADOS.txt"
printf 'Para compartir resultados, envia RESULTADOS.txt, los JSON y los logs; no hace falta profile/.\n'
(( failures == 0 ))
