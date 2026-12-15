# Inventario y prioridad gráfica — bases1.7.51–1.7.57

## Orden expresa posterior a ronda205
El usuario pregunta si están localizadas las optimizaciones gráficas de las últimas bases y pide implementarlas ya como prioridad. **Optimización gráfica pasa a primera prioridad**, sustituyendo la orden anterior de contenido antes de optimización. El inventario por sí solo no implementó render. Ronda206 añade la adaptación parcial de contextos indicada abajo; no equivale a todos los bloques.

Fuente: clasificación verificada BASE-MIGRATION-1756-204.md y notas originales consolidadas `base1757-source205/docs/IMPLEMENTACION-1.7.37-1.7.57.md`. Código completo original reconstruible offline con `tools/restore-base1757.py NEW_DEST`; no necesita descargar otra vez. El subset1756 retirado se recupera con `tools/restore-reference204.py NEW_DEST` si se necesita aislar la referencia anterior.

| Base | Bloque localizado | Archivos originales principales | Estado nativo216 / comprobación pendiente |
|---|---|---|---|
|1.7.51|Perfil gráfico independiente, controles de efectos y resolución; límite de presentación30/45/60/ilimitado y calidad adaptativa optativa|src/core/effects.js, src/core/engine.js, src/game/settings_panel.js, src/main.js|Parcial210: nueve efectos independientes en pausaHost, perfil cacheado/persistencia separada/defaults209 exactos. Limites30/45/60/ilimitado integrados211 enApp/Host/gestor con actualizacion independiente. Escala interna real/adaptativoHost/gestor integrados212; EfectosAppclásico integrados214 con F2 y perfil210; Escala/adaptativoAppclásico integrados215, HUD conserva raster interno y100/OFF default; arte Canvasportada separado. No reintroducir640×360 ni cambiar simulación/entrada. Consultar dudas de nuevos controles/comportamiento.|
|1.7.52|Reutilizar perfil gráfico, filas geométricas de arco planetario y contextos auxiliares de horizonte|src/core/effects.js, src/core/renderer.js, src/game/land_horizon.js, src/game/render.js|Perfil nativoconstexpr más perfil efectivo cacheado210, bandas/frames/panorama ytexturas existentes; contexto/filascielo206. Auditoría208:arco orbitalWeb aún sinarte nativo, no caché sinconsumidor. Noport52global.|
|1.7.53|Buckets circulares para candidatos visibles de árboles y plantas, manteniendo orden original|src/game/vegetation.js, src/game/render.js|Integrado207 en JourneyVisual::habitatImage: buckets circulares, márgenes520/24, orden y filtros originales, invalidación por valoresx/cantidad/ancho. Appclásico indexado213 víaSceneArt conservando sus márgenes100/24 yshortest-wrap. Ver FLORA-INDEX-207.md yCLASSIC-RENDER-CONTEXT-213.md.|
|1.7.54|Perfilador opcional, ventana240muestras, p95/p99, métricas de render/Strata/candidatos|src/core/diagnostics.js y puntos de medición de engine/render/land_strata|Integrado208 enHost:optin VOYAGER_DIAGNOSTICS=1,6timers×240/p95p99, contadores reales terrain/mix/sky/vegetacion/pixels, APIstart/pause/reset/snapshot yterminalLinux. NoAppglobal ni tiemposGPU/Stratahitmissinventados.|
|1.7.55|Índices por columna para treeNear/treesInColumn y actualización tras plantar/talar/sustituir colecciones|src/game/world.js, src/game/vegetation.js|Parcial207:Toolpoint ysoportealsocavar usan candidatos, conservando selección INVERSA nativa, loot ysiembra/compacción posteriores. Noexiste treeNear nativo igual alWeb.216aceleraatraque yrestauraciónporlotesdejardines; siembradirecta yaves conservansusrutas. No cambiar empates nativos para copiar otraAPI.|
|1.7.56|Haz de linterna también en LowLightSurface diurna, misma oclusión|src/game/headlamp_art.js|Auditoría208:JourneySolarLight/LightingGL ya usaLowLightSurface paralens+hazconoclusión. Appclásico aúnsinintegraciónsolarcompartida nihazdiurno; NOcerrado56global. Ver GRAPHICS-DIAGNOSTICS-208.md.|
|1.7.57|Lema bilingüe de portada|src/game/texts.js|Hecho205. No introduce otro bloque de rendimiento.|

