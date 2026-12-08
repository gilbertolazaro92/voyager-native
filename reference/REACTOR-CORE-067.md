# Ronda067 — núcleo mecánico RI-01, preparado para integración

## Estado real

Tres módulos C++17 nuevos, sin cambios en los src preexistentes:

- `part_storage.hpp`: propiedad de piezas en almacenes personales, locales/remotos.
- `reactor.hpp`: normalización del reactor, lectura de reserva, cotizaciones y transacciones de compra/instalación/recarga.
- `drive_quote.hpp`: prioridades de denegación y coste/restante de `jumpQuote`.

**Preparación mecánica, NO activación en App.** No hay tarjeta deSistemas nueva, taller visitable, botón de compra, instalación jugable, combustible interestelar activo, persistencia del reactor ni salto. Ningún consumidor del bucleApp incluye estos headers; `main.cpp`, inventario/guardado/generación/cabina actuales, recetas24–29 y assets siguen byteidénticos a066. El atlas066 sigue siendo sólo consulta. No se crea formato30 ni una compra ficticia desde la cabina.

Fuentes de control0.67.0; el móduloApp sigue mostrando0.66 porque no se cambió su implementación. Binarios048 y paquete jugable058 intactos. No confundir la versión de fuentes con una nueva entrega ejecutable.

## Autoridad y representación

Originales intactos1.6.11 `reactor_model.js`, `gear_storage.js`, `inventory.js`, `yard_plan.js`, `galaxy.js`, `jump_drive.js` y `util.js`. No se relabelan corpus históricos. El oráculo nuevo ejecuta sus funciones reales, sin reescribir fórmulas en el exportador.

`reactor::State` posee por valor reactor, inventarioEVA16, bodega32, créditosint64, fuentes de propiedad, contexto de cabina y contexto de servicio. No punteros aApp/World/Repository ni caché global. Son entradas **canónicas** de un futuro adaptador: inventarios válidos con ids/n/favoritas, créditos enteros seguros no negativos y reactor obtenido de `record`. Los campos de contexto representan una situación real que tendrá que verificar el futuro dueño; este núcleo no autentica una visita con sólo recibir strings.

`record` trata instalado sólo comoBooltrue; v2Numérica conserva carga entera segura recortada0–100, otras versiones empiezan vacías; no convierte strings, fracciones, booleanos o números inseguros en carga. `reserve` usa la misma lectura para carga, saltos de20, avisosinsuficiente/último y5segmentos. No significa que haya permiso de salto ni reserva de regreso.

## Propiedad sin duplicaciones

`parts::stored`:
1. Habitación actual existente+locker8 conpieza, incluso favorita, prevalece.
2. Progreso del sistema actual en ordenObject.entries, excluyendo el cuerpo vivo: su registro puede ser una foto vieja.
3. Progreso distante en orden original, excluyendo también el cuerpo vivo si aparece allí con la misma estrella/id.

Sólo cuenta un registro con `hab` truthy, `locker.slots`Array y una de las primeras8entradas stringcon prefijo exacto `item:` seguido de parseInt(radix10)>0. Respeta prefijos decimales, espaciosUnicode, signo, ceros, sufijos y enormes secuencias positivas que JS convierte enInfinity. No trata una pila en el9.ºhueco, un cofre sinhab, un prefijo parecido o la foto vieja local como propiedad vigente. Canonicaliza el orden de claves numéricas deObject.entries antes de las no numéricas de inserción. No construye planetas ni toca registros.

Se omite expresamente la rama de receipts/refunds/fleet del original porque multijugador está fuera de contrato; no se anuncia como implementada.

## Compra de pieza, instalación y recarga

