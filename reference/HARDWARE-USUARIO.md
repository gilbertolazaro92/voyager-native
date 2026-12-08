# Prueba de hardware comunicada por el usuario

Fecha de registro: 2026-12-03. Contexto: respuesta del usuario tras la entrega 0.9.0.

> «Ya probé en el hardware y funciona bien».

Resumen del glxinfo/inxi aportado por el usuario (no ejecutado por el asistente):

- Equipo objetivo: eMachines EM250, Atom N270, 2 GB RAM, Void Linux.
- Intel Mobile 945GSE Express, renderer i915 945GME, dispositivo 0x27ae.
- Mesa 26.2.8; direct rendering Yes, Accelerated yes, 192 MB de memoria unificada anunciada.
- OpenGL 2.1 de compatibilidad, GLSL 1.20, GLES 2.0; GLX 1.4.
- X11 / X.Org 21.1.26, modesetting / i915; resolución 1024×600 alrededor de 60 Hz.

Esta confirmación sustituye la advertencia absoluta anterior «sin prueba en hardware» para la versión que el usuario probó. No documenta FPS, memoria residente real, latencias, tiempo de sesión ni recorrido de todas las funciones. No es una certificación de versiones posteriores.

El objetivo técnico se mantiene en **i686 / SDL2 / OpenGL 1.4**: no se eleva a OpenGL 2.1 sólo porque el controlador lo anuncie. GLX1.4 no es lo mismo que OpenGL1.4. Los 192 MB no implican una GPU dedicada ni presupuesto de texturas libre garantizado. Las pruebas con Mesa override1.4/Xvfb no emulan el GMA950.

Falta registrar uname/libc y un benchmark reproducible en el equipo; los binarios del entorno de construcción pueden requerir recompilación nativa en Void. No copiar bibliotecas Debian a Void para resolverlo.


## Reporte posterior del usuario:0.11.0

El usuario comunica que **menú principal y gameplay funcionan fluidos**, pero **presentación y animación de la nave hacia el menú son muy lentas**. Solicita selector de resolución. No aportó FPS ni tiempos de fotograma. No se interpreta como aprobación general de rendimiento de0.11.

0.12 optimiza específicamente el compositor de arranque y añade el selector de ventana, sin simplificar arte. Las mediciones reproducibles del host se describen en STARTUP-PERFORMANCE-0.12.md. **Pendiente prueba de0.12 por el usuario enEM250**; ni Xvfb/Mesa ni ejecutar binarioi686 en este host emulanAtomN270/GMA950.
