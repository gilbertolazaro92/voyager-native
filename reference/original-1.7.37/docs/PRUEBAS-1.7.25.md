# Pruebas 1.7.25 · Dibujo directo del Alcaudón

## Cambio

- La capa geométrica de bloques observada en la captura se eliminó.
- Se refactorizó el pintado de `drawAfilada` para compartir la composición artística y habilitar `drawAfiladaDirect`, que aplica el arte existente pieza a pieza en el lienzo visible sin componer el caza completo en `shipBuffer`.
- En el vuelo, `GameScene` llama al compositor directo después de la escena para dejar el caza encima de los contactos y HUD.

## Verificación

- `npm run check` — sintaxis correcta.
- `npm test` — pasada.
- `python3 -m py_compile art.py` — correcto.
- `npm run build` — XDC generado como VOYAGER 1.7.25.
- No se dispone de Chromium/Playwright para inspección visual; falta confirmación del usuario.
