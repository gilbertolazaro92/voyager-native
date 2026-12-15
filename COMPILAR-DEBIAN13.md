# Compilar fuentes216 — Debian13/multilib y límites de portabilidad

Esta guía describe los scripts presentes; **no declara una compilación216 ejecutada** durante la depuración documental. El paquete fuente no trae un nuevo jugable. Estado de distribución y QA: reporte principal.

## Scripts Debian

Desde la raíz de las fuentes, junto a `src/`, `assets/`, `Makefile` y los scripts:

```sh
bash recompilar.sh --deps    # muestra dependencias; no las instala
bash recompilar.sh --plan    # muestra órdenes; no compila
bash recompilar.sh --check   # compila/enlaza sondas mínimas, no el juego
bash recompilar.sh           # compila ambos destinos secuencialmente
# O sólo uno:
bash recompilar.sh --i686
bash recompilar.sh --x86_64
```

`recompilar-i686.sh` conserva por compatibilidad el mismo comportamiento: ambos destinos por defecto. Invocar con bash no requiere chmod.

Salidas: `bin/voyager-native-i686` y `bin/voyager-native-x86_64`. i686 usa `-m32 -march=i686 -mtune=atom -msse2 -mfpmath=sse`;64bits es x86-64 genérico, sin `-march=native`. No cambiar aO3/native automáticamente como presunta optimización.

Se comprueban herramientas/dependencias y una sonda de enlace por destino antes de compilar el juego. Las sondas no se ejecutan. Si falla una compilación, los binarios previos se conservan. La publicación de dos salidas son dos renombrados individuales, no una transacción atómica entre ambos frente a cortes eléctricos.

## Dependencias Debian amd64

Receta para el usuario/administrador; este mantenimiento no la ejecutó:

```sh
sudo dpkg --add-architecture i386
sudo apt update
sudo apt install build-essential g++-multilib pkg-config binutils
sudo apt install libsdl2-dev:i386 libsdl2-dev:amd64 libgl-dev:i386 libgl-dev:amd64 zlib1g-dev:i386 zlib1g-dev:amd64
```

En un entorno Debian i386 existente la arquitectura adicional es amd64. Debian13 mantiene i386 como arquitectura parcial; esto no es una guía para instalar un Debian13 completo de32bits ni para ejecutar64bits en AtomN270. Las dependencias/sondas deben validarse en el host real.

## Void y compilación manual

No ejecutar apt/dpkg en Void ni copiarle bibliotecas Debian. Preparar compiladorC++17, make, pkg-config y desarrollo SDL2/OpenGL/zlib de la arquitectura correcta con las herramientas de la distribución. El objetivo EM250 es Linuxi686/SSE2; no se presupone glibc/musl ni versión deABI sin comprobar el sistema.

```sh
make ARCH=i686    # con pkg-config/libdir de32bits correctamente configurado
# make          # destino nativo del host; no significa i686 por sí solo
```

Make produce `bin/voyager-native-i686` paraARCH=i686 y `bin/voyager-native` en nativo. Los scripts de recompilación nombran explícitamente su salida64bits como se indicó arriba. No borrar binarios anteriores con `make clean` como parte de una simple revisión documental.

## Memoria, ejecución y alcance

Compilar en secuencia para no multiplicar picos deRAM. No asumir memoria instalada oGPU disponible a partir del modelo del portátil. Ejecutar desde un escritorioGL real cuando se mida el equipo; Xvfb/Mesa software no emula su rendimiento.

Una compilación/enlace exitosos no certifican hardwareGMA950, FPS, sonido/mando físicos, musl o distribuciones con otraABI. El último jugable local214i686 tiene sus propios requisitos de enlace; no se atribuyen a un216 aún no distribuido.

El informeEM250 vigente está anotado contra216. Sus recetas describen una futura validación; no se ejecutaron compilaciones por sustituir el documento. Usar sólo targets que existan en el Makefile actual, no los de informes retirados.

Para reproducirCPU216 con los oráculos conservados, usar la receta del apartado10 del reporte. No volver a ejecutar `round_close.py` con un plan ya cerrado. No se ejecutó una nueva matriz del juego por cambiar estos documentos.
