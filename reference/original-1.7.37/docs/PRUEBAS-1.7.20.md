# Pruebas 1.7.20 · Escala de vuelo del Alcaudón

## Cambio

La cámara de la transformación termina en escala 1,6, igual a la escala del primer cuadro jugable. El modelo queda aproximadamente un 60 % mayor que antes durante el vuelo y conserva su llamarada breve de entrega.

## Verificación

- `npm run check` — sintaxis correcta.
- `npm test` — comprueba la escala final de cámara, el estado tras la transformación y selección de armas por teclado/clic.
- `python3 -m py_compile art.py` — correcto.
- `npm run build` — XDC generado como VOYAGER 1.7.20.
- Sin prueba Chromium/WebView; Playwright no está disponible en el entorno.
