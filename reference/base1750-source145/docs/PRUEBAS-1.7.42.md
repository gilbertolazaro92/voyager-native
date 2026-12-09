# VOYAGER 1.7.42 · Pruebas del cofre F0

## Cambio

El estado restante de cada cofre de fortaleza se persiste inmediatamente tras cada extracción. Al reabrir, solo aparecen los objetos que aún estaban dentro; la munición que no cabe en la recámara y los materiales que no caben en el inventario permanecen en el cofre. Al vaciarlo, el cofre queda marcado como abierto y no vuelve a generar botín.

## Verificación automatizada

- Extracción parcial y reapertura: el montón conservado mantiene la cantidad exacta; lo retirado no reaparece.
- Recámara llena: no se retira munición y esta sigue en el cofre al reabrir.
- Inventario lleno: el material permanece; al liberar espacio se puede retirar y completar el cofre.
- Al completar la extracción, el cofre queda registrado como abierto.
- Se mantienen las pruebas existentes de los vigías independientes, proyectiles enemigos visibles y móviles, explosiones y drops persistentes de 1–3 unidades.

Comandos ejecutados: `npm run build`, `npm run check` y `npm test`.
