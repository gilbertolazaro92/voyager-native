# Pruebas 1.7.8 · Tala visible

## Corrección

`drawBreakingTree` dibujaba las dos mitades del árbol en coordenadas locales sin trasladar el contexto a la posición visible del árbol. La tala marcaba el objeto como talado y la animación sí avanzaba, pero quedaba fuera de su ubicación, por lo que no se veía sobre el árbol golpeado.

Ambos fragmentos ahora trasladan el contexto a `(x, base)` antes de aplicar recortes y rotaciones. Se reutilizan los dibujos existentes; la copa se mueve hacia el lado del golpe. Persistencia, botín, caída y economía no cambian.

## Regresión automatizada

La prueba crea una tala activa para un árbol, captura las traslaciones del contexto y confirma que las dos mitades parten de la posición real `(40, 80)`. También sigue vigente la prueba de ciclo de la animación (`beginTreeBreak`, dibujo dentro del intervalo de 0,48 s, retirada visual al terminar y marca persistente `talado`).

## Resultado

`npm run check`, `npm run build` y `npm test` completados. Suite completa: `TODAS LAS PRUEBAS PASARON`.
