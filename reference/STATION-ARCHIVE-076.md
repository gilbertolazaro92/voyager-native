# Archivo conjunto del dueño de estación — 076

**Fuentes preparadas SIN COMPILAR.** Sigue vigente la instrucción «No compiles». No se han probado tipos, comportamiento C++, IO, fallos, concurrencia ni sanitizadores de 075/076. Este contrato describe intención y revisión de fuentes, no garantías ejecutadas.

## Unidad persistida y límites

`StationArchive` describe TODO el estado duradero del dueño `StationExpedition075` ya existente: identidad de estación/sistema, contador de visitas, fase hold o visita activa, sesión071 completa (recursos vigentes y origen de esta visita) y superficie histórica inmutable con el Frame orbital congelado al salir del planeta. El consumidor es el dueño075, no otra sesión suelta ni un inventario que deba instalarse después en otro fichero.

NO es todavía formato de expedición completa: no guarda un SurfaceFlight mutable de superficie, un tránsito074 en curso ni el commit inicial que consume ese tránsito. Tampoco resuelve viajes a otros cuerpos, regreso al planeta, escenasApp o guardadoNative30. Se usa un archivo experimental separado `station-expedition.vystation`, nunca un slot.vyn ni expedition.vyhandoff072. No se debilitan validadores históricos.

## Representación

Envelope `VY-STATION-EXPEDITION-1`, longitud decimal canónica, CRC32 y JSON canónico; máximo8MiB, parser exterior profundidad8/256nodos. Esquema exterior cerrado de10claves: format/version/phase/systemSeed/body/visitNumber/historyRole/nativeSurface/frozenOrigin/session. Rechaza claves extra/duplicadas, números no finitos, etiquetas/tipos/longitudes incorrectos, bytes sobrantes y checksum inválido. CRC no autentica ni evita volver manualmente a un fichero antiguo.

`visitNumber` es decimal canónico1..UINT64_MAX como string, sin pérdida por JSONdouble ni ceros iniciales. Se rechaza desbordamiento antes de reatraque. Body/sistema se cotejan con catálogo real y origen nativo vinculado. Sources.star/body de recursos se cotejan con estación vigente, no cuerpo histórico.

La sesión se incluye una sola vez mediante Archive071. Enhold DEBE estar asentada y la vistaDeparture se deriva desde esa misma sesión, sin desasentar ni llamar de nuevo a takeDeparture. Envisita DEBE estar activa y no existe un inventarioheld independiente. No hay dos copias JSON de recursos cuyo desacuerdo permita duplicación. El conteo de visitas no es protección contra rollback de disco por el propio usuario.

## Historia y física congelada

Native25–29 queda byteidéntico. Cargar crea candidato con parse/planetForRecord/apply originales: valida receta y excavaciones; no ejecuta fieldLayout fresco. World y metadatos se reconstruyen desde ese registro histórico, NUNCA como recursos actuales después de servicios. La asignación cambia al cargar, pero datos y excavaciones deben conservarse; no se promete misma dirección de memoria entre cargas.

Las tablas explícitasSHIP/EVA cubren26escalares deFlight/Access y21 dePassenger/Player/Actor, más fase/banderas/facing/iceApex. Se preserva la observación física orbital congelada, no sólo la altura ni un seed inventado. Validación: órbita navegable vinculada, límites físicos/poses, pasajero a bordo, combustible y controles acotados, altitud/spaceBlend coherentes con el terreno. No se pretende demostrar la trayectoria histórica a partir de datos arbitrarios; es archivo cooperativo, no ticket firmado de navegación.

El decoder sólo instala eseFrame dentro de la historia const del dueño de estación, sin API de importación a vuelo mutable. El origen de reset de SurfaceFlight se reconstruye del mismoNative y sigue inaccesible para mutación desde el receptor. Checkpoints/épocas efímeros no se importan: nueva carga crea linaje nuevo. EventosPlayer de un frame no se guardan/reproducen. Modales/entrada deSession se revocan conforme alcodec071; modo/cap/calor/bloqueo/retraso y recursos sí se conservan. Esas fronteras intencionales deben verificarse en las pruebas nativas pendientes.

## Repositorio y publicación

`StationRepository` instancia AtomicRecordRepository072 sin modificar suIO: directorio explícito propio, lectura limitada, nofollow/regular/nlink, lock/token, temporal exclusivo, fsync/rename, limpieza precommit y aviso de durabilidad incierta trasrename.

`StationTransaction::acceptDepartureInto` y `dockAgainInto` clonan el registro conjunto completo, cambian sólo el candidato, guardanUNregistro y hacen swap del dueño vivo únicamente si se publicó. Un fallo previo a rename debe dejar memoria/disco anteriores; DirectorySync retorna published=true,durable=false y publica también memoria, sin reintentar con token viejo. No hay callbacks externos de inventario ni atomicidad prometida entre archivos separados. Paso/movimiento/compra siguen mutando memoria hasta que el llamador guarde; no hay autosaveApp implícito.

El traslado inicialTransit074→Owner075 sigue siendo sólo memoria, fuera de este protocolo a disco. Debe resolverse junto con todos los estados de viaje antes de activarApp. No vender esta frontera como guardado completo de expedición.

## Pruebas preparadas y revisión disponible

`tests/station76_tests.cpp` prepara5versiones, recursos adquiridos por servicios reales del modelo, roundtrips hold/captura/berth/exit/cubierta/modal/release, redock y recepción trasguardar, corrupción conCRCválido, countersUINT64, rechazofuerte, cinco fallos precommit en ambas transacciones, DirectorySync y carreras de2escritores. **Ninguna se compiló o ejecutó.** Reutiliza helpers075 extraídos léxicamente sin cambiar sumain. TargetsMakefile añadidos, no invocados.

Revisión ejecutada: Python puro de hashes/allowlists/includes/delimitadores (NOparserC++), ASTPython, lista de miembros numéricos del esquema frente a prefijos de declaraciones y fragmentos protegidos. El nuevo comprobador común está parametrizado para no copiar un verificador entero por ronda. Fixtures/originales existentes sólo se cotejan por hashes, sin regenerar oráculos.

Puerta de uso: autorización decompilar,075/076+regresiones070/071/072/073/074, ASan/UBSan/i686, corrupción y límites, no pérdida/duplicación en fallos/concurrencia, cargas por todas las fases y recursos, y después integración de persistencia previa alarribo. Nada de esto se sustituye por pasar revisión estática ni por el binario074.
