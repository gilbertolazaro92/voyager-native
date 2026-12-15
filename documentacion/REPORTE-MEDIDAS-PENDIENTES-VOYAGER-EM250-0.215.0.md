> **REVISIÓN DE ESTADO SOBRE EL PROYECTO ACTUAL — fuentes0.216.0 / base1.7.57 PARCIAL.**
> Este documento sustituye al informe de optimización anterior. El original recibido se conserva íntegro en su texto y orden, con este encabezado, una tabla y notas de estado añadidas; no es una nueva implementación. Las instrucciones de programar describen trabajo futuro, no trabajo ejecutado al incorporar el documento. No retroceder a215: el código vigente sigue siendo216 (`ronda-216`, `a4fb3cfc8b82ad2413aa914bde08221f2beed7bd`).
> **Etiquetas:** YA IMPLEMENTADO = consumidor real existente; PARCIAL = parte reutilizable existente, pero no la medida completa; PENDIENTE = solución propuesta no implementada; CONDICIONAL = sólo después de medir. Las notas se basan en inspección del código y QA histórica identificada, no en una compilación o benchmark físico nuevos.

### Estado contrastado de las medidas

| Apartado | Estado en216 | Qué está hecho y qué falta |
|---|---|---|
|§3, sistemas existentes|**YA IMPLEMENTADO**|BatchingJourney, atlas/páginas, contextos/cachés, vegetación, CabinCompositor, diagnóstico e independencia de presentación. Conservar; no rehacer. Son infraestructura existente, no cierre deP0/P1.|
|§4.1, EVA/herramienta App|**PENDIENTE**|Hay caché de pose seca y contador `evaUploads`; falta invalidación ambiental local completa que evite reconstrucciones/subidas por puntero no nulo.|
|§4.2, EVA Journey|**PENDIENTE**|**YA IMPLEMENTADO:** `Sprite::set` no rehace spans si dimensiones/bytes coinciden. No evita generar primero el raster; faltan caché de cuerpo/mano e instrumentación específicas.|
|§4.3, nave Journey|**PENDIENTE**|**YA IMPLEMENTADO:** caché por clave y CabinCompositor. Faltan clave fija, separación estática/dinámica y camino sin copia/rotación reutilizable.|
|§4.4, terreno|**PARCIAL; núcleo pendiente**|**YA IMPLEMENTADO:** atlas,128páginas, revisión por slot y subida sólo si su revisión difiere. Faltan revisiones locales del modelo y evitar comparaciones/invalidaciones globales.|
|§5.1, panorama Journey|**PENDIENTE**|Bandas y dosframes cacheados ya existen; no está el nuevo camino por capas/actualización parcial que evita recomponer con cámara.|
|§5.2, panorama App|**PENDIENTE**|DosPanoramaFrame y almacenamiento reutilizado ya existen; falta el cambio propuesto de composición/subida por movimiento.|
|§5.3, llamas|**PENDIENTE**|`roots`/`air` siguen consultando entorno por coordenadas; no está la nueva reutilización por celda.|
|§5.4, glGetError|**PENDIENTE de medir/decidir**|Siguen comprobaciones porframe. No se han retirado ni condicionado como optimización.|
|§6.1, clavesJourney|**PENDIENTE**|`shipKey`, `actorKey` y claves temporales siguen siendo vectores.|
|§6.2, temporales|**PARCIAL / CONDICIONAL**|Hay arrays/buffers/batches y cachés existentes; no una eliminación global de asignaciones ni la reutilización nueva de todos losRaster propuestos.|
|§6.3, vértices|**CONDICIONAL, no implementado como cambio nuevo**|El batchJourney conservaGL_DOUBLE; no convertir formatos sin equivalencia y medición.|
|§6.4, límites/OOM|**PARCIAL**|**YA IMPLEMENTADO:** límites de cachés y fallback deFloraSpatialIndex209/213;216 tiene máscara efímera acotada con fallback. No supone cubrirOOM/telemetría de toda futura caché.|
|§6.5, SIMD/hilos|**CONDICIONAL, no implementado como optimización nueva**|SSE2 ya es objetivo de compilación; no equivale aSIMD manual ni a multihilo del renderer.|
|§7.1/7.2, herramientas de medida|**YA IMPLEMENTADO**|`hardware::Report`/`Metrics`, diagnósticoHost208 opt-in, seis timersCPU×240 y contadores existentes. Faltan los contadores nuevos específicos enumerados cuando se necesiten.|
|§7.3–7.6, medición física|**PENDIENTE de ejecución**|Flags/rutas de informe ya existen; no se recompiló ni midió216 enEM250 al revisar este documento.|
|§10, fases0–5|**NO COMPLETADAS como campaña de optimización**|Herramientas/base parcial existen; no hay baseline físico ni nuevos resultados de estas fases.|

**216 fuera de la listaP0/P1:** ocupación por columna para atraque y restauración de jardines **YA IMPLEMENTADA**, con pruebas de la ronda216. No es caché deEVA, revisiones locales de terreno ni optimización de panoramas y no completa esas medidas.

**Alcance de los datos históricos:** cierres208/209/211–216 y el reporte consolidado del proyecto; sin certificación físicaEM250/GMA950, FPS, audio/mando físicos o campañaWeb completa. Esta incorporación sólo valida documentos, enlaces, hashes e integridad del paquete.

---

# ESPECIFICACIÓN DE OPTIMIZACIÓN PENDIENTE
# Voyager Native 0.215.0 — eMachines EM250

**Documento destinado a:** una IA programadora que modificará el código C++ del proyecto.  
**Código base:** `voyager-native-0.215.0-proyecto.zip`, versión 0.215.0 / base 1.7.57.  
**Equipo objetivo:** eMachines EM250, Intel Atom N270 a 1,60 GHz, Intel GMA 950, Linux x86 de 32 bits.  
**Motor:** C++17, SDL2 y OpenGL de funciones fijas.  
**Objetivo:** reducir el trabajo de CPU por fotograma, rasterizaciones repetidas, copias de memoria, invalidaciones amplias y transferencias de texturas que no sean necesarias, conservando la calidad visual actual.

---

## 0. ORDEN PRINCIPAL PARA LA IA IMPLEMENTADORA

Trabaja sobre el código fuente de Voyager Native 0.215.0 indicado en este documento. El propósito no es rediseñar el motor ni crear una versión gráfica reducida, sino aplicar optimizaciones internas, localizadas y medibles.

Debes seguir este procedimiento:

1. Abrir y estudiar el código fuente real antes de editar. No asumir que una optimización está ausente o presente sólo por su descripción en este informe.
2. Localizar las funciones exactas, sus consumidores, las estructuras de datos que modifican y los puntos donde se invalidan sus resultados.
3. Medir el coste actual usando los diagnósticos ya incluidos en el proyecto. Añadir contadores sólo cuando falte información necesaria.
4. Implementar una sola mejora por etapa, con una ruta de referencia para comparar el resultado anterior y el nuevo.
5. Demostrar equivalencia visual y funcional antes de conservar cada cambio.
6. Compilar para i686 y ejecutar las pruebas adecuadas al subsistema afectado.
7. Informar separadamente las mediciones en un PC de desarrollo, con Mesa/software, y las mediciones físicas realizadas en la GMA 950. No usar un resultado como sustituto del otro.

**Regla absoluta:** no reducir la calidad visual para conseguir rendimiento. No quitar luces, sombras, reflejos, agua, lava, escarcha, vegetación, partículas, niebla, nubes, estrellas, capas del fondo, detalles de vehículos ni animaciones. No cambiar los valores predeterminados de calidad, resolución, zoom o presentación.

