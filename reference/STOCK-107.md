# Vesperita nominal en el recorrido vigente —107

## Frontera funcional

Un nuevo objeto de1.6.14 atraviesa los mismos dueños que los18anteriores: inventario nativo→vuelo/astillero→cotización/cobro real→recibo de salida→regreso/State actual→carga de cabina→archivo conjunto. No hay setter de recursos, saldo de ensayo, compra gratuita ni siembra de terreno nuevos.

Las fixtures de prueba incorporan stock conocido en un archivo válido para comprobar este recorrido. **No constituyen evidencia de obtener ese mineral minando una geoda nativa:** esa adquisición aún no está implementada.

## Identidad de objeto y conservación

`inventory_data.hpp` añade sólo una fila al final. Se mantienen los índices0..17, textos, colores, patrones y paletas anteriores. `items::COUNT` alimenta organización, límites e índice del libro. La organización ya no puede desbordar su antiguo array de18 al recibir el objeto18. El libro se amplía a19páginas, incluida la última, con navegación y validación de duplicados/rango.

El icono y las descripciones nuevas proceden del original114. Se comparan los19iconos por píxel. No se insertan propiedades en medio del catálogo nativo ni se usan los ordinales JavaScript como IDs de guardado.

ORBE consume una tabla única de seis materiales compartida por cotización y panel Journey. El cobro existente conserva sus comprobaciones de contexto, favoritos, stock EVA, lotes, saldo seguro y preparación antes de publicar. No se cambia la tarifa de otros materiales ni se confunde Vesperita con combustible/termoxita de reactor.

## Persistencia y rollback

Los codecs existentes ya nombran objetos o validan contra catálogo. Se amplía el conjunto nominal aceptado y el límite del libro, **no la forma del registro**. Los guardados anteriores sin el objeto nuevo conservan sus IDs y bytes; no se inyecta un nuevo objeto al leer. Session/origen/recibo mantienen los recursos actuales tras vender, guardar, volver y transferir.

No hay nuevos campos de terreno, Native30 o Journey4 parciales. Los lectores antiguos no conocen el objeto/página nuevos: no se promete compatibilidad hacia atrás de un archivo que los contenga. La compatibilidad ensayada es lectura preservada de archivos antiguos por el port nuevo y continuación exacta en el port nuevo. Conservar las copias originales antes de volver a binarios anteriores.

## QA por riesgo

- Corpus nuevo independiente de1.6.14:3072casos de operaciones de inventario y2048de cotización/cobro, además de los19iconos originales. Tamaños8/16/32, pilas parciales, favoritos, organización, transferencia, cantidades inválidas, materiales desconocidos, contextos bloqueados y saldo máximo.
- CPU64/i686/ASanUBSanLSan64 sobre lo modificado, con regresión inmediata de dueños; la arquitectura principal añade economía069 y estación088/reactor089.
- IO con fallos antes del temporal/a mitad de escritura/antes de rename y reintento; OOM real muestreado en el cobro. No se anuncia muestreo exhaustivo ni atomicidad entre archivos externos arbitrarios.
- HostSDL/OpenGL1.4 real: sexta oferta visible tras navegación en ventana640×360, teclado/ratón/mando virtual, foco y guardado/resume. El renderer técnico existente pagina las filas; no se copia el diseño web para resolver el tamaño de una pantalla táctil.
- Libro real `BookUI` renderizado en CPU; el consumidor App usa ese mismo header. No se ha reconstruido por rutina el juego completo ni realizado un nuevo ensayo integral de todas sus escenas.

Los resultados efectivos y fallos corregidos del arnés constan en `qa/validation-records107.json` y `qa/failures107.json` cuando termine la matriz. Se conservan los corpus históricos; los basados en un catálogo cerrado de18 no se presentan como equivalentes a la nueva cardinalidad19 ni se regeneran para ocultar el cambio.

## Límites abiertos

Guía1.6.14 adoptada no significa port completo1.6.14. Siguen pendientes las geodas, su arte/faceta/extracción/archivo de presencia y el cambio del banco de portada. La EVAJourney completa sigue siendo el hito principal; las mejoras de inventario/economía no cierran su publicación ambiental conjunta.
