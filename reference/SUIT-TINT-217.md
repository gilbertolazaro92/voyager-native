# Ventana local del traje EVA217 — Fase1 / EM250 §4.2

> Contrato técnico de la implementación indicada. Estado global y pendientes vigentes: `reference/active-version.json` y el último manifiesto de `rounds/` (la narrativa vive en el historial Git). Las listas de QA y pendientes originales se consultan en Git `ronda-217:reference/SUIT-TINT-217.md`; no son instrucciones de ejecución sobre HEAD.

## Consumidores reales y reglas conservadas

`JourneySuitArt::body()` y `JourneySuitArt::hand()` (consumidos por `JourneyHost::draw()` en superficie y EVA, `src/journey_host.hpp`) reconstruían la imagen del traje cada fotograma y, dentro de `tint()`, consultaban `water::Flow::at`, `Flow::frost.locked` y `lava::at` **por píxel con alfa** mediante búsquedas en `std::map`. El sprite toca, como mucho, un puñado de celdas de 16×16; la consulta por píxel repetía las mismas celdas miles de veces por fotograma.

217 introduce una pasada previa acotada (`tintWindow`) que lee una vez las celdas que la imagen intersecta (peor caso ~8×9 para escala ≤ 1; tope 16×16) y guarda niveles de agua/lava e indicadores de helada en arreglos de pila. El bucle por píxel indexa esos arreglos con las **mismas fórmulas y redondeos**: `sx`, `sy`, `col = int(std::floor((sx-jr(-cx))/16))`, `row`, `bot = jr((row+1)*16-cy)`, condiciones `sy>=bot-n && sy<bot`, mezclas `(p+rgb+1)/2` y `floor(p*.42+rgb*.58+.5)`. Salida byte a byte idéntica; verificada por oráculo.

El orden de validaciones no cambia: `placement` y las dimensiones/mezclas de líquidos lanzan antes de tocar píxeles; sin líquidos se retorna tras validar. La política de helada (agua bloqueada por `frost.locked` no tiñe) y el espejo `dir=-1` de la herramienta se preservan. `marks` sigue requiriendo `scorch::paint` posterior; el alfa y la silueta nunca se alteran.

## Fronteras y memoria

`TintWindow` vive sólo durante la llamada a `tint()`; nada se retiene entre fotogramas, mundos o partidas. No hay caché nueva ni estado persistente: el coste es O(celdas tocadas + píxeles opacos). Si la ventana excede el tope 16×16 o la construcción falla, se usa el recorrido exacto por píxel (`tintCell` con `win=nullptr`), idéntico al comportamiento anterior. Las dimensiones de Flow (`w≥16`, `h≥1`, ≤8192) y la igualdad de dimensiones entre ambos líquidos se siguen validando como antes.

Contadores optativos: `JourneySuitArt::Stats` (`scaledCalls`, `handBuilds`, `tintPixels`, `windowCells`) inyectado por puntero (nullptr por defecto). `JourneyHost` los conserva y los expone en `suitStats()` junto a `revisions` y `flames`. No se miden GPU, swaps ni tiempos de controlador; no se llama a GL nuevo. `pose.time` sigue en la ruta: no se introduce una clave de presentación gruesa ni se congela respiración, casco, mochila, llamas o fases de animación.

## Evidencia y alcance vigente

Oráculo byte a byte contra HEAD (0.216.0) con namespace renombrado: `qa-external/qa217/oracles/reference217-suit.hpp` y `qa-external/qa217/oracle-provenance.json`. Runner: `tools/check-suit217.py`*(retirado en la ronda-252; historial en Git)* (modos `focused`, `native`, `i686`, `san`; el oráculo CPU no usa GL). Pruebas: `tests/suit217_tests.cpp` (dirigido + 1500 casos fuzz + contadores + bench opcional).

No certificado en esta ronda: EM250/GMA950 físico, FPS/GPU, SDL/GL, i686 si el host no lo permite, Mesa como rendimiento, audio/mando físicos ni campaña Web. No se repiten cierres ni runners pre-cierre sobre HEAD. No reemplaza `reference/active-version.json`.