## Orden de implementación inmediata
1. Auditar e integrar cachés/contextos52 que falten en las rutas realmente utilizadas. Comparar comandos/píxeles contra205 y medir frío/caliente, invalidación y memoria acotada.
2. Índice circular de render53 con orden estable, márgenes y conservación de copias en costura/mundos estrechos; invalidaciones y cambios de colección demostrados.
3. Índices de proximidad55, con oráculos independientes y pruebas de tala/replantación/empates/recarga. Separar de53 si cambia lógica o riesgo de persistencia.
4. Medición acotada54 según necesidad para localizar el siguiente coste. No retrasar pruebas de rendimiento esperando una API completa.
5. Completar opciones51 y eventual adaptación automática en bloque explícito, sin reducir calidad por defecto ni saltar simulación. Preguntar sólo dudas de diseño/lógica concretas, no volver a pedir autorización general para optimizar.
6. Auditar corrección56, separada de cualquier promesa de velocidad.

## Infraestructura nativa que ya existe y debe reutilizarse
JourneyBackground conserva bandas/frames/panorama; JourneySky conserva imágenes de cuerpos; JourneyVisual conserva sprites; JourneyTerrainGL usa atlas y batching. Rondas193–195 añadieron batching y camino de alfa; no trasladar literalmente CanvasWeb ni afirmar que todo lo reciente falta. El candidato scissor195 fue rechazado por diferenciasRGBA y NO debe reintroducirse sin resolverlas. FPS196 sigue siendo medición real trasSwap.

## Criterios de aceptación
Prioridad a optimizaciones que mantengan calidad e imagen. Elegir plan206 antes de editar producto, QA proporcional con comparación independiente contra205, frío/caliente, cambios de planeta/calidad/cámara, recarga y memoria/invalidación. Sanitizadores/i686 cuando el cambio afecte memoria o índices; SDL/GL real cuando cambie render. Guardados y resolución aprobada intactos. Medir por separado CPUaislada yframecompleto; Mesa no certifica FPS de EM250/GMA950. No prometer porcentajes de mejora antes de medir. Sin jugable/ZIP/Drive por rutina y retirar sólo ejecutables temporales propios después de conservar evidencias.

Esta lista localiza todos los bloques documentados51–57. No sustituye una auditoría exhaustiva de cada función ni prueba que estén todos integrados. Contenido, miniaturas y resto de interfaz pasan a segundo plano; F0/fortalezas/oleadas siguen aplazados y S0 ordinaria incluida.

## Adaptación206
`JourneyBackground`: mezcla sinStrata temporal/heap, caché1entrada porvalores completos/ancho/foco y112filasRGBA porbiomix/luz/fundido exactos. Mezclador estático también consumido porclima. Bandas/frames/cuerpos anteriores intactos; ≤10KiB extra porHost. Contrato `BACKGROUND-CACHE-206.md`, resultados en cierre206. Adaptación parcial52, no perfil/arcoWeb completo. Próximos53/55 siguen sin implementar.

## Adaptación207
Render53 yselección/socavación55 indexados con contenido dex comprobado ysin cambiar filtros/art/loot. Otros consumidores55 yAppclásico no indexados. Ver FLORA-INDEX-207.md y cierre207. Prioridad siguiente:auditoría52/56 ydiagnóstico54; opciones51 requieren bloque propio sin cambiar defaults ni simulación.

## Diagnóstico y auditoría208
54adaptadoHost optin conCPUsubmit separado deGPU/FPS;52/56 auditadosporfunción ypendientes delimitados. No confundir tablasconstexpr conobjetosWeb asignados, nioptimizararcoWeb inexistente enelrendernativo. Quedan51, Appclásico53/56 yotrosconsumidores55; no afirmar que toda la lista está terminada.

## Robustez209
Índicesderender/hit/soporte vuelvenalrecorridooriginal sibad_allocimpideconsulta; sinomitirniaproximar, ni capturar/repetircallbacksyainiciados. Corrigeelriesgodeintroducirunfallodespuésdeexcavarporunacachéopcional. FLORA-FALLBACK-209.md delimitaQAyelcontratoOOMnuevo. No completaopciones51 niotrosbloquespendientes.

## Efectos independientes210
Nueve opciones reales de dibujo en pausaHost y preferencias separadas, herencia209 exacta, perfil sinheap/cacheadoporvalores y rasterdeterreno invalidado por variantes. Meteorología0 conserva velo y no cambia step/RNG. Ver GRAPHICS-EFFECTS-210.md. Adaptación parcial51/perfil52, no cierre global: faltan45/ilimitado, escala interna/adaptativo y rutaAppclásica/portada, otros55 y56App.

## Presentación211
Limites persistentes30/45/60/ilimitado, guardia0sin división, deadline sincatchup yentryHost/gestorSTEP60Hz/cap.05/máx3 independiente deldibujo. Appacumuladorliteral210; QAframes/probeHostManager0updates. ContadorFPSgestortrasSwap ycrucetaajustescorregida. Ver PRESENTATION-PACING-211.md. Siguen escala interna0.5–4/adaptativo optin, efectosApp/portada, otros55/App53/56 y52arco. No promesaFPS/hardware.

