# Presentación de expedición083 — contrato y frontera

## Unidad funcional

Esta ronda mejora el host SDL/OpenGL082 existente, no añade un modelo mecánico paralelo. `JourneyVisual` sólo deriva cámara, texto, guías y arte de vistas const del dueño081/078. `JourneyHost` consume esa presentación en su renderer habitual. No cambian la física, los permisos, el controlador, JourneyScene, los formatos, el repositorio ni el cuerpo de App normal en main.cpp.

## Arte nativo y caché acotada

La nave en superficie reutiliza sin cambios `ship::pose`, `ship::CabinCompositor` y `ship::render`, con escotilla, piloto, rampa y apoyos de la superficie retenida real. El raster local320x320 coloca el ancla en140,128; apoyos/cables extraordinariamente largos quedan recortados por ese presupuesto visual, sin cambiar colisiones ni terreno. En vuelo se reutiliza casco/cabina nativos, sin inventar apoyos de suelo; las toberas son feedback sencillo de las potencias izquierda/derecha reales. No es aún el compositor articulado de vuelo completo del original: faltan inclinación, tren animado completo y FX finales.

El EVA visible durante acceso y en estación usa `eva::model` con tiempo/fase/marcha/dirección reales. Esto **no habilita caminar libremente ni minar en superficie**. Tampoco convierte los rectángulos de las salas, puertas o la nave de estación en arte final.

Los rasters se convierten a tramos horizontales RGBA, ignorando sólo píxeles totalmente transparentes. Se dibujan con quads OpenGL fijo y mezcla source-over; no hay textura nueva, shader, FBO, dependencia de assets externos ni asignación de recursos GL. Cada host conserva únicamente una imagen/tramos de nave y una de actor más el compositor de cabina. Misma pose no reconstruye raster/tramos; la cabina nativa conserva su propia invalidación. Al cambiar una pose se sustituye la caché, no se almacena una colección por fase/partida. Los campos de pose usados por este consumidor forman la clave; no hay API de skin/equipamiento mutable.

La reutilización del raster nativo valida el enlace de presentación, **no constituye un nuevo oráculo independiente de paridad visual de vuelo**. La procedencia y los tests/oráculos históricos se conservan, sin regenerar fixtures con el resultado de esta integración.

## Cámara y mundo

Cámara derivada sin reloj/interpolador persistente: foco en nave, o en pasajero mientras está fuera; anticipación `clamp(vx*.25,-48,48)` horizontal y `clamp(vy*.2,-35,35)` vertical. El ancla lógica es337,300 dentro del mundo674x445. Cada actor se transforma con distancia envuelta mínima para evitar saltos de un ancho completo al cruzar la costura. El render repetido, pausa o recarga no avanza la cámara por su cuenta.

Sólo se consultan tiles visibles con `World::at` const; no se reconstruye fieldLayout, ni se rellena terreno excavado. La paleta de tiles, cielo de transición orbital y estrellas deterministas son presentación simplificada, no la atmósfera/estratos/iluminación originales completos. Las estrellas no consumen RNG del mundo. Altitud, velocidades y combustible se derivan del estado real; números fuera del presupuesto de presentación muestran `--`, nunca conversión no acotada a int32.

## Guías, avisos y texto

La guía prioriza confirmación destructiva, bloqueo de disco, falta de foco, pausa y liberación de entrada sobre recomendaciones de gameplay. Después observa las fases reales: fuera/cerca o lejos, embarque, asiento, vuelo/órbita, checkpoint previo al viaje, tránsito/llegada, captura/desembarque, proximidad de puerta/servicio y espera de estación. Son recomendaciones, no una nueva autorización ni ejecución de comandos. El controlador revalida cada acción y precio.

Las puertas/servicios próximos muestran marcador E/X con `Visit::near` del modelo. No se aumenta su radio ni se activan por dibujar. Los avisos de Outcome existentes se muestran en hasta3líneas de106columnas; las guías en hasta4 de104. Truncamiento visible con puntos, sin ejecución de markup. Decodificación UTF8 estricta por scalar: sin overlong/surrogates/fuera deUnicode, bytes inválidos reemplazados sin tragarse ASCII posterior. Un carácter sin glyph usa un solo `?`; los espacios siguen en blanco. La fuente UI nativa mantiene sus límites de repertorio y mayúsculas, no se promete localización completa.

## Layout e input

Se mantiene el canvas960x540 y el Layout/hit-test080 compartido, con clipping antes de transformar y barras laterales/superiores sin sobrepintar. La nueva guía/instrumentación no crea zonas clicables ni cambia foco o entradas. Panel, confirmaciones de recuperación y cierre082 siguen por encima del mundo. Se conserva el muestreo físico de producción y la separación de eventos inyectados en el arnés.

## Aceptación y QA

`tests/journey83_tests.cpp` reutiliza por inclusión el recorrido SDL082 entero (sin editarlo) y añade controles de UTF8/wrapping/espacio, límites numéricos, costura y anticipación de cámara, expansión exacta de tramos frente al raster nativo y estabilidad/invalidation de cachés. También abre seis versiones Native24–29, compara píxeles de redraw, prueba24resize y exige record exacto/dirty inalterados al dibujar. Se ejecuta con SDL/GL real bajo Xvfb, no sustituto CPU.

`tools/check-journey83.py` selecciona nativo/i686/ASanUBSan64/32 en serie. Mismos binarios gráficos ofrecen `--cpu` para probar transformación de texto/rasters/cámara sin inicializarSDL/GL, con LSan habilitado en los modos de sanitizadores. El host gráfico usa LSanOFF por SDL/Mesa, no una afirmación de fugas cero del driver. Incluye App completa/CLI render-only ambas arquitecturas y controlesPC nativos por inclusión afectada. El paquete fuente extraído reconstruye y ejecuta el arnés enfocado; el i686 experimental tiene su verificación de extracción separada.

No se repite por costumbre la matriz IO/codec/concurrencia075–081 sin cambios: pasó en081 y la integración082 ya tuvo su batería propia. No se declara hardwareAtom/GMA950/FPS, teclados/mando físicos, crash/powercut exhaustivo, audio nuevo, arte completo, retorno estación→planeta ni slots normales. Evidencia final y selección real: `qa/validation-details83.json`, `qa/final83.json`, `ESTADO-PORT-083.md`.
