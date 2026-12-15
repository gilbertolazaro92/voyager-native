# Pruebas 1.7.32 · HUD y selector de F0

## Incidencias reportadas

- El rótulo/minimapa de F0 se dibujaba sobre la ubicación, reloj y salud del HUD estándar; el mensaje de carga podía dibujarse dos veces.
- El selector mostraba BROCA/FUEGO en el HUD de F0, pero el retorno temprano de la escena de estación no ejecutaba `modePressed`.
- Tras restaurar una partida dentro de la estación, el mismo manejador ausente dejaba el modo sin cambiar.

## Correcciones

- El mapa exclusivo de F0 va debajo de las cajas del traje (con separación de 5 px); la franja superior queda reservada para el HUD normal. Se pasa el planeta y nombre de F0 al HUD estándar.
- F0 deja de pintar el toast por segunda vez.
- El retorno de juego dentro de F0 procesa el cambio de modo por V, mando, toque o clic en el selector; mantiene la interrupción de herramienta y el tono de confirmación normales.
- `test/estacion_fortaleza_web.py` comprueba separación entre mapa y selector y alterna BROCA → FUEGO → BROCA → FUEGO dentro de una sala.

## Verificación

- `npm run build` — XDC actualizado a VOYAGER 1.7.32.
- `npm run check` — sintaxis correcta.
- `npm test` — pasó: TODAS LAS PRUEBAS PASARON; modelo de estación correcto.
- `python3 -m py_compile test/estacion_fortaleza_web.py test/afilada_web.py art.py` — correcto.
- La prueba visual Playwright no se pudo ejecutar porque el entorno no dispone del módulo Python `playwright`; confirmar en Delta Chat/WebView.
- **Nota 1.7.33:** el selector vuelve a quedar fijo en FUEGO dentro de F0 por decisión del autor; el código de alternancia descrito en esta entrega ya no se ofrece en esa estación.
