# INFORME TÉCNICO PARA IA IMPLEMENTADORA
# Optimización de rendimiento de Voyager Native 0.215.0 en eMachines EM250

**Tipo de documento:** especificación de auditoría e implementación para una IA programadora.  
**Proyecto analizado:** Voyager Native 0.215.0, base 1.7.57, C++17.  
**Equipo objetivo:** eMachines EM250, Intel Atom N270 a 1,60 GHz, Intel GMA 950, sistema Linux x86 de 32 bits.  
**Objetivo principal:** aumentar la fluidez y reducir el coste de CPU, llamadas OpenGL, rasterización, copias y transferencias de texturas sin reducir intencionadamente la calidad gráfica.  
**Prioridad:** optimizaciones internas que mantengan exactamente el mismo resultado visual. La reducción de resolución o de efectos no es la primera solución.

---

## 0. INSTRUCCIÓN PRINCIPAL PARA LA IA IMPLEMENTADORA

Actúa como ingeniero de rendimiento C++ especializado en motores 2D, SDL2, OpenGL de funciones fijas y hardware x86 antiguo.

Debes auditar y optimizar el proyecto Voyager Native 0.215.0 para una eMachines EM250 equipada con Intel Atom N270 y GPU integrada Intel GMA 950. Trabaja sobre el código fuente real, no sobre suposiciones generales.

Implementa las mejoras por etapas, empezando por las que tienen mayor probabilidad de reducir trabajo repetitivo de CPU o llamadas al controlador gráfico. Mantén el aspecto visual, las animaciones, la simulación y la compatibilidad con el hardware objetivo.

**No conviertas el proyecto en una versión gráfica inferior.** No elimines luces, reflejos, agua, lava, escarcha, vegetación, partículas, animaciones, sombras, detalles de los vehículos ni capas del fondo para conseguir más FPS. No cambies los valores gráficos predeterminados. No congeles animaciones para conseguir aciertos de caché.

Antes de editar:

1. Lee `README.md`, `PLAN-1x1-1.7.57.md`, `reference/GRAPHICS-OPTIMIZATIONS-1757.md`, los contratos de cada subsistema y los archivos fuente mencionados en este informe.
2. Comprueba el estado real del código. Algunas optimizaciones ya existen y no deben duplicarse.
3. Establece una medición de referencia con las herramientas que ya incorpora el proyecto.
4. Identifica qué modo está limitado por CPU de actualización, CPU de envío gráfico o espera de intercambio de buffers.
5. Implementa una mejora cada vez y compara el resultado con la versión de referencia.

Cada cambio debe incluir: explicación del cuello de botella, archivos afectados, algoritmo anterior, algoritmo nuevo, invalidación de caché, límites de memoria, pruebas de equivalencia y medición antes/después.

No declares una mejora de FPS sin medirla. No afirmes que una prueba con Mesa por software certifica el rendimiento de la GMA 950.

---

## 1. HARDWARE OBJETIVO Y RESTRICCIONES

### 1.1 Hardware

- CPU: Intel Atom N270, 1,60 GHz, arquitectura x86 de 32 bits.
- GPU: Intel Graphics Media Accelerator 950 (GMA 950), integrada.
- Controlador gráfico Linux habitual: familia Intel i915/Mesa, cuya versión real debe obtenerse en el portátil.
- Memoria RAM instalada: no asumir una cantidad fija; medirla en el equipo.
- Objetivo de compilación: i686 con SSE2.

El Atom N270 tiene un presupuesto de CPU muy limitado. El coste de recorrer imágenes, calcular geometría, ordenar datos, hacer búsquedas en contenedores, copiar memoria y preparar miles de primitivas puede ser importante incluso cuando la resolución es pequeña.

La GMA 950 también es una GPU antigua. La aplicación debe mantener una ruta gráfica sencilla y compatible con OpenGL de funciones fijas. No se debe introducir una dependencia obligatoria de shaders modernos, OpenGL moderno, VBO, FBO core o funciones que la máquina no ofrezca.

### 1.2 Configuración de compilación existente

El `Makefile` ya contempla:

```make
CXXFLAGS ?= -O2 -std=c++17
```

Para i686:

```make
-m32 -march=i686 -mtune=atom -msse2 -mfpmath=sse
```

Mantener esta base salvo que una medición comparativa demuestre un beneficio real y se compruebe la compatibilidad. No sustituirla por `-march=native`; no recomendar `-O3` como mejora automática. El aumento de optimización del compilador no garantiza mejores resultados en el Atom N270 y puede incrementar el tamaño del código.

### 1.3 Compatibilidad gráfica

El código crea un contexto OpenGL 1.4 en las rutas clásica y Expedición. Las optimizaciones deben funcionar con la ruta de funciones fijas y arrays de vértices de OpenGL 1.1 o superior.

Mantener:

- `SDL2` como capa de ventana, eventos y presentación.
- OpenGL 1.4 de funciones fijas como ruta base.
- Texturas `GL_NEAREST` para conservar el pixel art.
- Los modos de mezcla, alfa, orden de dibujo, recortes y coordenadas originales.
- Los fallbacks existentes cuando una extensión opcional no esté disponible.

No crear una ruta de renderizado que dependa obligatoriamente de GLSL, VBO, VAO, FBO core, temporizadores GPU o extensiones no verificadas en la GMA 950.

---

## 2. ARQUITECTURA GRÁFICA DEL PROYECTO

El proyecto contiene dos rutas de juego principales que deben perfilarse por separado.

### 2.1 Modo clásico / superficie

Archivos de referencia:

- `src/main.cpp`
- `src/visual_renderer.hpp`
- `src/classic_render_context.hpp`
- `src/classic_render_context.hpp` (cachés del cielo y contexto de vegetación)
- `src/lighting_renderer.hpp`
- `src/strata.hpp` y archivos relacionados con el terreno
- `src/hardware_report.hpp`

La ruta clásica utiliza `SceneArt` para construir el mundo, dibujar el personaje EVA, la herramienta, el vehículo, el terreno, el panorama y los efectos. La vista interna dispone de resoluciones aprobadas de 480×272, 800×450 y 960×540. No introducir 640×360 ni alterar la lista de resoluciones definida por el proyecto.

En `src/main.cpp`, la ruta del personaje llama a `SceneArt::drawEva()` y `SceneArt::drawTool()` aproximadamente en las líneas 1237–1239 del snapshot auditado.

### 2.2 Modo Expedición / Journey

Archivos de referencia:

- `src/journey_host.hpp`
- `src/journey_visual.hpp`
- `src/journey_suit_art.hpp`
- `src/ship_flight_art.hpp`
- `src/journey_lighting_gl.hpp`
- `src/lighting_renderer.hpp`
- `src/journey_terrain.hpp`
- `src/journey_terrain_gl.hpp`
- `src/journey_background.hpp`
- `src/journey_rect_batch_gl.hpp`
- `src/journey_diagnostics.hpp`