Las mejoras deben conservar el resultado del renderizador, no sólo una apariencia aproximada. Para las rutas de rasterización CPU, exigir igualdad RGBA exacta. Para OpenGL, comparar framebuffer en el mismo equipo, controlador, contexto y resolución, además de verificar el estado GL.

---

## 1. HARDWARE OBJETIVO Y RESTRICCIONES

### 1.1 Perfil del equipo

- Procesador: Intel Atom N270, 1,60 GHz, x86 de 32 bits.
- Gráficos: Intel GMA 950 integrada.
- Memoria y controlador: medir sus valores en el portátil; no asumir una cantidad de RAM ni una versión de Mesa concreta.
- Objetivo binario: i686 con SSE2.
- Sistema previsto: Linux de 32 bits.

El N270 tiene recursos de CPU limitados. Los bucles que recorren imágenes completas, la construcción repetida de vectores, las comparaciones de grandes arrays, la rasterización CPU, las copias de `Raster` y la preparación de muchas primitivas pueden costar más que el dibujo final.

La GMA 950 es hardware antiguo. Mantener la ruta compatible con OpenGL de funciones fijas y no introducir una dependencia obligatoria de shaders modernos, VBO, VAO, FBO core ni extensiones que no se hayan detectado en el equipo.

### 1.2 Compilación

El `Makefile` ya contempla:

```make
CXXFLAGS ?= -O2 -std=c++17
```

Para i686:

```make
-m32 -march=i686 -mtune=atom -msse2 -mfpmath=sse
```

Conservar esa configuración como referencia inicial. No cambiar a `-march=native`. No sustituir automáticamente `-O2` por `-O3`: cualquier cambio de flags debe justificarse con mediciones reales en el Atom y comprobar que el ejecutable sigue siendo compatible.

### 1.3 Contratos gráficos que deben conservarse

- SDL2 continúa gestionando ventana, eventos y presentación.
- El contexto OpenGL solicitado por el proyecto es 1.4.
- Mantener el muestreo nearest del pixel art.
- Conservar las coordenadas, redondeos, alfa, mezcla, orden de dibujo y regiones de recorte.
- Conservar los fallbacks actuales cuando no exista una extensión opcional.
- No añadir funciones GL modernas como requisito de ejecución.
- Mantener las resoluciones internas aprobadas: 480×272, 800×450 y 960×540. No reintroducir 640×360.
- Mantener separados la resolución interna, el tamaño físico de la ventana, el zoom y la escala raster opcional.

---

## 2. MAPA DE LA ARQUITECTURA QUE DEBE OPTIMIZARSE

El juego tiene dos rutas principales. Perfílalas por separado; no presupongas que un cuello de botella de una ruta también afecta a la otra.

### 2.1 Modo clásico / superficie

Archivos principales:

- `src/main.cpp`
- `src/visual_renderer.hpp`
- `src/classic_render_context.hpp`
- `src/lighting_renderer.hpp`
- `src/strata.hpp` y tipos de terreno asociados.
- `src/hardware_report.hpp`
- `src/hardware_metrics.hpp`

`SceneArt` administra texturas, rasterizaciones y dibujo del personaje EVA, herramientas, vehículo, terreno, panorama y efectos. Las operaciones que más interesan para esta auditoría son las que regeneran una imagen CPU o vuelven a subir su textura aunque el resultado visual no haya cambiado.

### 2.2 Modo Expedición / Journey

Archivos principales:

- `src/journey_host.hpp`
- `src/journey_visual.hpp`
- `src/journey_suit_art.hpp`
- `src/ship_flight_art.hpp`
- `src/ship_cabin.hpp`
- `src/journey_background.hpp`
- `src/journey_terrain.hpp`
- `src/journey_terrain_gl.hpp`
- `src/journey_rect_batch_gl.hpp`
- `src/journey_lighting_gl.hpp`
- `src/lighting_renderer.hpp`
- `src/scorch_art.hpp`
- `src/scorch.hpp`
- `src/journey_diagnostics.hpp`

Journey ya tiene varios sistemas de presentación y caché. La IA debe ampliarlos sólo donde sea necesario, sin crear subsistemas duplicados.

---

## 3. SISTEMAS EXISTENTES QUE DEBEN CONSERVARSE

> **ESTADO REVISADO216:** YA IMPLEMENTADO — Los sistemas de esta tabla tienen consumidores nativos reales. Evidencia: src/journey_rect_batch_gl.hpp, journey_terrain_gl.hpp, journey_background.hpp, journey_visual.hpp, classic_render_context.hpp, flora_spatial_index.hpp, ship_cabin.hpp, journey_diagnostics.hpp. Véase también §7 y los contratos206–216. No significa que las nuevas medidas4–6 estén terminadas.


Estas estructuras ya están presentes en el código base. No crear una segunda versión equivalente ni sustituirlas sin una comparación que demuestre una mejora real.

| Sistema existente | Ubicación | Condición para la IA |
|---|---|---|
| Lotes de rectángulos de Journey | `src/journey_rect_batch_gl.hpp`, `src/rect_batch.hpp` | Reutilizar el batching actual para las rutas que ya lo consumen. Conservar límites, estado GL y fronteras de mezcla. |
| Atlas de terreno de Journey | `src/journey_terrain_gl.hpp` | Mantener el atlas, los slots y las subidas de páginas existentes. Optimizar la generación e invalidación de páginas, no crear otro atlas en paralelo. |
| Caché de páginas de terreno | `src/journey_terrain.hpp` | Mantener el límite `PAGE_LIMIT=128`. La búsqueda `std::map::find` es logarítmica; no describirla como lineal. El barrido LRU mediante `std::min_element` es lineal, pero ocurre al expulsar una página con la caché llena. |
| Contexto de biomas y filas de cielo | `src/journey_background.hpp` y clases relacionadas | Conservar sus claves, resultados y límites de memoria. No recalcular gradientes completos cada fotograma. |
| Bandas y frames del fondo Journey | `src/journey_background.hpp` | Conservar las cachés existentes. La optimización pendiente debe centrarse en el coste de reconstrucción causado por cambios de cámara o mezcla, no duplicar sus recursos. |
| Índices espaciales de vegetación | `src/classic_render_context.hpp`, `src/journey_visual.hpp` y `src/flora_spatial_index.hpp` (si existe en esta instantánea) | Conservar el orden de dibujo, márgenes de selección, copias de mundos estrechos y fallback por falta de memoria. |
| Cachés de imágenes de sprites | `src/journey_visual.hpp` | Conservar las claves completas y la invalidación. No guardar imágenes ilimitadas por coordenada, tiempo o semilla. |
| Caché de cabina | `src/ship_cabin.hpp`, consumida por `src/journey_visual.hpp` | Reutilizar `CabinCompositor`; no regenerar la cabina si su revisión y parámetros visuales no cambiaron. |
| Diagnóstico Journey | `src/journey_diagnostics.hpp` | Ampliar contadores sólo si son necesarios. Mantener su carácter optativo y no invasivo. |
| Informe general de hardware | `src/hardware_report.hpp`, `src/hardware_metrics.hpp` | Usar las mediciones existentes antes de crear un perfilador alternativo. |
| Control de presentación | `src/main.cpp`, `src/journey_host.hpp` y las clases `PresentationPacer` / `PresentationTicks` | No cambiar el paso de simulación para hacer coincidir FPS. No saltar ni agrupar pasos físicos para ocultar lentitud. |

