# Invalidación selectiva híbrida del atril de terreno — Fase1 / EM250 §4.4

> Contrato técnico de la implementación indicada. Estado global y pendientes vigentes: `reference/active-version.json` y el último manifiesto de `rounds/` (la narrativa vive en el historial Git). Listas históricas de QA: Git `ronda-219:reference/TERRAIN-219.md`.

## Consumidores reales y reglas conservadas

`JourneyTerrain::prepare()` (src/journey_terrain.hpp) es la puerta de `draw()`, usado por `JourneyHost` para la presentación del terreno y por `JourneyTerrainGL`, que ya sube texturas sólo cuando cambia `Page::revision` (atlas de 128 slots, intacto). Antes de la ronda-219, cualquier `tiles_ != w.tiles` implicaba `pages_.clear()` — incluso un único tile minado descartaba hasta 128 páginas y forzaba rehorneado + `glTexSubImage2D` de todas. Lo que NO cambiaba (Crust/biomas/original/semilla/detalle) ya invalidaba por identidad completa; se conserva.

## Qué hace la ronda-219

Híbrido con seguridad global (el propio §4.4 lo permite mientras la cobertura de mutaciones no esté probada):

1. Identidad estable del planeta (semilla, dimensiones, costra, biomas, original) y detalle de calidad siguen con invalidación TOTAL — sin cambios.
2. `tiles_ != w.tiles`: se cuenta el diff (un pase, mismo orden que la comparación anterior).
   - diff > 64 tiles ⇒ vaciado global + `invalidations_++` (comportamiento pre-219).
   - diff pequeño ⇒ se descartan selectivamente sólo las páginas cuyo horno lee un tile modificado.
3. Huella de lectura de `bake()`/`patch()` medida en el código: `x ∈ [4col−7, 4col+10]` (con wrap horizontal vía `at()`/`wrapi`), `y ∈ [4row−7, 4row+10]` (sin wrap; `at()` devuelve 0/9 fuera de rango, constantes). Se usa `[tx−11, tx+8]×[ty−11, ty+8]` (margen ±1). Un tile modificado ensucia ≤ 7×9 páginas (huella con margen); uniones solapadas colapsan en el conjunto. En el túnel minero de 12 tiles en columna 0 (el caso de la prueba 122) se descartan selectivamente 21 páginas (medido en el host de esta ronda) frente a las 88 rehorneadas por el vaciado global anterior.
4. Tope de seguridad: si el conjunto sucio supera 96 páginas ⇒ vaciado global. Evita invalidar el atril lentamente en tormentas de edición.
5. `invalidations_` conserva su semántica (evento en que se descartó ≥1 página); nuevo `Stats::selectiveErases` cuenta páginas descartadas por selectividad. Ningún camino de mutación del mundo se toca: `prepare()` sigue comparando los vectores completos como comprobación de seguridad.

## Memoria y partidas

Cero tablas persistentes: el conjunto sucio vive en la pila/el heap durante `prepare()` (≤96 pares de 8 B). Ninguna revisión ni caché se serializa: `World`, partidas y formatos intactos. `pages_` se sigue acotando a 128 con LRU por `age_`. Las páginas no descartadas conservan `revision` ⇒ `JourneyTerrainGL` no re-sube su slot.

## Evidencia y alcance vigente

Oráculo byte a byte contra HEAD 0.218.0 (d76f383) con namespace renombrado: `qa-external/qa219/oracles/reference219-terrain.hpp`, procedencia en `oracle-provenance.json`. Runner: `tools/check-terrain219.py`*(retirado en la ronda-252; historial en Git)* (focused/native/san). Prueba: `tests/terrain219_tests.cpp` (frames composados byte-iguales al oráculo en: construcción, wrap circular, cámara negativa, calidades 0/5, túnel minado de 12 tiles, tiles aislados en bordes de página y sello, diff masivo >64 tiles, cambio de crust/bioma/original, 24 cámaras exploratorias con atril acotado). Contadores: tras el túnel minado, la implementación selectiva rehornea menos páginas que el oráculo global (medido: 21 vs 88) y el frame es idéntico byte a byte.

No certificado: EM250/GMA950 físico, FPS/GPU, SDL/GL ni paridad visual, i686, musl. `tools/check-terrain122.py`*(retirado en la ronda-252; historial en Git)* no compila en este host (ICE de gcc-12 en `src/action_sound.hpp`, ajeno al cambio y reproducible en HEAD); la regresión de minado queda cubierta por `tests/terrain219_tests.cpp`. No repite cierres ni runners pre-cierre.
