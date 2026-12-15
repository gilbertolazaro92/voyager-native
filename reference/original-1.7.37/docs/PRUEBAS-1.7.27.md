# Pruebas 1.7.27 · Posición de vuelo unificada

## Cambio

- Se elimina la llamada de dibujo final desde `GameScene` con una transformación aparte.
- El arte original de AC-01 se pinta directamente dentro del pase 400×210 de `flightView`, con la matriz que ya usan movimiento, hitbox, proyectiles y efectos.
- Se mantiene el clip del atlas 344×190; sin siluetas sustitutas ni marcas de diagnóstico.

## Verificación

- `npm run check` — sintaxis correcta.
- `npm test` — pasada.
- `python3 -m py_compile art.py` — correcto.
- `npm run build` — XDC generado como VOYAGER 1.7.27.
- No hay Chromium/Playwright disponible; la alineación visual requiere confirmación del usuario.