---

# 4. PRIORIDAD P0 — CUELLOS DE BOTELLA A INVESTIGAR Y CORREGIR PRIMERO

Estas tareas tienen una relación directa con trabajo repetitivo de CPU, generación de imágenes o invalidaciones demasiado amplias. Deben perfilarse antes y después de cada modificación.

## 4.1 Modo clásico: evitar reconstrucciones y subidas redundantes del EVA y su herramienta

> **ESTADO REVISADO216:** PENDIENTE — SceneArt::drawEva conserva `!haveEva || evaKey != key || wet || hot || marks || evaWetUploaded` (src/visual_renderer.hpp); la existencia del puntero todavía invalida. Caché seca de14valores y evaUploads YA IMPLEMENTADOS, pero no la clave ambiental local solicitada.


**Archivos:** `src/visual_renderer.hpp`, `src/main.cpp`  
**Funciones:** `SceneArt::drawEva()`, `SceneArt::drawTool()`, `SceneArt::wetTint()`.

### Comportamiento observado en el código base

`SceneArt::drawEva()` genera una imagen mediante `eva::scaled(pose, scale)`, aplica los efectos ambientales que correspondan y actualiza la textura con `glTexSubImage2D()`.

La condición de actualización depende, entre otros datos, de que los punteros `wet`, `hot` o `marks` sean distintos de nulos. En `main.cpp` pueden pasarse esos punteros porque el mundo contiene agua/lava/marcas, aunque el conjunto de datos que afecta al personaje no haya cambiado desde el fotograma anterior.

`SceneArt::drawTool()` presenta un patrón equivalente: los punteros ambientales pueden hacer que se vuelva a copiar y procesar la imagen de la herramienta y se vuelva a subir la textura aun cuando la imagen final sea igual.

El problema que se debe resolver no es eliminar el efecto ambiental, sino distinguir entre “existe un sistema ambiental” y “cambió la información ambiental que afecta a estos píxeles”.

### Medidas de implementación

1. Instrumentar llamadas a `eva::scaled`, procesamiento ambiental, `scorch::paint`, bytes rasterizados y llamadas reales a `glTexSubImage2D` para EVA y herramienta.
2. Separar la clave de pose de la clave ambiental. La clave de pose debe incluir todos los parámetros que cambian el modelo o su animación.
3. La clave ambiental debe describir únicamente la región del mundo que intersecta el sprite actual, considerando posición, cámara, escala, dirección y celdas de borde.
4. No usar la mera existencia de `wet`, `hot` o `marks` como motivo permanente de invalidación.
5. Si el modelo ofrece revisiones de contenido, reutilizarlas. Si no, calcular una huella local y acotada de los datos que realmente influyen en el sprite. No recorrer el mundo completo para validar una imagen pequeña.
6. Conservar el raster final mientras la clave completa no cambie. Si la imagen no cambia, no repetir `glTexSubImage2D`.
7. Mantener animaciones. No quitar `pose.time`, `phase`, `walk`, `air`, `fly`, `thrust`, `crouch`, `rise`, `direction`, `lamp`, `tool`, `swim` o `stroke` de la clave si cualquiera de ellos cambia el raster.
8. Aplicar el mismo criterio a la herramienta, incluyendo los parámetros de `tool::Frame`, `eva::grip`, dirección y los datos ambientales locales.
9. Invalidar correctamente al cambiar mundo, cargar otra partida, cambiar de planeta, cambiar la escala visual o recrear los recursos OpenGL.
10. Mantener una memoria pequeña y acotada: EVA y herramienta tienen recursos de presentación identificables; no crear una caché ilimitada por cada posición de cámara.

### Pruebas obligatorias

- EVA quieto, caminando, saltando, volando, usando jetpack y nadando.
- EVA normal y reflejado.
- Herramientas, fases y armas distintas.
- Agua, lava, escarcha, marcas de quemadura y combinaciones.
- Cámara estable y cámara en desplazamiento fraccionario.
- Personaje en los límites de celdas del mundo.
- Carga de partida y cambio de planeta.
- Igualdad byte a byte del raster final anterior/nuevo.
- Confirmar que caen las rasterizaciones/subidas cuando el resultado no cambia y que se actualizan de inmediato cuando sí cambia.

**Criterio de aceptación:** mismo resultado RGBA, mismos efectos y animaciones, menos reconstrucciones y transferencias redundantes.

## 4.2 Journey: reducir el trabajo repetido al preparar el traje EVA y construir sus spans

> **ESTADO REVISADO216:** PENDIENTE — JourneySuitArt::body genera eva::scaled y tint en cada llamada; Sprite::set compara dimensiones/datos antes de reconstruirspans (esa deduplicación YA ESTÁ IMPLEMENTADA). No confundirla con evitar generar el raster previamente. Rutas: src/journey_suit_art.hpp y journey_visual.hpp.


**Archivos:** `src/journey_host.hpp`, `src/journey_suit_art.hpp`, `src/journey_visual.hpp`, `src/eva_art.hpp`, `src/scorch_art.hpp`.

**Funciones:** `JourneyHost::draw()`, `JourneySuitArt::body()`, `JourneySuitArt::hand()`, `JourneyVisual::Sprite::set()`.

### Comportamiento observado en el código base

Mientras el personaje está visible, `JourneyHost::draw()` solicita `JourneySuitArt::body()`. Esa función genera el raster EVA, aplica las transformaciones ambientales y las marcas correspondientes. El resultado se entrega después a `suitSprite_.set()`.

`Sprite::set()` evita reconstruir los spans si el contenido final es idéntico, pero para saberlo el programa ya puede haber generado el raster completo y comparado sus bytes. Por tanto, evitar la reconstrucción de spans no evita necesariamente el coste de regenerar y recorrer el raster.

La mano/herramienta y las llamas se procesan en rutas separadas. No se deben mezclar sus invalidaciones con la del cuerpo si tienen ciclos de cambio diferentes.

### Medidas de implementación

1. Añadir contadores independientes para llamadas a `eva::scaled`, rasterizaciones EVA, píxeles procesados, comparaciones de `Sprite::set`, reconstrucciones de spans, llamadas a `hand()` y generación de llamas.
2. Construir una clave de presentación completa para el cuerpo basada en todos los valores visuales que realmente alteren el raster: pose, escala, dirección, lámpara, natación, fase/tiempo de animación, marcas y estado ambiental local.
3. No tratar el cuerpo como una imagen estática. La respiración, oscilación, casco, mochila y movimiento de extremidades pueden depender del tiempo.
4. Reutilizar el almacenamiento de `Raster` y los buffers de spans en lugar de crear y destruir vectores de tamaño similar en cada frame.
5. Evitar limpiar o escribir sólo una parte del buffer sin inicializar transparentemente las regiones que dejan de utilizarse. No permitir residuos del frame anterior.
6. Separar capas estables y animadas sólo si una comparación completa demuestra que conserva exactamente el mismo orden de composición, alfa y ubicación de píxeles.
7. Aplicar una clave equivalente a `JourneySuitArt::hand()` para que la herramienta no se copie y procese cuando frame, pose y entorno efectivo no hayan cambiado.
8. Mantener las llamas como una capa temporal independiente. No guardar su resultado usando una clave que omita el tiempo, contacto o estado térmico.
9. Invalidar los recursos al cambiar de mundo, planeta, partida, pose base, escala o estado visual.
10. Mantener límites claros de memoria y evitar múltiples copias del mismo raster.

### Pruebas obligatorias

