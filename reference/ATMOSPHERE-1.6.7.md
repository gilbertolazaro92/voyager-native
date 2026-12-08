# Nubes y estrellas nativas — hito 0.13.0

## Cambio integrado

`src/atmosphere.hpp` traslada de `src/game/render.js` de **Voyager 1.6.7** los métodos `buildStars`, `buildClouds`, `drawStars` y `drawClouds`. `SceneArt` genera el campo al inicializar un planeta y lo descarta al destruir/cambiar su identidad. No consulta posiciones exportadas ni usa un fallback de la semilla anterior.

- **150 estrellas cercanas y 90 lejanas**, con el PRNG, orden de llamadas, colores y tamaños originales. Se conserva el segundo sorteo de color condicional, el mínimo de dominio 1600×900 y el XOR de semilla. `seed + 7` se convierte módulo 2³² como el XOR de JavaScript, incluso cerca de UINT32_MAX.
- **18 nubes en tres capas (4/6/8)**, con dos o tres cúpulas por nube. Se preservan radios, desplazamientos, ancho redondeado, altura, velocidad, parallax, orden de composición y paletas por bioma.
- Las listas se construyen **una vez por identidad**, no por fotograma. La aplicación usa tamaño lógico inicial 480×270, no el tamaño físico de ventana ni el del zoom. Como el original, resize/syncSize sólo modifica los límites de dibujo: no vuelve a sortear las listas. El parallax/recorte se calcula con el viewport actual.
- El dibujo conserva límites por preset, deriva por tiempo, viento visual habilitado/deshabilitado, wrap vertical de estrellas, wrap horizontal de nubes, mezcla de colores y alfa. La generación no consume el RNG de terreno, plantas o árboles.
- Se retiraron **las tres tablas de posiciones** (`originalClouds`, `stars`, `starsFar`) y sus tipos del encabezado generado `visual_data.hpp`; `tools/build_visual.py` ya no las emite. Las paletas y constantes artísticas originales permanecen: son constantes del algoritmo, no posiciones por semilla.
- `reference/visual.json` conserva datos antiguos para reproducir QA/herencia, no se lee al jugar. El ejecutable no carga JavaScript, Node, ese JSON ni los oráculos nuevos. El pack de escena, world.bin y terrain-fields.bin continúan sin lectura en la escena activa.

## Referencia diferencial

`tools/export_atmosphere.cjs` carga **los módulos originales sin modificarlos** mediante VM de Node. Ejecuta los métodos del prototipo; el arnés prepara los mismos argumentos iniciales del constructor sin inicializar su terreno/Canvas, que no son objeto de esta prueba. Los seis presets se leen del módulo original `core/effects.js`, no se redefinen a mano.

El arnés registra datos y órdenes `fillRect` con una pila mínima de fillStyle/globalAlpha. **No implementa un rasterizador Canvas ni usa imágenes nativas como oráculo del JavaScript.** Los registros se comprimen con zlib y son sólo herramientas/datos de desarrollo.

```
node --experimental-vm-modules tools/export_atmosphere.cjs
make test
make ARCH=i686 test
```

El generador de este bloque sólo necesita Node estándar; `@napi-rs/canvas` sigue siendo necesario para otros exportadores de arte. Node/npm no son necesarios para jugar o compilar el ejecutable C++.

### Cobertura observada

