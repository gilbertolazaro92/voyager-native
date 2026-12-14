# Índice circular de vegetación207 — bloques53 y equivalentes nativos55

## Integración
`FloraSpatialIndex` conserva valores x y listas planas de índices originales en buckets horizontales de aproximadamente128px, hasta65536buckets y1000000entidades. No guarda direcciones ni copias de entidades. Las consultas incluyen buckets vecinos conservadores, ordenan los candidatos por índice original y mantienen los filtros finales vivos. Ventanas que abarcan toda la circunferencia y listas menores de32 usan todos los índices: no pierden copias en mundos estrechos ni crean duplicados.

`JourneyVisual::habitatImage` consulta árboles con margen520 y plantas con24, sin cambiar wrappedCopies, filtro vertical, roots, redondeo, sprites, orden ni viento. Crecimiento, tala, y, especie yforest se leen del modelo actual. La caché sólo depende de valoresx, cantidad yanchomundo; detecta reemplazos, reordenaciones, append/erase y ediciones in-place. Una lista nueva con idénticasx puede reutilizar el índice porque éste sólo almacena posiciones de elementos, nunca su identidad.

`ecology::Tool::point` usa candidatos para árboles±100 y plantas±12. Mantiene el recorrido INVERSO y la prueba de píxeles original: el nativo selecciona el último solapado, no se sustituye por la regla nearest/primer empate de otraAPIWeb. `surface::tool` reutiliza estos índices para socavación: mismos filtros de columna/fila, orden, capacidad de mochila, premios y banderas. Ambas consultas falibles se completan antes de cortar o añadir material. La firma anterior sin índice sigue válida con recorrido literal completo.

No existe treeNear() nativo con contrato igual alWeb: no se añade una API huérfana para afirmar paridad. Búsquedas de siembra, generación, aves y atraque conservan sus reglas y no se presentan como aceleradas. Se cubren render53 y selección/soporte de vegetación usados por herramienta, equivalentes parciales55; no todo55 global ni Appclásico indexado.

## Memoria, invalidación y coste
Reconstrucción staged antes de publicar. Fallos del asignador en coordenadas/offsets/items/cursor/query no envenenan el índice; la consulta no se marca lista hasta terminar. Validaciones acotan geometría y tamaño. CPU64:coordenadas4B+índice8B por entidad, candidatos hasta8B adicionales por entidad, offsets8B porbucket, y cursor temporal durante construcción. Noheap en consulta caliente idéntica, capacidad de candidatos reutilizable. La validación completa dex sigue siendo O(N) ligero porconsulta: no se afirma O(1), tampoco se confía en punteros, revisiones inexistentes o hashes con colisiones.

## QA y medición
`tools/check-flora207.py focused DESTINO_NUEVO`: oráculos literales desdeGit206 fijado081b58112130db1267d67e8f206603d9c7dace2d. Namespace antiguo de ecology/tool renombrado; habitatImage literal hereda los helpers intactos actuales. No regeneración de resultados esperados desde el nuevo índice. CPU64/O2, i686AtomSSE2 yASan/UBSan/LSan verifican inclusividad/costuras/anchos/límites, consultas ordenadas sin duplicados, mutación/reemplazo, cortes/crecimiento/replantado real con consumo de semilla, empates nativos yloot con mochila llena. InyecciónOOM recorre la reconstrucción ylas dos consultas antes desocavar. Comparación de comandos usa conteo ydigest bitexacto de geometría/color contra el recorrido206.

SDL:Host206 con sólo tipoVisual sustituido por el compositor de vegetación206; mismo contextoGL1.4, fases reales, mundo jardín, tres resoluciones, pausa/frío/caliente, igualdadRGBA y modelo/disco intactos. Humo203:guardar/cargar/F5/AUTO/legacy/Selene/dispositivosvirtuales yCPU203. Sinrelajar tests antiguos. Runner exige fuentes/referencias sinmutaciones deQA.

Benchaislado:cinco muestras alternadas,3000consultas/6000entidades, estático ymóvil. Incluye validación dex yconstrucción de candidatos, no sólo iteración ya filtrada. El índice usa buckets conservadores, por eso candidatos no equivale a visibles finales. Framecompleto:cinco pares alternos de20frames, glFinish yllvmpipe. Sólo logs oficiales identifican tiempos finales; no prometer FPS físicos por un microbenchmark.

## Límites y evidencia
Resultados finales: `cierres/RONDA-207.md`; evidencia persistida posterior en `/home/user/qa207`. No se probaron hardwareEM250/GMA950, SDL32SAN, mando/audio físicos ni campañaWeb completa. No cambia formatos, State, Strata, simulación, calidad por defecto, resoluciones o contenido de partidas. Sinpaquete/subidaDrive. Restan opciones51, diagnóstico54, equivalencias52/56 pendientes de auditoría yotros consumidores55 si las mediciones justifican adaptarlos.
