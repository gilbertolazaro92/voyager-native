# Generación inicial nativa — hito 0.8.0

## Qué cambia en ejecución

La escena actual genera su terreno en C++17 al entrar a jugar. `App::initGame` ya no lee `assets/world.bin`. La revisión/confirmación de importaciones nativas también regenera la base en C++ antes de aplicar cambios guardados. `world.bin` sigue incluido exclusivamente como referencia de QA, para comprobar la migración, y no como fallback oculto.

La escena sigue siendo **HELYSS-637, semilla 12345, 256×234 tiles**. No se ha habilitado selección libre de semilla, galaxia, expansión del arco ni viajes. No se deben confundir 44 casos de prueba con 44 destinos accesibles desde el menú.

## Traslado implementado

`src/world_generation.hpp` traslada la construcción inicial de `Planet.generate` 1.6.7:

1. Ruido valor 1D, fBm 1D/2D normalizado, PRNG mulberry32 y hash de coordenadas existentes. Se conservan las operaciones intermedias double de JS: **no** se reemplaza el hash por una fórmula puramente uint32 ni se envuelve prematuramente `seed + offset`.
2. Nombre aleatorio predeterminado, perfil circular de superficie, escala por `baseWidth`, montañas/ridges, redondeo JS, dos pasadas 1-2-1 y ocho pasadas de limitación de escalones. `surfaceY` final se guarda en float32 como el original.
3. Biomas normales y perfiles de jardín, desierto, yermo, abrasado, helado y regolito; media del relieve para nivel del mar; bandas LOW/HIGH/PEAK y transición nevada.
4. Relleno de columnas, materiales, cuevas de dos ruidos, dos filas de roca madre y vetas de cobre/hierro/oro/cristal con su secuencia RNG original.
5. Búsqueda de aterrizaje por puntuación y desempate original.
6. Metadatos iniciales de árboles y plantas: especie, posición, tamaño, variante, carga/drop, despeje de aterrizaje, pendiente, separación y estados iniciales. No implementa todavía tala, siembra, crecimiento ni recogida jugables. El campo `blocks` de árboles representa bloques de madera del original, no inventario ya funcional.

`orbital_climate.js` sólo se traslada en su parte **surfaceProfile** para la generación; no se da por portado el atlas orbital, clasificación de catálogo, solarBand o gravedad.

## Dominio admitido

El backend permite semillas uint32, anchura y anchura base de 16 a 2048 columnas, cielo de 32 a 512 tiles y subsuelo de 32 a 256. `baseWidth=0` significa usar la anchura (opción omitida). Tipos admitidos: normal/desert/barren/garden/scorched/frozen/regolith. Son límites nativos explícitos para el hardware objetivo, no la aceptación de cualquier número u objeto que JavaScript permita pasar al constructor. No hay sobrescritura personalizada de nombre ni reanudación de un RNG de ecología en este hito.

Esas opciones pertenecen al backend y QA. El juego/guardados siguen bloqueados a la semilla y dimensiones de referencia hasta adaptar el arte, sus campos y la persistencia por planeta. No se han añadido controles de menú que finjan cambiar de mundo.

## Identidad y guardados

- `initialWorld()` verifica una huella FNV-1a64 del flujo canónico VYW1 generado (cabecera, semilla/dimensiones/spawn, tiles y superficie) contra `generation_reference.hpp`, derivada del original al construir.
- Si una compilación/plataforma genera una base distinta, se informa del error y se detiene esa operación **antes** de cargar/escribir sobre una base errónea. No se sustituye silenciosamente por el fixture. La huella detecta cambios accidentales, no es firma ni garantía criptográfica.
- No cambia el formato de partida nativo v1/v2: las excavaciones se aplican sobre `World::original` regenerado, tras validar el registro. El banco conserva su contrato nativo. **La conversión jugable del JSON web sigue pendiente**.
- `reference/native-save-from-0.7.vyn` es una partida sintética v2 producida ejecutando el binario i686 real del ZIP 0.7.0 verificado. Su procedencia, SHA y registro de ejecución están en el JSON adyacente. No contiene datos de un usuario. `tools/export_legacy_save07.py ARCHIVO_0.7.zip` bajo Xvfb permite reproducir esa extracción opcional; no es dependencia de `make assets`.

## Evidencia

`tools/export_generation.cjs` ejecuta **sin modificar** los módulos originales 1.6.7 y exporta 44 planetas completos a `reference/generation/`:

- Siete tipos × semillas 0, 1, 12345, 0xffffffff.
- Tamaños 16/64/128/320/512/704 y anchuras impares 257/321.
- Casos de anchura 704 con baseWidth 320 para no estirar el mismo relieve al ampliar el arco.
- Distintos espesores de cielo/subsuelo y semillas altas con offsets mayores que 2³².
- 495 vectores de ruido/fBm en coordenadas positivas, negativas y fraccionarias.

`tests/generation_tests.cpp`: **42 364 comprobaciones** por arquitectura, más comparación completa de **3 052 148 tiles: cero diferencias**. También coinciden superficies float32, perfiles, biomas, bandas, nombres, nivel del mar, aparición y metadatos iniciales de vegetación. El error máximo de los 495 vectores de ruido es 0 en este entorno. Repetición determinista, límites, huella, lectura real de v2 0.7 y cambios minados sobre una base regenerada. PASS i686/64 y ASan/UBSan64.

`tests/generation_interactive.py`: app SDL i686 con `world.bin` ausente y después inválido a propósito; ambas capturas son iguales. Carga la partida v2 real de 0.7, autoguarda e importa esa partida al banco usando una base generada, sin alterar local/origen. Cero errores GL1.4 bajo Mesa llvmpipe. El fichero de prueba inválido permanece intacto.

`tests/generation_visual.py`: 44 comparaciones completas de arrays y cinco mapas diagnósticos de índices de tile. **No son capturas del arte final ni una nueva modalidad de juego**. Los mapas sólo ayudan a inspeccionar superficie/cuevas/minerales.

## Límites importantes

Desde 0.9 los campos de Strata se generan por planeta en C++ (ver TERRAIN-FIELDS-1.6.7.md). El renderer continúa usando arte de vegetación/horizonte precalculado para la referencia; no basta generar tiles/campos de otra semilla para dibujarla con fidelidad. Los metadatos de vegetación generados se validan en el backend, pero todavía no reemplazan los recursos precalculados del renderer.

No se ha trasladado todo `world.js`: faltan ecología dinámica, edición/callbacks de fluidos, estado persistente por planeta y otras interacciones. Tampoco generación de galaxia, atlas, encuentros, naves o progresión. Se conserva la instantánea de referencia sólo en QA y las pruebas de arte anteriores, sin afirmar equivalencia visual completa.

Se usa `-ffp-contract=off` y SSE2 para i686; no compilar con fast-math. Las funciones trigonométricas/pow dependen de libm: los resultados medidos en este entorno no prueban identidad universal para todas las semillas en cualquier libc. Ejecutar `make test` al recompilar en Void. No hay prueba física de rendimiento/compatibilidad en Atom N270/GMA950; los tiempos del equipo de construcción no se presentan como tiempos del EM250.

## Siguiente bloque

Los campos geológicos ya se adaptaron en 0.9. Falta desacoplar vegetación/horizonte y separar correctamente la identidad de planeta en persistencia, con más vectores y sin romper partidas previas. La selección de semilla sólo se conectará cuando terreno, presentación y guardado describan el mismo planeta.