- Comparación exacta RGBA del cuerpo y la mano.
- Comparación exacta de spans o del framebuffer.
- EVA idle, marcha, salto, jetpack, natación, dirección invertida, lámpara y herramientas.
- Animación de casco y mochila.
- Marcas, agua, lava, escarcha y contacto térmico.
- Llamas activas con uno y dos focos.
- Reanudación de partida y cambio de planeta.
- Medir rasterizaciones, bytes leídos/escritos, comparaciones, spans reconstruidos y memoria retenida.

**Criterio de aceptación:** no se regeneran ni convierten imágenes cuando todos sus parámetros visuales siguen iguales; las animaciones y efectos continúan siendo idénticos.

## 4.3 Journey: evitar rasterizar y rotar la nave animada completa en cada cambio temporal

> **ESTADO REVISADO216:** PENDIENTE — JourneyVisual::articulatedImage aún construye vector y renderiza al cambiar clave; ship::flight_art::rotate devuelve `input` por valor si !tilt. CabinCompositor y caché de la clave completa YA IMPLEMENTADOS; no separación de capas ni eliminación de copia.


**Archivos:** `src/journey_visual.hpp`, `src/ship_flight_art.hpp`, `src/ship_cabin.hpp`.  
**Funciones:** `JourneyVisual::articulatedImage()`, `JourneyVisual::flightImage()`, `ship::flight_art::render()`, `ship::flight_art::rotate()`.

### Comportamiento observado en el código base

`JourneyVisual::articulatedImage()` construye una clave dinámica con `std::vector<double>`. Cuando hay motor, RCS o movimiento, la clave incluye `p.time`, por lo que cambia continuamente.

Al cambiar la clave, se ejecuta `ship::flight_art::render(p, cabin)`, que genera nuevamente un raster de 320×320. Si existe inclinación, `rotate()` genera una imagen rotada. Cuando la inclinación es cero, la función devuelve el raster de entrada por valor; debe comprobarse si ello provoca una copia completa.

La cabina ya dispone de `CabinCompositor`; reutilizarlo.

### Medidas de implementación

1. Medir cuántas veces por segundo cambian las claves, se llama a `render()`, se rota la imagen y se copian bytes del raster.
2. Sustituir la clave `std::vector<double>` por almacenamiento de tamaño fijo cuando el número máximo de campos sea conocido. Mantener exactamente los campos, el orden y los tipos de comparación actuales.
3. No eliminar `p.time` si cambia visualmente el escape, RCS, luces, vibración, motores o cualquier otro componente.
4. Separar casco/cabina y otras partes invariantes de las capas dinámicas sólo después de comprobar que su geometría y composición son realmente independientes.
5. Considerar capas independientes para estructura, cabina, tren, rampa, toberas, escape y RCS, siempre que se mantenga el orden original, coordenadas, alfa y comportamiento al rotar.
6. Evitar la copia de 320×320 cuando la inclinación es cero. Diseñar una API que permita dibujar el raster existente por referencia o escribir en un destino reutilizable, garantizando la vida útil del buffer mientras se dibuja.
7. Reutilizar el buffer de salida de rotación. No asignar un raster nuevo por frame cuando se pueda escribir sobre almacenamiento ya reservado.
8. Si se rota por capas, demostrar que el punto pivote, el redondeo, la interpolación por vecino más cercano y el orden de superposición son exactamente los mismos.
9. Mantener la actualización original de tren de aterrizaje, compresión, patas, anclajes, cubierta, rampa, cabina, motores, llamas y RCS.

### Pruebas obligatorias

- Nave estacionaria, motores apagados y encendidos.
- Despegue, vuelo, maniobra RCS, aterrizaje y despliegue del tren.
- Rampa y compresión en varias fases.
- Inclinación cero y ángulos fraccionarios positivos/negativos.
- Cabina con sus estados, piloto, luces y compuertas.
- Cubierta activa e inactiva.
- Igualdad píxel a píxel del raster 320×320 y framebuffer.
- Contar renderizaciones, rotaciones, copias y asignaciones.

**Criterio de aceptación:** reutilizar la geometría que no cambia sin congelar motores, RCS, luces, tren, compresión ni cualquier otra animación temporal.

## 4.4 Journey: evitar comparar y invalidar todo el terreno por una modificación local

> **ESTADO REVISADO216:** PARCIAL — JourneyTerrainGL ya conserva revisions_ por128slots y condiciona glTexSubImage2D a su revisión. JourneyTerrain::prepare todavía compara los vectores y hace pages_.clear() ante tiles_!=w.tiles. Las revisiones locales del modelo y la invalidación selectiva pedidas siguen PENDIENTES.


**Archivos:** `src/journey_terrain.hpp`, `src/journey_terrain_gl.hpp`, `src/core.hpp` y puntos de mutación del terreno que la IA localice.

### Comportamiento observado en el código base

`JourneyTerrain::draw()` ejecuta `prepare()` antes de dibujar páginas. `prepare()` compara vectores completos como `crust`, `biomes`, `w.original` y `w.tiles` para reconocer cambios del mundo.

En mapas extensos, esas comparaciones pueden recorrer una cantidad elevada de datos en cada llamada a `draw()`, aunque no haya cambiado ningún tile.

Cuando `tiles_ != w.tiles`, la implementación vuelve a calcular la columna abierta y limpia la caché `pages_` completa. Una modificación local puede provocar que se descarten páginas no relacionadas con el área modificada.

La caché tiene hasta 128 páginas. `pages_.find()` es una búsqueda logarítmica de `std::map`, no una búsqueda lineal. El barrido LRU con `std::min_element()` sí es lineal, pero se realiza al insertar una página nueva cuando la caché está llena.

### Medidas de implementación

1. Medir por separado el tiempo de comparación de vectores, `Strata::bake()`, copia de páginas y subida de texturas.
2. Introducir revisiones monotónicas en memoria para los datos de terreno que cambian. No guardar estas revisiones en las partidas.
3. Separar la identidad estable del planeta (semilla, dimensiones, biomas, costra y datos originales) de las revisiones del terreno editable.
4. Siempre que sea posible, mantener revisiones por columna o región/página, no sólo una revisión global.
5. Al cambiar un tile, invalidar las páginas que realmente dependen de ese tile y de sus vecinos necesarios para cuevas, paredes, techo, bordes y paletas.
6. Localizar todos los puntos que mutan `w.tiles`, `w.original`, `crust`, biomas y límites de superficie. Ninguna ruta de minería, excavación, regeneración, carga o restauración puede omitir la actualización de revisión.
7. Si no puede demostrarse que todos los caminos de mutación incrementan las revisiones, conservar una comprobación global de seguridad o aplicar una estrategia híbrida. No eliminar la comparación hasta que la cobertura esté probada.
8. Actualizar `JourneyTerrainGL::revisions_` para que sólo se suban las páginas cuya imagen cambió.
9. Mantener el atlas actual, sus slots y el límite de 128 páginas.
10. Mantener invalidación total para sustitución de planeta, carga de partida, cambio de calidad/variantes, cambio de dimensiones y recuperación ante una inconsistencia.
11. Evitar estructuras que aumenten demasiado el consumo de RAM. El EM250 es limitado; medir el coste de las tablas de revisión.

### Pruebas obligatorias

