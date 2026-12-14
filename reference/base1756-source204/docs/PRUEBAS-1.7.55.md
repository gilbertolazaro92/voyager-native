# VOYAGER 1.7.55 · Consultas de proximidad de árboles

## Cambio

`Planet.treeNear()` ahora usa el índice por columna para inspeccionar celdas próximas, conservando la medida de distancia circular y el desempate según el orden original del arreglo. `treesInColumn()` comparte el índice. Árboles sembrados se insertan en el mismo bucket; si la colección se sustituye o su longitud cambia, el índice se reconstruye antes de consultar.

## Regresión

La prueba compara la respuesta indexada con la búsqueda lineal anterior en múltiples posiciones, radios, posiciones fuera del rango y alrededor del cierre circular. Incluye árboles talados, empates, nuevas entradas y sustitución del arreglo. También verifica mediante los contadores `vegetation.treeNear.candidates` y `vegetation.treeNear.total` del perfilador que una consulta local examina menos candidatos que el total.

`npm run build`, `npm run check` y `npm test` pasan.

No se modificó la generación del mundo, el orden de dibujo ni el estado persistente. No se midieron FPS ni se ejecutó en un móvil; el contador de candidatos demuestra reducción del trabajo de búsqueda en la prueba sintética, no una ganancia de tiempo real.