- Compra cuesta **30iolitas no favoritas deEVA +20CR**. Bloquea por reactor instalado o pieza en mochila/bodega/locker actual/registros de almacenes personales. Cotizar es puro. Prueba en copia la cesta: consumir la última esquirla puede liberar el único hueco necesario para la pieza. Si no cabe, no descuenta nada.
- `buyCore` sólo acepta contexto shipyard, página distinta deshrike, visita andando, salaM-01 y `near=coreCradle` originales. Recalcula la cotización al actuar; no consume una oferta vieja. Devuelve pieza en mochila y descuentaCR, **no instala ni carga**.
- `inCabin`: aboard y noinside/viaje; rechazaopening/closing/boarding/disembark. Una transición de acceso no es una cabina estable.
- `installReason` conserva prioridadcabina→ya instalado→selección inválida/no pieza→favorita. Instalar consume exactamente1pieza del hueco seleccionado y deja RI-01 instalado con carga0. No barre bodega/locker ni desmarca favoritos.
- Recarga sólo desdeSistemas, no páginaShrike; necesita instalado, cabina válida, espacio en capacidad y termoxita no favorita enEVA. Distingue ausente/favorita/lleno. Capacidad100, relación1unidad→1carga, sobrante conservado; `remaining` cuenta también pilas favoritas que quedaron.
- La retirada de no favoritas se ordena por pila más pequeña y empate estable por hueco, como el original. El helper `removeFree` puede retirar parcialmente y devuelve cuántas retiró; **las transacciones de compra/recarga lo usan sobre una copia**, no confundir el helper con un commit atómico.
- Compra, instalación y recarga preparan los cambios antes de publicar; todo rechazo deja reactor/inventarios/créditos/registros íntegros. Es atomicidad **en memoria de un valor propio**, no escritura atómica a disco ni sincronización entre procesos. No hay callbacks de stock dentro de estas operaciones.

## Cotización de salto: frontera, no motor

`drive::jumpQuote` coteja tarifa18/36/54→20/40/60 de galaxy, normaliza reserva, calcula restante nullable, y mantiene prioridades originales: destino ausente/range→aquí→índice>=32cerrado→fuera de rango→sin navegación/cabina→sin reactor→carga corta. Destinos cerrados o aquí no cambian motivo según el combustible. Cotizar nunca paga, crea llegada, mueve nave, modifica marca/ruta ni reserva carga de vuelta. Fuente nula se rechaza de forma segura, en vez de dereferenciar una fuente inexistente.

`engageDrive`, `arrivalRecord`, escritura de cruce, libro/ruta/retornos de la llegada y restitución por fallo **no implementados**. La futura integración deberá resolver dueño galáctico, visitas/taller, contexto y guardado de forma transaccional antes de activar los commits enApp; no reutilizar elG00 de referencia del atlas como ubicación real.

## QA reproducible

- `sh tools/check-reactor67.sh`: hashes de originales/corpus, todos los motivos cubiertos y CPU64 optimizada.
- `sh tools/check-reactor67-sanitizers.sh`: CPUASan+UBSan y CPUi686 completa, no juego32.
- `sh tools/reactor-regression67.sh`: atlas066CPU y minería065CPU. Sin recompilar la App ni repetir la cadena histórica o las capturas066.
- Regeneración sólo desarrollo: `node --no-warnings --experimental-vm-modules tools/export_reactor67.cjs`. SinCanvas/npm, navegador oJS de ejecución.

Corpus31748filas:2758normalizaciones,222reservas,96contextos,4096consultas de propiedad,8192escenarios transaccionales con todas las cotizaciones y las3acciones aisladas,16384cotizaciones de salto. Inventarios se crean con elInventory REAL original; el reactor de escenario se normaliza con `reactorRecord` real, como hace la escena original. Los rawmalformados se prueban en su propio bloque, sin exigir que un estado canónico conserve basura de una entrada anterior.

Todos los casos comparan motivos y estados completos de reactor/mochila/bodega/créditos/locker/progresos. Compra103éxitos y rechazo de cada motivo, instalación590éxitos y todos los motivos, recarga391éxitos y todos los motivos; saltos incluyen todos los motivos y38ofertas válidas. Manifiesto conSHA256 y recuentos en `reference/reactor-1.6.11/manifest.json`.

Los imports de las rutas no invocadas del futuro cruce/generación/equipo son stubs **denegados**, no generadores sustitutos: si se usaran el exportador fallaría. No se anuncian pruebas de llegada/persistencia porque existen esos nombres importados.

CPU añade invariantes de cesta que libera hueco, precio/contexto/selección/favorito cambiados después de cotizar, exceso de mineral, estabilidad de empates, no cargo, no instalación doble, no compra doble, capacidad, índicesNaN/infinito/fracción, conservación en denegaciones y copias aisladas. QA/CRC/extracción y respaldo propios en qa/focused67/sanitizers67/regression67/extraction67 y qa/backup67.json / qa/closure67.json al cierre.

No AppQA nueva, render/capturas, juego completo32, prueba física/FPS/global o viaje. No avance porcentual inventado. Sin fuentes originales, partidas o respaldos remotos eliminados por la limpieza.
