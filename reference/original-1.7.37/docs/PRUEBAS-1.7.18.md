# Pruebas 1.7.18 · Interiores de estación fortaleza

## Cambios

- Tras la fase de cañones, `landFortress` hace que la llegada desemboque en F0 (interior orbital del planeta fortaleza), no en S0 (astillero heliocéntrico).
- Se reutiliza el plano procedural propio de la fortaleza, con habitaciones de servicio, cofres y registro por cuerpo.
- Las guarniciones se dibujan con el sprite de patrulla planetaria; se conserva el combate con el traje y se evita regenerar drones en salas ya limpias al cargar.
- La selección de salas con contraseña es pseudoaleatoria pero estable por estación. Cada dron elegido ofrece una sola tentativa: acierto limpia la sala y paga 3 chatarras; fallo persiste y activa el combate normal.

## Verificación

- `npm run check` — sintaxis correcta.
- `npm test` — incluye regresiones para el aterrizaje directo a F0, la ausencia de desvío a S0, salas/guarnición persistentes y el reto aleatorio de contraseña.
- `python3 -m py_compile art.py` — correcto.
- `npm run build` — XDC generado como VOYAGER 1.7.18.
- La fase jugable no se ha recorrido en Chromium/WebView en esta ejecución.
