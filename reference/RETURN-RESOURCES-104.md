# 104 — Preparación tipada y publicación conjunta de recursos de regreso

## Problema integrado

La ruta103 era correcta en su publicación, pero una transferencia o un favorito pasaban por `StationArchive::encode/decode` y una copia profunda de `surface::State`. Eso volvía a validar/materializar la historia Native y copiaba terreno, vegetación y líquidos para cambiar unas pocas pilas. No era adecuado trasladar ese mecanismo costoso a un futuro dueño de simulación con recursos actuales.

104 sustituye esa ruta **en el ReturnFlight utilizado por Journey y sus controles existentes**; no añade otro dueño sin consumidor. El trabajo es de frontera transaccional y coste de preparación, no una nueva capacidad jugable EVA.

## Preparación privada

1. ReturnFlight conserva las mismas comprobaciones de cabina física, llegada, modal, operación, índice, cantidad y protección. Rechazos no entran a preparar la operación.
2. Su StationExpedition llama a una preparación privada de la Session liquidada. Copia sólo el Frame económico/visita existente, aplica la operación tipada y prepara el origen de recursos y un nuevo recibo Departure.
3. `Session::prepareResources` contiene las mismas asignaciones de rebasing que el antiguo `publishResources`: cuenta, bolsas, almacenes, equipo, reactor, herramienta, vitales y combustible se rebajan conjuntamente al origen. No permite restaurar sólo las bolsas reteniendo compras.
4. ReturnFlight construye una proyección **sólo de recursos** desde el nuevo recibo: mochila/bodega, pasajero, salud, escudo/demora, herramienta y cuaderno derivado. Mantiene la validación Session1 de103, incluido delay hasta99 y calor acotado que no cumple la forma más restrictiva de un Native.
5. Sólo tras completar todas las copias, asignaciones y validaciones se publican los Frames, el recibo y la proyección mediante swaps/movimientos/asignaciones sin lanzamiento. Las propiedades de asignación de los tipos proyectados se comprueban con `static_assert`.

No hay callback público de edición, recurso proporcionado por UI, Session mutable, token de preparación reutilizable ni nueva oportunidad de duplicar el recibo. La preparación queda confinada a la llamada síncrona privada ReturnFlight→Station→Session; no es un protocolo de concurrencia ni una transacción de disco. El epoch de Session sigue avanzando y se comprueba antes de preparar.

Las otras operaciones económicas de estación siguen llamando al mismo `publishResources`, ahora expresado como preparación seguida de commit privado. Por eso se incluyen las regresiones de estación088/089 además de la de regreso096.

## Lo que ya no se copia o reconstruye

Una operación de recursos no reemplaza State ni sus contenedores ambientales. Conserva las direcciones del mundo, almacenamiento de tiles, vegetación/árboles, agua, lava y corteza. Tampoco clona StationExpedition ni decodifica su Native retenido en cada operación. El mapa excavado, anclaje procedural, geometría de vuelo y backing mecánico del renderer permanecen en sus dueños actuales.

Se siguen haciendo copias acotadas de Frames económicos y de los recursos que se van a publicar. No es una ruta sin asignaciones, sin coste o certificada para cada tick de EVA. Una eventual simulación ambiental mutable necesitará preparar sus propias diferencias y persistirlas conjuntamente.

Los epochs observacionales internos de inventario ya no se reinician incidentalmente al pasar por un codec en cada edición; el cuaderno se vuelve a enlazar a los mismos epochs y existencias publicados. No son saldos ni campos nuevos del archivo, y no se utilizan como permiso para gastar o restaurar recursos.

## Compatibilidad y límites

- Native1–29, Session1, Station1 y Journey1–3 **sin nuevos campos ni versiones**. Los codecs siguen siendo frontera de validación para datos importados y guardados; no se sustituyen por una copia sin validar al abrir archivos.
- La preparación tipada parte sólo de un dueño ya construido y validado por sus rutas existentes. No es una API de importación arbitraria que eluda esa validación.
- El estado histórico sigue sin ser stock gastable. Se conservan rangos comprados, vitales, calor/bloqueo y pagos actuales, protección de pilas y reentrada a estación.
- La física no cambia. Tampoco render/input, algoritmos de minería, combate, flora, clima o generación.
- Sin EVA libre, caminar/minar parcial, Native30/Journey4, nuevo ejecutable, cambios táctiles/multijugador ni informe porcentual.

## QA por dependencias

`tools/check-return-resources104.py native|i686|sanitizers|extracted`:

- Primero se verificó la compilación y la compatibilidad103/096 acotada. Se ejecuta después una matriz final coherente, no una campaña tras cada edición.
- CPU104 ejecuta las regresiones de recursos de estación088/089, compatibilidad de límites Session103 y096 acotada. El modo principal añade096 completa con fallos IO, comandos obsoletos y repetición del circuito físico.
- Cuatro operaciones reales (favorito, retirada, instalación y recarga) sufren fallos reales de asignación muestreados al principio, interior y final; deben conservar juntos archivo, entorno, recurso y modal anteriores. No se afirma cobertura exhaustiva de todo OOM.
- Se comprueba identidad del almacenamiento ambiental tras cada operación exitosa y conservación de sus bytes, además del roundtrip de recursos comprados y del caso de stock actual frente al histórico.
- El mismo recorrido de seis operaciones se ejecuta con los tres headers previos a104; sus archivos se comparan estrictamente, sin normalizar valores ni enmascarar diferencias. También se cuentan las llamadas a `operator new` con lanzamiento en esas operaciones, excluyendo buffers nothrow opcionales. Es una medida acotada, no FPS/RAM/hardware globales.
- CPU se ejecuta en64, i686 y ASan/UBSan/LSan64 porque cambia la frontera de memoria y ownership. Se conserva el arnés de asignaciones corregido en103, sin desactivar el detector de mismatch.
- SDL64 ejecuta el consumidor real096/103 y compara sus dosBMP y archivo final con la revisión anterior. No se repite SDL con sanitizadores: no cambió render/input ni su backing y la ruta nueva de recursos queda instrumentada en CPU. No se repite State102 completo, sus algoritmos no cambiaron. Sin compilación rutinaria del juego completo.
- La extracción del ZIP recompila/ejecuta la compatibilidad de recursos103/096 con vista actual (191 comprobaciones) y comprueba la identidad final104; no repite la campaña de fallos de asignación. El cambio final del runner sólo selecciona esa rama de extracción, conservando los comandos/test/producto de las tres matrices ya pasadas (`qa/extraction-focus104.json`). Los corpus originales no se regeneran ni se presenta la comparación previa C++ como un oráculo JS nuevo.

Resultados, tiempos y evidencias en `ESTADO-PORT-104.md`, `qa/validation-records104.json` y `qa/evidence104/`.

## Siguiente prioridad

La optimización elimina la serialización y copia ambiental de las ediciones de recursos existentes y deja una frontera prepare/commit compartida, pero **no resuelve por sí sola la simulación EVA ni su archivo**. Lo siguiente sigue siendo el dueño completo de simulación de regreso, con recursos extendidos actuales y diferencias ambientales publicadas/archivadas juntas. No prolongar esta preparación con microUI o capas sin consumidor, ni activar una EVA parcial.
