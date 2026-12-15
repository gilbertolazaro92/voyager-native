# Vetas de brasa · 0.43.0

**Desde 0.54.1:** las 120 unidades históricas de esta guía corresponden al ancho clásico. En un planeta caliente **EXTENSO** hay más vetas en proporción a su ancho, mitad afloramientos y mitad enterradas; cada una sigue rindiendo cinco. Los planetas visitados no reciben vetas nuevas. [Horizontes](HORIZONTES.md).

Un mineral nuevo, no otro nombre ni otro color del cristal de Selene. Cada **planeta** de la franja caliente (tipo `scorched`) recibe 12 afloramientos y 12 vetas entre uno y tres bloques bajo tierra: **24 × 5 = 120 cristales**. Ninguna luna, aunque sea caliente; ninguna estación, mundo habitable, frío o de regolito. Se usan columnas naturales distintas a las de la iolita. La semilla minera es independiente: no mueve árboles, rampas, cuevas o instalaciones. El Atlas añade una línea roja sólo a las fichas pertinentes.

La placa escarlata se apunta con la misma broca de EVA. [Captura](capturas/ruta/43-veta.png). Si caben menos de cinco unidades no se rompe el bloque. Al cargar o regresar se aplican las excavaciones después de sembrar los minerales; incluso un hueco de una 0.42 no se rellena con una veta nueva. No se vende, no reposta los motores y no se gasta en esta versión.

Pruebas: censo de mundos, separación con iolita, cuota, profundidad, devolución al estado anterior de todas las matrices de terreno. `npm run termoxita -- --base /ruta/al/0.42.xdc`: extracción con puntero, mochila casi llena, carga, ida y vuelta desde una luna caliente, ficha táctil EN y excavación anterior. `python3 scripts/probar_etapa.py --xdc voyager.xdc --port 8107` da acceso al ejemplo, al juego completo y al XDC.