- Modificar un tile aislado y registrar todas las páginas que deben reconstruirse.
- Modificar tiles en los bordes de páginas de 64×64.
- Probar costuras de mundo circular.
- Probar cuevas, techo, paredes, bioma y costra.
- Minería, excavación, construcción, carga y sustitución de planeta.
- Cambio de perfil de calidad y regeneración de mundo.
- Igualdad del framebuffer contra la ruta anterior.
- Contar elementos comparados, páginas reconstruidas, páginas subidas, invalidaciones, búsquedas y memoria.

**Criterio de aceptación:** una modificación local no requiere comparar todos los vectores ni regenerar páginas no afectadas; el resultado del terreno sigue siendo idéntico.

---

# 5. PRIORIDAD P1 — OPTIMIZACIONES DE FONDO Y EFECTOS

Aplicar después de P0, y sólo cuando el perfilador confirme un coste apreciable.

## 5.1 Journey: reducir la recomposición del panorama al mover la cámara

> **ESTADO REVISADO216:** PENDIENTE — JourneyBackground::frame/panorama conserva claves y buffers pero vuelve a componer con cambios de desplazamiento. Las cachés206 YA IMPLEMENTADAS no son el nuevo camino por capas/UV propuesto.


**Archivo:** `src/journey_background.hpp`  
**Métodos:** `JourneyBackground::frame()`, `JourneyBackground::panorama()` y `JourneyVisual::Sprite::set()`.

### Comportamiento observado

`JourneyBackground` conserva bandas y dos frames de panorama. La posición de cámara cambia los offsets parallax que forman parte de las claves. Cuando el desplazamiento cambia, `frame()` vuelve a componer una imagen de 674×160 combinando las bandas. Cuando hay mezcla de familias de bioma, `panorama()` puede copiar un frame completo y mezclar sus bytes antes de actualizar `panorama_`.

La operación también puede provocar la reconstrucción de spans del sprite. El coste puede repetirse durante el desplazamiento de cámara aunque las bandas fuente no hayan cambiado.

### Medidas de implementación

1. Instrumentar frames reconstruidos, cambios de clave, píxeles copiados, bytes mezclados y reconstrucciones de spans.
2. Medir por separado uno, dos y tres niveles de crestas, una familia de bioma y mezcla entre dos familias.
3. Evaluar dibujar las bandas desde sus recursos existentes con offsets de textura/parallax, evitando recomponer la imagen CPU completa en cada cambio de cámara.
4. La alternativa debe mantener transparencia, premultiplicación, orden de capas, offsets, mezcla entre biomas, color inferior y recorte exactamente como el camino original.
5. Usar únicamente capacidades compatibles con OpenGL 1.4 y con los recursos ya disponibles. No exigir shaders.
6. Si el dibujo por capas cambia el resultado alfa o el orden visual, mantener la ruta actual y evaluar una actualización parcial de filas/regiones.
7. Conservar un camino de referencia y comparar el framebuffer completo.

**Criterio de aceptación:** el movimiento de cámara no debe reconstruir la imagen completa cuando los mismos píxeles se puedan producir con desplazamiento de texturas sin diferencia visual.

## 5.2 Modo clásico: reducir la recomposición y transferencia del panorama

> **ESTADO REVISADO216:** PENDIENTE — SceneArt::panoramaFrame conserva buffers, compone y sube cuando cambia la clave. Esa reutilización previa no completa composición circular/parcial ni reducción de subidas con la cámara.


**Archivo:** `src/visual_renderer.hpp`  
**Métodos:** `SceneArt::panoramaFrame()` y `SceneArt::panorama()`.

### Comportamiento observado

La ruta clásica conserva dos `PanoramaFrame` y reutiliza el almacenamiento CPU de 480×160. Si cambian familia, número de capas o desplazamientos parallax, vuelve a componer las bandas, recorre los píxeles para premultiplicar alfa y sube el raster con `glTexSubImage2D()`.

### Medidas de implementación

1. Contar cuántas veces cambian `shifts` por segundo en desplazamiento normal y cuántos bytes se suben.
2. Medir el coste CPU de composición, premultiplicación y envío de textura.
3. Evaluar renderizar las bandas como capas independientes con offsets de textura, o actualizar sólo regiones afectadas mediante una composición circular/parcial.
4. Reutilizar los buffers CPU actuales y evitar crear un `Raster` temporal de 480×160 en cada actualización.
5. Mantener el muestreo nearest y la premultiplicación actual para impedir halos o bordes oscuros.
6. Comprobar las tres resoluciones internas aprobadas, zooms, familias de planeta y transiciones de bioma.
7. No implementar el cambio si el coste medido es insignificante frente a otras rutas.

**Criterio de aceptación:** misma imagen del panorama con menos píxeles procesados o menos bytes subidos durante el movimiento.

## 5.3 Journey: reducir consultas repetidas al buscar aire para las llamas de quemadura

> **ESTADO REVISADO216:** PENDIENTE — scorch_art.hpp llama roots y air por los tramos de llama; scorch.hpp mantiene consultas de terreno/líquidos por coordenada. No hay nueva caché por celda o raíces validada por esta medida.


**Archivos:** `src/scorch_art.hpp`, `src/scorch.hpp`, `src/journey_suit_art.hpp`, `src/journey_host.hpp`.  
**Funciones:** `scorch::roots()`, `scorch::air()`, `scorch::flames()` y `JourneySuitArt::flames()`.

### Comportamiento observado

Cuando existe contacto térmico, `JourneySuitArt::flames()` solicita `scorch::flames()`. Esta operación calcula raíces y recorre tramos de píxeles para determinar si existe aire. `scorch::air()` consulta terreno, agua y lava con coordenadas de píxel.

El chequeo puede repetir consultas a las mismas celdas mientras recorre una misma fila o tramo.

### Medidas de implementación

1. Contar llamadas a `roots()`, `air()`, accesos a `World::at()`, `water::Flow::at()` y `lava::at()` por frame.
2. Identificar qué datos son constantes por celda de 16×16 y cuáles dependen de la coordenada exacta del píxel.
3. Reutilizar consultas de terreno, agua y lava mientras el recorrido permanezca en una misma celda, sin almacenar como constante el resultado completo de `air()` cuando dependa de altura u otra coordenada.
4. Evaluar una caché local de raíces basada en posición, forma/placas del personaje, contacto y revisiones de las celdas próximas.
5. Invalidar ante cambios de pose, contacto, terreno, agua, lava, mundo, planeta o estado a bordo.
6. No congelar la animación temporal de llamas ni alterar el orden de raíces y segmentos.

### Pruebas obligatorias

Comparar exactamente las coordenadas, colores, alfa y orden de los segmentos de llama en condiciones de aire, agua, lava, suelo, contacto mixto y movimiento del personaje. Medir llamadas a las estructuras ambientales y tiempo CPU.

**Criterio de aceptación:** menos consultas repetidas con las mismas raíces, llamas y secuencia visual.

## 5.4 Revisar el coste de `glGetError()` dentro del bucle de presentación

> **ESTADO REVISADO216:** PENDIENTE / CONDICIONAL — Siguen glGetError porframe en main.cpp y el bucle de journey_host.hpp. No se han movido a diagnóstico ni se ha medido un ahorro físico.


**Archivos:** `src/main.cpp`, `src/journey_host.hpp`.

### Comportamiento observado

El bucle clásico consulta `glGetError()` después del render y antes del intercambio de buffers. Journey realiza una comprobación equivalente tras `host.draw()` en su bucle de presentación.

Las comprobaciones al crear recursos y subir texturas son útiles. Las comprobaciones por frame deben estudiarse por separado porque pueden añadir consultas frecuentes al controlador.

### Medidas de implementación

