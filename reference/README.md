# Referencias: contratos y datos, no un segundo estado del proyecto

El estado vigente está en `active-version.json` (prioridad y metadatos) y en el último manifiesto de `../rounds/`; la narrativa de rondas vive en el historial Git (`ronda-*`). El informe EM250 (0.215.0, anotado contra 0.216.0) se retiró en la ronda-252; sigue disponible en el historial Git.

## Contratos conservados

- `GRAPHICS-OPTIMIZATIONS-1757.md`: índice de los contratos gráficos.
- `BACKGROUND-CACHE-206.md`, `FLORA-INDEX-207.md`, `FLORA-FALLBACK-209.md`: invalidación, orden, márgenes y memoria.
- `GRAPHICS-DIAGNOSTICS-208.md`: alcance CPU/Host, no GPUtime.
- `GRAPHICS-EFFECTS-210.md`, `PRESENTATION-PACING-211.md`, `WORLD-RESOLUTION-212.md`: preferencias, paso/presentación, FBO opcional y adaptación.
- `CLASSIC-RENDER-CONTEXT-213.md`, `CLASSIC-EFFECTS-214.md`, `CLASSIC-RESOLUTION-215.md`: consumidores App clásicos.
- `COLUMN-PROXIMITY-216.md`: atraque y jardines; no índice de aves.
- `SOLAR-LOW-LIGHT-128.md`: reglas solares Host, no implementación solarApp.

Se compactaron los contratos para retirar listas de pendientes y planes QA superados. Las versiones originales se recuperan desde `ronda-216`; los cierres no se reescribieron. El número del contrato identifica su origen, no la versión global vigente. Las referencias a `cierres/` o `documentacion/` que aparezcan en estos contratos son históricas: esos directorios se retiraron en la ronda-252; su contenido vive en el historial Git y en `../rounds/*.json`.

## Datos originales y evidencias

Los subdirectorios de fuentes originales, deltas, inventarios JSON, ZIP de fixtures y corpus se mantienen sin cambios: algunos tests y restauradores dependen de rutas/hashes exactos. Sus README/notas originales no son órdenes nuevas ni certificaciones del port. No se podan por llevar un número antiguo.

- `BASE-181-DELTA-235.json`, `BASE-182-DELTA-252.json`, `BASE-184-DELTA-273.json`: manifiestos de conmutación de base (…→1.8.1→1.8.2→1.8.4) con hashes SHA-256 por fichero. `active-version.json` es la fuente de verdad de la base vigente (**1.8.4**, tag v1.8.4, commit `77324049…`).
- `base181-source235/` (1.8.1) y `base182-source252/` (1.8.2) se conservan como historia de las conmutaciones de base (los contratos de audio/atribución referencian esos árboles byte a byte; LICENSE y AUDIO-CREDITS son idénticos en 1.8.4). `base184-source273/` (1.8.4) es el snapshot curado de la base vigente.

La presencia de un corpus o informe no significa que se haya ejecutado de nuevo. Algunos corpus históricos están ausentes o incompletos; usar los límites del reporte, no regenerarlos para atribuirse su QA anterior.

Restauración offline 137→1750→1756→1757 y recuperación del bundle: instrucciones en el historial Git (apartado 10 del informe EM250 retirado). Ninguna referencia requiere JavaScript en ejecución del juego nativo.
