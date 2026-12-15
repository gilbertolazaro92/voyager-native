# Contextos de dibujo de la ruta clásica — ronda213

## Integración52/53 real, sin nuevos controles
`SceneArt`, consumidor deAppclásico, usa `ClassicFloraView` y `ClassicSkyRows` de `classic_render_context.hpp`. No se cambian main.cpp, App/State, owners, formatos, economía, simulación, controles, arte, preferencias, presets ni resoluciones. Es un bloque de optimización de las rutas efectivamente utilizadas, no una API sin consumidor. No introduce selectorSDL: OpenGL sigue vigente.

### Vegetación visible
Reutiliza **FloraSpatialIndex**207/209; no se duplica el índice. Dos instancias derivadas porSceneArt, para árboles y plantas. Query circular con márgenes **100** y **24** respectivamente: son los márgenes **literales deApp212**, no los520 deHost. Se conservan shortest-wrap `wrapDelta`, recorte inclusivo, orden original, cortes, crecimiento, y, especie, bosque, raíces, viento, redondeo y claves de imágenes por índice. Mundos estrechos siguen su comportamiento clásico: no se añaden copias deHost/Web ni se corrigen otras diferencias visuales dentro de esta optimización.

Índice porvaloresx/anchomundo/cantidad; detecta append, erase, reorder y sustitución de vectores/in-place sin identidad de punteros. Cambios cut/y/growth se leen vivos sin reconstrucción innecesaria. Misma invalidación de sprites ya existente, no se ocultan con el índice problemas ajenos de caché poríndice. `tryCandidates` captura exclusivamente bad_alloc del query/build: vuelve al recorrido completo **antes de ese recorrido**, nunca captura callbacks ni repite dibujos ya emitidos. El fallo del query de plantas no repite los árboles anteriores. No se cambia la selección de herramientas ni búsquedas de siembra, aves, atraque o generación.

Memoria poríndice: coordenadas4B+índice size_t porentidad, candidatos hasta otro size_t porentidad, offsets hasta65536buckets y cursor temporal enrebuild. Máximo1000000entidades según contrato207. No hay copias del modelo. La validación completa dex sigue siendoO(N)ligera: no afirmar complejidadO(1), ni FPS a partir de candidatos. Estadísticas sólo deconsulta vía contexts SceneArt.

### Cielo clásico exacto
Caché fija de512coloresRGB (objeto1600B enCPU64), una entrada poraltura lógica, biomix a/b/t exactos yday.light exacto, sin cuantizar. Alturas1..2048; fuera de ellas se usa `background::sky`original completo, sin crecer memoria. La altura lógica realApp está actualmente entre150y360 porzoom75..180. No se confunde con la resolución interna ni drawable físico.

Sólo guarda el gradiente opaco. Ancho de emisión, cameraY, atmósfera, número/posición/alfa deestrellas y parámetros restantes son vivos; cambiar ancho no exige reconstruir colores. Cada pasada emite los mismos rectángulos con última fila de4 aun si excede alto, igual que212. Publicación completa antes del sink, ceroheap frío/caliente/cambiado. Excepción del sink se propaga sinreplay. No cachea brilloWeb orbital inexistente, ni pausa estrellas/meteorología/reloj.

## QA elegida
Matriz completa por consumidorcompartidoSceneArt/App, aunque dueños ymain se conservan byteidénticos. Runner `tools/check-classic213.py` audita los demás src/tests/assets contra `ronda-212`4d8d9d385e7e3ab05288d1842784bb2e86134044 antes de probar.

- CPU64/O2, i686AtomSSE2 yASanUBSanLSan: oráculo de `background::sky`212 sinmodificar,1350comandos-frame×coldhot;1800recorridos decolecciones comparados con bucles planos independientes; narrow/seams/umbrales±100/24/zoom/cut/y/phase/append/erase/reorder/relocation;17posiciones deallocation fallida yrecuperación/noheap/exception callbacks sinreplay. RegresiónUI203CPU literal yfixtures201congelados enlas3arquitecturas.
- SDLGL1.4software: sky+foliage deSceneArt212 literales extraídos ensubclasequeheredahelpers sinmodificar,72framesRGBA (dosmundos×seispresets×tresresoluciones/zooms×fríocaliente), terreno/fondo/raíces/viento/seam/edicionesincluidos. Appreal36rendersdepresets/resoluciones,contextosconsumidos, modelo/clock/drawinmutables,F5manual ycoldloadexacto. RegresiónUI203SDL literal.
- Entradas reales completas: baselineApp212 conmain ySceneArt212 literales yrestoheaders auditados iguales salvoidentidadversion;18paresdecapturas (seispresets×tresresoluciones) enprocesosfrescos congelados,cuadrocompletoexacto. Entry211interactivo yresolution203interactive literales cubrenAppinput/config/reinicio yQAHost/Manager0updates.
- Mediciónaislada:1000consultas/6000árboles+6000plantas,cinco paresalternados CPUO2, incluye validar/reconstruirconsultas, no sóloiterarvectorpreparado. MediciónAppcompleto:cinco paresdeprocesosalternados,calidad1/480×272/cap0/modelocongelado,GL1.4single-threadllvmpipe,1scalentamiento+1smedido;informeCPUdraw+Swap, noFPSfísicos. Resultados sólo enlogs/cierre, no garantía de ganancia global.

## Límites
Adaptación parcial52/53 en otra ruta nativa, no porttotalWeb. Opciones51 deefectos/escala/adaptación deAppclásico/portada, corrección56App conidentidadsolarreal, otros55 yartearco52 siguen pendientes. No AppSDL32/SAN, hardwareEM250/GMA950/musl/FPS/audio o mandofísicos/campañaWeb. Sin jugable,ZIP niDrive porrutina. Las capturas/evidencias deQA no son una compilación distribuida.
