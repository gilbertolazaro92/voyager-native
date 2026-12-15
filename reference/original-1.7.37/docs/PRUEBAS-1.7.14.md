# Pruebas 1.7.14 · Cañones a la vista

## Incidencia reproducida

En el tercer asalto del bloqueo, las naves y satélites aparecían, pero los cañones sólo disparaban desde fuera de la pista. El perfil de cañón tiene deriva cero; al nacer en `x=416` (más allá del ancho lógico de 400) se quedaba fuera de pantalla permanentemente.

## Corrección

- Los enemigos con perfil estático nacen en `x=350`, dentro del campo y dentro del alcance de Alondra.
- Naves y satélites conservan su entrada desde el borde con la deriva habitual.
- El HUD usa el objetivo de la fase activa (`f.goal`) y no el objetivo genérico del simulador.

## Regresión automatizada

- `test/bloqueo.js`: crea un asalto real de cañón, verifica que el enemigo permanezca dentro de la pista y confirma que dispara.
- `test/bloqueo_web.py`: el recorrido del asedio continuo llega también al tercer asalto; en un entorno con Playwright comprueba las tres fases de punta a punta.

## Ejecución

- `npm run check`
- `npm test`
- `npm run build`
- `python3 test/bloqueo_web.py` (requiere Playwright y navegadores Chromium/WebKit instalados).
