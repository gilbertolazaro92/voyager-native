# Diagnóstico gráfico208 y auditoría de pendientes51–56

## Uso real en el Host
Activación optativa desde la terminalLinux que ejecuta el lanzador:

```sh
VOYAGER_DIAGNOSTICS=1 ./jugar.sh
```

Sólo el valor exacto1 activa el diagnóstico; por defecto permanece apagado. Se aplica al Host de expedición, tanto si entra desde el gestor como mediante opcionesJourney. No instrumenta la portada ni Appclásico. No añade consola, aviso, leyenda, atajo de teclado o HUD al juego, no guarda preferencia yno modifica configuración/partidas. Informa cada240 llamadasdraw completadas yuna última ventana parcial al destruir elHost. Los procesos sin render no reciben un informe de FPS ficticio.

API nativa de desarrollo: `host.diagnostics208().start()`, `.pause()`, `.disable()`, `.reset()`, `.snapshot()` y `.report(ostream)`. Pausar conserva muestras; reset limpia anillos/contadores sin modificar el estado enabled/paused. Snapshot es una copia independiente yno escribe disco. Guardas empezadas antes de reset/pause/restart no insertan muestras atrasadas; las llamadas que salen por excepción no se cuentan como completadas.

## Métricas y coste
Seis temporizadores independientes, cada uno con240 doubles recientes: actualización completaHost, envío de render, fondo, terreno, vegetación e iluminación. Percentiles p50/p95/p99 nearest-rank, media ymáximo sobre la ventana; total acumulado por temporizador. Incluye actualizaciónHost (entradas, escena yeventual IO), NO afirma aislar el paso mecánico fijo de simulación. Los tiempos de render son CPU de envío, sin introducir glFinish ni esperas GPU. No son GPU ni FPS físicos yno sustituyen el contadorFPS trasSwap ya existente.

Contadores reales expuestos por los consumidores: batches/quads, páginas/campos/construcciones/invalidaciones del caché nativo de terreno, aciertos/construcciones del contexto de biomas yfilas del cielo, candidatos/total deárboles/plantas ydimensiones/píxeles drawable. LógicoUI960×540 ymundo674×445 se distinguen del framebuffer real. Vegetación se marca actual sólo si se dibujó esa ruta; en otras fases no recicla candidatos deotroplaneta. Construcciones/invalidaciones pueden conservar acumulados de un caché anterior: sus nombres no implican coste exclusivo del frameactual. No se inventan contadores hit/miss deStrata: el nativo no los publica.

ObjetoCPU64:11816bytes porHost, memoria fija; no asignaciones deheap enrecord/Scope/snapshot. Scope apagado no consulta steady_clock, acumula ni imprime; sólo comprueba estado yfrontera de excepción. Ordenar240valores se hace alconsultar/informar, no alinsertar muestras. Informar en terminal tiene coste optativo yseñal explícita; fallos de salida no deben romper el juego. Sin calidadadaptativa oculta, cuantización, saltos de simulación ni cambios GL.

## Verificación208
Runner `tools/check-diagnostics208.py focused DESTINO_NUEVO`: CPU64/i686AtomSSE2/ASanUBSanLSan para ventana240, percentiles exactos, pause/reset/epoch, noheap, validación, copia desnapshot, salida apagada yoptin1. Host literal207 delcommit2bb6f3936ebdc3a896397ad638f3731205f9a452, sólo clase renombrada para comparación independiente. MismoGL1.4/Mesa: píxeles completos iguales con diagnósticoapagado/activo/pausado ylas tres resoluciones, gauges reales, temporizadoresdelosconsumidores ymodelo/disco intactos.

Humo utiliza el MISMO arnés compilado/cotejado: inicia envoptin, F5 real, reanudación fría delregistro completo,241redraw sin avanzar estado/disco, impresión periódica yúltimo informe parcial; sin duplicar toda la regresión203 ya ejecutada inmediatamente en207. No se relajan históricos. Resultados finales: `cierres/RONDA-208.md`; evidencia persistida después en `/home/user/qa208`. Nohardware/FPS/GPU/audio-mando físicos niSDL32SAN.

## Auditoría concreta52 — no duplicar caches ni inventar arte
Referencia1757 restaurada offline yverificada763archivos, sin ejecutar juegoWeb: `src/core/effects.js::GraphicsSettings.getPreset()` memoiza un objeto creado dinámicamente. En nativo `src/quality.hpp::qualities` son seis objetosconstexpr: no existe esa asignación repetida que eliminar. Futuras opciones individuales51 necesitarán invalidación propia, no una caché duplicada ahora.

`src/game/land_horizon.js` conserva imágenes/buffers/contextosCanvas. En nativo JourneyBackground ya conserva bandas, dosframes ypanorama desde121; JourneySky imágenes decuerpos yJourneyClouds sus cachés. Contexto demezcla y112filas exactas añadidos206 cubren otra ruta real. Canvas.getContext no existe jugando enC++.

`src/game/render.js::spaceArcRows(R,topY)` cachea geometría dearco orbital generada pordrawSpace. ElHost nativo actual hace fundido espacial/estrellas, pero NO dibuja ese arcoWeb. No hay un bucleequivalente de arco que pueda optimizarse sin añadir primero arte nuevo ycambiar imagen. Se mantiene pendiente esa implementación visual, no se añade caché sinconsumidor ni se declara paridad52completa.

## Auditoría56 — límite real de la corrección
JourneySolarLight::area admite LowLightSurface diurna; JourneyLightingGL::draw habilita el haz para cualquierárea distinta deNone con casco/visibilidadválidos, usando el mismo renderer ray-clipped para cuevas/noche/tenue. No necesita un segundo parche dehaz. La cobertura128 ylasregresionesHost posteriores son históricas, no una nueva certificación exhaustiva56.

Appclásico conserva lighting::Area{None,Cave,SurfaceNight}, lampArea() ydrawHelmet dentro de la rama nocturna. No tiene aún la adaptación solar compartida completa deJourney parafactorsegúnorigen; por ello56 NO está terminado globalmente. Corregirlo requiere planconAppdueñocompartido yQA correspondiente, no añadir una condición aislada inventando luz o identidad.

## Lo que falta para terminar todas
51: controles independientes originales, fpsCap30/45/60/ilimitado yadaptativo optativo; el nativo sólo ofrece el conjunto previo de presets/resoluciones/zoom/fps30/60. Resolución internaWeb0.5–4× no se puede confundir con las tres resoluciones aprobadas deventana ni conzoom; requiere adaptación explícita delrendererGL1.4, no unvalor inerte. No se habilita ni reduce calidad por defecto.

53: integrado207 enrenderHost; Appclásico todavía recorre colecciones. 55: selección de herramienta ysoportealsocavar indexados207; siembra/aves/atraque/generación siguen sus búsquedas originales. No existe una API treeNear nativa idéntica aWeb yno se declara acelerada por añadir una función sinconsumidor. 54: presente208 enHost, con métricas nativas equivalentes disponibles, noAPIJavaScriptglobal niinstrumentaciónAppcompleta. El cierre de207/208 no equivale a terminar todos esos pendientes.