La zona lógica de mundo usada por Journey es 674×445; la ventana inicial del Host se crea a 960×540. El renderizador conserva cachés de fondo, atlas de terreno, vegetación, sprites y lotes de rectángulos. No sustituir estos sistemas por otros sin demostrar que el nuevo camino es más rápido y visualmente idéntico.

### 2.3 Presentación y resolución

El proyecto ya contiene control de límite de presentación y escala raster del mundo. La escala del mundo clásico permite 50–400 %, con 100 % como valor predeterminado y adaptación automática desactivada por defecto. Journey/Host dispone también de política de resolución y adaptación descrita en sus documentos.

No activar automáticamente escalas inferiores ni la adaptación automática. Son mecanismos opcionales que pueden cambiar el muestreo de la imagen. Este informe busca primero reducir el trabajo interno conservando el mismo raster de origen.

---

## 3. OPTIMIZACIONES YA EXISTENTES: NO DUPLICARLAS

La IA debe reconocer y reutilizar estos sistemas antes de crear nuevos.

| Subsistema | Implementación que ya existe | Directriz |
|---|---|---|
| Lotes de rectángulos Journey | `JourneyRectBatchGL` y `RectBatch` agrupan primitivas y las envían con `glDrawArrays`. | No sustituir por un `glBegin/glEnd` por rectángulo. Mantener límites y orden entre pasadas. |
| Atlas de terreno Journey | `JourneyTerrainGL` usa un atlas de 1024×512 con páginas de 64×64 y `TextureQuadBatch`. | No crear un segundo atlas equivalente. Optimizar invalidación y generación de páginas. |
| Caché de páginas de terreno | `JourneyTerrain` conserva hasta 128 páginas y usa `std::map` para localizarlas. | No describir la búsqueda normal como lineal: `std::map::find` es logarítmico. El barrido LRU para expulsar una página sí es lineal, pero sucede al insertar con caché llena. |
| Cielo Journey | `JourneyBiomeContext` y `JourneySkyRows` conservan la mezcla y 112 filas de cielo. | No recalcular el gradiente completo cada fotograma ni duplicar estas cachés. |
| Fondo Journey | `JourneyBackground` conserva bandas, dos frames, panorama, atmósfera y cachés de mezcla. | Mejorar invalidación/recomposición; no crear una caché paralela sin medir. |
| Vegetación Journey | `FloraSpatialIndex` selecciona candidatos visibles de árboles y plantas con márgenes propios. | Preservar orden, copias en mundos estrechos y fallback por falta de memoria. |
| Vegetación clásica | `ClassicFloraView` reutiliza el índice para árboles y plantas. | No volver al recorrido completo en cada fotograma salvo fallback. |
| Cielo clásico | `ClassicSkyRows` guarda el gradiente opaco sin cuantizar la mezcla ni la luz. | No reconstruir el gradiente si no cambia su clave. Las estrellas siguen siendo dinámicas. |
| Nubes y bandas | Existen cachés de imágenes/bandas y texturas en las clases de fondo. | Conservar límites de caché y claves completas. |
| Iluminación de máscaras | `lighting::Renderer` ya conserva texturas de máscaras y aperturas/meshes. | No recalcular máscaras o mallas si no cambian mundo, origen, dirección o parámetros. |
| Perfil de efectos | `JourneyGraphics210` y configuración clásica separan opciones de dibujo. | No activar un preset inferior por defecto ni modificar simulación/RNG. |
| Perfilado | `JourneyDiagnostics` y `hardware::Report` ya existen. | Extenderlos con contadores útiles antes de incorporar otra infraestructura. |
| Límite de presentación | `PresentationPacer` y `PresentationTicks` separan el dibujo del avance del modelo en Host/gestor. | No usar el framerate para saltar pasos de simulación ni crear ráfagas para recuperar tiempo. |

La documentación de referencia es `reference/GRAPHICS-OPTIMIZATIONS-1757.md`, `reference/GRAPHICS-DIAGNOSTICS-208.md`, `reference/CLASSIC-RENDER-CONTEXT-213.md`, `reference/CLASSIC-RESOLUTION-215.md` y `reference/PRESENTATION-PACING-211.md`.

---

## 4. PARCHE LOCAL EM250 YA INCORPORADO EN LA COPIA OPTIMIZADA

La copia local preparada a partir de 0.215.0 contiene tres cambios. La IA debe tratarlos como trabajo ya presente, revisar su corrección y completar sus pruebas; no volver a implementarlos desde cero.

### 4.1 Agrupación de rectángulos de iluminación de Expedición

**Archivo:** `src/journey_lighting_gl.hpp`  
**Clase:** `JourneyLightingGL::Painter`

Antes, `Painter::rect()` ejecutaba para cada rectángulo:

- `glDisable(GL_TEXTURE_2D)`
- `glColor4f(...)`
- `glBegin(GL_QUADS)`
- cuatro `glVertex2d(...)`
- `glEnd()`

Ahora acumula vértices y colores en `std::vector<Vertex>` y envía el lote con arrays de cliente y `glDrawArrays(GL_QUADS, ...)`. Reserva inicialmente capacidad para 8192 vértices y expone contadores `rectBatches` y `rectQuads`.

**Objetivo:** reducir cientos de envíos pequeños a uno por lote de resaltados de cada pasada de iluminación, manteniendo los mismos rectángulos.

**Invariantes que deben conservarse:**

- Coordenadas, anchura, altura y orden de los rectángulos.
- Valores RGB y alfa en coma flotante.
- `GL_ONE, GL_ONE_MINUS_SRC_COLOR` durante los resaltados y restauración posterior a `GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA`.
- `GL_SCISSOR_TEST` y la región exacta de recorte del mundo.
- Estado de arrays de vértices, arrays de colores, texturas y color actual GL.
- Las máscaras ray-clipped, las luces de casco y los haces siguen usando su ruta original.
- No añadir shaders ni FBO.

**Estado de verificación:** la comprobación sintáctica aislada del encabezado fue satisfactoria con prototipos temporales de GL, pero eso no sustituye una compilación real SDL2/OpenGL ni la comparación de framebuffer. La prueba `make test-journey-lighting-batch` está añadida y debe ejecutarse con dependencias reales y contexto GL.

**Trabajo adicional permitido:** comprobar si la capacidad inicial evita reasignaciones en todos los casos reales; medir `rectBatches`, `rectQuads`, tiempo CPU de iluminación y framebuffer. Si se introduce un límite o vaciado por fragmentos, demostrar que no cambia el orden de mezcla.

### 4.2 Consultas de agua/lava/escarcha por tramo de celda

**Archivos:** `src/journey_suit_art.hpp` y `src/visual_renderer.hpp`  
**Funciones:** `JourneySuitArt::tint()` y `SceneArt::wetTint()`

