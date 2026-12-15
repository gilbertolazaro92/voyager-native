# Pruebas 1.7.30 · Acoplamiento a F0

## Decisiones conservadas

- Se mantiene la elección «Aterrizar en estación» y la aproximación de 3,6 s confirmadas por el autor.
- Se conserva la estación exterior elegida (opción 2), los cañones (opción 1) y el satélite (opción 1), así como la entrada lenta desde la derecha y el acoplamiento habilitado al destruir los cañones.
- La llegada es a F0, estación fortaleza propia del planeta asediado; no a S0, el astillero solar.
- Se conserva el interior existente: plano generado por cuerpo con identidad/paleta de fortaleza, salas de guarnición, contraseñas aleatorias por dron seleccionado y registro de salas/cofres.

## Corrección

- La orden explícita de acoplamiento se guarda en el ticket antes de iniciar la cinemática. Sobrevive a checkpoints y restauración.
- Ganar la fase de cañones ya no convierte por sí solo una retirada en una orden de acoplamiento; «Retirarse» vuelve a la órbita limpia.
- La llegada valida fase `guns`, destino y cuerpo fortaleza. Si el acoplamiento no se puede completar, no continúa silenciosamente por la ruta que puede mostrar S0.
- Se añadió una prueba de recorrido completo: victoria de cañones → botón de acoplamiento → 3,6 s → liquidación → F0. Otra prueba verifica que retirarse deja al jugador en órbita.

## Verificación

- `npm run check` — sintaxis correcta.
- `npm test` — pasó, incluidas la regresión de llegada completa, retirada sin acoplamiento, entrada directa de compatibilidad, interior F0, contraseñas aleatorias y persistencia.
- `python3 -m py_compile art.py test/afilada_web.py` — correcto.
- `npm run build` — XDC VOYAGER 1.7.30 generado.
- No se ejecutó una prueba visual Chromium/WebView en este entorno. La prueba de recorrido es simulada; la captura en Delta Chat aún requiere confirmación del usuario.
