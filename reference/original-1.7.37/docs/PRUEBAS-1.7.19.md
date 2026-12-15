# Pruebas 1.7.19 · Alcaudón visible y armas seleccionables

## Cambios

- Tras la transformación, el relevo al control conserva un pulso visible del Alcaudón y un pequeño aumento temporal de escala; el estado de arma elegido se persiste junto al checkpoint.
- `1` selecciona láser y `2` misil buscador; los dos botones de arma del HUD también responden al clic del ratón. Espacio/disparo principal usa el arma seleccionada; `X` conserva el atajo de misil directo.

## Verificación

- `npm run check` — sintaxis correcta.
- `npm test` — incluye regresión de la fase posterior a la transformación, selección por teclado y clic, y consumo de munición del arma elegida.
- `python3 -m py_compile art.py` — correcto.
- `npm run build` — XDC generado como VOYAGER 1.7.19.
- No se ejecutó Chromium/WebView; Playwright no está instalado en este entorno.
