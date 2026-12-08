# Recompilar en Debian13: i686 y x86_64

Mantenimiento posterior al cierre090: no es una ronda091 ni un nuevo jugable.
Los ZIP históricos no se han modificado. Estas herramientas se aplican a las
fuentes que extraigas; los binarios resultantes contienen esa versión de fuentes.
El último jugable previamente publicado sigue siendo086 (sin087–090).

## Uso

Coloca `recompilar.sh` y `recompilar-i686.sh` en la raíz de las fuentes,
al lado de `src/`, `assets/`, `Makefile` y `bin/`. Desde esa carpeta:

```sh
bash recompilar.sh --deps   # muestra lo que puedes necesitar instalar
bash recompilar.sh --plan   # revisa herramientas/.pc, muestra las órdenes; no compila
bash recompilar.sh --check  # sólo sondas mínimas de cabeceras/enlace, no el juego
bash recompilar.sh          # genera AMBOS ejecutables, secuencialmente
```

El nombre histórico `bash recompilar-i686.sh` también genera ambos por defecto.
Para pedir sólo uno: `bash recompilar.sh --i686` o `--x86_64`.
No requiere permisos de ejecución si se invoca con `bash`.

Salidas:

- `bin/voyager-native-i686`: ELF32, instrucciones i686/SSE2, ajuste Atom.
- `bin/voyager-native-x86_64`: ELF64, base x86-64 genérica, sin `-march=native`.

Se comprueban todas las dependencias y se enlaza una sonda por destino ANTES de
compilar el juego. Las sondas no se ejecutan. Si una compilación falla, los dos
binarios anteriores permanecen intactos. Sólo después de compilar y verificar
ambos se publican con dos renombrados individuales: no es una transacción
atómica entre archivos frente a cortes eléctricos.

## Bibliotecas y compiladores

En host Debian amd64:

```sh
sudo dpkg --add-architecture i386
sudo apt update
sudo apt install build-essential g++-multilib pkg-config binutils
sudo apt install libsdl2-dev:i386 libsdl2-dev:amd64 libgl-dev:i386 libgl-dev:amd64 zlib1g-dev:i386 zlib1g-dev:amd64
```

En un entorno Debian i386 existente, cambia la primera orden por:

```sh
sudo dpkg --add-architecture amd64
```

El resto de las órdenes es el mismo. El script prefiere `g++` nativo con multilib
(`-m32`/`-m64`) en ambos hosts x86; no instala el compilador amd64 para ejecutarlo
en una CPU32. Debian13 mantiene i386 como arquitectura parcial, no como una
instalación oficial32bits completa: esto no es una guía para instalar Debian13
nuevo en un equipo sólo32bits.

Si quieres usar compiladores cruzados explícitos:

```sh
sudo apt install g++-i686-linux-gnu g++-x86-64-linux-gnu
CXX_I686=i686-linux-gnu-g++ CXX_X86_64=x86_64-linux-gnu-g++ bash recompilar.sh --check
CXX_I686=i686-linux-gnu-g++ CXX_X86_64=x86_64-linux-gnu-g++ bash recompilar.sh
```

Las variables aceptan un nombre o ruta de ejecutable, no una cadena de opciones.
Se aíslan los `.pc` por arquitectura y se ignoran `PKG_CONFIG_PATH` y sysroots
heredados. SDL2/OpenGL/zlib se resuelven desde las bibliotecas Debian de destino,
no desde las del host. Una sonda comprueba punteros y cabeceras y el script revisa
clase ELF, little-endian y máquina x86 para no publicar un archivo de otra ABI.

El script muestra instrucciones si falta algo y conserva el error real del
compilador si el enlace falla. No instala nada ni descarga paquetes por su cuenta.
`apt` calcula dependencias transitivas y tamaño de descarga; no se inventa una
cifra fija. Revisa sus propuestas antes de confirmar. Si no encuentra paquetes,
comprueba repositorios Debian13/main y filtros de arquitectura de tus entradas;
no mezcles releases para forzar la instalación.

## Memoria y ejecución

Se usa una compilación a la vez, sin batería de tests ni regeneración de assets.
En2GB de RAM puede ser necesario swap. Si el compilador termina por falta de
memoria, prueba `OPT_LEVEL=1 bash recompilar.sh`; puede tardar y no hay garantía
de rendimiento/memoria sin medir en tu equipo.

Para ejecutar directamente desde la raíz:

```sh
./bin/voyager-native-i686 --assets "$PWD/assets"
# Sólo en CPU/kernel64 con sus bibliotecas instaladas:
./bin/voyager-native-x86_64 --assets "$PWD/assets"
```

El `jugar.sh` del árbol de fuentes da preferencia al nuevo binario64 en host64
y conserva el nombre antiguo como fallback. Los launchers de ZIP experimentales
históricos siguen fijados a i686; recompilar no los reescribe. Ejecuta la ruta
explícita anterior si quieres probar64 desde uno de esos paquetes.

**Generar un ejecutable64 no permite ejecutarlo en una CPU exclusivamente32.**
El AtomN270 no pasa a ser64bits por compilación cruzada. Una compilación y enlace
correctos tampoco certifican FPS, GMA950, OpenGL real, jugabilidad ni portabilidad
a distribuciones con otra glibc. El usuario compila y prueba el juego; el control
del asistente en este mantenimiento cubre scripts y sondas, no un juego recompilado.

## QA por riesgo y documentación antigua

- Ronda normal: pruebas mínimas del cambio y consumidores inmediatos; no
  reconstruir el juego, ambas arquitecturas o suites globales por costumbre.
- Memoria/ownership/formatos/persistencia: i686, sanitizadores y pruebas de
  corrupción/rollback/preservación dirigidas a esa frontera.
- Escena/input/audio: arnés/SDL real de lo afectado; CPU sola no lo sustituye.
- Hitos de integración o acumulación relevante: batería amplia y jugable cuando
  proceda. Distinguir NOT_RUN, timeout y fallo de PASS.

Los `.md` y `.sha256` antiguos no hacen falta para ejecutar el juego y ocupan
poco; son evidencia de procedencia, cierres y cotejo. Mantener documentación
vigente y evidencias únicas; retirar hashes huérfanos o notas duplicadas sólo
tras inventariarlos y preservar lo que sea único. Este mantenimiento NO borra
indiscriminadamente la documentación local ni modifica recibos históricos.
En Drive se aplicó la retención autorizada una vez:089+090+jugable086 y la
referencia original;116 archivos antiguos enviados a papelera recuperable, sin
vaciarla. La consulta final no encontró versiones antiguas activas del port.

## Referencias de paquetes

- https://packages.debian.org/trixie/g++-multilib (disponible amd64/i386).
- https://packages.debian.org/trixie/g++-x86-64-linux-gnu (incluye hosti386).
- https://packages.debian.org/trixie/libsdl2-dev

Las recetas deben validarse con `--check` en el sistema real. No se ha probado
una instalación nueva completa de dependencias en un hosti386 físico aquí.
