# Pruebas 1.7.26 · Alineación del Alcaudón

## Cambio

- El pase directo aplica un clip local idéntico a los límites del sprite-buffer (344×190) antes de pintar las piezas.
- Se preserva el arte oficial del Alcaudón; no se usa una silueta de reemplazo.

## Verificación

- `npm run check` — sintaxis correcta.
- `npm test` — pasada.
- `python3 -m py_compile art.py` — correcto.
- `npm run build` — XDC generado como VOYAGER 1.7.26.
- Playwright/WebView no disponible en este entorno; alineación visual pendiente del usuario.
