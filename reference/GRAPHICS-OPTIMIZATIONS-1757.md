# Gráficos — índice técnico

La narrativa histórica de la implementación gráfica vive en el historial Git (la ronda-252 retiró `cierres/` y el informe EM250 de `documentacion/`). Este índice no mantiene otra lista acumulativa de pendientes.

| Contrato | Implementación que no debe duplicarse |
|---|---|
|206|Contexto de mezcla y112filas de cielo Host; cachés de fondo anteriores conservadas|
|207/209|Índice circular Host/herramienta/soporte, orden y fallback exacto ante bad_alloc|
|208|Diagnóstico opt-in Host: seis timersCPU×240, percentiles y contadores reales; terminal|
|210|Nueve efectos independientes Host, perfil/preferencias fuera de partidas|
|211|Límites30/45/60/ilimitado; scheduling Host/gestorSTEP60Hz|
|212|Mundo Host raster50–400%, adaptaciónOFF de fábrica, FBOEXT/fallback|
|213|Vegetación/cielo App con márgenes y comportamiento propios|
|214|Nueve efectos App, configuración desde portada; no efectosCanvas de su arte|
|215|Raster/adaptaciónApp, HUD a resolución interna elegida, no a escala adicional del mundo|
|216|Ocupación por columna de atraque y restauración de jardines; efímera y acotada|
|128|Solar y baja luz diurna Host; no corrección solarApp completa|

Archivos técnicos con esos números, en esta carpeta. No confundir una tablaconstexpr con una asignaciónWeb repetida ni cachear arco orbital sin arte nativo consumidor.

## Informe EM250 (retirado del árbol en la ronda-252)

El informe `documentacion/REPORTE-MEDIDAS-PENDIENTES-VOYAGER-EM250-0.215.0.md` (anotado contra 0.216.0) fue retirado del árbol en la ronda-252; su contenido está íntegro en el historial Git. Los candidatos que materializaron (panorama por tejas, aves55, claves y caches acotadas) están implementados en las rondas 217–233; todo lo demás queda para rondas propias si algún día se audita de nuevo. Nada del informe se incorpora por el hecho de portar su documentación.

Comparaciones de imagen y modelo, memoria acotada, OOM exacto, RNG/simulación/guardados intactos. Sin bajar calidad/defaults o congelar animaciones. Mesa no certificaFPS/GMA950. Escalas y efectos opcionales no sustituyen optimizar trabajo repetido. El candidato scissor195 fue rechazado por diferenciasRGBA; no reintroducirlo como mejora ya validada.