El mundo está dividido en celdas de 16×16 píxeles. Los valores de agua, lava y escarcha son constantes dentro de cada celda. Antes, el procesamiento de cada píxel opaco consultaba los mapas de agua/lava y el conjunto de escarcha repetidamente.

La implementación nueva conserva, para cada fila rasterizada, la clave de la última celda horizontal consultada. Sólo vuelve a buscar los valores en `std::map`/conjuntos cuando el píxel entra en otra celda.

**Invariantes:**

- Centro de píxel y redondeo de cámara originales.
- Cálculo de la columna para dirección normal y espejada.
- Selección de la fila y la celda, incluyendo cruces de borde.
- Orden de aplicación de agua/escarcha y lava.
- Fórmulas RGB, redondeo, canal alfa y dimensiones de la imagen.

**Prueba disponible:** `make test-liquid-tint-cache`. La prueba diferencial compara el resultado contra el algoritmo anterior en 24 escenarios y debe producir igualdad exacta de bytes RGBA. En la ejecución registrada se obtuvo `LIQUID_TINT_CACHE_PASS cases=24 exact_rgba=1 mirrored=1 frost=1 water_lava=1`.

**Límite:** esta optimización reduce búsquedas por píxel, pero no evita por sí sola rasterizar el traje, recorrer la imagen ni subir una textura completa a OpenGL en cada fotograma. Esas tareas constituyen otro objetivo descrito más abajo.

### 4.3 Clave fija del vehículo clásico

**Archivo:** `src/visual_renderer.hpp`  
**Función:** `SceneArt::drawShip()`

La clave del vehículo de superficie contiene siempre 34 valores: ocho parámetros de pose/estado y las 26 coordenadas de 13 puntos de cubierta. Se sustituye el `std::vector<double>` temporal por `std::array<double, 34>`.

**Objetivo:** eliminar una asignación dinámica por llamada al comprobar la caché.

**Invariantes:** los 34 valores y el criterio de invalidación deben permanecer idénticos. No omitir puntos ni redondear valores.

**Importante:** este cambio afecta al vehículo de superficie del modo clásico. No resuelve el uso de vectores dinámicos y la rasterización del vehículo animado de Journey, que vive en `src/journey_visual.hpp` y `src/ship_flight_art.hpp`.

---

## 5. CUELLOS DE BOTELLA PENDIENTES Y MEJORAS A IMPLEMENTAR

Las prioridades de esta sección son candidatos detectados en el código. No son afirmaciones de FPS ganados ni pruebas de que cada candidato sea el mayor coste en el portátil. La IA debe confirmar cada uno con medición.

# PRIORIDAD P0 — medir y corregir primero

## 5.1 Modo clásico: subida redundante de la textura EVA

**Archivos:** `src/visual_renderer.hpp`, `src/main.cpp`  
**Funciones:** `SceneArt::drawEva()`, `SceneArt::drawTool()`, `SceneArt::wetTint()`  
**Punto de llamada:** `src/main.cpp`, llamadas a `art.drawEva(...)` y `art.drawTool(...)`.

### Comportamiento actual observado

`SceneArt::drawEva()` crea `eva::scaled(pose, scale)`, aplica `wetTint()` y, cuando hay marcas, `scorch::paint()`. Después actualiza la textura con `glTexSubImage2D()`.

La condición de actualización incluye:

```cpp
!haveEva || evaKey != key || wet || hot || marks || evaWetUploaded
```

Por tanto, cuando los punteros `wet`, `hot` o `marks` no son nulos, la imagen se reconstruye/sube aunque la información relevante de esas celdas no haya cambiado. En `main.cpp` se pasan punteros de agua/lava cuando existen celdas en el mundo, no necesariamente sólo cuando el personaje está dentro del líquido.

`SceneArt::drawTool()` presenta un patrón parecido: los punteros de agua/lava fuerzan una copia, tinte y `glTexSubImage2D()` del recurso de herramienta aunque el resultado pueda ser idéntico al del fotograma anterior.

### Implementación requerida

1. Añadir una clave de invalidez de presentación para EVA y herramienta. Debe representar los datos que cambian realmente los píxeles, no sólo la existencia de un puntero.
2. Separar la clave de pose de la clave ambiental.
3. La clave ambiental debe cubrir exactamente las celdas de agua, lava y escarcha que intersectan el rectángulo rasterizado del personaje/herramienta, incluyendo la transformación de cámara, dirección espejada y las celdas del borde.
4. Incorporar una revisión explícita de los mapas si el modelo ya dispone de ella. Si no existe, calcular un fingerprint únicamente sobre la región afectada, no sobre el mundo entero en cada fotograma.
5. Guardar el último resultado rasterizado y la última clave. Si la clave completa es idéntica, no ejecutar `glTexSubImage2D()`.
6. Mantener la animación EVA: `eva::joints()` y `eva::model()` usan tiempo, fase, marcha, vuelo, natación, empuje, dirección, herramienta, lámpara y otros valores para cambiar píxeles. No eliminar el tiempo de la clave si visualmente afecta al modelo.
7. Para el traje seco, utilizar la caché existente por pose. Para el traje mojado/quemado, recalcular sólo al cambiar la pose o la huella local de líquidos/escarcha.
8. En herramienta, conservar la clave de `frame.degrees`, `frame.phase`, la pose/grip, dirección y estado ambiental que realmente afectan la imagen.
9. Limitar la memoria retenida. El traje y la herramienta son recursos únicos de la escena; no crear un atlas ilimitado por cada coordenada o cámara.

### Pruebas obligatorias

- Comparar el raster del método anterior y el optimizado píxel a píxel.
- EVA quieto, caminando, saltando, volando, usando jetpack y nadando.
- Personaje normal y espejado.
- Cámara quieta y en movimiento fraccionario.
- Agua, lava, agua + lava, escarcha y marcas de quemadura.
- El personaje cerca de los bordes de celdas de 16×16.
- Herramientas diferentes, fases animadas y arma de combate.
- Verificar que el número de subidas de textura cae cuando la imagen no cambia y aumenta cuando debe cambiar.

**Criterio de éxito:** mismo RGBA final y menos subidas/rasterizaciones repetidas en escenas con agua/lava presentes.

## 5.2 Journey: coste de reconstrucción del traje EVA y conversión a spans

**Archivos:** `src/journey_host.hpp`, `src/journey_suit_art.hpp`, `src/journey_visual.hpp`, `src/eva_art.hpp`, `src/scorch_art.hpp`  
**Funciones:** `JourneyHost::draw()`, `JourneySuitArt::body()`, `JourneySuitArt::hand()`, `JourneyVisual::Sprite::set()`.

### Comportamiento actual observado

Mientras el EVA está visible, `JourneyHost::draw()` llama a `JourneySuitArt::body()` en cada dibujo. `body()` genera `eva::scaled(pose, scale)`, puede aplicar tinte de líquidos y escarcha, pinta marcas de quemadura y devuelve una imagen `Raster`.

