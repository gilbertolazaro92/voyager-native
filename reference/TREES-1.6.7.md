# Árboles nativos — hito 0.11.0

Fuente única: `original-1.6.7/src/game/land_flora.js` y `vegetation.js`, con las primitivas `land_ink.js` / `eva_model.js`. Continúa el paisaje de 0.10; no sustituye los árboles por figuras simplificadas.

## Implementación

`src/tree_art.hpp` calcula en C++:

- Robles de pradera/bosque: esqueleto de ramas, tronco y raíces superficiales, dieciséis masas de hojas con ruido, luz/sombra, pinceladas, huecos y desplazamiento de filas según variante. Paletas y fórmulas originales.
- Abetos: tronco, pisos de agujas y bolsillos de nieve. Cactus: brazos, cuerpo, costillas, espinas y flor. Se conservan las distintas dimensiones de sus imágenes fuente.
- Brote, joven y adulto de las especies con copa; escalado/anclas según especie, altura y bioma. Se reproduce la resolución hacia el texel inferior en los empates exactos del vecino cercano Canvas mediante aritmética entera; no se relaja la prueba para ocultar una columna desplazada.
- Árbol muerto, cristal y seco: sus dibujos originales de rectángulos, con escalado por fase. No se los convierte en robles.
- Imágenes de brisa originales: dos zonas desplazadas un píxel con composición source-atop, sin mover el tronco ni la máscara de selección. `sway` conserva el umbral estricto abs(wind)>7 y su fase temporal.
- Máscaras de selección de las copas con alfa>48 y transformación inversa original. Son utilidades probadas, **no una implementación de selección/tala interactiva ya conectada**.
- Raíces subterráneas muestreadas contra tiles actuales al dibujar, fuera de la imagen cacheada. Excavar cambia su visibilidad; se conserva el nivel gráfico que activa/desactiva esas raíces.

`SceneArt` obtiene árboles y biomas de la misma instancia nativa de Planet que generó el terreno. Ya no consulta `originalFoliage`, imágenes exportadas ni índices del pack para dibujar ningún árbol. Copas escaladas y variantes comparten la caché LRU de **48 texturas** con horizonte y plantas bajas. La biblioteca de imágenes fuente tiene un espacio finito de **48 claves**, con **1 019 776 bytes de RGBA** al poblarla por completo (no es una medición de la RAM total de la app). Se limpia al cambiar de planeta y al destruir la escena. El render sigue usando GL fijo1.4, texturas potencias de dos y sin shaders.

El cero exacto en la variante del roble tiene una peculiaridad en los caches originales (`variante || 0.5` frente a la clave de spec): se conserva y se prueba en ambos órdenes de llamada. No se corrige silenciosamente el arte de 1.6.7. La biblioteca acepta las entradas acotadas de esta etapa: fases0–2, variantes finitas [0,1), alturas1–512; entradas inválidas se rechazan antes de cachear.

## Independencia del antiguo pack

La app **ya no lee `scenery.vyp`**, ni `world.bin` ni `terrain-fields.bin`, para inicializar la escena. No hay fallback a esas imágenes. Los tres archivos permanecen en el proyecto como referencias/compatibilidad de herramientas de QA; las imágenes de presentación, atlas y menús siguen siendo recursos necesarios independientes.

La prueba de integración compara cinco vistas (inicio, borde entre biomas, costura, zoom75 y180) con los tres archivos normales, ausentes y completamente inválidos: las capturas de cada vista son idénticas. También se comprueban carga v2 previa de0.7, auto e intercambio nativo sin esos tres archivos. No significa que todos los recursos gráficos puedan eliminarse.

## Oráculo y pruebas

`tools/export_trees.cjs` ejecuta los módulos originales con Canvas sólo en construcción. Añade exports de los caches/roots para inspeccionarlos, sin cambiar sus algoritmos. Los RGBA comprimidos de `reference/tree-generation/` no se leen en el juego.

- **44 planetas /1 031 árboles generados**: imágenes fuente, brisa, escaladas, dimensiones, anclas y máscaras.
- **972 muestras de frontera independientes**: seis especies, tres fases, nueve variantes (cero y ambos lados de cada cuarto), tres alturas y dos contextos de bosque. Los caches originales se reinician para cada caso independiente.
- Dos órdenes del caso especial de variante cero.
- **5 862 placas de raíces** en tres fases, antes/después de excavar bajo los árboles.
- **51 369 265 píxeles de imagen** y **10 467 251 puntos de máscara**. Alfa idéntico en todas las muestras; sin píxeles de alfa intermedio en este conjunto. RGB visible exacto en robles/abetos/árbol muerto/cristal/seco y raíces. Para cactus se admite hasta2/255 por la cobertura de fillRect fraccional; máximo observado **1/255**. RGB transparente se ignora. No se declara identidad RGBA absoluta del juego ni equivalencia con todos los rasterizadores web.
- **10 539 164 comprobaciones** por arquitectura, PASS i686/64; ASan/UBSan64 PASS.
- **835 checks de caché/renderer SDL/OpenGL1.4 real**: expulsión LRU, regeneración de las tres capas nativas, anclas, cambio de identidad, selección de brisa por fase/umbral/calidad, exclusión de metadatos cut y liberación de recursos. Son estados de QA, no nuevos destinos/acciones públicas.
- Comparación de seis escenas completas de entorno con1.6.7 mantiene sus umbrales previos, sin un píxel con diferencia de canal>2; regresiones anteriores pasan. Recompilación limpia desde el ZIP verificada en32/64bits.

## Límites explícitos

El renderer sabe recibir tiempo/viento y seleccionar la imagen de brisa, pero **la expedición actual pasa viento0**: falta el sistema de clima que produce viento y reinicia su reloj. No se inventa una oscilación sustitutiva sólo para mostrar movimiento. Tampoco se activan crecimiento, tala, siembra, recolección, drops ni persistencia mutable de árboles/plantas. Las tres fases se prueban como estados, pero no hay ciclo de crecimiento jugable.

Nubes/estrellas y otros metadatos aún se exportan. El planeta público continúa HELYSS-637 /12345 /256×234; no selector de semilla ni galaxia ni guardado multiplaneta. Formatos nativos v1/v2 sin cambios; JSON web sólo validación. El usuario confirmó0.9 y posteriormente reportó menú/escena fluidos pero presentación/nave lentas en0.11; verHARDWARE-USUARIO.md. No hay benchmark físico propio niFPS comunicados.

Siguiente: terminar metadatos ambientales por semilla y preparar identidad/persistencia por planeta, antes de abrir otras semillas. Ecología y clima completos siguen como bloques de juego pendientes. Avance global orientativo individual se mantiene10–15%; no se calcula a partir de los millones de puntos de prueba.
