# VOYAGER 1.7.43 · Reentrada a F0

## Cambio

Al salir de la estación fortaleza se consolida el progreso vivo de la visita antes de regresar a la órbita. Las fases de defensa orbital no se borran ni se confunden con el avance interior; por eso se conserva el permiso para aterrizar y volver a abordar. La reentrada conserva las salas despejadas, los cofres y la vida de cada vigía/bajas parciales, tanto al soltar amarras como al ser repelido. Al guardar la partida dentro de F0, la ficha de visita también lleva la salud parcial de la guarnición.

## Pruebas

- La consolidación del progreso interior conserva las tres fases orbitales y el permiso de aterrizaje.
- Se conserva el historial de salas despejadas, cofres abiertos y loot persistente.
- Prueba Webxdc ampliada: salir sin completar la estación, volver a abordar sin reescribir las fases y solicitar el descenso desde la órbita.
- Se mantienen las pruebas de persistencia parcial de cofres de 1.7.42 y el resto de las correcciones F0.

Comandos ejecutados: `npm run build`, `npm run check`, `npm test` y `python3 -m py_compile test/estacion_fortaleza_web.py`.