## Resolución y adaptación212
51Host incluye escala raster real0.5–4 y adaptación opt-in,HUDnativo, fallbackEXT/recursos explícito y100%bypasssin cambiar defaults. Consumido también porHostdelgestor; noequivalenteAppclásico/portada, no selectorSDL. ControlCPUdraw+Swap noGPUtime, sin promesaFPS. Ver WORLD-RESOLUTION-212.md; quedan opcionesApp/portada, otros55/App53/56 y arco52sinartesnativos.

## Contextos clásicos213
SceneArt/Appclásico adopta selecciónvisible53 conFloraSpatialIndex207/209 yfallbackexacto, máscachegradienteopaco52 de512RGB/1entrada/estrellasvivas. No main/State/owners/config/formatos modificados. Matrizelegidacompletaporconsumidorcompartido. Seconservan comportamiento/píxeles212, incluidosmárgenes yshortest-wrap propiosdeApp. Ver CLASSIC-RENDER-CONTEXT-213.md. No aceleraotros55 niintegraopciones51/solar56App, no arcoWeb.

## Efectos clásicos214 — preferencias del mundo

F2 → Gráficos → Efectos permite ajustar nueve opciones de dibujo, también desde portada para la próxima partida: nubes, horizonte, estrellas, límite de partículas meteorológicas, variantes de terreno, halo solar, viento visual, resplandor de lava y mezcla del horizonte. Flechas izquierda/derecha reducen/aumentan; Enter, ratón o A activan; teclado y mando recorren todos los controles. Restablecer y elegir un preset (incluidas teclas1–6) eliminan las excepciones. Bilingüe ES/EN.

Reutiliza `JourneyGraphics210` y el perfil global `graphics-effects.txt`, fuera de partidas. PRESET conserva exactamente la imagen nativa213, incluidas las diferencias de viento App/Host. Cambia sólo dibujo; no generación, RNG, física ni formatos. El límite meteorológico no crea partículas adicionales: como máximo dibuja las ya existentes (array160). Portada permite configurar el mundo, no modifica su arte Canvas ni la introducción. Escala/adaptaciónApp y solar56 continúan pendientes. Contrato `reference/CLASSIC-EFFECTS-214.md`; QA efectiva en `cierres/RONDA-214.md` al cerrar. Sin nuevo jugable/ZIP/Drive ni promesaFPS.

## Render clásico215 — escala del mundo y adaptación opcional

F2 → Gráficos → Render mundo: escala50–400%, adaptaciónOFF por defecto, dimensiones/estado efectivos, reset100/OFF y reintento. Reutiliza FBOEXT/política212 intactos y `render-presentation.txt` global separado de partidas. Mundo realmente rasterizado a otra resolución, HUD a la resolución interna elegida sin esa escala extra; zoom/ventana/cámara/entrada no cambian. FaltaEXT/recursos: fallback nativo explícito. 100% conserva imagen214 y no crea recursos opcionales. Adaptación aprende sólo del CPUrender+present+Swap elegible, sin promesaFPS ni cambio de simulación/RNG. Portada configura el mundo, pero su arte y la intro no se escalan. Contrato `reference/CLASSIC-RESOLUTION-215.md`; resultados efectivos en `cierres/RONDA-215.md` al cerrar. Solar56App/otros55/arco52 pendientes. El jugable214i686 entregado no incluye215; sin nuevo jugable/ZIP/Drive rutinario.

## Proximidad216 — atraque y restauración de jardines

Bloque55: ocupación efímera por columna para las2254consultas de obstáculos de cada búsqueda de atraque y para restaurar lotes de árboles plantados. Una máscara de1bit/columna (máximo128KiB, sin estado retenido) conserva las reglas distintas de floor delatraque y truncado dela siembra, sin envolver coordenadas externas. La búsqueda conserva orden, reservas, coste y desempates215. El jardín se valida y prepara antes de publicar; su máscara se actualiza sólo en ese lote. Ante falta de memoria o cota excedida, recorrido completo exacto sin asignaciones opcionales. La siembra directa, semilla, crecimiento, talas, RNG, arte, simulación y formatos no cambian. Contrato `reference/COLUMN-PROXIMITY-216.md`; QA ylímites en `cierres/RONDA-216.md` al cerrar. No mejoraFPSglobal prometida, ni nuevosíndices paraaves/atraquevuelo continuo; solar56App yartearco52 siguen pendientes. Sinjugable/ZIP/Drive rutinarios.

