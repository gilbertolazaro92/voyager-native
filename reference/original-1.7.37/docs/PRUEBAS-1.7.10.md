# Pruebas 1.7.10 · Clics del banco

## Corrección

Las filas de interruptor que dibujaba `renderBanco` no incluían `actionIndex`. El camino de entrada (`updateBanco`) entregaba ese valor a `runBanco`, por lo que el clic izquierdo no tenía una acción. Cada fila ahora registra el índice real del interruptor; las filas de pie conservan los índices de Listo y Quitar todo.

El foco de navegación se calcula por el orden de las filas realmente visibles, de modo que el teclado sigue funcionando si el panel recorta opciones en pantallas bajas.

## Regresión automatizada

La prueba de humo abre el menú oculto, activa y desactiva por clic izquierdo el interruptor «Picado de bloques ×1,5», y comprueba después que «Quitar todo» y «Listo» aún funcionan. Se mantiene el acceso secreto de cinco clics rápidos/toques sobre la nave, sólo en la portada.

## Resultado

`npm run check`, `npm run build` y `npm test` completados. Suite completa: `TODAS LAS PRUEBAS PASARON`.