1. Identificar cada `glGetError()` y clasificarlo: inicialización, creación/subida de recurso, prueba, pasada o fotograma.
2. Mantener comprobaciones después de operaciones delicadas de creación de recursos y en builds de diagnóstico.
3. Evaluar mover la comprobación general por fotograma detrás de una opción de depuración o ejecutarla con una frecuencia controlada en builds normales.
4. No eliminar comprobaciones que detecten fallos de recursos ni silenciar errores de OpenGL.
5. Medir en el controlador real antes y después. No asumir que `glGetError()` siempre fuerza una sincronización completa; demostrar si supone un coste en la GMA 950.

**Criterio de aceptación:** cualquier reducción de coste conserva un mecanismo fiable de detección de errores gráficos.

---

# 6. OPTIMIZACIONES SECUNDARIAS — SÓLO CON EVIDENCIA DEL PERFILADOR

## 6.1 Claves dinámicas de caché en `JourneyVisual`

> **ESTADO REVISADO216:** PENDIENTE — src/journey_visual.hpp conserva std::vector<double> para shipKey, actorKey y claves locales. No marcar como resuelto por la clave EVA clásica de14valores, que pertenece a otra ruta.


**Archivo:** `src/journey_visual.hpp`  
**Funciones:** `shipImage()`, `articulatedImage()`, `evaImage()`.

El código crea claves `std::vector<double>` para nave y actor. Comprobar si el tamaño máximo es fijo y si las claves se construyen en cada llamada de dibujo. Si los campos máximos son conocidos, reemplazar el vector temporal por almacenamiento de tamaño fijo, por ejemplo `std::array`, más una longitud válida.

Conservar todos los valores, su orden y el criterio de comparación. No sustituir claves por punteros, direcciones de objetos o hashes incompletos. Un hash sólo puede usarse como filtro rápido si luego se verifica la clave completa para evitar colisiones visuales.

No quitar el tiempo de la clave mientras el tiempo cambie realmente el raster, y no alterar la caché de `CabinCompositor`.

## 6.2 Otras asignaciones dinámicas dentro de rutas de dibujo

> **ESTADO REVISADO216:** PARCIAL / CONDICIONAL — Existen buffers de batches y claves fijas en otras rutas; no se ha implementado la reutilización nueva de todos losRaster ni una auditoría global de asignaciones porframe.


Buscar `std::vector`, `std::string`, `Raster` y contenedores temporales sólo en funciones que se ejecutan por frame o por objeto visible. Medir antes de cambiar.

Priorizar:

- Reutilizar buffers de salida de tamaño fijo.
- Reservar capacidad cuando el tamaño máximo está demostrado.
- Evitar copias completas de imágenes cuando se puede transferir propiedad o usar una referencia segura.
- Evitar construir cadenas o claves de texto en cada frame si realmente aparecen en el perfil.
- Mantener buffers transparentes inicializados correctamente.

No preasignar grandes bloques de memoria sin calcular su coste en el EM250. Una reducción de asignaciones no debe convertirse en un aumento excesivo de RAM.

## 6.3 Formato de coordenadas y vértices

> **ESTADO REVISADO216:** CONDICIONAL — JourneyRectBatchGL usa GL_DOUBLE para coordenadas. No se ha cambiado aGLfloat/enteros como optimización nueva, ni debe hacerse por intuición.


Algunas rutas usan `GLdouble` para coordenadas. Evaluar `GLfloat` o formatos más compactos únicamente si el perfilador indica que la preparación/envío de vértices tiene un coste relevante.

No cambiar formatos por intuición: el juego usa coordenadas fraccionarias, redondeos y pixel art. Una conversión puede mover un borde de un píxel o modificar la rasterización del driver.

Toda prueba debe comparar la salida en el mismo renderer y resolución.

## 6.4 Política de cachés y LRU

> **ESTADO REVISADO216:** PARCIAL — Límites de páginas128, flora64 e índiceFloraSpatialIndex con fallbackOOM209/213 YA IMPLEMENTADOS. FloraColumns216 también es acotado/efímero y tiene fallback exacto. Resta la cobertura/telemetría específica de cada caché que se modifique; no es garantíaOOM global.


Para cualquier caché que se modifique:

- Registrar hit, miss, eviction, reconstrucciones y memoria máxima.
- Conservar límites de memoria explícitos.
- Probar saltos de cámara, mundos estrechos, costuras circulares, cambios de planeta y cambios de calidad.
- Definir el comportamiento ante `std::bad_alloc` y mantener el fallback correcto.
- No crear cachés ilimitadas por semilla, coordenada, timestamp o cámara.

## 6.5 SIMD y multihilo

> **ESTADO REVISADO216:** CONDICIONAL — i686/SSE2 YA ES el objetivo del Makefile. No se ha añadidoSIMD manual ni render multihilo como solución nueva.


No introducir SIMD manual ni multihilo como primera respuesta. El N270 es un procesador antiguo y el coste de sincronización, caché o transferencia puede anular la mejora.

Si se prueba SSE2, conservar una ruta escalar y demostrar igualdad exacta. No introducir instrucciones posteriores a SSE2 en el binario i686 objetivo.

Las llamadas OpenGL deben permanecer en el hilo/contexto propietario. No moverlas a hilos secundarios sin un diseño probado de contexto y sincronización.

---

## 7. MEDICIÓN Y DIAGNÓSTICO

Usar los mecanismos ya incluidos antes de añadir un perfilador nuevo.

### 7.1 Informe general de hardware

> **ESTADO REVISADO216:** YA IMPLEMENTADO — src/hardware_report.hpp, hardware_metrics.hpp y consumidores main.cpp/journey_host.hpp. Son tiemposCPU y Swap, noGPUtime ni benchmarkEM250 ejecutado en esta tarea.


Archivos:

- `src/hardware_report.hpp`
- `src/hardware_metrics.hpp`

El JSON puede incluir arquitectura, renderer/vendor/versión OpenGL, versión SDL2, controlador de vídeo, resolución de ventana/drawable/interna, RAM, CPUs, SSE2, intervalos de frame y tiempos de actualización, envío CPU y espera de presentación.

Interpretación obligatoria:

- `update_cpu`: trabajo de actualización medido.
- `draw_cpu_submission`: trabajo CPU para preparar y enviar comandos gráficos; no es tiempo GPU.
- `swap_wait`: espera durante el intercambio/presentación; puede incluir VSync y espera del controlador; no es tiempo GPU puro.
- El proyecto no utiliza `glFinish()` ni un temporizador GPU real en este informe.

### 7.2 Diagnóstico detallado de Journey

> **ESTADO REVISADO216:** YA IMPLEMENTADO — JourneyDiagnostics208: VOYAGER_DIAGNOSTICS=1, seis temporizadores, ventanas240 y contadores de los consumidores. Las nuevas métricas deEVA/spans/copia/rotación propuestas no se dan por incorporadas.


Activación optativa desde la terminal:

```bash
VOYAGER_DIAGNOSTICS=1 ./bin/voyager-native-i686 --journey-resume "/ruta/a/partida"
```

Temporizadores existentes:

- `host_update_cpu_ms`
- `render_submit_cpu_ms`
- `background_cpu_ms`
- `terrain_cpu_ms`
- `vegetation_cpu_ms`
- `lighting_cpu_ms`

Contadores existentes: drawable y píxeles, batches/quads, páginas, construcciones e invalidaciones de terreno, construcciones/aciertos de mezcla y cielo, candidatos y totales de árboles/plantas.

