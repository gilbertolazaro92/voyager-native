# Alondra en superficie — alcance de 0.19.0

## Fuente y contrato

`src/ship_surface.hpp` traslada `Ship.berth`, `skid`, `groundBelow`, `doorFoot`, `doorFootY`, `deck` y la rama de apoyos de `pose` de `original-1.6.7/src/game/ship.js`. Escala .8 y geometría del modelo original: hatchX−38, sill24, footX−96, tail−111, nose110, roof108. El mínimo superficial usa intervalos semiabiertos con EPS .00001 como `actor_terrain.surfaceSpan`.

Amarre: busca i−80..80 a paso16; evalúa apoyos/despeje, altura de entrada, relieve, distancia al origen y columnas de árboles. Empates conservan el primer coste estrictamente menor. No modifica terreno/semilla. `blocked` reproduce reserva inclusiva de baliza y reservas estrictas de hábitat/ruinas; ruina no laboratorio usa radio116, como la referencia. Árbol `cut` nativo representa el filtro de árbol talado para este subconjunto; aún no hay tala jugable.

En App, la posición inicial es `berth(spawnX + 6*TILE)` sobre el mundo seco disponible. Hábitat/ruinas/baliza no están montados en el juego actual: **probar su política como entradas no equivale a implementar esas estructuras ni garantiza idéntico amarre a una escena original que sí las contenga**.

## Arte: qué es nativo y qué se almacena

`ship_art.hpp` implementa primitivas originales, patas delanteras/traseras, estabilizadores y pasarela desplegada. Sólo rama `outside`: gear/hatch/ramp1, compression/engine/pilot0, sin livery. La pasarela usa los13puntos de cubierta calculados con el terreno; patas amplían hasta16unidades y el exceso forma anclaje/cable, como el original.

`ship_body_data.hpp` contiene dos placas RGBA comprimidas del **fuselaje exterior fijo**, con sus dos estados de baliza. No se almacena una colección de poses de nave ni pasarelas/alturas pregeneradas. La referencia también almacena una placa fija de fuselaje, pero esta extracción incluye los detalles fijos de la rama exterior abierta (canopy/hatch/nozzle/bay); por eso **no se declara portado el modelo animado completo**. No hay arteIA ni reinterpretación gráfica.

`tools/export_ship_surface.cjs` ejecuta Ship original y el draw original completo para el oráculo visual. Adaptadores declarados:
- night_watch sólo expone FLOOD_RANGE80: no se importa la escena de iluminación no usada por esta rama.
- alondra_model conserva su fuente y se le añade un arnés de extracción `outsideBody` que omite temporalmente leg/ramp para obtener la capa fija; se restaura antes de generar los cuadros completos del oráculo. **El draw completo original del corpus no se modifica.**

Hashes originales y corpus en `ship-surface-1.6.7/report.json`. Se conserva `body-rgba.gz` para inspeccionar la capa. Ningún oráculo/JS/Canvas se abre al jugar: el cuerpo se descomprime desde C++ y el resto se calcula nativamente.

## Geometría compartida y persistencia

`cargo::surface` llama a `ship::foot/footY`, las mismas funciones de la pose mostrada. La cámara/zoom no afectan permisos. El dibujo provisional anterior en spawnX deja de ser autoridad.

`SaveMeta.surfaceShipX`, v7/`SHIP7 outside x`, guardan la posición horizontal. Sólo se admite fase outside, x finita en[0,ancho). No se serializa una cabina falsa. Altura de nave, patines y cubierta se recalculan sobre el terreno restaurado, sin reejecutar berth cuando existe x guardada. Excavar puede cambiar el mejor amarre futuro, pero no desplaza una nave estacionada al cargar.

Writer/parser rechazan faltantes/extras, fase desconocida, NaN/inf, coordenadas fuera de rango incluso con checksum recalculado; ambos contenedores y la receta siguen validados. App prepara x y valida antes de sustituir mundo/CPU/GL. Carga cierra modal y libera páginas anteriores. Nuevo juego reinicia nave y contenedores. Manual/auto/banco y reinicio comprobados.

