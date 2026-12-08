# Horizonte y vegetación baja nativos — hito 0.10.0

**Nota de seguimiento0.11:** los límites de árboles exportados y lectura de scenery.vyp descritos aquí corresponden al hito0.10. Desde0.11 los árboles son nativos y el pack completo no se lee; ver `TREES-1.6.7.md`. Las mediciones históricas se conservan.

Referencia única: `original-1.6.7/src/game/land_horizon.js`, primitivas `land_ink.js` / `eva_model.js`, `land_flora.js` (herb, leaf, herbShape) y los tres dibujos de respaldo de `vegetation.js`.

## Implementado y conectado

- `src/landscape.hpp`: las nueve familias meadow, woods, dunes, mesa, taiga, glacier, regolith, regHot y regIce; tres capas por familia. Perfil periódico, dispersión, colores, alturas, relieves, vegetación lejana, cráteres y anchura/ciclos calculados según semilla y anchura del planeta. No se usa el mapa de colores como sustituto del dibujo original.
- Se conserva la aritmética de hash y LCG de 32 bits; la adición de semillas pasa primero por la semántica double / ToUint32 de JavaScript. Perfil, fase y amplitudes siguen el original. Los IDs de paleta/Strata y `generation::Biome` **no tienen el mismo orden**: conversión explícita `familyOfArt`, cubierta por pruebas de los diez biomas. La prueba de escena detectó y permitió corregir esa confusión antes de entregar.
- Seis clases de plantas bajas: hierba, matorral, liquen, hongo, cristalillo y hueso. Imagen 23×17 con ancla (11,15), usando posición/variante/metadatos del Planet nativo y no la lista de plantas exportada. Las tres primeras conservan las primitivas y máscara alfa original; `plantHit` es una utilidad probada, **no un sistema de recolección ya integrado**.
- `SceneArt` genera las imágenes bajo demanda. Comparte el límite LRU de 48 texturas, usa potencias de dos y GL fijo 1.4, sin shaders ni requisitos nuevos. Al inicializar otro planeta se eliminan imágenes/texturas anteriores; reset del mismo planeta conserva las imágenes inmutables y descarta terreno/horizonte dependientes de cámara. Las plantas actuales son una copia del estado inicial, no ecología mutable.
- `panoramaDefs` y las imágenes precalculadas de horizonte/plantas bajas aún existen como referencias y metadatos del pack VYP2, **pero no se decodifican para esas capas en ejecución**. No se ha cambiado el contenedor del pack; sigue siendo necesario para árboles y otros recursos. No se afirma que `scenery.vyp` pueda eliminarse.

## Oráculo independiente, sólo durante construcción/QA

`tools/export_landscape.cjs` ejecuta los módulos originales sin modificarlos, con Canvas de construcción. Guarda RGBA comprimido en `reference/landscape-generation/`; el ejecutable no lee estos archivos ni necesita Node/Canvas.

- Los mismos 44 planetas de generación; semillas 0,1,12345,2147483648,4294967295 y otras, siete tipos principales, anchos 16–704 incluyendo 257/321 y alturas/baseWidth distintos.
- **1 188 bandas** (9×3×44), ciclos, dimensiones y color inferior.
- **1 256 plantas generadas** y **108 casos de frontera** adicionales: seis clases, tres posiciones y variantes a ambos lados de 0,5, cero y casi uno.
- **120 790 604 píxeles**, 64 506 046 opacos en el oráculo, sin píxeles de alfa intermedio en estas muestras. Alfa: **0 diferencias**. Las plantas bajas se exigen exactas en RGB visible. Horizonte: tolerancia RGB **2/255** por cobertura/composición de los pocos fillRect con anchura/altura fraccional; no se redondean sus extensiones arbitrariamente. Diferencia máxima observada 2, nunca una diferencia geométrica grande. RGB de alfa cero se ignora.
- **120 774 229 píxeles exactos** bajo ese criterio visible; 16 375 con diferencia RGB de 1–2. No se afirma identidad RGBA absoluta con Canvas/Skia.
- **476 615 comprobaciones** por arquitectura, PASS i686 y 64 bits; ASan/UBSan64 PASS.

## Pruebas de integración

- Comparación de las seis escenas controladas (inicio, borde entre biomas, costura circular × dos detalles) frente a 1.6.7, sin cambiar sus umbrales previos: cero píxeles con diferencia de canal >2. No equivale a fidelidad de todo el juego.
- `tests/landscape_interactive.py`: se conservan dimensiones/índices del pack y se sustituyen **77 payloads antiguos de horizonte/plantas** por zlib inválido, sin modificar árboles. La app i686 produce capturas idénticas con pack normal y envenenado en cinco vistas, incluyendo zoom75/180 y costura. La carpeta envenenada tampoco contiene world.bin ni terrain-fields.bin. No hay fallback oculto a esas imágenes.
- `tests/landscape_cache_tests.cpp`: **398 comprobaciones** sobre SceneArt/Painter real con SDL/OpenGL1.4. Fuerza expulsiones LRU, verifica regeneración idéntica, límite48, reset, cambio real de semilla/anchura en un escenario de QA y liberación de recursos; cero errores GL. Ese segundo planeta no se habilita como destino jugable.
- Suite completa anterior de arranque, menús, audio, ajustes, guardados, intercambio, JSON web, terreno y generación conservada.

## Lo que falta (no declarado terminado)

- Copas y demás dibujos de árboles, viento, crecimiento/tala/siembra y persistencia de vegetación. La escena conserva árboles exportados para HELYSS-637.
- Nubes/estrellas y otros metadatos aún exportados; iluminación/ambiente completo y resto de mecánicas.
- Identidad y guardado por planeta, selector de semillas y galaxia jugable. La expedición pública sigue HELYSS-637 / 12345 / 256×234. No se cambia el formato v1/v2 ni se convierten partidas web jugables.
- Medición de FPS, memoria y estabilidad prolongada del EM250. El usuario confirmó funcionamiento de 0.9.0 en su equipo; eso no constituye benchmark de esta versión ni prueba propia del asistente. Ver `HARDWARE-USUARIO.md`.

Avance individual global orientativo: **10–15 %**, no un porcentaje calculado a partir del número de pruebas, módulos o rondas. Siguiente bloque: árboles nativos; después terminar el desacoplamiento ambiental y la persistencia por identidad antes de habilitar otros planetas.
