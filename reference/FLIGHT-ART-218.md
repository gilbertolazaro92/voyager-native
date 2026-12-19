# Claves fijas y sin copia 218 — Fase1 / EM250 §4.3 y §6.1

> Contrato técnico de la implementación indicada. Estado global y pendientes vigentes: `reference/active-version.json` y el último manifiesto de `rounds/` (la narrativa vive en el historial Git). Las listas de QA y pendientes originales se consultan en Git `ronda-218:reference/FLIGHT-ART-218.md`; no son instrucciones de ejecución sobre HEAD.

## Consumidores reales y reglas conservadas

`JourneyVisual::articulatedImage()` (nave en vuelo/estacionaria, llamada por `JourneyHost::draw()` y `dockImage()`), `shipImage()` (nave apoyada) y `evaImage()` (estación) construían `std::vector<double>` por llamada como clave de caché. Los tamaños máximos son conocidos (13×2 puntos de cubierta + 18 campos base), así que217/218 los sustituye por `FixedKey`: `std::array<double,64>` + longitud + bandera de desborde. Se conservan exactamente los campos, el orden y la comparación exacta de dobles; el desborde nunca compara igual (peor caso: reconstruir, nunca confundir claves). Cero asignaciones de heap por clave.

`flight_art::rotate()` devuelve el raster sin copiar cuando `tilt==0` (firma `Raster&&`). El bucle nearest-neighbour, el pivote, el redondeo y los límites no cambian. Antes, `return input` por valor copiaba 320×320 (~400 KB) en cada render sin inclinación — el caso habitual en nace/estacionaria y atraque.

`flight_art::render()` acepta `ArtStats*` optativo (`renders`, `rotations`, `tiltZeroMoves`). `JourneyVisual` cuenta aciertos/reconstrucciones de clave (`articulatedHits/Builds`, `shipImageHits/Builds`, `evaHits/Builds`) y expone todo junto con `artStats` vía `JourneyHost::shipStats()`. Mismo tiempo de clave que antes: `p.time` participa sólo cuando la pose es dinámica (motores/RCS sobre umbral); estacionaria sigue reusando el raster como antes de la ronda.

## Fronteras y memoria

`FixedKey` vive en la pila del llamador y se copia por valor (≤520 B); `shipKey`/`actorKey` la persisten como miembro de `JourneyVisual`. No hay cachés nuevas ni estado en partidas. `Sprites` y sus comparaciones de bytes siguen intactas; el buffer de rotación se sigue asignando por `render` cuando `tilt≠0` (reutilizarlo exigiría transferir propiedad a través de `Sprite::set`, fuera de esta ronda). `CabinCompositor` no cambia.

## Evidencia y alcance vigente

Oráculo byte a byte contra HEAD 0.217.0 con namespaces renombrados: `qa-external/qa218/oracles/reference218-flight.hpp` y `reference218-visual.hpp`, procedencia en `oracle-provenance.json`. Runner: `tools/check-flight218.py`*(retirado en la ronda-252; historial en Git)*. Prueba: `tests/flight218_tests.cpp` (400 fuzz + dirigidos + contadores + bench opcional). Regresión de arte: `tests/flight_art95_tests.cpp` (corpus original 1.6.11) sigue PASS, valores idénticos a la ronda anterior.

No certificado en esta ronda: EM250/GMA950 físico, FPS/GPU, SDL/GL ni paridad visual, i686 si el host no lo permite, Mesa como rendimiento, audio/mando físicos ni campaña Web. No repite cierres ni runners pre-cierre.
