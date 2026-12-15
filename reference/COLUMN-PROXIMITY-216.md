# Proximidad por columnas216 — adaptación parcial55

> Contrato técnico de la implementación indicada, conservado por sus reglas e invariantes. Estado global y pendientes vigentes: [reporte216](../ESTADO-IMPLEMENTACION-Y-CONTINUIDAD-216.md). Las listas de QA y pendientes originales se consultan en Git `ronda-216:reference/COLUMN-PROXIMITY-216.md`, no son instrucciones de ejecución sobre HEAD.

## Consumidores reales y reglas conservadas
`ship::berth`: antes construía `std::set<int>` de columnas de árboles vivos y realizaba161×14 búsquedas logarítmicas durante cada búsqueda de atraque. Ahora la pertenencia se calcula con una máscara efímera de1bit por columna. Se preservan los161candidatos en su orden original, las14muestras de superficie, reservas/habitación/ruinas/baliza, expresiones de coste, comparaciones estrictas, desempates y posición circular final. No cambia el plan de vuelo ni el punto guardado de una nave estacionada.

`cultivation::install`: restauración/validación por lotes del jardín original, consumida por los cargadores de superficie y guardados. La copia `next` y toda validación preceden a publicación. La máscara se construye una vez para un lote de almenos2árboles y se marca después de cada append exitoso; así también detecta ocupación añadida durante el lote. Para0/1plantado no hay máscara. Los árboles naturales originales, geometría/variante determinista, fases/relojes y orden quedan exactos. El jardín final sigue publicándose por swap único; un fallo previo deja intacto el vector recibido.

La función pública `cultivation::candidate` conserva firma y recorrido directo; `plant`, crecimiento, captura y formatos son los mismos. No se introduce una API global `treeNear` con empates ajenos al nativo ni una caché retenida que pueda quedar obsoleta tras plantar, talar, compactar, editar o cargar otro mundo.

## Fronteras y memoria
`FloraColumns216` vive sólo durante esa llamada/lote. No retiene punteros, identidad de modelo, revisiones, hashes ni metadatos en State. Cualquier colección reemplazada o editada se vuelve a leer al empezar el próximo lote. La pertenencia de atraque usa exactamente `int(floor(t.x/16.))`; la siembra usa exactamente `int(t.x/TILE)`, distinto para valores negativos cercanos a cero. Las coordenadas externas NO se envuelven al indexar: sólo las columnas válidas consultables importan, igual que los antiguos recorridos.

Una asignación opcional de `ceil(cols/64)` palabrasuint64, máximo1048576columnas/131072B. El mundo vacío de árboles no asigna máscara en atraque. Fallo `bad_alloc` o columnas fuera de presupuesto deja la máscara no disponible y activa el recorrido original de pertenencia sobre todos los árboles vivos. Este fallback no necesita heap; no implica que una futura asignación obligatoria del juego deba tener éxito. No se capturan excepciones de generación/validación/append ni se repiten mutaciones.

Construcción O(N+C/64), consultas O(1), carga dejardín O(G logG + N + C/64 + G) más copias/creación de árboles, en lugar de explorar todos los naturales/plantados en cada candidato. No se promete mejora en todos los casos pequeños o mundos muy dispersos: inicializar la máscara tiene coste y sustituye la estructura sólo dentro de este presupuesto. Se evita construirla para jardines de0/1, y no se altera la siembra directa de un único árbol.

## Evidencia y alcance vigente

Evidencia histórica de esta implementación: `cierres/RONDA-216.md` y QA preservada cuando esté disponible. El contrato no sustituye los resultados ejecutados ni certifica hardware físico. No repetir cierres ni sus runners pre-cierre sobre el árbol actual. Estado acumulado hasta216 y exclusiones: reporte principal.
