# Contextos de fondo206 — adaptación nativa parcial del bloque52

> Contrato técnico de la implementación indicada, conservado por sus reglas e invariantes. Estado global y pendientes vigentes: [reporte216](../ESTADO-IMPLEMENTACION-Y-CONTINUIDAD-216.md). Las listas de QA y pendientes originales se consultan en Git `ronda-216:reference/BACKGROUND-CACHE-206.md`, no son instrucciones de ejecución sobre HEAD.

## Producto
`JourneyBackground` usa `JourneyBiomeContext`: elimina el Strata temporal y las asignaciones del mezclador. Misma ventana circular radio8, recorrido inclusivo, acumulación en orden de primera aparición, ordenación estable y peso final que205. Diez acumuladores locales; validación completa de IDs en consultas estáticas y contenido nuevo. `JourneyEnvironment::climate` recibe el mismo mezclador estático sin cambiar su dueño ni su campo meteorológico.

La entrada privada retiene hasta2048 valores de bioma, ancho y foco envuelto. Comparación completa por bytes de los enums enteros, no hash ni dirección: detecta cambios in-place del mismo tamaño, reemplazo de colección y reutilización del asignador. Se valida antes de indexar y se publica después de calcular. Exactitud de foco, sin cuantización. El coste de comprobar contenido sigue siendo O(columnas); no se afirma búsqueda O(1). El contenido idéntico ya validado no necesita otro barrido de IDs.

`JourneySkyRows` retiene112 coloresRGBA, uno por fila lógica de4px del viewport674×445. Clave exacta de dos biomas, peso, luz diurna y fundido espacial. Conserva la última fila de altura4, interpolación y redondeo originales y no guarda estrellas, cámara, reloj ni geometríaGL. Las estrellas siguen en su paso original. Se generan todos los colores antes de invocar el sink; una excepción al emitir no publica filas parciales.

Memoria adicional de objetos CPU64:8248+504=8752bytes por fondo, sin heap en caminos válidos del mezclador ni de filas, incluso fríos. Bandas/frames/panorama/cuerpos celestes anteriores se reutilizan sin duplicar. Stats añadidos sólo lectura. No cambios de modelo, State/Strata/App, simulación, calidad, resoluciones, formatos, entradas ni contenido guardado.

## Evidencia y alcance vigente

Evidencia histórica de esta implementación: `cierres/RONDA-206.md` y QA preservada cuando esté disponible. El contrato no sustituye los resultados ejecutados ni certifica hardware físico. No repetir cierres ni sus runners pre-cierre sobre el árbol actual. Estado acumulado hasta216 y exclusiones: reporte principal.
