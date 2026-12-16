# Evidencia histórica de rondas

Los cierres son registros inmutables de cambios y pruebas en su contexto, **no el estado vigente ni una cola de pendientes**. No se editaron durante la depuración documental.

- Estado vigente y continuación: `../reference/active-version.json` (prioridad) y el último cierre de código (`RONDA-233.md`).
- El informe consolidado del corte216 y su plan se retiraron en la limpieza posterior a ronda233; se conservan en el historial Git (`ronda-216`/`ronda-233`). El informe EM250 vigente: `../documentacion/REPORTE-MEDIDAS-PENDIENTES-VOYAGER-EM250-0.215.0.md`.

«Sin Drive/jugable» en un cierre se refiere a esa ronda; no niega operaciones de entrega posteriores. Fechas/rutas de caché se conservan como registro, sin prometer que el scratch exista todavía. Los formatos/funciones pendientes de un cierre anterior pueden haberse implementado después.

No volver a ejecutar un cierre ya terminado ni reemplazar etiquetas. Los planesJSON conservados son entradas históricas de QA. Para reproducir una ronda antigua, usar su tag y sus dependencias declaradas; no lanzar indiscriminadamente su runner sobre HEAD.
