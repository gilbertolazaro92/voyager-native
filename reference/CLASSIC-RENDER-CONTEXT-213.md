# Contextos de dibujo de la ruta clásica — ronda213

> Contrato técnico de la implementación indicada, conservado por sus reglas e invariantes. Estado global y pendientes vigentes: [reporte216](../ESTADO-IMPLEMENTACION-Y-CONTINUIDAD-216.md). Las listas de QA y pendientes originales se consultan en Git `ronda-216:reference/CLASSIC-RENDER-CONTEXT-213.md`, no son instrucciones de ejecución sobre HEAD.

## Integración52/53 real, sin nuevos controles
`SceneArt`, consumidor deAppclásico, usa `ClassicFloraView` y `ClassicSkyRows` de `classic_render_context.hpp`. La integración213 no cambió main.cpp, App/State, owners, formatos, economía, simulación, controles, arte, preferencias, presets ni resoluciones. Es un bloque de optimización de las rutas efectivamente utilizadas, no una API sin consumidor. No introduce selectorSDL: OpenGL sigue vigente.

### Vegetación visible
Reutiliza **FloraSpatialIndex**207/209; no se duplica el índice. Dos instancias derivadas porSceneArt, para árboles y plantas. Query circular con márgenes **100** y **24** respectivamente: son los márgenes **literales deApp212**, no los520 deHost. Se conservan shortest-wrap `wrapDelta`, recorte inclusivo, orden original, cortes, crecimiento, y, especie, bosque, raíces, viento, redondeo y claves de imágenes por índice. Mundos estrechos siguen su comportamiento clásico: no se añaden copias deHost/Web ni se corrigen otras diferencias visuales dentro de esta optimización.

Índice porvaloresx/anchomundo/cantidad; detecta append, erase, reorder y sustitución de vectores/in-place sin identidad de punteros. Cambios cut/y/growth se leen vivos sin reconstrucción innecesaria. Misma invalidación de sprites ya existente, no se ocultan con el índice problemas ajenos de caché poríndice. `tryCandidates` captura exclusivamente bad_alloc del query/build: vuelve al recorrido completo **antes de ese recorrido**, nunca captura callbacks ni repite dibujos ya emitidos. El fallo del query de plantas no repite los árboles anteriores. No se cambia la selección de herramientas ni búsquedas de siembra, aves, atraque o generación.

Memoria poríndice: coordenadas4B+índice size_t porentidad, candidatos hasta otro size_t porentidad, offsets hasta65536buckets y cursor temporal enrebuild. Máximo1000000entidades según contrato207. No hay copias del modelo. La validación completa dex sigue siendoO(N)ligera: no afirmar complejidadO(1), ni FPS a partir de candidatos. Estadísticas sólo deconsulta vía contexts SceneArt.

### Cielo clásico exacto
Caché fija de512coloresRGB (objeto1600B enCPU64), una entrada poraltura lógica, biomix a/b/t exactos yday.light exacto, sin cuantizar. Alturas1..2048; fuera de ellas se usa `background::sky`original completo, sin crecer memoria. La altura lógica realApp está actualmente entre150y360 porzoom75..180. No se confunde con la resolución interna ni drawable físico.

Sólo guarda el gradiente opaco. Ancho de emisión, cameraY, atmósfera, número/posición/alfa deestrellas y parámetros restantes son vivos; cambiar ancho no exige reconstruir colores. Cada pasada emite los mismos rectángulos con última fila de4 aun si excede alto, igual que212. Publicación completa antes del sink, ceroheap frío/caliente/cambiado. Excepción del sink se propaga sinreplay. No cachea brilloWeb orbital inexistente, ni pausa estrellas/meteorología/reloj.

## Evidencia y alcance vigente

Evidencia histórica de esta implementación: `cierres/RONDA-213.md` y QA preservada cuando esté disponible. El contrato no sustituye los resultados ejecutados ni certifica hardware físico. No repetir cierres ni sus runners pre-cierre sobre el árbol actual. Estado acumulado hasta216 y exclusiones: reporte principal.
