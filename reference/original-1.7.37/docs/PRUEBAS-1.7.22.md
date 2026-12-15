# Pruebas 1.7.22 · Capa final del Alcaudón

## Cambio

- El respaldo directo del Alcaudón se pinta una segunda vez tras paneles y HUD, con `globalAlpha=1` y `source-over` explícitos.
- Cuatro marcas mint delimitan la posición de la nave del jugador para comprobar que la capa final cae en el lugar esperado.
- No se alteran simulación, movimiento, escala de combate ni controles.

## Verificación

- `npm run check` — sintaxis correcta.
- `npm test` — pasada.
- `python3 -m py_compile art.py` — correcto.
- `npm run build` — XDC generado como VOYAGER 1.7.22.
- Playwright no está instalado; no se ejecutó Chromium/WebView. La posición final requiere confirmación visual del usuario.
