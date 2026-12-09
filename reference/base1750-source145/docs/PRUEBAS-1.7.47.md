# VOYAGER 1.7.47 · Cierre de cofres vacíos

## Cambio funcional

Al retirar la última pila de un cofre de fortaleza, el cofre queda registrado como saqueado y el panel se cierra. EVA vuelve al juego normal; no queda una consola modal sin contenido bloqueando los controles.

## Conservación del estado

El cierre se produce únicamente cuando la última pila pudo transferirse. Si el inventario no tiene espacio, el contenido pendiente sigue dentro del cofre y el panel permanece disponible para reintentar. El registro de cofre saqueado sigue persistiendo.

## Verificación

- `npm run build`
- `npm run check`
- `npm test`

La regresión del cofre agotado verifica que se cierren `supplyModal` y `fortBoxLive` tras retirar la pila final, y que el cofre se mantenga marcado como abierto/saqueado en el progreso guardado.
