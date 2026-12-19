# Clave ambiental local de EVA/herramienta — Fase1 / EM250 §4.1

> Contrato técnico de la implementación. Estado global y pendientes vigentes: `reference/active-version.json` y el último manifiesto de `rounds/` (la narrativa vive en el historial Git). Listas históricas de QA: Git `ronda-220:reference/APP-EVA-220.md`.

## Consumidor real y reglas conservadas

`SceneArt::drawEva()` y `SceneArt::drawTool()` (src/visual_renderer.hpp) son la presentación App de la EVA a pie y de su herramienta. Antes de la ronda-220, la decisión de reconstruir la textura (`glTexSubImage2D`) incluía `wet || hot || marks || evaWetUploaded` (EVA) y `wet || hot || toolWetUploaded` (herramienta): **la mera existencia del puntero de flujo forzaba re-subida cada fotograma** mientras el jugador estaba bajo agua/lava, aunque ningún píxel del sprite pudiera cambiar. Lo que NO cambiaba (arte procedural, pose de 14 dobles, escala, marcas) ya tenía clave; se conserva íntegra.

## Qué hace la ronda-220

Se sustituye la condición de existencia de puntero por una **clave ambiental local acotada**:

1. Nueva huella `vy::ambientWindow()` (src/ambient_window.hpp, `namespace vy`): función pura, sin estado persistente y sin retener punteros. Sólo recorre las celdas 16×16 que la ventana del sprite puede visitar per-píxel:
   - `col` desde `dir` (1 = EVA normal; ±1 = herramienta): `sx = dir == 1 ? left + x + .5 : left − x − .5`, `col = floor((sx − jr(−cx)) / 16)`, extremos y `std::swap` si el espejo invierte; filas `rowA/rowB` análogas a `sy = top + y + .5`.
   - cada `row` en `[rowA, rowB]` fuera de `[0, h)` se salta (como `wetTint`); `bot = jr((row + 1) * 16 − cy)` se mezcla por fila idéntico a `wetTint` (sub-quántizo de `cy` bajo el umbral de `jr` ⇒ huella idéntica);
   - cada celda se mezcla con `row * cols + wrapi(col, cols)` (wrap horizontal como `wetTint`); el frost (`frost.locked`) **sólo** se mezcla para el flujo húmedo; la lava aporta `at()` cruda, exactamente como `wetTint`.
   - el resultado es `hash | 1` (0 queda reservado a "sin flujos"); el llamador aporta 0 cuando no pasa flujos ⇒ sin ambiental la clave no cambia por movimientos/escala ajenos.
2. `EvaSignature`: pose de 14 dobles íntegra + `scale`; `withMarks`; si `marks`, sus 14 valores + el desplazamiento local del paint (`x − jr(x − 42 * scale)`, `y − jr(y − 73 * scale)` — los mismos argumentos con que se llama a `scorch::paint`); `window` si hay flujos. `ToolSignature`: `degrees`/`phase` (la identidad de `frame.image` vía `Frame::phase = 100 + band`), `direction`, `jr` grip y la ventana ambiental de 54×52.
3. `destroy()` ya liberaba `evaTexture`/`toolTexture` y anulaba `haveEva`/`toolDegrees`/`toolPhase` ⇒ fuerza re-subida tras recrear recursos GL o partida; ahora también vacía `EvaSignature`/`ToolSignature` y los contadores.
4. Contadores nuevos: `evaHits`, `evaBuilds`, `toolHits`, `toolBuilds`. `evaUploads`/`toolUploads` conservan su semántica (subidas reales) para los tests existentes.

## Memoria y partidas

Cero tablas persistentes: las huellas viven en la pila. Ningún valor se serializa; `World`, partidas, formatos y resoluciones intactos. El raster final es byte-igual por construcción: cada camino reconstruye con las mismas primitivas en el mismo orden que antes de la ronda-220 (`eva::scaled`/`tool::get` + `wetTint` + `scorch::paint` + el mismo `TexSubImage2D` de 128²/64²).

## Evidencia y alcance vigente

Oráculo byte a byte contra HEAD 0.219.0 (143ffdd) con namespace renombrado: `qa-external/qa220/oracles/reference220-visual-renderer.hpp`, procedencia en `oracle-provenance.json`. Runner: `tools/check-eva220.py`*(retirado en la ronda-252; historial en Git)* (focused/native; compatible con i686/san en CI). Prueba CPU: `tests/eva220_tests.cpp` (cobertura de la huella vs réplica per-píxel independiente, celda cercana vs lejana, frost húmedo vs lava sin frost, wrap de borde, umbrales de `jr` en `cy`, espejo `dir = −1`, restaurado exacto al borrar la celda). Prueba SDL/GL: `tests/eva220_sdl_tests.cpp` (GL 1.4 bajo Xvfb+Mesa en CI; cero re-subidas ante puntero vivo, re-subida sólo ante celda ambiental cercana o paint local distinto, `destroy()` fuerza re-subida, cero errores GL). Suite ejecutada en `.github/workflows/sdl-tests.yml` junto con la regresión `suit125_sdl_tests`; `eva_gl_tests` excluido por fixtures no versionados.

No certificado: EM250/GMA950 físico, FPS/GPU, paridad física con el App original, i686 físico, sonido/mando físicos, campaña web. Xvfb+Mesa no sustituye un ensayo en hardware. No repite cierres ni runners pre-cierre.
