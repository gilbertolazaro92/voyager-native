#!/usr/bin/env bash
# setup-local-env.sh — bootstrap local de Voyager Native (ronda-265).
#
# Qué hace (idempotente):
#   1) Comprueba herramientas del sistema (git, python3, g++, make, curl) e informa versiones.
#   2) zlib: acepta la del sistema si compila+enlaza el fixture; si no, construye en
#      .local/zlib la zlib 1.3.1 fijada por COMMIT (51b7f2ab…), sin sudo y sin tocar
#      el entorno global. En re-ejecuciones la reutiliza tal cual (no recompila).
#   3) Informa de lo que es CI-only (SDL2/GL, suites Xvfb/Mesa): aquí NUNCA se instala
#      ni se ejecuta SDL; eso pertenece a GitHub Actions.
#
# Qué NO hace: sudo, cambios en el entorno global, pip/system installers,
# descargas fuera de github.com, tocar el oráculo (referencia 1.8.2) ni los assets.
# Exit: 0 correcto (avisos permitidos), 2 fallo duro.
set -uo pipefail
cd "$(dirname "$0")/.."
ROOT="$(pwd)"
ZLIB_SHA="51b7f2abdade71cd9bb0e7a373ef2610ec6f9daf"   # madler/zlib commit de tag v1.3.1
PASS=0; WARN=0; FAIL=0
ok()   { printf 'ok   %s\n' "$*"; }
warn() { printf 'avis %s\n' "$*"; WARN=$((WARN+1)); }
bad()  { printf 'FALLO %s\n' "$*"; FAIL=$((FAIL+1)); }

echo "== herramientas =="
for tool in git python3 g++ make curl; do
  if command -v "$tool" >/dev/null 2>&1; then ok "$tool: $("$tool" --version 2>&1 | head -1)"; else bad "$tool no encontrado (desinstálalo vía tu distro; no se instala nada con sudo)"; fi
done

FIXTURE='#include <zlib.h>
#include <string.h>
int main(void){ return strcmp(zlibVersion(), "1.3.1") == 0 ? 0 : 1; }'

echo "== zlib =="
mkdir -p .local
echo "$FIXTURE" > .local/.zlib-fixture.c
zlib_status="ausente"
# (a) ¿sirve la del sistema?
if echo '#include <zlib.h>' | cc -E - >/dev/null 2>&1 && cc .local/.zlib-fixture.c -o .local/.zlib-fixture -lz >/dev/null 2>&1 && .local/.zlib-fixture; then
  ok "zlib del sistema 1.3.1 enlazable (-lz); no hace falta build local"
  zlib_status="sistema"
  LIBS_NOTE="-lz (sistema)"
fi
# (b) ¿hay build local previo válido?
if [ "$zlib_status" = "ausente" ] && [ -f .local/zlib/lib/libz.a ] && [ -f .local/zlib/include/zlib.h ]; then
  if cc .local/.zlib-fixture.c -o .local/.zlib-fixture -I.local/zlib/include .local/zlib/lib/libz.a >/dev/null 2>&1 && .local/.zlib-fixture; then
    ok "zlib local 1.3.1 fijada presente (.local/zlib) — reutilizada (no se recompila)"
    zlib_status="local"
  else
    warn ".local/zlib existe pero no supera el fixture; se reconstruirá"
    rm -rf .local/zlib .local/zlib-src
  fi
fi
# (c) construir desde cero, fijada por commit
if [ "$zlib_status" = "ausente" ]; then
  echo "construyendo zlib 1.3.1 (commit $ZLIB_SHA) en .local/zlib-src …"
  if [ -d .local/zlib-src/.git ]; then
    if [ "$(git -C .local/zlib-src rev-parse HEAD)" != "$ZLIB_SHA" ]; then
      warn ".local/zlib-src estaba en otro commit; se descarta y se re-clona"
      rm -rf .local/zlib-src
    fi
  fi
  if [ ! -d .local/zlib-src ]; then
    if ! git clone --depth 1 --branch v1.3.1 https://github.com/madler/zlib "$ROOT/.local/zlib-src" >/dev/null 2>&1; then
      bad "no se pudo clonar madler/zlib (github.com); instálalo a mano o usa TRAVEL238_ZLIB_*"
    fi
  fi
  if [ -d .local/zlib-src ]; then
    head_sha="$(git -C .local/zlib-src rev-parse HEAD)"
    if [ "$head_sha" != "$ZLIB_SHA" ]; then
      bad "commit inesperado en .local/zlib-src: $head_sha (esperado $ZLIB_SHA); se aborta sin instalar"
    else
      rm -rf .local/zlib
      if (cd .local/zlib-src && ./configure --static --prefix="$ROOT/.local/zlib" >/dev/null 2>&1 \
          && make -j"$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 2)" >/dev/null 2>&1 \
          && make install >/dev/null 2>&1); then
        if cc .local/.zlib-fixture.c -o .local/.zlib-fixture -I.local/zlib/include .local/zlib/lib/libz.a >/dev/null 2>&1 && .local/.zlib-fixture; then
          ok "zlib local construida y verificada (.local/zlib/lib/libz.a)"
          zlib_status="local"
          LIBS_NOTE=".local/zlib/libz.a"
        else
          bad "la zlib local construida no supera el fixture"
        fi
      else
        bad "falló la construcción de zlib en .local/zlib-src"
      fi
    fi
  fi
fi

echo "== SDL/GL: sólo CI =="
if command -v pkg-config >/dev/null 2>&1 && pkg-config --exists sdl2 gl 2>/dev/null; then
  warn "SDL2/GL presentes en este host, pero las suites SDL/GL sólo se consideran verificadas en CI (Xvfb + Mesa); no se ejecutan aquí"
else
  ok "SDL2/GL no disponibles localmente (esperado): su verificación vive en GitHub Actions (xvfb + Mesa)"
fi

echo "== resumen =="
echo "  zlib: $zlib_status"
echo "  fija: madler/zlib v1.3.1 commit $ZLIB_SHA (rama git, hash criptográfico del commit)"
echo "  check-all.py detecta .local/zlib automáticamente (TRAVEL238_ZLIB_LIB/INCLUDE opcionales)"
echo "  oráculo (reference/, 1.8.2): NO se toca; assets y rounds históricas intactas"
echo "  siguiente paso: python3 tools/check-all.py   # batería completa local"
if [ "$FAIL" -gt 0 ]; then echo "setup: $FAIL fallo(s), $WARN aviso(s)"; exit 2; fi
echo "setup: 0 fallos, $WARN aviso(s)"
exit 0