Si una optimización necesita más datos, añadir contadores baratos para rasterizaciones EVA, subidas de texturas, spans reconstruidos, rotaciones de nave, copias de raster, páginas invalidada/subidas o píxeles de panorama compuestos. Desactivar totalmente esos contadores adicionales cuando el diagnóstico esté apagado.

### 7.3 Compilación base para 32 bits

> **ESTADO REVISADO216:** INFRAESTRUCTURA YA IMPLEMENTADA; EJECUCIÓN PENDIENTE — Flagsi686/SSE2 presentes. Esta revisión no ejecuta make clean ni compila el juego; conservar entregas existentes.


```bash
make clean
make ARCH=i686
```

La máquina debe disponer de compilador C++17, `make`, `pkg-config`, SDL2 de 32 bits, OpenGL y zlib compatibles. No asumir que el script específico de Debian 13 es válido en Void Linux.

### 7.4 Informe del modo clásico

Ejecutar en una sesión gráfica real del EM250:

```bash
./bin/voyager-native-i686 \
  --assets "$PWD/assets" \
  --game \
  --planet-seed 12345 \
  --quality 2 \
  --hardware-report /tmp/voyager-classic-em250.json \
  --probe-seconds 20
```

Usar un nombre de informe nuevo en cada ejecución. La prueba debe ser comparable entre variantes: mismo planeta/semilla, cámara, resolución, calidad y escena.

### 7.5 Informe de Journey

```bash
./bin/voyager-native-i686 \
  --journey-resume "/ruta/a/partida-de-prueba" \
  --hardware-report /tmp/voyager-journey-em250.json \
  --probe-seconds 20
```

La sonda render-only de Journey no avanza la simulación. Sirve para medir la ruta de presentación, pero no representa por sí sola el rendimiento total de una partida interactiva. Complementar con `VOYAGER_DIAGNOSTICS=1` durante una sesión real.

### 7.6 Condiciones de comparación

- Ejecutar desde el escritorio gráfico real del portátil.
- Comprobar que el renderer es Intel i915/GMA950 y no `llvmpipe`.
- Conectar alimentación y evitar cambios de frecuencia por batería.
- Cerrar procesos ajenos y evitar tareas del sistema en paralelo.
- Calentar el juego antes de medir.
- Realizar al menos tres ejecuciones por versión y alternar el orden base/optimizada.
- Registrar resolución, calidad, semilla, estado, renderer, controlador y configuración.
- Comparar media, p50, p95, p99 y máximo; no usar sólo FPS promedio.
- Separar CPU de actualización, CPU de envío, espera de swap y GPU. No atribuir a GPU un tiempo que no se midió directamente.

---

## 8. MATRIZ DE EQUIVALENCIA VISUAL Y FUNCIONAL

Toda modificación de raster, geometría, caché o mezcla debe probarse contra el camino original.

### 8.1 Modo clásico

- Resoluciones internas 480×272, 800×450 y 960×540.
- Zoom mínimo, intermedio y máximo permitido.
- Día, noche, cuevas y superficie iluminada.
- EVA normal/reflejado, seco/mojado, agua, lava, escarcha y quemaduras.
- Herramientas normales y armas.
- Vehículo en estados de tren, pose, cubierta y rampa.
- Panorama con diferentes familias y capas.
- Vegetación en mundos anchos/estrechos y costuras circulares.
- Cambios de terreno, minería, carga de mundo y sustitución de planeta.

### 8.2 Journey

- Nave inmóvil, vuelo, RCS, despegue, aterrizaje, tren y rampa.
- EVA quieto, caminando, saltando, volando, nadando y usando herramientas.
- Iluminación de casco/focos, oclusiones y recortes.
- Agua, lava, escarcha, contacto térmico y quemaduras.
- Panorama con una/dos familias, mezcla parcial y distintas capas.
- Terreno normal, cuevas, bordes de página, cambios de tiles y costuras.
- Vegetación con distintas densidades y costuras de mundo circular.
- Redimensionado de ventana, viewport y scissor.

### 8.3 Métodos de comparación

- Comparación byte a byte de los rasters CPU cuando la ruta sea determinista.
- SHA256 de los buffers RGBA como evidencia adicional.
- Capturas completas de framebuffer en el mismo hardware, renderer, resolución y estado de ventana.
- Verificación del estado OpenGL: blend function, scissor, textura enlazada, matrices, color actual y client arrays.
- No utilizar una comparación Mesa versus GMA950 como oráculo definitivo de equivalencia.
- Mantener una copia independiente de la ruta anterior durante el desarrollo de cada optimización.

---

## 9. ELEMENTOS QUE NO SE PUEDEN MODIFICAR

Las optimizaciones son de presentación y coste computacional. No cambiar:

1. Física, movimiento, colisiones, gravedad, daño ni contactos.
2. Reloj del juego, pasos de simulación o separación entre modelo y render.
3. Generación procedural de planetas, terreno, biomas, vegetación o semillas.
4. RNG ni orden de consumo de números aleatorios.
5. Agua, lava, escarcha, clima, exposición o quemaduras.
6. Estado y transiciones de nave, EVA, herramientas, combate o luces.
7. Formatos de partidas, guardado, carga, autoguardado o importación/exportación.
8. Controles, entrada de teclado/ratón/mando, foco o pausa.
9. Textos, idiomas, HUD, menús o navegación.
10. Calidad, presets y preferencias predeterminados.
11. Resoluciones internas aprobadas: 480×272, 800×450 y 960×540.
12. Compatibilidad con OpenGL 1.4.

Las cachés contienen datos derivados de presentación. No pueden convertirse en fuente de verdad del mundo ni persistirse en una partida.

---

## 10. ORDEN DE TRABAJO OBLIGATORIO

### Fase 0 — establecer una línea base

- Compilar la versión base para i686.
- Ejecutar las pruebas existentes relevantes.
- Medir modo clásico y Journey por separado.
- Confirmar renderer real y controlador en la EM250.
- Identificar si domina `update_cpu`, `draw_cpu_submission` o `swap_wait`.
- Añadir contadores específicos sólo cuando los actuales no expliquen el coste.

**Entrega de fase:** tabla de tiempos, percentiles, renderer, resolución, calidad, estado de escena y comandos exactos.

### Fase 1 — quitar trabajo repetido de sprites

- Resolver la invalidación excesiva de EVA/herramienta en modo clásico.
- Implementar caché correcta del cuerpo/mano EVA de Journey.
- Reutilizar buffers sin dejar datos residuales.
- Mantener la animación temporal y validar RGBA.

**Entrega de fase:** código, comparaciones de imagen, contadores de reconstrucción/subidas y medición antes/después.

### Fase 2 — vehículo de Journey

- Reducir la reconstrucción de 320×320 cuando sólo cambian componentes dinámicos.
- Optimizar el camino sin rotación para evitar copias innecesarias.
- Reutilizar buffer de rotación y claves de presentación.
- Preservar exactamente animación y composición.

**Entrega de fase:** pruebas de vuelo/aterrizaje, hashes de raster, contadores de render/rotación/copia y memoria.

### Fase 3 — terreno

- Reemplazar comparaciones completas por revisiones locales sólo después de cubrir todas las rutas de mutación.
- Invalidar páginas afectadas y actualizar únicamente sus texturas.
- Mantener fallback de invalidación global.

**Entrega de fase:** pruebas de minería, bordes de página, costuras, carga/sustitución de mundo y framebuffer.

### Fase 4 — fondos y efectos

- Medir y optimizar recomposición del panorama Journey.
- Medir y optimizar panorama clásico.
- Reducir consultas repetidas en cálculo de llamas.
- Evaluar las comprobaciones OpenGL por frame.

