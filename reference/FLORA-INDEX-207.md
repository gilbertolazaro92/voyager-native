# Índice circular de vegetación207 — bloques53 y equivalentes nativos55

> Contrato técnico de la implementación indicada, conservado por sus reglas e invariantes. Estado global y pendientes vigentes: [reporte216](../ESTADO-IMPLEMENTACION-Y-CONTINUIDAD-216.md). Las listas de QA y pendientes originales se consultan en Git `ronda-216:reference/FLORA-INDEX-207.md`, no son instrucciones de ejecución sobre HEAD.

## Integración
`FloraSpatialIndex` conserva valores x y listas planas de índices originales en buckets horizontales de aproximadamente128px, hasta65536buckets y1000000entidades. No guarda direcciones ni copias de entidades. Las consultas incluyen buckets vecinos conservadores, ordenan los candidatos por índice original y mantienen los filtros finales vivos. Ventanas que abarcan toda la circunferencia y listas menores de32 usan todos los índices: no pierden copias en mundos estrechos ni crean duplicados.

`JourneyVisual::habitatImage` consulta árboles con margen520 y plantas con24, sin cambiar wrappedCopies, filtro vertical, roots, redondeo, sprites, orden ni viento. Crecimiento, tala, y, especie yforest se leen del modelo actual. La caché sólo depende de valoresx, cantidad yanchomundo; detecta reemplazos, reordenaciones, append/erase y ediciones in-place. Una lista nueva con idénticasx puede reutilizar el índice porque éste sólo almacena posiciones de elementos, nunca su identidad.

`ecology::Tool::point` usa candidatos para árboles±100 y plantas±12. Mantiene el recorrido INVERSO y la prueba de píxeles original: el nativo selecciona el último solapado, no se sustituye por la regla nearest/primer empate de otraAPIWeb. `surface::tool` reutiliza estos índices para socavación: mismos filtros de columna/fila, orden, capacidad de mochila, premios y banderas. Ambas consultas falibles se completan antes de cortar o añadir material. La firma anterior sin índice sigue válida con recorrido literal completo.

No existe treeNear() nativo con contrato igual alWeb: no se añade una API huérfana para afirmar paridad. El índice207 cubre renderHost y selección/soporte de herramienta. App adopta render53 en213; atraque y jardines usan una máscara distinta en216. Siembra directa, generación y aves no quedan aceleradas por este contrato.

## Evidencia y alcance vigente

Evidencia histórica de esta implementación: `cierres/RONDA-207.md` y QA preservada cuando esté disponible. El contrato no sustituye los resultados ejecutados ni certifica hardware físico. No repetir cierres ni sus runners pre-cierre sobre el árbol actual. Estado acumulado hasta216 y exclusiones: reporte principal.