A continuación, `suitSprite_.set(std::move(body.image))` compara dimensiones y bytes; si cambia, vuelve a construir la lista de spans de color. El dibujo final emite esos spans mediante el lote de rectángulos.

El método `Sprite::set()` ya evita reconstruir spans cuando los bytes son idénticos, pero el trabajo de crear el raster, aplicar tinte y comparar el buffer puede seguir ocurriendo cada fotograma.

Además, `JourneyHost::draw()` llama a `JourneySuitArt::hand()` para la herramienta cuando corresponde y llama a `JourneySuitArt::flames()` en el EVA visible.

### Implementación requerida

1. Instrumentar por separado: llamadas a `eva::scaled`, píxeles de tinte, `scorch::paint`, comparaciones de `Sprite::set`, reconstrucciones de spans y cantidad total de spans dibujados.
2. Crear una caché de presentación del traje con clave explícita basada en todos los parámetros visuales de `eva::Pose`, escala, dirección, lámpara, natación, marcas y huella ambiental local.
3. No asumir que el traje es estático. `eva::model()` usa tiempo en movimiento de extremidades, oscilación corporal, visor, mochila y otros detalles. Una clave que ignore esos valores congelaría partes de la animación.
4. Separar, si la prueba demuestra que es equivalente, capas visuales estables y capas animadas. La capa estable debe conservarse y las capas dinámicas deben regenerarse con los mismos valores temporales que usa el renderer original.
5. Reutilizar buffers `Raster` y vectores de spans para evitar crear y destruir almacenamiento cada fotograma. La reutilización no debe dejar datos del fotograma anterior en zonas transparentes.
6. Evitar volver a convertir el raster completo a spans cuando sólo cambie una capa pequeña. Una actualización incremental por filas/regiones es válida sólo si reproduce exactamente el mismo raster y el mismo orden de composición.
7. Aplicar la misma idea a `JourneySuitArt::hand()` cuando la frame de herramienta y su tinte ambiental sean idénticos.
8. No cachear llamas de escarcha/quemadura con una clave incompleta: la animación de `scorch::flames()` depende del tiempo, el contacto y los líquidos.

### Pruebas obligatorias

- Comparación RGBA de traje completo antiguo/nuevo.
- Comparación exacta de spans o del framebuffer final.
- Animación idle: comprobar que respiración, movimiento mínimo y reflejo del casco continúan.
- Marcha, jetpack, natación, dirección invertida, lámpara y herramienta.
- Quemaduras y llamas con los dos focos activos y con agua/lava.
- Reanudación de partida y cambio de planeta: ninguna clave puede conservar datos del mundo anterior.
- Verificar número de reconstrucciones, bytes procesados y spans por fotograma.

**Criterio de éxito:** reducción de rasterizaciones y conversiones repetidas sin perder un solo detalle o fotograma de animación.

## 5.3 Journey: rasterización completa del vehículo animado en cada cambio temporal

**Archivos:** `src/journey_visual.hpp`, `src/ship_flight_art.hpp`, `src/ship_cabin.hpp`  
**Funciones:** `JourneyVisual::articulatedImage()`, `JourneyVisual::flightImage()`, `ship::flight_art::render()`, `ship::flight_art::rotate()`.

### Comportamiento actual observado

`JourneyVisual::articulatedImage()` crea una clave `std::vector<double>` en cada llamada. Si el vehículo está en movimiento, incluye `p.time`, por lo que la clave cambia continuamente cuando hay motor, RCS o empuje.

Cuando cambia la clave, ejecuta `ship::flight_art::render(p, cabin)`, que vuelve a dibujar el vehículo en un raster de 320×320 píxeles. La función `rotate()` realiza una rotación por vecino más cercano cuando hay inclinación. Si el ángulo es cero, devuelve el raster por valor, lo que puede generar una copia de memoria de la imagen.

La cabina ya está parcialmente cacheada mediante `CabinCompositor`; no reconstruirla innecesariamente.

### Implementación requerida

1. Sustituir la clave dinámica por una clave de tamaño fijo cuando el número máximo de campos sea estático. Incluir todos los campos que afectan realmente el raster y el bloque de coordenadas de cubierta cuando `deck` está activo.
2. No eliminar `p.time` de la clave si las llamas, la animación de RCS, la vibración del cuerpo, el escape o las luces realmente cambian con el tiempo.
3. Separar las partes de la nave que no cambian por fotograma de las partes animadas: casco/cabina, tren de aterrizaje, rampa, toberas, escape y RCS. Utilizar el mismo orden de composición y el mismo alfa.
4. Cachear partes estáticas con una clave que incluya pose, cabina, tren, cubierta y geometría. Las capas dinámicas deben seguir actualizándose con el tiempo original.
5. Evitar copiar un `Raster` de 320×320 cuando no hay rotación. Preferir una referencia/constante o transferir propiedad sin duplicación, siempre que no se invalide el buffer mientras se dibuja.
6. Si hay inclinación, evitar volver a rotar la capa estática completa cuando la geometría no ha cambiado. Cualquier separación de capas debe demostrar que la rotación y el orden de mezcla producen el mismo resultado.
7. Reutilizar el buffer de salida de 320×320 y evitar asignaciones temporales por fotograma.
8. Mantener exactos el movimiento del tren, compresión, piernas, anclajes, rampa, puntos de cubierta, cabina, llamas, RCS y vibración del motor.

### Pruebas obligatorias

- Fotogramas con nave inmóvil, motores apagados y encendidos.
- Despegue, vuelo, RCS, aterrizaje, tren desplegándose y rampa.
- Inclinación cero y valores fraccionarios de inclinación.
- Cabina con piloto, luces y compuertas.
- Deck/cubierta activo e inactivo.
- Comparación píxel a píxel de las imágenes 320×320 y framebuffer final.
- Medir rasterizaciones, rotaciones, copias de bytes, tamaño de clave y tiempo CPU.

**Criterio de éxito:** el casco y los componentes invariantes no se regeneran por cambios exclusivos de llamas o tiempo; los componentes animados siguen siendo idénticos.

## 5.4 Journey: evitar comparaciones completas del mundo en cada preparación del terreno

**Archivos:** `src/journey_terrain.hpp`, `src/journey_terrain_gl.hpp`, `src/core.hpp` y puntos de mutación del terreno que identifique la IA.

### Comportamiento actual observado

`JourneyTerrain::draw()` llama a `prepare()` antes de dibujar las páginas. `prepare()` valida y compara vectores completos como `crust`, `biomes`, `w.original` y `w.tiles` para detectar cambios. En mundos grandes, algunas de estas comparaciones pueden visitar una cantidad considerable de celdas en cada fotograma.

Cuando `tiles_ != w.tiles`, el código recalcula el límite superior abierto y borra `pages_` completo. Esto puede invalidar todas las páginas aunque el cambio de terreno afecte sólo a una pequeña región.

