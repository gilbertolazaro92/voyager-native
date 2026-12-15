# Fallback exacto del índice opcional209

> Contrato técnico de la implementación indicada, conservado por sus reglas e invariantes. Estado global y pendientes vigentes: [reporte216](../ESTADO-IMPLEMENTACION-Y-CONTINUIDAD-216.md). Las listas de QA y pendientes originales se consultan en Git `ronda-216:reference/FLORA-FALLBACK-209.md`, no son instrucciones de ejecución sobre HEAD.

## Hallazgo de integración y corrección
Revisión posterior207/208: surface::tool excava el tile antes de llamar aecology::undermine. Preparar las dos consultas del índice antes de cortar árboles/premiar evita una mutación parcial dentro deundermine, pero NO hace rollback del terreno ya excavado por el llamador. Un bad_alloc nuevo enelíndice no debe interrumpir el trabajo original después decortar terreno. No se reescriben cierres207/208 paraocultar ese límite.

`FloraSpatialIndex::tryCandidates` captura EXCLUSIVAMENTE std::bad_alloc al preparar la consulta ydevuelve nullptr. Los consumidores interpretan nullptr como recorrer la colección completa enelorden original. Se integra enrender deárboles/plantas, point deherramienta (ordeninverso) ysocavación (ordenascendente). El camino estricto candidates sigue existiendo paraQA/llamadores que quieran elerror. Límites/validacionesmalformadas siguen rechazándose, no se silencian.

La consulta acaba ANTES deemitir elprimercomando/cortar/premiar. No se captura ninguna excepción de lossinks después deempezar salida; por tanto no se duplica un sprite, elbotín ni un fragmento si elcallback lanza bad_alloc. El fallback no reserva memoria, no aproxima geometría, no reduce calidad, no cambia filtros/empates ni modifica cantidades. Puede volver al coste lineal antiguo bajo presión dememoria; la caché se reconstruye yrecupera alvolver adisponer deella.

Stats añaden fallbacks yreflejan candidatos=total dela colección actual durante elfallback, no lacolección anterior retenida. Elprofiler208 conserva así sus gauges correctos. No se toca GL, State, Strata, App, archivos deguardado, simulación, configuración oinput. No se promete tolerancia alOOM de otras rutas dearte originales o deldriver.

## Evidencia y alcance vigente

Evidencia histórica de esta implementación: `cierres/RONDA-209.md` y QA preservada cuando esté disponible. El contrato no sustituye los resultados ejecutados ni certifica hardware físico. No repetir cierres ni sus runners pre-cierre sobre el árbol actual. Estado acumulado hasta216 y exclusiones: reporte principal.
