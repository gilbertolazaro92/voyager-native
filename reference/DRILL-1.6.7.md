# Broca y selección de bloques — 0.16.0 / referencia 1.6.7

## Procedencia y alcance

Traslado C++ de la rama individual seca de `tool.js`, funciones de `mining.js`, selección de `drill_run.js` y marca/fisura `quarryMark` de `land_strata.js`. `drill::Run` integra la rama de tiles de `GameScene.updateTool`; no incorpora redes ni código de cofres enemigos. El arnés de desarrollo ejecuta el texto sin modificar de ese método contra un mundo controlado, con interacción multijugador desactivada y callbacks de plantas/facetas/estructuras fuera de este corpus.

No arte generado por IA, atlas reinterpretado, navegador ni JavaScript en ejecución. `export_drill.cjs` y Node Canvas son herramientas de desarrollo opcionales. Los módulos originales y los oráculos no se abren al jugar. Hashes de fuentes y fixtures en `drill-1.6.7/report.json`.

## Implementación

- `src/tool_art.hpp`: carcasa, punta, hélice y recorte 54×52 del modo broca. Primitivas enteras del modelo EVA con paleta propia de equipment_ink. Seis ángulos cuantizados **del original**, no cuantización añadida; caché acotada a 24 claves ángulo/fase. Simulación independiente del dibujo/caché.
- `src/drill.hpp`: punto directo, prioridad teclado, selección de vecinos ortogonales, asistencia snap, cilindro/desempates. `Run` conserva blanco y último bloque, progreso y estado detenido hasta soltar; gesto con aumento original y decaimiento posterior vía `finish(dt)`.
- `src/main.cpp`: ratón o E; minería antes de caminar; movimiento/mezclas de EVA después; decaimiento del gesto después. Fija origen de mano sin redondearlo antes del agarre, y redondea la mano como tool.js. Minado/edición gráfica/contadores se ejecutan una vez por extracción. Pausa/ajustes y cambio de planeta/carga limpian el ciclo transitorio.
- `src/visual_renderer.hpp`: textura POT64×64 del recorte, actualizada sólo al cambiar ángulo/fase; POT32×32 para la marca y las etapas de fisura; limpieza/recreación explícita. El traje mantiene su POT128×128. OpenGL fijo 1.4, sin shaders/FBO. Rayo de contacto de tool.js por rectángulos enteros y tres capas; sólo smoke test de su framebuffer.
- `src/core.hpp`: descarta AIR, BEDROCK y tipos fuera del catálogo en dropGroup. Se corrige el alcance de la integración para medir desde los pies, como tileAlAlcance original, no desde y−22.

El callback de disponibilidad deja preparada la conexión con mochila/capacidad sin afirmar que ya existe. En ejecución se mantiene `available=true` y los cinco contadores provisionales de material; no hay capacidad real, filas ni pilas. No usar el callback probado como evidencia de una mochila funcional.

Guardado nativo v4 sin un nuevo contrato de inventario: planeta, terreno, cinco contadores y cinemática. No se serializa una pulsación ni el progreso parcial de la broca. Datos en directorio0.16 separado, sin migraciones nuevas ni promesa de compatibilidad temprana.

## Evidencia reproducible

```sh
npm ci
node --experimental-vm-modules tools/export_drill.cjs
make bin/drill-tests bin/drill-gl-tests
./bin/drill-tests
MESA_GL_VERSION_OVERRIDE=1.4 xvfb-run -a ./bin/drill-gl-tests
make ARCH=i686 bin/drill-tests-i686 bin/drill-gl-tests-i686
./bin/drill-tests-i686
MESA_GL_VERSION_OVERRIDE=1.4 xvfb-run -a ./bin/drill-gl-tests-i686
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/drill_interactive.py
./tools/validate.sh
```

- 1.191.226 checks por arquitectura en drill_tests; 72frames/202.176píxelesRGBA exactos, punta/error<1e−12.
- 30.000 casos de alcance/pick/point/next/snap en tres geometrías; incluye costura, diagonales, bloque desconocido y tie-breaks. Snap es sólo función probada; mando/touch no conectado.
- 18 secuencias/8.640ticks del updateTool original; 48extracciones. Comparación de progreso, orientación, lock/last/ray, firing/stopped, gesto y extracciones. Incluye mundo cambiado por la propia extracción, objetivo fuera de alcance, soltar/reiniciar, ratón/teclado y disponibilidad simulada.
- 292 checks SDLGL por arquitectura;144frames/2.359.296RGBexactos a128×128 con orientación izquierda/derecha, origen fraccional, agarre, ángulos, fases y fisuras. Reutilización, destrucción y recreación de texturas. Sólo el modelo de broca tiene corpus RGBA directo; la composición de broca/fisura tiene RGB leído de OpenGL.
- Prueba SDLi686 real de E (girarse primero hacia terreno en el borde inicial), pausa sin minería, recuperación de terreno/contadores vía F9 y reinicio; GL_ERRORS=0. Captura real qa/native-drill-016.png. No confundir el FPS que aparece con un benchmark EM250.
- ASan/UBSan64 del nuevo bloque y regresión completa32/64 en qa/validation16.log; logs de reconstrucción extraída en qa/package-build16.log.

## Límites explícitos

Faltan modo fuego/calor/bloqueo, mejoras, tala/plantas/facetas, protecciones de estructuras y rendimientos especiales de vetas, mochila/contenedores/capacidad real y fabricación; sonidos y efectos completos. No se afirma equivalencia píxel a píxel del haz, toda la composición en cualquier situación o precisión global de Canvas. En este hito histórico no se conectaba mando;035 integra RT/mira/snap para los sistemas existentes (PC-CONTROLS-1.6.7.md). Táctil excluido de PC; estados húmedos pendientes. Las prioridades de la escena completa con embarque, interacción, supervivencia y naves requieren futuras integraciones y pruebas, no quedan cerradas por este bloque.

Falta medir FPS/memoria/costes en el AtomN270/GMA950/Void del usuario. Xvfb/Mesa no es una emulación del hardware. Multijugador excluido deliberadamente, no pendiente.