La caché mantiene hasta 128 páginas. La búsqueda `pages_.find(key)` usa `std::map`; no es una búsqueda lineal. La selección del elemento LRU mediante `std::min_element` sí recorre las páginas cuando se expulsa una al estar llena.

### Implementación requerida

1. Perfilar el coste de las comparaciones de vectores frente al coste de `Strata::bake()`, la copia de páginas y las subidas `glTexSubImage2D()`.
2. Diseñar revisiones monotónicas de terreno en memoria, no persistentes. Cada operación que cambia un tile debe incrementar la revisión correspondiente.
3. Separar revisiones de datos estáticos del planeta (semilla, dimensiones, biomas, costra/pristine) y revisiones de terreno editable.
4. Preferir revisiones por columna o por región/página. Un cambio en un tile debe invalidar sólo las páginas cuya rasterización depende de esa celda y de sus vecinos necesarios para bordes/cuevas/paletas.
5. Conservar las comprobaciones robustas actuales en límites de entrada, carga de partida y reconstrucción de mundo. La revisión no puede hacer que un cambio quede invisible por una ruta de mutación olvidada.
6. Si no se pueden instrumentar todos los puntos de mutación con seguridad, no eliminar la comparación global hasta disponer de una prueba de cobertura. Se puede usar una estrategia híbrida durante la transición.
7. Actualizar `JourneyTerrainGL::revisions_` y subir únicamente las páginas realmente modificadas. Mantener el atlas y el batching actuales.
8. Mantener un fallback de invalidación completa al sustituir mundo, cargar partida, cambiar calidad/variantes o detectar inconsistencia.
9. Mantener la memoria acotada y los números de slot válidos para las 128 páginas.

### Pruebas obligatorias

- Minería y modificación de un solo tile: identificar exactamente qué páginas cambian.
- Cambios en borde de página 64×64 y en costuras de mundo circular.
- Cambios en cuevas, techo, bioma y costra cuando sean aplicables.
- Sustituir mundo/planeta, cargar partida y volver a entrar.
- Cambiar perfil de calidad y detalle del terreno.
- Comparar el framebuffer completo con la ruta anterior.
- Contar comparaciones de celdas, páginas reconstruidas, páginas subidas, invalidaciones y memoria.

**Criterio de éxito:** una modificación local del terreno no obliga a comparar/copiar todo el mundo ni a regenerar todas las páginas si no es necesario.

# PRIORIDAD P1 — optimizaciones de alto potencial tras P0

## 5.5 Journey: recomposición del panorama causada por el movimiento de cámara

**Archivo:** `src/journey_background.hpp`  
**Clases y métodos:** `JourneyBackground::frame()`, `JourneyBackground::panorama()`, `JourneyVisual::Sprite::set()`.

### Comportamiento actual observado

`JourneyBackground` conserva bandas y dos frames en caché. Sin embargo, el desplazamiento de cámara modifica los offsets parallax de los frames. Cuando cambia la clave de desplazamiento, `frame()` reconstruye una imagen de 674×160 píxeles combinando capas. Después `panorama()` puede copiar esa imagen, mezclar dos familias de bioma byte a byte y actualizar `panorama_`. La conversión de esa imagen a spans puede volver a ejecutarse.

Esta ruta es un buen candidato para medir porque se puede repetir en cada movimiento de cámara, aunque las bandas originales no hayan cambiado.

### Implementación propuesta

1. Añadir contadores de frames reconstruidos, píxeles copiados, píxeles mezclados, cambios de clave y spans regenerados.
2. Medir el coste en escenas con 0, 1, 2 y 3 capas de crestas y con mezcla de dos familias de bioma.
3. Investigar una ruta por capas que dibuje las bandas desde sus texturas con offsets UV/parallax en lugar de reconstruir la composición CPU completa en cada movimiento.
4. Mantener idénticas la transparencia, premultiplicación, orden de capas, desplazamientos, familia de bioma, mezcla `t`, color inferior y recorte.
5. Usar únicamente operaciones compatibles con GL1.4 y las texturas ya disponibles. No exigir shaders.
6. Si la solución por capas cambia el orden alfa o provoca diferencias visuales, conservar la ruta anterior y probar una actualización parcial de filas/regiones.
7. Mantener una ruta de referencia para comparación exacta.

**Criterio de éxito:** el movimiento de cámara no debe reconstruir y copiar la imagen completa cuando se pueda resolver mediante offsets de textura sin modificar el resultado.

## 5.6 Modo clásico: recomposición y subida del panorama

**Archivo:** `src/visual_renderer.hpp`  
**Métodos:** `SceneArt::panoramaFrame()` y `SceneArt::panorama()`.

### Comportamiento actual observado

Hay dos `PanoramaFrame` con raster CPU y textura GL. Se reutiliza el almacenamiento de 480×160, pero cuando cambia la familia, el número de capas o los desplazamientos parallax se vuelve a componer la imagen, se premultiplica el alfa por píxel y se sube con `glTexSubImage2D()`.

### Implementación propuesta

1. Medir cuántas veces cambia `shifts` por segundo en movimiento normal.
2. Contar píxeles compuestos y bytes subidos por fotograma.
3. Evaluar dibujo de bandas por capas con offsets de textura, o actualización circular/parcial de regiones, sin cambiar el muestreo nearest ni la premultiplicación.
4. Reutilizar siempre los buffers CPU existentes; evitar `Raster` temporal de 480×160 en cada actualización.
5. Mantener la imagen idéntica en las tres resoluciones internas, zooms y familias de planeta.

No asumir que debe cambiarse: sólo implementarlo si el perfilador muestra que esta ruta pesa de forma apreciable.

## 5.7 Journey: raíces de fuego y detección de píxeles con aire

**Archivos:** `src/scorch_art.hpp`, `src/scorch.hpp`, `src/journey_suit_art.hpp`, `src/journey_host.hpp`.

### Comportamiento actual observado

Cuando hay contacto térmico, `JourneySuitArt::flames()` llama a `scorch::flames()`. Este calcula raíces con `scorch::roots()` y recorre pequeñas líneas de píxeles para averiguar si hay aire. La función `scorch::air()` consulta terreno, lava y agua usando la posición de cada píxel.

Es un cálculo dinámico y no se debe eliminar; sí puede evitarse consultar tres estructuras repetidamente para píxeles de una misma celda.

### Implementación propuesta

1. Medir llamadas a `roots()`, `air()`, `World::at()`, `water::Flow::at()` y `lava::at()` por fotograma.
2. Dentro de cada fila o tramo de celda, reutilizar los valores de terreno, agua y lava mientras el píxel permanezca en la misma celda 16×16.
3. Mantener la condición de altura `below`, que sí cambia con la posición vertical del píxel aunque las cantidades de la celda sean constantes.
4. Evaluar una caché de raíces por posición/forma del personaje y revisiones de las celdas locales de líquidos/terreno. Invalidar al cambiar contacto, pose, mundo o estado a bordo.
5. No cachear el patrón temporal de llamas si eso congela su animación.

