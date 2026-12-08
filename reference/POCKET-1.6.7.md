#046 · Claros compactos y sentidos de trípodes

Autoridad: `original-1.6.7/src/game/prairie_sites.js` (`pocketMeadow`, `meadowFloor`), `prairie_life.js` (`settle`, `groupAt`), `meadow_herd.js`, `scene_game.js` orden de primera visita/agua. Originales intactos. ExportadoresVM de desarrollo; no JavaScript, Node, Canvas ni corpus en ejecución nativa.

## Bloque jugable

- Nueva receta local de jardín con horizonte ampliado, sin territorio primario: sondeo después de las piscinas/capa reales. Conserva siete columnas centrales secas de pradera y el margen de13columnas del original; ninguna edición de terreno, plantas ni agua para obtener fauna.
- Exclusiones originales de spawn15T/amarre17T y capacidad genérica de obstáculos/agua en el sondeo. En el juego local no existen aún hábitat/vestigios/menas de suministro/patrulla de jardín; no se fabrican para simularlos.
- Puntuación `verde*2 + rng*2 - distancia(pasarela-18)/(6T)`; soporte de ambos adultos ±38/pad15 y cría0/pad9. Huella compacta `abs(u)+pad <= 3.5T-.01`, sin extenderla al tamaño de un territorio primario.
- Grupo original: tres trípodes y dos velarias, fases/PRNG, pastoreo/cobijo/huida, posaderos y audio ya portados. Conexión nueva del destello real de la herramienta de combate a los sentidos (`disparo`), sin convertir animales en objetivos ni botín. Wrapper admite patrullas reales pero el catálogo local de jardín no añade ninguna.
- SelectorPC de pruebas: sexta fila «Horizonte de prueba» +0/+96/+192/+320 sobre256columnas; mouse/teclado/mando. Afecta sólo Nueva partida. CLI `--planet-extra`. Es una receta de ensayo explícita, NO política de órbitas/tamaños del catálogo ni mapas/viaje. +0 conserva el predeterminado anterior.
- Ejemplo reproducible: jardín semilla4 +192 -> claro tx282/x4520. Hay que explorarlo andando/jet; no se añade teletransporte jugable. +96 -> tx214. La semilla no garantiza fauna si se elige otro tamaño o hay territorio primario.

## Persistencia y transacciones

Guardado completo nativo24. `PRAIRIE24 tx` se emite sólo si hay claro compacto; ramas primarias/ausentes conservan `PRAIRIE13`. Se regenera y valida la coordenada fija y la huella al cargar; no se busca otro claro según dónde quedó agua. Las continuaciones de fauna/aves de13/14 se conservan. No se injerta fauna en registros anteriores vacíos ni al reescribirlos. Corrupción de coordenada/marca se rechaza antes de instalar mundo/GL/inventario. No se promete migración nueva; se ensaya únicamente la ausencia histórica23 y la transacción propia24.

## Evidencia

- `tools/export_pocket.cjs`: originalVM, 28800consultas (1200mundos, siete/otros biomas, extremos y coordenadas guardadas, columnas húmedas y reservas sintéticas explícitas). Corpus `pocket-1.6.7/sites.txt.gz` recuperable.
- `tools/export_pocket_motion.cjs`: 5400pasos de6claros naturales originales, lluvia/umbral de humedad, proximidad, disparo y jet. Corpus `motion.txt.gz` recuperable.
- `tests/pocket_tests.cpp`: sondeo/posición/rango/RNG/huella inmutables, continuación y movimiento original, wrapper disparo/patrulla. `tests/pocket_game_tests.cpp`: escena real,3+2, GL puro, pausa, continuación exacta, corrupción transaccional, ausencia histórica, selector/config/mandoSDL.
- `tools/check-pocket.sh`: CPU/App32/64, procesosSDLi686 selector/pausa/activo/reinicio, regresión enfocada045..034. `tools/check-pocket-sanitizers.sh`: ASan/UBSan64; fugasAppSDL no medidas (CPU sí).
- Cifras finales y estado de ejecución: `qa/final46.log`, `qa/package-final46.json`, `qa/closure46.json`. No dar por cerrada una ejecución en curso.

Límites: no catálogo de jardín peligro1/`meadow_watch`, hábitats, vestigios, fortalezas, vuelo, órbita o economía nuevos. No paridad artística global certificada; no se han cambiado los atlas ni se declara equivalencia nueva de todas las aves. Xvfb/Mesa software no es Atom/GMA950 físico ni garantía de ABI Void.