**Entrega de fase:** equivalencia visual, contadores específicos y perfil comparativo.

### Fase 5 — microoptimizaciones

- Revisar claves dinámicas restantes de `JourneyVisual`.
- Revisar asignaciones dinámicas en rutas medidas como costosas.
- Evaluar formatos de vértices sólo con evidencia.
- Evaluar SIMD o multihilo sólo si las fases anteriores no son suficientes.

**Entrega de fase:** justificación de cada cambio con cifras, pruebas y coste de memoria.

---

## 11. CRITERIOS DE ACEPTACIÓN

Una optimización sólo se acepta cuando cumple todos los puntos aplicables:

- La imagen CPU/framebuffer es idéntica en las pruebas definidas.
- Ninguna animación se congela por una clave incompleta.
- Todas las variables que afectan a una caché tienen invalidación demostrada.
- Las cachés tienen límites de memoria y comportamiento definido ante fallos de asignación.
- No cambia física, simulación, RNG, controles ni partidas.
- No se filtran recursos OpenGL ni se destruyen después del contexto.
- No queda estado GL alterado para el siguiente subsistema.
- La compilación i686 termina correctamente.
- Pasan las pruebas CPU, SDL/GL y regresiones relevantes.
- Hay medidas repetidas antes/después en la eMachines EM250 para afirmar una mejora en ese equipo.
- Se documentan las pruebas no ejecutadas y sus razones.

El informe de resultados debe separar `update_cpu`, `draw_cpu_submission`, `swap_wait` y cualquier temporizador específico. Proporcionar media, p50, p95, p99 y máximo. No inventar porcentajes de mejora ni presentar el tiempo de envío CPU como tiempo GPU.

---

## 12. CAMBIOS QUE NO DEBEN UTILIZARSE COMO SOLUCIÓN PRINCIPAL

No realizar estas acciones para aparentar una mejora:

- Reducir por defecto la resolución interna.
- Cambiar el preset de calidad predeterminado.
- Apagar nubes, horizonte, estrellas, agua, lava, iluminación, vegetación, reflejos, partículas, niebla o animaciones.
- Reducir el número de capas del panorama por defecto.
- Congelar respiración EVA, destellos del casco, llamas, motores, RCS, tren o compresión.
- Sustituir texturas por imágenes menores sin equivalencia demostrada.
- Cambiar blend functions, alfa, orden de dibujo o scissor para reducir coste.
- Usar `glFinish()` o `glReadPixels()` durante el juego normal para medir.
- Exigir shaders modernos o extensiones no verificadas en la GMA950.
- Convertir indiscriminadamente todo el motor a multihilo.
- Rehacer el renderer completo o duplicar cachés que ya existen.
- Alterar partidas o guardar datos derivados de gráficos.

La escala raster y los controles de calidad existentes pueden servir como configuración manual de contingencia, pero no sustituyen la optimización interna solicitada.

---

## 13. ESTADO DE VALIDACIÓN DE LA VERSIÓN BASE

> **ESTADO REVISADO216:** CONTEXTO ACTUAL — Además deQA215 histórica, el código216 tiene el cierre216 y su evidencia de pruebasCPU/i686/sanitizadores ySDL/GL conservada. No son ejecuciones nuevas ni medidas de los cambiosP0/P1, que siguen pendientes; sin certificación físicaEM250.


El cierre de la versión 0.215.0 (`cierres/RONDA-215.md`) registra pruebas de la ronda para CPU normal, i686, sanitizadores y SDL/GL dentro del alcance del plan. El mismo cierre indica expresamente que no se probó físicamente la GPU de la eMachines EM250/GMA950 ni se certificaron FPS en ese equipo.

Por tanto:

- La existencia de pruebas i686 no significa que el rendimiento de la GMA950 esté certificado.
- Una ejecución con Mesa por software no reemplaza una medición en el portátil.
- El informe de hardware mide CPU de actualización, CPU de envío y espera de presentación, no tiempo GPU exacto.
- Ninguna ganancia de FPS puede declararse antes de realizar mediciones repetibles en la EM250.

---

## 14. ARCHIVOS QUE DEBE LEER LA IA ANTES DE PROGRAMAR

> **ESTADO REVISADO216:** RUTAS TRAS DEPURACIÓN — Los contratos JOURNEY-BACKGROUND-121.md, JOURNEY-TERRAIN-122.md, JOURNEY-SUIT-125.md y JOURNEY-FLIGHT-ART-095.md de la lista histórica ya no están en el árbol activo. Consultar los módulosC++ respectivos, el reporte consolidado y contratos gráficos vigentes. Si se requiere el texto histórico: `git show ronda-216:reference/NOMBRE.md`. No restaurarlos como nueva documentación vigente ni bloquear la lectura por su ausencia.


Orden recomendado:

1. `README.md`
2. `PLAN-1x1-1.7.57.md`
3. `reference/GRAPHICS-OPTIMIZATIONS-1757.md`
4. `reference/GRAPHICS-DIAGNOSTICS-208.md`
5. `reference/CLASSIC-RENDER-CONTEXT-213.md`
6. `reference/CLASSIC-RESOLUTION-215.md`
7. `reference/PRESENTATION-PACING-211.md`
8. `reference/JOURNEY-BACKGROUND-121.md`
9. `reference/JOURNEY-TERRAIN-122.md`
10. `reference/JOURNEY-SUIT-125.md`
11. `reference/JOURNEY-FLIGHT-ART-095.md`
12. `src/main.cpp`
13. `src/visual_renderer.hpp`
14. `src/classic_render_context.hpp`
15. `src/journey_host.hpp`
16. `src/journey_visual.hpp`
17. `src/journey_suit_art.hpp`
18. `src/eva_art.hpp`
19. `src/scorch_art.hpp` y `src/scorch.hpp`
20. `src/ship_flight_art.hpp` y `src/ship_cabin.hpp`
21. `src/journey_background.hpp`
22. `src/journey_terrain.hpp` y `src/journey_terrain_gl.hpp`
23. `src/journey_rect_batch_gl.hpp` y `src/lighting_renderer.hpp`
24. `src/journey_diagnostics.hpp`, `src/hardware_report.hpp` y `src/hardware_metrics.hpp`
25. `Makefile` y las pruebas existentes de cada subsistema.

---

## 15. ENTREGABLES QUE DEBE PRODUCIR LA IA IMPLEMENTADORA

Al terminar, entregar:

1. El proyecto fuente modificado.
2. Lista de archivos modificados y explicación concreta del algoritmo anterior y nuevo.
3. Pruebas ejecutadas, con comando, arquitectura, renderer y resultado.
4. Comparaciones visuales exactas o una explicación precisa de las que no pudieron ejecutarse.
5. Tabla de rendimiento antes/después con media, p50, p95, p99 y máximo.
6. Separación de tiempos de actualización CPU, envío CPU, espera de swap y cualquier medición GPU real disponible.
7. Memoria añadida o reducida por cada caché/buffer.
8. Lista de invalidaciones cubiertas y pruebas de cambio de mundo/partida/calidad.
9. Limitaciones restantes y pruebas físicas pendientes en la EM250.

**Resultado final esperado:** Voyager Native debe realizar menos trabajo repetido por fotograma y conservar la imagen, los efectos, las animaciones, la simulación y la compatibilidad con OpenGL 1.4. El éxito se determina mediante equivalencia y medición, no por la cantidad de cambios incluidos en el código.
