# Copas dinámicas137 — contrato135

## Unidad funcional y límites

Plan `rounds/000135-canopy.json` escrito ANTES de producto. Se integra el arte de brisa ya existente de botany::Library en los consumidores reales JourneyVisual (árboles vivos) y JourneyHarvestGL (tala manual y árboles retirados al socavar). No es una nueva simulación de vegetación ni un módulo preparatorio. Sin cambios en tree_art.hpp, selección, kernel, App, Strata, Journey, economía o formatos.

JourneyHost entrega a ambos el MISMO reloj actual de superficie y el MISMO wind del dueño meteorológico actual, también en Return ya llegado. Vuelo histórico anterior al dueño ground carece de Weather: se entrega calma explícita0, no viento inventado desde un seno/reloj ni un segundo RNG. El reloj sigue siendo el retenido existente. Dibujar no avanza tiempo, viento, partículas ni semillas.

La regla original: abs(wind)>7 y floor(time*2+variant*9)%4==1. Sólo roble/abeto de fases1/2 disponen de imagen alternativa; cactus, plántulasfase0 y árbolesfallback no duplican imagen. Brisa cambia mechones de color: NO rota ni desplaza tronco/raíces y NO modifica la máscara de selección. Algunas imágenes alternativas de plantones pueden ser visualmente idénticas al reposo: seleccionar un wind raster no garantiza por sí solo un píxel distinto.

Caídas: cada una de las dos secciones129 utiliza la imagen completa ACTUAL con el mismo tiempo/viento que los árboles vivos, no una captura congelada al cortar. Recortes, transformaciones, raíces, alfa y vida0.48s permanecen intactos. No se cambia tala/drop ni socavado; árboles cut guardados sin evento nuevo no reaparecen ni reproducen caídas.

## Caché y estado

El campo reservado de la clave privada FloraKey ahora incluye únicamente el bit de brisa normalizado. Tiempo y amplitud de viento NUNCA entran en la clave. Claves previas de dimensiones, fase, variante, forest y clase árbol/planta siguen separadas. Se mantiene límite64LRU compartido con plantas; biblioteca de originales finita≤48. Dos estados calientes se reutilizan sin asignaciones de memoria. Bosques con mucha diversidad pueden tener más reconstrucciones, pero no crecimiento sin límite por fotograma. No se promete rendimientoAtom medido.

Las estadísticas nuevas son diagnósticos de presentación: consultas de brisa, reconstrucciones, entradasLRU y tiempo/viento entregados a vivos/caídas; no son fuente de simulación ni datos guardados. Pausa/redraw/resize mantienen los mismos píxeles lógicos y entradas de dueño. Reload mantiene terreno/recursos/reloj guardados, pero Weather es transitorio y se reinicia según contrato nativo existente: la copa se recalcula en calma, NO restaura viento antiguo desde una caché. Un Host nuevo tampoco serializa copas/caídas.

## Oráculo y QA

`tools/oracle-canopy135.cjs` ejecuta land_flora/vegetation originales1.7.37 desde subset129 ya conservado, sin otra copia de fuentes. Sólo añade export de library para resetear caché entre muestras independientes, como QA histórico de árboles. Canvas build-time fijado en @napi-rs/canvas1.2.1 según package-lock; `npm ci --ignore-scripts` si no está instalado. Nada de JavaScript/Canvas en el juego nativo.

Corpus nuevo `reference/canopy137-135`:10080comandos canopy (especies/fases/variantes/fronteras±7/tiempo negativo y1e12/forest),324casos de raster escalado×2estados y sus máscaras estáticas;252verificaciones de que ambas secciones de caída originales reciben la misma copa actual. SHA de cada original cotejado contra inventario126 y regeneración en scratch nuevo byteexacta. Raster: alpha exacto, RGB exacto salvo tolerancia histórica cactus≤2RGB8 (NO ampliada); máscaras de selección exactas. Esto no afirma paridad global de navegador.

CPU: selección/destinos versus original, escalado/cache versus originales y botany existente, máscaras estáticas, LRU64/plantas/fallback, ceroalloc tras calentamiento y no replaycut. SDL/GL1.4: píxeles vivos y unión de secciones a edad0exactos al raster actual, caída intermedia real, ambos sentidos/fases, restauraciónGL. Host real: viento alcanzado por ticks normales, soporte excavado, Return con seis mejoras pagadas (fixture133sinmodificar), pausa/foco/redraw/resize/F5/UIreload/nuevoHost y rama histórica sinWeather. Regresiones de tala129/socavado133/capacidad/plantas130/controles123/viaje118; CPU133 y música134 preservados.

QA proporcional de render privado, no matriz completa por rutina. No probado: Appcompleto, i686/sanitizadores, hardwareAtom/GMA950/FPS, audio/mando físicos, paridadglobal137 ni partidasWeb137. Fortalezas/oleadas/F0 siguen aplazados, estacionesnormales/S0 incluidas. Sin nuevoZIP/Drive/jugable; único cierre≤15líneas por herramienta en `cierres/RONDA-135.md`.