Formato propio nativo, no formato web de Voyager. Lectores tempranos ya existentes se mantienen sin trabajo nuevo de migraciones. Directorio nuevo `voyager-native-dev-0.19`; sin garantía de compatibilidad temprana.

## GL1.4 y caché

La imagen exterior se genera en escala .8 cuando cambian apoyos/cubierta o estado de baliza. Clave independiente de cámara. El buffer posterior respeta el recorte original258×177; patas delanteras/cables/rampa quedan fuera de ese recorte.

Resultado dividido en páginas **POT256×256**; no textura de altura gigante. La última página se limpia antes de subir para evitar residuos. Geometría profunda usa varias páginas; cambio de cantidad libera las anteriores. Reset/carga/cambio de planeta/destrucción libera todas. Sin shaders/FBO/JavaScript. Extensión CPU validada y acotada a16384px; el mundo jugable actual queda muy por debajo. Aún pendiente medir su coste real en Atom/GMA950.

## Evidencia y tolerancias, sin confundir comparaciones

- **89114 checks por arquitectura32/64**,2400casos de terreno sintético con árboles/costura/reservas/desniveles. Comparación de campos geométricos a tolerancia relativa1e−10, decisiones y resultados de amarre contrastados con el original. Se comprueba además que berth no muta terreno.
- **96 casos visuales, canvas320×640, origen140,120, escalas1/.8**. Fuente: NaveAlondra.draw completo original, no el renderer nativo.
- **Escala1: 19.660.800píxeles RGBA exactos**,78.643.200bytes, sin diferencias.
- **Escala.8: no igualdadRGBA.** 246.814bytes diferentes en88.443píxeles de19.660.800; máximo alfa5. RGB al componer sobre fondos por canal0/32/255: máximo5. Los RGB sin premultiplicar de texeles casi transparentes difieren hasta245: no confundir ese valor con error visible ni afirmar igualdad. Corresponde al rasterizado de rectángulos transformados/mezcla frente aCanvas; no se cambia geometría ni se simplifica arte para ocultarlo. Queda abierta la equivalencia final de rasterizado.
- **114SDL/GL por arquitectura**,25cuadros y4.096.000píxelesRGB GPU frente aCPU nativo, diferencia máxima1 por mezcla. Es una comparación distinta de la anterior. Incluye página larga≥4texturas, tamañoPOT, reutilización sin subida al mover cámara, limpieza y aislamiento de instalaciónv7 inválida.
- SDLi686 real: vistas normal/excavada, depósito con pie compartido, ancla estable al guardar/reiniciar, rechazo de fase ready falsificada sin reemplazar estado ni reescribir fuente al fallar carga. Capturas `qa/native-ship-{surface,dug}-019.png`.
- ASan/UBSan64 sin incidencias: `qa/ship-sanitizer19.log`.
- Regresiones completas: `qa/validation19.log`. Rebuild extraído y pruebas32/64/GL/SDL: `qa/package-build19.log`. No se alteran los oráculos anteriores para ocultar diferencias.

```sh
npm ci
node --experimental-vm-modules tools/export_ship_surface.cjs
make all test bin/ship-surface-gl-tests
make ARCH=i686 all test bin/ship-surface-gl-tests-i686
MESA_GL_VERSION_OVERRIDE=1.4 xvfb-run -a ./bin/ship-surface-gl-tests
MESA_GL_VERSION_OVERRIDE=1.4 xvfb-run -a ./bin/ship-surface-gl-tests-i686
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/ship_surface_interactive.py
./tools/validate.sh
```

## Se detiene antes de

Aproximación/boarding/rampWalk/cierre/apertura/salida, animación de hojas/piloto, audio de nave, cabina, retirada de bodega, motor/vuelo/combustible/aterrizaje/reentrada/galaxia. La pasarela dibujada no habilita atravesarla como recorrido de embarque ni prueba acceso completo. Siguiente dependencia: esos estados de acceso con arte y persistencia antes de permitir retirada. Multijugador excluido.

Mesa/Xvfb no emulan hardware objetivo. El feedback cualitativo de presentación0.16fluida no mide esta etapa0.19.