### Pruebas

Comparar todas las coordenadas y colores generados por las llamas, incluyendo los tramos de aire, agua, lava, suelo y costuras. Repetir para personajes en movimiento y con marcas de quemadura.

## 5.8 Journey: clave dinámica del vehículo y copias de raster

**Archivo:** `src/journey_visual.hpp`  
**Métodos:** `JourneyVisual::articulatedImage()` y `shipImage()`.

Además de la reconstrucción de 320×320 descrita en 5.3, hay claves `std::vector<double>` en `JourneyVisual` para nave y actor. La clave de la nave animada puede incluir `p.time` mientras hay componentes dinámicos. `shipImage()` también construye una clave dinámica para la nave de superficie/estación.

**Implementación propuesta:**

- Sustituir claves de tamaño máximo conocido por `std::array` más una longitud válida, sin cambiar campos ni orden de comparación.
- Identificar el tamaño real de `ship::Deck`; no suponerlo sin comprobar el tipo.
- Reutilizar almacenamiento de clave y evitar asignaciones por llamada.
- Aplicar la misma comprobación a `actorKey` sólo si el número de campos es fijo y el cambio es medible.
- No usar una clave basada en punteros o direcciones de objetos: debe depender de valores visuales y revisiones de contenido.

## 5.9 Comprobaciones OpenGL frecuentes en los bucles de presentación

**Archivos:** `src/main.cpp`, `src/journey_host.hpp`.

Hay comprobaciones `glGetError()` en puntos de inicialización y carga de recursos, que son útiles y deben conservarse. También hay comprobaciones en rutas de presentación por fotograma (por ejemplo, alrededor de `src/main.cpp` tras dibujar y de `JourneyHost::draw()`).

**Implementación propuesta:**

1. Confirmar exactamente cuáles se ejecutan una vez por recurso, una vez por pasada o una vez por fotograma.
2. Conservar las comprobaciones después de crear/subir recursos, en pruebas y en builds de diagnóstico.
3. Evaluar mover las comprobaciones generales por fotograma detrás de una opción de depuración o hacerlas menos frecuentes en builds normales.
4. No eliminar comprobaciones que detecten fallos de recursos ni esconder errores de GL.
5. Medir antes/después en el controlador real. No asumir que `glGetError()` siempre provoca una sincronización completa; tratarlo como posible sobrecoste a comprobar.

---

## 6. OPTIMIZACIONES SECUNDARIAS: SÓLO DESPUÉS DE PERFILAR

### 6.1 Asignaciones dinámicas en rutas de dibujo

Revisar las llamadas repetidas a `std::vector`, `std::string`, `std::map` y objetos `Raster` dentro de rutas que se ejecutan cada fotograma. No eliminar contenedores dinámicos indiscriminadamente: algunos son necesarios para tamaños variables y ya tienen límites/cache.

Objetivos concretos:

- Claves de cache de tamaño fijo: `std::array`.
- Buffers de vértices/span reutilizables con capacidad preasignada y límite verificable.
- Buffers `Raster` reutilizables para los objetos de tamaño fijo.
- Evitar concatenaciones de texto y construcción de listas de códigopoints para HUD si el perfilador demuestra que son relevantes.
- No reservar grandes cantidades de memoria fija sin calcular el coste en la RAM real del EM250.

### 6.2 Formato de vértices

Los batches existentes usan coordenadas `GLdouble` en algunas rutas y colores byte/float según el caso. Se puede evaluar `GLfloat` o coordenadas enteras sólo con una prueba estricta de equivalencia.

No cambiar formatos por intuición: el pixel art usa coordenadas redondeadas, offsets fraccionarios y escalados. Una conversión puede alterar la ubicación del borde de un píxel o el resultado de rasterización del driver.

### 6.3 LRU y límites de caché

Las cachés deben permanecer limitadas. Antes de cambiar un límite:

- Registrar hit/miss/evictions.
- Medir memoria máxima y frecuencia de expulsión.
- Comprobar saltos de cámara, planetas distintos, cambio de calidad y recarga.
- Evitar cachés sin límite basadas en semilla, cámara o timestamp.

### 6.4 Subpasadas y estado GL

Reducir cambios de estado OpenGL sólo si se mantiene la frontera de mezcla, textura, scissor, color y orden original. No unir pasadas que tengan diferentes blend functions, destinos, capas o transparencia.

### 6.5 SIMD y multihilo

No introducir SIMD manual ni multihilo como primera medida. El Atom N270 es débil y antiguo; la sincronización, la caché y el coste de transferencia pueden anular los beneficios. Si se prueba SIMD, usar sólo instrucciones disponibles en el objetivo (SSE2 como mínimo), conservar un camino de referencia escalar y comparar exactitud y velocidad en el equipo real.

OpenGL debe seguir ejecutándose en el hilo/contexto propietario. No mover llamadas GL a hilos sin un diseño explícito de contexto y sincronización.

---

## 7. INSTRUMENTACIÓN Y MEDICIÓN

El proyecto ya ofrece dos mecanismos. Utilizarlos antes de añadir otro.

### 7.1 Informe general de hardware

Archivos:

- `src/hardware_report.hpp`
- `src/hardware_metrics.hpp`

El JSON recoge:

- Arquitectura de punteros.
- Vendor, renderer y versión OpenGL.
- Versión SDL2 y controlador de vídeo.
- Resolución de ventana, drawable y resolución interna.
- RAM reportada por SDL, número de CPUs y presencia de SSE2.
- Tiempo total entre fotogramas.
- Tiempo CPU de actualización (`update_cpu`).
- Tiempo CPU de envío gráfico (`draw_cpu_submission`).
- Espera de presentación/intercambio (`swap_wait`).
- Media, máximo y percentiles superiores p50/p95/p99.

**Interpretación:** `draw_cpu_submission` mide trabajo CPU de envío; no mide tiempo de ejecución GPU. `swap_wait` puede incluir espera de VSync/controlador y tampoco es un temporizador GPU. El informe declara expresamente que no utiliza `glFinish` ni temporizador GPU.

### 7.2 Diagnóstico detallado de Journey

Archivo: `src/journey_diagnostics.hpp`.

Activar:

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

Contadores existentes incluyen drawable y píxeles, batches/quads, páginas/invalidaciones de terreno, builds/hits de mezcla y cielo, candidatos/total de árboles y plantas.

Si hace falta, añadir contadores específicos para rasterizaciones EVA, subidas de texturas, spans de sprites, frames de nave y píxeles recompuestos de panorama. Los contadores deben ser baratos y no cambiar el comportamiento del juego.

### 7.3 Comandos de referencia

**Compilación i686:**

```bash
make clean
make ARCH=i686
```

