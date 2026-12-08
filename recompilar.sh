#!/usr/bin/env bash
# Debian13: compila ambos destinos secuencialmente; nunca ejecuta los binarios.
set -Eeuo pipefail
export LC_ALL=C
BASE=$(CDPATH= cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
mode=build
targets=(i686 x86_64)
help() {
 cat <<'EOF'
Uso: bash recompilar.sh [--check | --plan | --deps] [--ambas | --i686 | --x86_64]
Sin opciones: verifica dependencias y recompila i686 Y x86_64, uno tras otro.
  --deps   Sólo muestra instalación manual para Debian13; no modifica el sistema.
  --plan   Verifica herramientas/.pc y muestra órdenes; NO invoca el compilador.
  --check  Compila/enlaza pequeñas sondas SDL/GL/zlib; NO compila el juego.
Salidas: bin/voyager-native-i686 y bin/voyager-native-x86_64.
CXX_I686 y CXX_X86_64: ruta/nombre de un compilador, sin argumentos adicionales.
OPT_LEVEL=0,1,2,3,s,g (predeterminado2); con poca RAM prueba OPT_LEVEL=1.
No instala paquetes, no usa sudo automáticamente, no limpia bin/ ni toca partidas.
Una CPU sólo32bits NO puede ejecutar el resultado64bits. Compilar no exige ejecutarlo.
EOF
}
for arg in "$@"; do
 case "$arg" in
 --help|-h) help; exit 0 ;;
 --check) mode=check ;;
 --plan) mode=plan ;;
 --deps) mode=deps ;;
 --ambas) targets=(i686 x86_64) ;;
 --i686) targets=(i686) ;;
 --x86_64) targets=(x86_64) ;;
 *) echo "Opción desconocida: $arg" >&2; help >&2; exit 64 ;;
 esac
done
host=$(dpkg --print-architecture 2>/dev/null || uname -m)
x86host=false
case "$host" in amd64|x86_64|i386|i486|i586|i686) x86host=true ;; esac
deps() {
 cat <<EOF
Dependencias Debian13 (revisa las órdenes y ejecútalas tú; no se instalan aquí).
Sistema detectado: $host. Bibliotecas de destino: i386 para i686, amd64 para x86_64.
EOF
 case "$host" in
 amd64|x86_64) echo '  sudo dpkg --add-architecture i386' ;;
 i386|i486|i586|i686) echo '  sudo dpkg --add-architecture amd64' ;;
 *) echo '  sudo dpkg --add-architecture i386'; echo '  sudo dpkg --add-architecture amd64' ;;
 esac
 echo '  sudo apt update'
 if "$x86host"; then
  echo '  sudo apt install build-essential g++-multilib pkg-config binutils'
 else
  echo '  sudo apt install build-essential g++-i686-linux-gnu g++-x86-64-linux-gnu pkg-config binutils'
 fi
 echo '  sudo apt install libsdl2-dev:i386 libsdl2-dev:amd64 libgl-dev:i386 libgl-dev:amd64 zlib1g-dev:i386 zlib1g-dev:amd64'
 cat <<'EOF'
Si usas compiladores cruzados opcionales, sus paquetes son:
  sudo apt install g++-i686-linux-gnu g++-x86-64-linux-gnu
No mezcles repositorios/releases; si apt no encuentra un paquete, comprueba que
las entradas de Debian13/main permiten las arquitecturas i386 y amd64.
No se necesita Node, navegador ni regenerar assets. Más datos: COMPILAR-DEBIAN13.md.
EOF
}
if [[ "$mode" == deps ]]; then deps; exit 0; fi
[[ -f "$BASE/src/main.cpp" ]] || { echo 'Falta src/main.cpp: pon el script en la raíz de las fuentes extraídas.' >&2; exit 2; }
opt=${OPT_LEVEL:-2}
case "$opt" in 0|1|2|3|s|g) ;; *) echo 'OPT_LEVEL no válido (usa0,1,2,3,s,g).' >&2; exit 64 ;; esac
bad=0
for tool in pkg-config od mktemp mv chmod; do
 if ! command -v "$tool" >/dev/null 2>&1; then echo "Falta herramienta: $tool" >&2; bad=1; fi
done
if (( bad )); then deps >&2; exit 2; fi
# No heredar .pc del host, SDKs o sysroots ajenos al destino.
pc() { PKG_CONFIG_PATH= PKG_CONFIG_SYSROOT_DIR= PKG_CONFIG_LIBDIR="/usr/lib/$triplet/pkgconfig:/usr/share/pkgconfig" pkg-config "$@"; }
select_target() {
 local t=$1
 if [[ "$t" == i686 ]]; then
  triplet=i386-linux-gnu; bits=32; machine='3 0'; flags=(-m32 -march=i686 -mtune=atom -msse2 -mfpmath=sse)
  compiler=${CXX_I686:-}; cross=i686-linux-gnu-g++
 else
  triplet=x86_64-linux-gnu; bits=64; machine='62 0'; flags=(-m64 -march=x86-64 -mtune=generic)
  compiler=${CXX_X86_64:-}; cross=x86_64-linux-gnu-g++
 fi
 if [[ -z "$compiler" ]]; then
  if "$x86host" && command -v g++ >/dev/null 2>&1; then compiler=g++
  else compiler=$cross; fi
 fi
}
# Primera pasada completa: si falta una biblioteca del segundo destino, no se
# compila el primero inútilmente. No crear salidas antes de esta comprobación.
for target in "${targets[@]}"; do
 select_target "$target"
 if ! command -v "$compiler" >/dev/null 2>&1; then echo "[$target] Falta compilador: $compiler" >&2; bad=1; fi
 for lib in sdl2 gl zlib; do
  if ! pc --exists "$lib"; then echo "[$target] Falta paquete de desarrollo/.pc: $lib en /usr/lib/$triplet/pkgconfig" >&2; bad=1; fi
 done
