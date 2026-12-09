# VOYAGER 1.7.45 · Silueta de F0 en órbita

## Cambio

Al alcanzar la capa orbital de un planeta fortaleza aparece la silueta de la estación F0, fija en relación con el planeta y junto al limbo. Se dibuja detrás del disco planetario para que quede integrada en el fondo. La vista de planetas que no son fortalezas no cambia.

## Verificación

- La capa de espacio de un planeta fortaleza dibuja la silueta.
- Cambiar la posición de la nave o el reloj no la desplaza respecto al planeta.
- Un planeta normal no dibuja la silueta.
- Se conserva el arte inline existente; si el sprite aún no termina de cargar, hay una silueta pixelada de reserva.

Comandos ejecutados: `npm run build`, `npm run check`, `npm test`.