La máquina de compilación debe tener C++17, make, pkg-config, SDL2, OpenGL y zlib de 32 bits. En Void Linux no se debe ejecutar el script específico de Debian 13 como si fuera universal.

**Prueba de tinte por celda:**

```bash
make ARCH=i686 test-liquid-tint-cache
```

**Prueba SDL/OpenGL del batch de iluminación:**

```bash
make ARCH=i686 test-journey-lighting-batch
```

La segunda prueba necesita dependencias SDL2/OpenGL y entorno gráfico/Xvfb según el Makefile.

**Informe del modo clásico:**

```bash
./bin/voyager-native-i686 \
  --assets "$PWD/assets" \
  --game \
  --planet-seed 12345 \
  --quality 2 \
  --hardware-report /tmp/voyager-classic-em250.json \
  --probe-seconds 20
```

El modo probe es una prueba de tiempo real de una partida nueva; no combinar con `--frames`. Usar un nombre de informe nuevo porque el programa rechaza sobrescribir un destino ya existente.

**Informe de Expedición:**

```bash
./bin/voyager-native-i686 \
  --journey-resume "/ruta/a/partida-de-prueba" \
  --hardware-report /tmp/voyager-journey-em250.json \
  --probe-seconds 20
```

La sonda de Journey es render-only: no avanza la simulación ni guarda progreso. No representa por sí sola FPS de una partida jugable con simulación activa.

**Condiciones de benchmark:**

- Ejecutar desde el escritorio gráfico real del EM250, no desde una sesión SSH sin pantalla.
- Conectar alimentación y evitar que el equipo cambie de frecuencia por batería.
- Cerrar procesos ajenos y no ejecutar una actualización del sistema en paralelo.
- Usar el mismo planeta/semilla, cámara, escena, resolución, perfil y estado de efectos para las comparaciones.
- Hacer al menos tres ejecuciones por variante y alternar orden base/optimizada para reducir sesgo térmico.
- Calentar el juego antes de medir; no medir la carga inicial como si fuera coste por fotograma.
- Registrar el renderer GL real. No aceptar `llvmpipe` como sustituto de la GMA950 al certificar rendimiento físico.
- Comparar p50, p95, p99 y máximo; no basarse sólo en FPS promedio.

---

## 8. MATRIZ DE PRUEBAS DE EQUIVALENCIA VISUAL

Toda modificación de rasterización, geometría o mezcla debe probarse contra una ruta de referencia independiente.

### 8.1 Modo clásico

- Resoluciones internas 480×272, 800×450 y 960×540.
- Zoom mínimo, intermedio y máximo permitido.
- Día, noche, cuevas y superficie con iluminación.
- EVA normal/espejado, seco/mojado, lava, escarcha y quemaduras.
- Herramientas normales y armas.
- Vehículo en estados de tren/pose/rampa.
- Fondos con 0–3 capas y mezclas de bioma.
- Vegetación en mundos anchos y estrechos, costura circular y límites de cámara.
- Cambios de terreno, terreno minado y regeneración/carga de mundo.

### 8.2 Modo Journey

- Vuelo, retorno, aterrizaje, despegue, nave inmóvil y nave en movimiento.
- Iluminación de casco y focos de trabajo, uno y dos focos, muros/oclusiones y clipping.
- Agua, lava, escarcha, contacto térmico y marcas del traje.
- Personaje caminando, saltando, volando, nadando y usando herramienta.
- Panorama con una/dos familias de bioma, mezcla parcial y diferentes capas.
- Terreno normal, cuevas, bordes de página, cambio de tiles y carga de partida.
- Vegetación en diferentes densidades y costuras de mundo circular.
- Redimensionar ventana y comprobar viewport, scissor y textura.

### 8.3 Métodos de comparación

- Comparación exacta byte por byte del raster CPU cuando proceda.
- SHA256 de buffers RGBA antes/después.
- Capturas de framebuffer completas con el mismo renderer y el mismo tamaño.
- Si el driver produce pequeñas diferencias entre entornos, comparar en la misma máquina y mismo renderer. No aceptar una comparación Mesa vs GMA950 como oráculo visual definitivo.
- Mantener pruebas de estado OpenGL: blend, scissor, texture binding, matrices, color actual y client arrays.

---

## 9. INVARIANTES FUNCIONALES QUE NO SE PUEDEN MODIFICAR

Toda implementación debe conservar literalmente:

1. Física, movimiento, colisiones, gravedad, daño y contactos.
2. Actualización temporal, pasos de simulación y separación entre lógica y presentación.
3. Generación procedural de planetas, terreno, biomas, vegetación y semillas.
4. RNG y orden de consumo de números aleatorios.
5. Sistemas de agua, lava, escarcha, clima, exposición y quemaduras.
6. Estado y transiciones de la nave, EVA, herramientas, combate y luces.
7. Formatos de partidas, guardado, carga, autoguardado e importación/exportación.
8. Controles, entrada de teclado/ratón/mando, foco y pausa.
9. Idiomas, textos, HUD, menús y navegación.
10. Calidad, presets y preferencias predeterminados.
11. Tres resoluciones internas aprobadas: 480×272, 800×450 y 960×540. No introducir 640×360.
12. La ruta de OpenGL 1.4 debe seguir siendo funcional.

Las cachés son datos derivados de presentación. Nunca deben convertirse en fuente de verdad del mundo ni persistirse en las partidas.

---

## 10. ORDEN DE IMPLEMENTACIÓN RECOMENDADO

La IA debe seguir este orden. No realizar una reescritura general del renderer.

### Fase 0 — baseline y perfilado

- Compilar el código base para i686.
- Ejecutar suites existentes y obtener informes clásicos/Journey.
- Confirmar renderer GMA950 real y driver.
- Identificar el subsistema con mayor p95 CPU y la proporción entre actualización, dibujo y swap.
- Añadir contadores de trabajo si faltan, sin cambiar el raster.

**Entrega:** tabla base con tiempos, percentiles, renderer, resolución, perfil, temperatura/condición del equipo y comandos exactos.

### Fase 1 — optimizaciones locales de bajo riesgo

- Validar el nuevo batching de iluminación.
- Mantener y ejecutar la optimización por tramo de celda del tinte.
- Mantener la clave fija del vehículo clásico.
- Eliminar asignaciones dinámicas triviales de claves fijas en `JourneyVisual`.
- Reutilizar buffers temporales de tamaño fijo sólo cuando el tamaño y vida útil estén demostrados.

**Entrega:** código, tests unitarios/diferenciales y mediciones.

### Fase 2 — cachés visuales correctas

- Corregir subidas redundantes de texturas en `SceneArt::drawEva()` y `drawTool()`.
- Añadir caché por pose/entorno para EVA de Journey sin congelar animaciones.
- Evitar regenerar spans si el raster final no cambia y estudiar actualización parcial de capas.
- Separar partes estáticas y dinámicas del vehículo animado.

