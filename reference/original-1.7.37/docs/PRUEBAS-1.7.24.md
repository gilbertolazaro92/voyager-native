# Pruebas 1.7.24 · Recomposición del sprite AC-01

## Cambio

- Se retiró la silueta geométrica de reemplazo que aparecía como bloques en la captura del 1.7.23.
- Tras dibujar `flightView`, `GameScene` vuelve a llamar a `fighterArt` con la pose y escala jugables de AC-01.
- El pase final fija explícitamente la transformación del bitmap del renderer y conserva la posición del modelo.

## Verificación

- `npm run check` — sintaxis correcta.
- `npm test` — pasada.
- `python3 -m py_compile art.py` — correcto.
- `npm run build` — XDC generado como VOYAGER 1.7.24.
- Playwright no está instalado; no se puede verificar visualmente aquí. Confirmación del sprite real pendiente del usuario.
