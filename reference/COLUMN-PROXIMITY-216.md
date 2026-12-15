# Proximidad por columnas216 — adaptación parcial55

## Consumidores reales y reglas conservadas
`ship::berth`: antes construía `std::set<int>` de columnas de árboles vivos y realizaba161×14 búsquedas logarítmicas durante cada búsqueda de atraque. Ahora la pertenencia se calcula con una máscara efímera de1bit por columna. Se preservan los161candidatos en su orden original, las14muestras de superficie, reservas/habitación/ruinas/baliza, expresiones de coste, comparaciones estrictas, desempates y posición circular final. No cambia el plan de vuelo ni el punto guardado de una nave estacionada.

`cultivation::install`: restauración/validación por lotes del jardín original, consumida por los cargadores de superficie y guardados. La copia `next` y toda validación preceden a publicación. La máscara se construye una vez para un lote de almenos2árboles y se marca después de cada append exitoso; así también detecta ocupación añadida durante el lote. Para0/1plantado no hay máscara. Los árboles naturales originales, geometría/variante determinista, fases/relojes y orden quedan exactos. El jardín final sigue publicándose por swap único; un fallo previo deja intacto el vector recibido.

La función pública `cultivation::candidate` conserva firma y recorrido directo; `plant`, crecimiento, captura y formatos son los mismos. No se introduce una API global `treeNear` con empates ajenos al nativo ni una caché retenida que pueda quedar obsoleta tras plantar, talar, compactar, editar o cargar otro mundo.

## Fronteras y memoria
`FloraColumns216` vive sólo durante esa llamada/lote. No retiene punteros, identidad de modelo, revisiones, hashes ni metadatos en State. Cualquier colección reemplazada o editada se vuelve a leer al empezar el próximo lote. La pertenencia de atraque usa exactamente `int(floor(t.x/16.))`; la siembra usa exactamente `int(t.x/TILE)`, distinto para valores negativos cercanos a cero. Las coordenadas externas NO se envuelven al indexar: sólo las columnas válidas consultables importan, igual que los antiguos recorridos.

Una asignación opcional de `ceil(cols/64)` palabrasuint64, máximo1048576columnas/131072B. El mundo vacío de árboles no asigna máscara en atraque. Fallo `bad_alloc` o columnas fuera de presupuesto deja la máscara no disponible y activa el recorrido original de pertenencia sobre todos los árboles vivos. Este fallback no necesita heap; no implica que una futura asignación obligatoria del juego deba tener éxito. No se capturan excepciones de generación/validación/append ni se repiten mutaciones.

Construcción O(N+C/64), consultas O(1), carga dejardín O(G logG + N + C/64 + G) más copias/creación de árboles, en lugar de explorar todos los naturales/plantados en cada candidato. No se promete mejora en todos los casos pequeños o mundos muy dispersos: inicializar la máscara tiene coste y sustituye la estructura sólo dentro de este presupuesto. Se evita construirla para jardines de0/1, y no se altera la siembra directa de un único árbol.

## Validación reproducible
`tools/check-proximity216.py`: extrae desdeGit `ronda-215` los dos headers completos, cambia sólo namespaces para obtener kernels independientes literales215; no genera resultados esperados desde la máscara216. Extrae todo src215 para comparar App completo con la misma identidad visible216 a ambos lados, sin normalizar arte/posiciones.

CPU64/i686/SAN planificados: oráculo independiente de pertenencia en ambas reglas con columnas1..1048576, árboles0/1/31/32/79/777, cortes, negativos, fuera de rango, marcas y noheap tras construcción;150pares deatraque con reservas/costuras/empates,25lotes dejardín yrechazos/rollback,70posiciones de fallos deasignación y prueba explícita de laasignación opcional. Planetas generados5tipos×3semillas ymutaciones/reordenación al mismo tamaño; fallback real deatraque sobrecota. Siembra directa/consumo/ocupación/compactación cotejados contra215. Regresión CPU203 literal conNative/Journey201 verificados.

SDL/App planificados: test histórico `cultivation_game_tests.cpp` sin modificar (plantar,3fases,guardar/cargar,cortar/replantar/soporte,GL), regresiónHostUI203 literal (guardar/cargar/F5/AUTO/legacy/Selene),18pares de capturasApp215/216 en6presets×3resoluciones y2pares portada/intro, más recorrido interactivo resolución203. Éxitos y conteos efectivos sólo en cierre/logs oficiales; esta lista no sustituye la ejecución.

Medición CPUaislada O2 con5pares alternados:6000árboles/8192columnas,100búsquedas deatraque y8restauraciones de1500árboles por muestra, incluyendo construcción, validación ycopias, sin excluir el coste del nuevo índice. El benchmark no es FPS ni una medición global de carga de campaña. No se alteran corpus históricos ni se descargan referencias por rutina.

## Límites
No completa55: aves, resto deproximidad y siembra directa no acelerados. Sin solar56App, artearco52, selectorSDL ni cambio de backend. Arte/defaults/tresres/entrada/RNG/simulación/partidas/fortalezasF0/oleadas conservados. NoGPUfísicaEM250/GMA950/FPS,musl,SDL32SAN,audio-mandofísicos ni campañaWeb completa. No nuevas entregas/ZIP/Drive por cerrar esta ronda.