**Entrega:** equivalencia RGBA, recuento de rasterizaciones/subidas/span rebuilds y memoria acotada.

### Fase 3 — terreno y fondos

- Sustituir comparaciones globales repetidas por revisiones de mundo/página si se demuestra completa la cobertura de mutaciones.
- Invalidar sólo páginas de terreno afectadas.
- Reducir recomposición del panorama por desplazamiento de cámara.
- Probar alternativas por capas de textura compatibles con GL1.4.

**Entrega:** pruebas de minería, cambios de mundo, cámara, bioma y framebuffer.

### Fase 4 — efectos y llamadas restantes

- Optimizar las consultas de `scorch::roots()`/`scorch::air()` por celda.
- Revisar comprobaciones OpenGL por fotograma y conservar las de depuración/recursos.
- Auditar cualquier otro cuello medido por `JourneyDiagnostics`.

**Entrega:** informe final con mediciones repetidas en el EM250.

---

## 11. CRITERIOS DE ACEPTACIÓN

Una mejora sólo se acepta cuando cumple todos los puntos aplicables:

- El resultado visual CPU/framebuffer es idéntico, salvo que la tarea haya declarado expresamente una transformación visual (no es el objetivo de este informe).
- Las animaciones mantienen sus fases y no se congelan por una clave incompleta.
- La caché se invalida por todos los datos que afectan al raster.
- La caché tiene límite de memoria y comportamiento definido en OOM.
- No hay cambios en física, RNG, simulación o partidas.
- No se filtran recursos OpenGL ni se destruyen después del contexto.
- No se deja estado GL alterado para el siguiente subsistema.
- La compilación i686 finaliza correctamente con las dependencias del objetivo.
- Las pruebas CPU, SDL/GL y regresiones relevantes pasan.
- Se registra la comparación antes/después en el EM250.
- Se informa qué pruebas no se pudieron ejecutar.

**Medición de mejora:** informar valores reales de media, p50, p95, p99 y máximo para `update_cpu`, `draw_cpu_submission`, `swap_wait` y temporizadores específicos. Si el promedio aumenta pero p95/p99 bajan, explicar el comportamiento. Separar siempre CPU de envío, espera de swap y GPU: el código actual no tiene temporizador de ejecución GPU.

No usar porcentajes estimados como resultados. No escribir “duplica los FPS” ni “mejora X %” sin medición real repetible.

---

## 12. CAMBIOS PROHIBIDOS O NO RECOMENDADOS COMO PRIMERA SOLUCIÓN

No realizar estas acciones para conseguir una mejora artificial:

- Bajar de forma predeterminada la resolución interna.
- Cambiar el preset predeterminado a uno inferior.
- Apagar nubes, horizonte, estrellas, agua, lava, iluminación, vegetación, reflejos, partículas, niebla o animaciones.
- Reducir la cantidad de capas del panorama por defecto.
- Congelar la respiración del EVA, destellos del casco, llamas, RCS, motores o tren de aterrizaje.
- Sustituir texturas por imágenes de menor tamaño sin demostrar equivalencia.
- Eliminar alfa, cambiar blend functions o dibujar los efectos en otro orden.
- Usar `glFinish()` para medir o sincronizar.
- Hacer `glReadPixels()` durante el juego normal.
- Añadir shaders como requisito para la GMA950.
- Convertir toda la lógica en multihilo sin medir.
- Rehacer el motor completo o duplicar los sistemas de caché existentes.
- Cambiar los formatos de guardado o escribir cachés gráficas dentro de las partidas.

La escala interna opcional y los controles de efectos existentes pueden documentarse como herramientas de contingencia para el usuario, pero no sustituyen las optimizaciones de CPU/renderer que se solicitan.

---

## 13. ESTADO DE VALIDACIÓN CONOCIDO

La instantánea 0.215.0 declara pruebas de ronda en CPU normal, i686, sanitizadores y SDL/GL en el alcance descrito por `cierres/RONDA-215.md`. Ese cierre deja expresamente sin probar la GPU física EM250/GMA950 y los FPS en ese hardware.

El parche local EM250 añade la prueba de igualdad exacta del tinte en 24 escenarios. La prueba de framebuffer del batching de iluminación está preparada, pero no fue posible ejecutarla en el entorno donde se creó el parche porque faltaban las cabeceras de desarrollo SDL2/OpenGL y los metadatos `pkg-config` correspondientes.

No existe una medición física certificada de FPS en la eMachines EM250 en el material auditado. No se debe tratar la prueba Mesa/Xvfb, una compilación en otro PC o un análisis estático como sustituto de esa medición.

---

## 14. ARCHIVOS QUE LA IA DEBE LEER PRIMERO

Orden recomendado de lectura:

1. `README.md`
2. `PLAN-1x1-1.7.57.md`
3. `reference/GRAPHICS-OPTIMIZATIONS-1757.md`
4. `reference/GRAPHICS-DIAGNOSTICS-208.md`
5. `reference/CLASSIC-RENDER-CONTEXT-213.md`
6. `reference/CLASSIC-RESOLUTION-215.md`
7. `reference/PRESENTATION-PACING-211.md`
8. `src/main.cpp`
9. `src/visual_renderer.hpp`
10. `src/journey_host.hpp`
11. `src/journey_visual.hpp`
12. `src/journey_suit_art.hpp`
13. `src/eva_art.hpp`
14. `src/scorch_art.hpp` y `src/scorch.hpp`
15. `src/ship_flight_art.hpp`
16. `src/journey_background.hpp`
17. `src/journey_terrain.hpp` y `src/journey_terrain_gl.hpp`
18. `src/journey_lighting_gl.hpp` y `src/lighting_renderer.hpp`
19. `src/journey_rect_batch_gl.hpp`
20. `src/journey_diagnostics.hpp`, `src/hardware_report.hpp` y `src/hardware_metrics.hpp`
21. `Makefile` y las pruebas existentes relacionadas.

---

## 15. RESULTADO FINAL QUE DEBE ENTREGAR LA IA

Al terminar, entregar:

1. Proyecto fuente modificado, manteniendo la identidad de versión/historial de forma honesta.
2. Lista de archivos modificados y descripción técnica de cada cambio.
3. Lista de optimizaciones que ya existían y que se conservaron.
4. Pruebas ejecutadas con comando, arquitectura, renderer y resultado.
5. Comparaciones visuales exactas o explicación de las que no pudieron ejecutarse.
6. Tabla antes/después con tiempos y percentiles, separando CPU de envío y espera de swap.
7. Memoria adicional o reducida por cada caché.
8. Limitaciones restantes y pruebas físicas pendientes en la EM250.

**Condición final:** el proyecto debe mantener su calidad visual y compatibilidad OpenGL 1.4, pero realizar menos trabajo repetido por fotograma. El éxito se determina por medición y equivalencia visual, no por el número de optimizaciones escritas en el changelog.
