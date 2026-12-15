# Pruebas 1.7.28 · Ancla visual del AC-01

## Cambio

- El sprite directo recibe compensación de origen gráfico de +26×(+k/1,6) y +80×(+k/1,6) unidades en su llamada de vuelo, calibrada sobre la separación observada en la captura.
- No se modifica el estado `f.x/f.y`, el cálculo de proyectiles, ni la hitbox; solo se mueve el dibujo del sprite.
- Continúa el dibujo directo dentro del pase 400×210 con clip del atlas.

## Verificación

- `npm run check` — sintaxis correcta.
- `npm test` — pasada.
- `python3 -m py_compile art.py` — correcto.
- `npm run build` — XDC generado como VOYAGER 1.7.28.
- No hay Chromium/Playwright disponible; falta confirmación visual en WebView.
