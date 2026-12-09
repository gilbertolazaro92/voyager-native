# VOYAGER 1.7.48 · Reentrada segura a cofres vacíos

## Corrección

El progreso de los cofres F0 se mantiene sincronizado tanto en el estado general guardado como en el registro activo de la visita. Un cofre marcado como saqueado no vuelve a presentarse como interactivo.

Como defensa adicional ante estados restaurados antiguos o inconsistentes, si aparece un panel de cofre de fortaleza sin una pila viva, el panel se cierra antes del render. Así no queda una consola invisible interceptando la actualización ni desaparece el escenario.

## Conservación de botín

Los cofres parcialmente saqueados siguen ofreciendo sólo lo que queda; los objetos que no caben continúan dentro. Cerrar automáticamente se reserva para un cofre sin botín o ya marcado como saqueado.

## Verificación

- `npm run build`
- `npm run check`
- `npm test`

La regresión verifica la sincronización de `openedBoxes` al vaciar, que un cofre saqueado no se reabre, y que un modal de fortaleza sin contenido se autocierra antes de dibujar.
