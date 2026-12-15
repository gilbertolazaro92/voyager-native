# Pruebas 1.7.16 · Satélite de defensa animado

## Decisiones aplicadas

- Sprite seleccionado por la persona usuaria: satélite blindado con paneles solares gemelos, antena y cañón frontal.
- Movimiento: giro/balanceo lento del conjunto y pulso del núcleo.
- Destrucción: fallo eléctrico en cascada por paneles/antena, sobrecarga con anillo de energía y piezas que se desprenden.

## Implementación

- `assets/satellite-defense.png`: PNG de 64 × 39 píxeles con transparencia, derivado del sprite seleccionado.
- `art.py` y `src/game/assets.js`: inclusión del sprite dentro del bundle Webxdc, sin solicitudes de red.
- `src/game/flight_art.js`: dibuja el sprite orientado a pantalla, aplica el balanceo y el pulso, y presenta la explosión exclusiva de satélites.
- `src/game/flight_model.js` y `src/game/flight_scene.js`: marca la especie de la explosión y la mantiene viva 0,66 s, incluso si era la última unidad de la oleada.

## Verificaciones

- `npm run check`
- `npm run build`
- `npm test` — recurso, transparencia y dimensión del arte; muerte de satélite etiquetada y duración de efecto extendida.
- La comprobación visual Chromium/WebKit requiere Playwright y los navegadores instalados; no se debe marcar como aprobada si no se ejecutó.
