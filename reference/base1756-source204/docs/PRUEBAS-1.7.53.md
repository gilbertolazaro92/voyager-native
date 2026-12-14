# VOYAGER 1.7.53 · Índice espacial de vegetación

## Cambio

Los pases de árboles y plantas consultan sectores horizontales de 128 píxeles mediante un índice circular reutilizable. Después mantienen los chequeos previos de tala, alcance exacto de cámara, forma de copa y dibujo. Los candidatos se vuelven a ordenar por su índice en la lista original para conservar exactamente el solapamiento visual.

El índice se reconstruye si cambia el arreglo, el ancho del planeta o la cantidad de elementos (por ejemplo, al plantar). El estado de tala y el crecimiento no obligan a reconstruirlo porque no mueven los objetos.

## Pruebas

- Para varias cámaras, anchos de vista, márgenes y el límite circular, se compara la lista visible final con el recorrido lineal anterior.
- Se comprueba que el orden permanece igual, que se incorporan árboles/plántulas añadidos y que una vista acotada consulta una fracción de la lista total.
- `npm run check` y `npm test` pasan.

No se midieron FPS ni tiempo de frame en un dispositivo. La prueba automatizada confirma equivalencia de selección/orden y reducción del conjunto candidato; no cuantifica por sí misma la mejora real de rendimiento.