- **84 configuraciones iniciales**: las 44 entradas del manifiesto de planetas y 40 casos de dimensiones/PRNG. Los tipos/anchuras de planeta se repiten deliberadamente para verificar su independencia: las nubes/estrellas dependen de semilla y tamaño inicial de renderer, no del ancho del terreno.
- **20.160 estrellas y 1.512 nubes**, campos numéricos comparados exactamente. Se incluyen semilla 0, 1, 12345, 2³¹, UINT32_MAX y semillas que dejan a cero el XOR del PRNG cercano, lejano o de nubes (fallback original a estado 1).
- Tamaños iniciales **480×270, 12×17, 267×150, 640×360, 1600×900 y 2048×1080**. El extremo diminuto comprueba el mínimo de altura de las nubes; el grande rebasa el mínimo del campo estelar. No supone que todos esos tamaños estén expuestos como opciones jugables.
- **1.008 casos de dibujo**: seis presets originales y seis variantes de QA con viento desactivado, cambios de viewport sin regenerar listas, cámaras positivas/negativas/grandes, tiempos 0/fraccionarios/negativos/grandes, diez biomas con mezclas antes/en el umbral .02 y opacidad antes/en/después de los umbrales de descarte.
- **155.652 órdenes de dibujo**, con geometría entera, RGB y alfa idénticos a los métodos originales. Son **1.132.661 comprobaciones por arquitectura**, i686 y 64 bits, más ASan/UBSan de 64 bits: PASS. No se usan tolerancias relajadas para hacer pasar esas órdenes/datos.
- Estas pruebas **no certifican identidad de rasterización** entre Canvas, OpenGL y todos los controladores ni equivalencia del render completo del juego original.

Archivos: `reference/atmosphere-generation/{metadata.bin.z,draw.bin.z,report.json}`, `tests/atmosphere_tests.cpp`, `qa/atmosphere-export13.log` y `qa/atmosphere-sanitizer13.log`. La regeneración repetida conserva hashes de ambos oráculos.

## Integración SDL/OpenGL 1.4

- **18 capturas nocturnas** en i686, seis calidades × zoom 75/100/180, en la costura circular: idénticas a la entrega nativa **0.12**. Su procedencia y SHA del binario anterior constan junto a los PNG. Son una regresión de integración nativo→nativo, **no capturas del JavaScript**.
- `tests/landscape_cache_tests.cpp`: **842 comprobaciones SDL/GL1.4**; añade tamaño/listas por identidad, viewport ida/vuelta sin sorteo nuevo, reset del terreno sin alterar el cielo, cielo visible distinto con otro planeta, retorno al planeta original y limpieza. El segundo planeta sólo existe en QA; no es selector público.
- La prueba de cinco vistas con world.bin/terrain-fields.bin/scenery.vyp normales, ausentes e inválidos sigue pasando. Arranque (322 hashes), menús, ajustes/resoluciones/F11, guardados, intercambio y las seis comparaciones originales de entorno conservan sus límites anteriores.
- El campo es de tamaño constante: 240 estrellas y 18 nubes; no crea texturas nuevas ni imágenes por fotograma. Esto **no es una medición de RAM total o FPS** del EM250.

## Límites y siguiente bloque

Este hito sustituye las posiciones precalculadas de nubes/estrellas; **no completa el ambiente ni añade galaxia, viaje, órbita o clima**. Lunas/planeta padre y render orbital, atenuación por altura, meteorología, sombras/refugios y efectos posteriores siguen pendientes de integración/equivalencia. El helper de nubes admite fade para la comparación con el original; la escena actual aún pasa 1, como antes. No se habilita un clima ficticio: el viento de los árboles sigue en 0 hasta portar Weather.

Continúa HELYSS-637 / semilla 12345 / 256×234; antes de abrir otros destinos falta identidad/persistencia por planeta y trasladar estados de expedición. No se modifica el formato nativo v1/v2 ni se convierte JSON web a partidas jugables. No hay multijugador ni dependencias nuevas de ejecución.

La optimización de presentación y selector de ventana de 0.12 permanecen. El usuario reportó fluidez de menú/escena y lentitud de presentación/nave en 0.11; **no ha confirmado el rendimiento de 0.12/0.13 en el EM250**. Mesa/Xvfb no emulan Atom/GMA950. Avance global orientativo del individual: sigue **10–15 %**, no un porcentaje calculado por volumen de tests.

## Comprobación de la entrega

Se extrajo el ZIP en una carpeta limpia y se restauraron sus permisos. `make clean`, `make all test` de 64 bits e i686, 842 checks SDL/GL1.4, las 18 capturas nocturnas, el selector de resolución/F11 y las seis vistas de entorno pasan desde esa copia. `qa/package-build13.log` registra `PACKAGE_REBUILD_EXIT=0`; la validación integrada del proyecto registra `VALIDATION_EXIT=0`. Esto no sustituye la prueba en el EM250 real.