done
if (( bad )); then deps >&2; exit 2; fi
common=(-std=c++17 "-O$opt" -ffp-contract=off)
prepare() {
 select_target "$1"
 local text
 text=$(pc --cflags sdl2 gl zlib); read -r -a includes <<< "$text"
 text=$(pc --libs sdl2 gl zlib); read -r -a libs <<< "$text"
 links=("-L/usr/lib/$triplet" "-Wl,-rpath-link,/usr/lib/$triplet" "${libs[@]}")
}
show() { printf '  '; printf '%q ' "$@"; printf '\n'; }
if [[ "$mode" == plan ]]; then
 for target in "${targets[@]}"; do
  prepare "$target"; echo "[$target] destino explícito $bits bits, bibliotecas $triplet"
  show "$compiler" "${common[@]}" "${flags[@]}" "${includes[@]}" "$BASE/src/main.cpp" -o "$BASE/bin/voyager-native-$target" "${links[@]}"
 done
 echo 'Sólo plan: no se invocó el compilador ni se generaron ejecutables.'; exit 0
fi
# Verificación ELF sin ejecutarlo: clase, endianness y e_machine x86.
elf_ok() {
 local file=$1 class endian mach magic
 magic=$(od -An -tx1 -N4 "$file" | tr -d ' \n')
 read -r class endian < <(od -An -tu1 -j4 -N2 "$file")
 mach=$(od -An -tu1 -j18 -N2 "$file" | xargs)
 [[ "$magic" == 7f454c46 && "$class" == "$((bits / 32))" && "$endian" == 1 && "$mach" == "$machine" ]]
}
for tool in tr xargs; do command -v "$tool" >/dev/null || { echo "Falta $tool" >&2; exit 2; }; done
work=$(mktemp -d "${TMPDIR:-/tmp}/voyager-recompilar.XXXXXXXX")
publish=''
cleanup() { rm -rf -- "$work"; if [[ -n "$publish" ]]; then rm -rf -- "$publish"; fi; }
trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM
cat > "$work/probe.cpp" <<'EOF'
#include <SDL.h>
#include <GL/gl.h>
#include <zlib.h>
static_assert(sizeof(void*)*8 == VY_BITS, "Arquitectura de puntero incorrecta");
#if VY_BITS == 32 && !defined(__i386__)
#error Se esperaba x86 i686
#endif
#if VY_BITS == 64 && !defined(__x86_64__)
#error Se esperaba x86_64
#endif
int main(){ return SDL_Init(0) + (glGetString(GL_VERSION)==nullptr) + (zlibVersion()==nullptr); }
EOF
for target in "${targets[@]}"; do
 prepare "$target"; echo "[$target] Verificando compilador, cabeceras y enlace ($bits bits)..."
 if ! "$compiler" "${common[@]}" "${flags[@]}" "${includes[@]}" "-DVY_BITS=$bits" "$work/probe.cpp" -o "$work/probe-$target" "${links[@]}" > "$work/probe.log" 2>&1; then
  cat "$work/probe.log" >&2; echo "[$target] No se puede compilar/enlazar esta arquitectura. No se modificó ningún binario." >&2; deps >&2; exit 2
 fi
 elf_ok "$work/probe-$target" || { echo "[$target] La sonda no es un ELF x86 de $bits bits." >&2; exit 2; }
done
if [[ "$mode" == check ]]; then echo 'Sondas correctas. Juego NO compilado; binarios de sonda NO ejecutados.'; exit 0; fi
mkdir -p "$BASE/bin"
publish=$(mktemp -d "$BASE/bin/.recompilar.XXXXXXXX")
for target in "${targets[@]}"; do
 prepare "$target"; echo "[$target] Compilando juego; espera (un compilador a la vez)..."
 if ! "$compiler" "${common[@]}" "${flags[@]}" "${includes[@]}" "$BASE/src/main.cpp" -o "$publish/voyager-native-$target" "${links[@]}"; then
  echo "[$target] Falló la compilación. Se conservan los ejecutables anteriores de ambos destinos." >&2
  echo 'Si terminó por falta de RAM, revisa swap y prueba OPT_LEVEL=1 bash recompilar.sh.' >&2; exit 1
 fi
 elf_ok "$publish/voyager-native-$target" || { echo "[$target] ELF de arquitectura incorrecta; no se publican los resultados." >&2; exit 1; }
 chmod +x "$publish/voyager-native-$target"
done
# Sólo se publica tras terminar todas las compilaciones. Son renames individuales,
# no una transacción atómica entre dos archivos frente a cortes de alimentación.
for target in "${targets[@]}"; do
 mv -f -- "$publish/voyager-native-$target" "$BASE/bin/voyager-native-$target"
 echo "Generado: $BASE/bin/voyager-native-$target"
done
echo 'Listo. No se ejecutó el juego ni la batería de tests. El binario64 requiere CPU/kernel64 y sus bibliotecas.'
