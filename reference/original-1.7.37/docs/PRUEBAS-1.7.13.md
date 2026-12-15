# Pruebas 1.7.13 · Asedio orbital continuo

## Incidencia reproducida

En una fortaleza planetaria, tras ganar el asalto de naves y elegir «Seguir a [planeta]», el vuelo llegaba a la órbita en vez de lanzar el asalto de satélites. El sello de aterrizaje seguía correctamente cerrado porque aún faltaban satélites y cañones, pero no había una continuación directa del combate en ese mismo viaje.

## Corrección

- «Siguiente: Satélites» / «Siguiente: Cañones» cierra la fase ganada y crea la fase que sigue en el mismo trayecto.
- Al ganar la última fase, «Seguir a [planeta]» termina el viaje y deja a Alondra en órbita; las tres defensas quedan registradas y ya se permite aterrizar.
- «Retirarse» conserva su función: cierra sólo la fase ganada y sale a la órbita del planeta. El piloto puede volver a la fortaleza después.
- El punto de ruta guarda el progreso vivo de las fases junto al estado del nuevo asalto, para que una continuación guardada no pierda defensas ya eliminadas.
- La actualización de la ruta es atómica: si falla el guardado, se conserva el panel de resultado y el piloto puede reintentar.

## Regresión automatizada

`test/bloqueo_web.py` recorre el XDC en Chromium y WebKit. Conserva el recorrido de retirada y reentrada, y añade una pasada que gana las tres fases seguidas con la opción de continuar. Comprueba el orden `ships → sats → guns`, que las primeras victorias mantienen el vuelo en tránsito, la llegada a la órbita tras la última fase y que el aterrizaje entra en frenado.

## Ejecución

- `npm run check`
- `npm test`
- `npm run build`

## Resultado en este entorno

- `npm run check`: aprobado.
- `npm test`: aprobado, incluida la regresión de encadenado y persistencia del punto de ruta.
- `npm run build`: aprobado; generado `voyager.xdc` para 1.7.13.
- `python3 test/bloqueo_web.py`: no ejecutado; este entorno no tiene instalado el módulo Python `playwright`. El recorrido Chromium/WebKit queda preparado para un entorno con Playwright y sus navegadores.
