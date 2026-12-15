# Pruebas 1.7.23 · Dibujo directo en el renderer

## Cambio

- El caza de respaldo se dibuja desde `GameScene` después de `flightView`, no desde el módulo de arte de vuelo.
- Se fija explícitamente la matriz al tamaño del bitmap del renderer y se usa el tamaño lógico del escenario para convertir coordenadas.
- Si la posición del jugador no es finita, el dibujo usa coordenadas seguras de inicio (81,108) para no dejar la nave fuera del lienzo.
- Capa de alto contraste con marcas mint para distinguir el caza de los contactos.

## Verificación

- `npm run check` — sintaxis correcta.
- `npm test` — pasada.
- `python3 -m py_compile art.py` — correcto.
- `npm run build` — XDC generado como VOYAGER 1.7.23.
- Playwright no está instalado; no se puede afirmar verificación visual en Chromium/WebView.
