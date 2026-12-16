# Referencias: contratos y datos, no un segundo estado del proyecto

El estado vigente está en `active-version.json` (prioridad y metadatos) y en el último cierre de código; los pendientes, en el informe EM250 `../documentacion/REPORTE-MEDIDAS-PENDIENTES-VOYAGER-EM250-0.215.0.md`. (El informe consolidado ESTADO-216 y su plan se retiraron en la limpieza posterior a ronda233; siguen en el historial Git.)

## Contratos conservados

- `GRAPHICS-OPTIMIZATIONS-1757.md`: índice de los contratos gráficos.
- `BACKGROUND-CACHE-206.md`, `FLORA-INDEX-207.md`, `FLORA-FALLBACK-209.md`: invalidación, orden, márgenes y memoria.
- `GRAPHICS-DIAGNOSTICS-208.md`: alcance CPU/Host, no GPUtime.
- `GRAPHICS-EFFECTS-210.md`, `PRESENTATION-PACING-211.md`, `WORLD-RESOLUTION-212.md`: preferencias, paso/presentación, FBO opcional y adaptación.
- `CLASSIC-RENDER-CONTEXT-213.md`, `CLASSIC-EFFECTS-214.md`, `CLASSIC-RESOLUTION-215.md`: consumidores App clásicos.
- `COLUMN-PROXIMITY-216.md`: atraque y jardines; no índice de aves.
- `SOLAR-LOW-LIGHT-128.md`: reglas solares Host, no implementación solarApp.
- `CIERRE-LIGERO.md` y `CIERRE-PLANTILLA.md`: uso público del script local de cierre.

Se compactaron los contratos para retirar listas de pendientes y planesQA superados. Las versiones originales se recuperan desde `ronda-216`; los cierres no se reescribieron. El número del contrato identifica su origen, no la versión global vigente.

## Datos originales y evidencias

Los subdirectorios de fuentes originales, deltas, inventariosJSON, ZIP de fixtures y corpus se mantienen sin cambios: algunos tests y restauradores dependen de rutas/hashes exactos. Sus README/notas originales no son órdenes nuevas ni certificaciones del port. No se podan por llevar un número antiguo.

La presencia de un corpus o informe no significa que se haya ejecutado de nuevo. Algunos corpus históricos están ausentes o incompletos; usar los límites del reporte, no regenerarlos para atribuirse su QA anterior.

Restauración offline137→1750→1756→1757 y recuperación del bundle: instrucciones actuales en el apartado10 del reporte principal. Ninguna referencia requiere JavaScript en ejecución del juego nativo.
