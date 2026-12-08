# VOYAGER — cambios desde 1.6.7 hasta 1.6.11
## Notas técnicas consolidadas para el port a Linux

Documento técnico breve; no sustituye ni actualiza el manual del juego.

## Resumen cronológico

### 1.6.7-bis — limpieza de arte heredado
- Se retiraron de `art.py` el atlas de 42 tiles y su paleta: no se utilizaban para dibujar el terreno actual.
- Se eliminaron `tileCanvas()` y su caché de `src/game/assets.js`. El arte compartido generado al compilar quedó en `font`, `logo` y `logoSize`.
- `src/core/external-link.js` salió del bundle; los restos retirados se conservaron en `docs/archivo/restos-1.6.7/`. El inventario está en `docs/RESTOS-1.6.7.md`.

### 1.6.8 — facciones e icono de mapa
- Una facción admite hasta **7 miembros contando al capitán**. Las invitaciones no reservan plazas: se une quien acepta primero, hasta el máximo.
- Se conservan los rosters antiguos con más de 7 miembros. El primer evento nuevo `invite`/`join` lleva `limited: true`; `limitAt` marca el punto del historial desde el que se aplica el máximo también a las altas posteriores no marcadas.
- El botón táctil `S` recibió un icono pixelado de Saturno para abrir el mapa solar.

**Archivos:** `src/game/faction_log.js`, `src/game/faction_port.js`, `src/game/panel_ink.js`.

### 1.6.9 — primer aumento del alcance superior
- Se amplió la minería por encima de EVA a cuatro alturas contando desde la fila de la cabeza, con diagonal en la dirección en que mira.
- La selección de teclado/mando, el apuntado y la validación compartida utilizaron el mismo criterio de alcance.

### 1.6.10 — ajuste del alcance y acabado del icono
- Se redujo el alcance superior a **3 alturas totales**, contando la fila de la cabeza; la diagonal hacia delante quedó limitada a **2 tiles**.
- El icono del mapa se refinó con el concepto elegido: planeta anillado de píxel, tonos cobre/marfil y acentos mint, dentro de la carcasa existente del botón.

### 1.6.11 — límite hacia abajo
- El pico llega como máximo a **2 filas debajo de la fila de referencia de EVA**; el máximo vertical también se aplica a las diagonales hacia abajo.
- El radio normal sigue siendo circular: `Math.hypot(dx, dy) <= RADIO_PICO + 0.35`, con `RADIO_PICO = 3` tiles. Por eso las diagonales mantienen un alcance menor que el máximo axial.
- El alcance lateral y superior de 1.6.10 permanece sin cambios.

**Archivos de minería:** `src/game/mining.js`, `src/game/scene_game.js`, `src/game/drill_run.js`, `src/game/live_motion.js`; pruebas en `test/equipo.js`.

## Puntos de integración para Linux

- El artefacto de publicación continúa siendo Webxdc, no un ejecutable Linux nativo. `python3 make.py` genera `voyager.xdc` con `index.html`, `icon.png` y `manifest.toml`.
- Un contenedor desktop necesita DOM, Canvas 2D, `requestAnimationFrame`, `localStorage` y entrada compatible con teclado/ratón; los controles táctiles/mando se activan cuando el host los proporciona.
- La expedición compartida usa las APIs Webxdc del host: `setUpdateListener` y `sendUpdate` (`src/game/crew_link.js` / `src/main.js`). Las operaciones opcionales incluyen `sendToChat`, `importFiles` y `retry`. Si el host Linux no ofrece transporte compartido, deben quedar desactivadas las funciones que dependan de él sin impedir el modo local.
- Conservar el evento `voyager.faction.v1` y el campo `limited` en `invite`/`join`; descartarlo puede reabrir el crecimiento de facciones tras activarse el tope.
- En el port del pico, conservar `tileAlAlcance(...)` como regla común: máximo de dos filas hacia abajo, radio lateral de 3,35 tiles y pasillo superior de 3 alturas con diagonal de hasta 2 tiles hacia donde mira EVA.

## Verificación registrada

- `python3 make.py`
- `node test/smoke.js` — todas las pruebas pasaron en 1.6.11.
- `npm run check` — sintaxis correcta en 1.6.11.
- Las suites web de navegador no se ejecutaron en el entorno de empaquetado porque faltaba el módulo Python `playwright`; no se registró como fallo del juego.
