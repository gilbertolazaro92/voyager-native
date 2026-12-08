# Campos de arte geológico nativos — hito 0.9.0

## Cambio en ejecución

El terreno lógico ya se generaba en C++ desde 0.8. Ahora `SceneArt::init` obtiene también los campos de Strata **desde el planeta generado**, sin leer `assets/terrain-fields.bin`. El fichero sigue incluido únicamente como oráculo de regresión del planeta anterior; no existe fallback oculto a sus campos precalculados.

La app sigue jugando en **HELYSS-637, semilla 12345, 256×234 tiles**. No se abre el cambio libre de semilla ni se modifica el formato de guardados. Las otras semillas/tipos siguen perteneciendo al backend/QA hasta completar vegetación, horizonte y persistencia por planeta. Generar campos por planeta no equivale a que todo el renderer ya sea independiente de la semilla de referencia.

## Implementación y procedencia

`src/strata_fields.hpp` traslada las fórmulas y primitivas de tinta de `land_strata.js`, `land_caves.js`, `land_ink.js` y el rasterizador entero compartido de `eva_model.js` 1.6.7:

- **Tintas maestras universales**: ocho campos 256×128, deformación multiescala, contactos con signo y cosido de solape en x/y. Se sintetizan una vez por proceso y se copian a la instancia; no dependen de la semilla del planeta y no se repiten por tile de juego.
- **Folio de cueva**: hoja de índices 512×256 específica por semilla, con PRNG de tinta original (distinto del mulberry32 del terreno), facetas poligonales, estratos, cortes y líneas enteras. El dibujo envuelve x/y como el original.
- **Paletas de fondo**: pizarra/fría/cálida, selección por bioma y mezcla por columna con radio 5, orden estable de pesos, umbral 0.02, cuantización a 32 pasos y redondeo original.

`Strata::generate` en `src/strata.hpp` toma el perfil virgen del planeta, mapea explícitamente los IDs de bioma del generador al orden de arte (NO son el mismo orden), calcula el límite de tierra/hierba y construye sus paletas por píxel horizontal. Mantiene separados el perfil virgen y el aire abierto tras excavaciones. `reset`/`edit` y la propagación local de luz siguen trabajando sobre los tiles actuales.

Antes de cambiar la vinculación de una instancia se verifican semilla, dimensiones y terreno original: un mundo que no corresponde al planeta no recibe campos ajenos. Regenerar los campos tras aplicar excavaciones usa la base virgen y recalcula el aire abierto, no desplaza la corteza hacia el fondo de un pozo.

`App::initGame` construye una sola instancia de `generation::Planet`, comprueba la huella de la base de referencia, copia el mundo y entrega ese mismo planeta a `SceneArt`. El menú y la presentación siguen sin inicializar la escena. No añade JavaScript, red, navegador ni biblioteca de ejecución nueva.

## Oráculos reproducibles

`node --experimental-vm-modules tools/export_terrain_fields.cjs` ejecuta las funciones originales sin modificar su lógica. Sólo añade una exportación de herramienta para acceder a `inks`. Usa los 44 casos de `reference/generation/manifest.txt` de 0.8. Extrae:

- Tintas maestras originales, `reference/terrain-generation/inks.bin`.
- 44 archivos de campos VYF1: dimensiones, perfil, límite, IDs de bioma, folio y paletas. No son recursos de ejecución.
- **1 041 placas RGBA originales** VYG2: detalles 1/2/3, superficie, aparición, subsuelo, costura del planeta y extremos parciales de anchura/altura. Estados vírgenes y tras excavar un pozo de ocho tiles (o hasta antes de roca madre). Las placas totalmente por encima del terreno pueden ser omitidas por el original.

El primer intento del oráculo reevaluaba el perfil modificado al construir el límite del bucle de excavación, y excavaba más de ocho tiles. Se corrigió fijando la altura inicial antes del bucle; no se cambió código del juego original ni se relajó la comparación para hacer pasar ese error de herramienta.

## Pruebas

`tests/terrain_fields_tests.cpp` pasa **28 527 comprobaciones** en i686 y 64 bits:

- **12 302 514 bytes** de tintas/biomas/folio/paletas: igualdad exacta. Perfiles y límites se comparan además como enteros.
- 1 041 placas, **3 717 120 píxeles**. Tamaños parciales, contenido antes/después de excavar y alfa comparados con el original.
- **2 806 944 píxeles opacos: diferencia RGB máxima 0. Alfa de todas las placas: cero diferencias.**
- 47 712 píxeles semitransparentes no nulos: se mantiene el límite de cuantización Canvas ya usado por el port, tolerancia por canal `max(2, floor(255/alfa))`. Diferencia máxima observada 21/255 en RGB no premultiplicado de esos píxeles. Los RGB de píxeles totalmente transparentes no se comparan. Por tanto NO se afirma identidad RGBA absoluta de todas las placas.
- Igualdad completa de los campos generados del planeta actual con `terrain-fields.bin` de 0.8.
- Regeneración después de excavar conserva el perfil virgen y el aire abierto; identidad incorrecta rechazada sin sustituir la vinculación anterior.

PASS también con AddressSanitizer/UBSan en 64 bits. Las pruebas anteriores de Strata (72 placas), superficie, startup, ajustes, guardados/intercambio y JSON siguen aprobadas.

`tests/generation_interactive.py` ahora excluye **world.bin Y terrain-fields.bin** de los recursos temporales. Ejecuta SDL i686 primero con ambos ausentes y después con ambos inválidos a propósito. Las capturas resultan idénticas; se carga la partida v2 sintética del ejecutable real 0.7, autoguarda e importa usando la base regenerada sin alterar el guardado de origen. Se comprueban los marcadores `WORLD_GENERATED_NATIVE=1` y `TERRAIN_FIELDS_GENERATED_NATIVE=1`. Cero errores OpenGL 1.4 bajo llvmpipe.

`tests/compare_environment.py` vuelve a comparar el entorno actual con la referencia 1.6.7 para no cambiar el aspecto al retirar los campos precalculados. No es equivalencia del juego completo ni prueba sobre GMA950 real.

## Límites y siguiente trabajo

- Vegetación renderizada, algunas capas del horizonte, estrellas/nubes y arte de escena todavía provienen de recursos y metadatos de la semilla de referencia. No presentar un mundo de otra semilla usando esas posiciones antiguas.
- La persistencia sigue aceptando únicamente la identidad fija actual. No hay migración multiplaneta ni selección libre ni conversión jugable web.
- No se ha trasladado todo el sistema visual de cuevas del juego: relieve interactivo/decoración de otras capas, fluidos y estructuras son sistemas aparte. Este hito trata los campos de Strata/fondo que ya consume el renderer nativo.
- Funciones trigonométricas/libm pueden variar entre plataformas; pruebas i686/64 corresponden al entorno de construcción, no a la laptop física. Se conserva `-ffp-contract=off` y SSE2 en i686; no compilar con fast-math. Ejecutar `make test` al recompilar en Void.

Siguiente ronda: desacoplar los metadatos/arte de vegetación y paisaje de la semilla fija, y preparar identidad de planeta/persistencia sin romper las partidas anteriores. No aumentar el porcentaje global por el número de muestras de esta prueba: estimación funcional solicitada aún **10–15 %**, orientativa.
