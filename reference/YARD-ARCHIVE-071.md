#071 — archivo completo del modelo de astillero y repositorio Linux aislado

## Qué implementa

`src/yard_archive.hpp`: codec nativo C++ de una Session070 completa, con live y origin, semilla de sistema, estado captured/departed/settled, visita exacta, EVA/bodega/cuenta/mejoras/filtros/reactor/prensa/locker/registros remotos y herramienta opcional. Incluye cooldowns/phase/walk/doorFlash/millTime que el snapshot tolerante original omite. Guarda el Unit vivo, por lo que un cargador10/calor8/bloqueo1.75 no se transforma en calor10 al cargar.

Formato independiente con cabecera `VY-YARD-SESSION-1`, longitud, CRC32 y JSON canónico propio. **No es un fichero .vyn, Native30, exportación web ni guardado completo del juego.** Version1 pertenece sólo a este archivo aislado. No se han cambiado guardados1–29 ni el estadoApp066.

Carga estricta en candidato separado, sin corregir silenciosamente corrupción: esquema y claves exactas, tipos, rangos, inventarios16/32/8, favoritos y epoch seguro, seis niveles0–3, filtros booleanos, saldoMAX_SAFE_INTEGER, reactor canónico0–100, serial0..4294967294, herramientas coherentes con el rangocharger, semilla/etapa/nodo/pose/cooldowns/seen y coherencia mínima de flags. Origen debe serholdinicial de reloj0; settled exige salida completada enhold. Logs remotos se conservan por valor como objetos, sin construir cuerpos ni regenerar terrenos. El codec es estricto propio, no importador de los registros tolerantes del original.

Límites:2MiB por archivo completo (incluidoslive+origin); JSONmáximo32niveles/50000nodos; cadenas262144unidadesUTF16, claves1024; identificadores128. Rechaza duplicados, claves desconocidas del esquema, números no finitos, representación no canónica, truncación, CRC/longitud incorrectos y formatos ajenos. Logs demasiado grandes o no representables se rechazan, **no se recortan ni se pierden datos**. CRC32 detecta corrupción accidental, no autentica ni impide edición voluntaria.

Al cargar se crean linaje/época nuevos, se cierran modales/páginas y se interrumpe entrada de herramienta. Nunca se recupera autoridad de mostrador de un campoJSON. Checkpoints efímeros anteriores no se aceptan en la sesión cargada. Capacidades/vitales/reactor/RNG/combustible/inventarios quedan conjuntos. El origen persistido permite reset completo antes de entrega, sin alterar copias del llamante.

## Repositorio aislado

`src/yard_repository.hpp`, LinuxPOSIX. Recibe un directorio ya existente elegido por el llamante; trabaja sólo con `session.vysession`, `.yard-session.lock` y temporales exclusivos propios. No abre ranuras del juego, no busca partidas ni usa directorios personales por defecto.

- Bloqueoflock para escritores cooperantes y lectores. Token de concurrencia = bytes anteriores exactos; tokenvacío significa sólo creación. Dos escritores con el mismo token no pisan cambios: uno publica y otro recibe conflicto.
- Rechaza symlinks en raíz final/archivo/lock, archivos no regulares, enlaces duros yFIFO. Raíz/ancestros de confianza elegidos por el llamante; no es un servicio para directorios hostiles con editores ajenos al bloqueo.
- Archivos0600; lectura acotada; no se reemplazan registros existentes corruptos, ni aunque se aporte su token exacto.
- Guarda primero en temporalO_EXCL/O_NOFOLLOW, escribe, fsyncdelarchivo, renameat atómico y fsyncdeldirectorio. Fallo antesderename deja bytes antiguos idénticos y retira el temporal de esa operación.
- Despuésderename un fallo de fsync del directorio se devuelve como **published=true,durable=false** con aviso explícito; no se finge que no hubo cambio ni se anima a repetir con el token antiguo.
- `loadInto` sólo intercambia el dueño después de leer, verificar y construir todo. Fallos de carga no sustituyen la sesión válida.
- El repositorio no borra por su cuenta temporales de procesos muertos; la garantía antefallos se prueba con inyección controlada, no corte físico de alimentación. Bloqueo es para procesos cooperantes, no autenticación.

## Frontera de entrega: no prometer exactamente-una-vez entre disco yApp

Persistir unaSession ya settled conserva la prohibición de volver a entregar tras cargarla. **No existe todavía una transacción única entre takeDeparture(), este archivo y el inventario realApp.** Un crash entre entrega y guardado, una copia antigua del archivo o su edición no quedan resueltos por unCRC o un token. Por eso este repositorio NO activa viajes/escena ni se usa como guardado de expedición. Falta un commit conjunto real para no duplicar ni perder recursos al cruzar ese límite. Las garantías070 de entrega única son de la instancia, no de dos ficheros independientes.

## Pruebas y evidencia

`sh tools/check-archive71.sh`

`sh tools/check-archive71-sanitizers.sh`

`sh tools/archive-regression71.sh`

Arnés nativo:32visitas físicas económicas completas, herramientas presente/ausente, reactorcon37/sininstalar, serial al límite, stockfavorito/cargo/locker/logs.1287roundtrips por memoria/disco;666comprobaciones de disco, incluidoslectura posterior/concurrencia/loadInto;574corrupciones conCRC erróneo o recalculado;19casos de error/IO/seguridad. Rechazos conservan la sesión y/o los bytesanteriores según frontera. Se verifica conservación exacta de calorbloqueado y caducidad decheckpoint, cooldowns, origin/reset ysettled.

Cinco puntos de fallo antesdepublicar (antesdetemporal, escritura parcial, despuésdeescribir, despuésdefsync, antesderename), sincronización incierta después, tokenscaducados, corrupcióndeexistente, oversized/duplicados, symlink/hardlink/FIFO y raíz/locksymlink. Dos procesos reales con mismotoken:exactamente un escritor ganador y unconflicto. No se declara una prueba real de corteeléctrico.

Este formato es un contrato nativo nuevo: no existe un oráculoJavaScript del mismo formato. Las reglas económicas/herramienta de las que depende mantienen oráculos originales independientes; regresión070completa (8464casos/76288ticks) y069(19016casos). CPU64/ASanUBSan/CPUi686; stderr finalvacío. Extracciónlimpia recompila/ejecutaCPU071. NoAppQA/juegocompleto32/hardware/Voidmusl/FPS ni batería histórica global con corpus podados.

## Integridad y cambios

Nuevoscodec/repositorio/pruebas/scripts. Sólo se añaden declaracionesfriend paraSessionArchive en Session/WorkshopVisit/Unitprevios; no cambia su comportamiento ni APIpública. Appsrc066, combat.hpp, save_repository.hpp, state.hpp, codecs24–29, terreno y ejecutables048/jugable058 byteidénticos. Se conservan fuentes y referencias necesarias; limpieza propia conmanifiesto, sin borradosDrive ni partidas.

Siguiente frontera: dueño persistente completo de expedición y estadoorbital auténtico, commit deentrada/salida, integraciónSDL/escena y una nueva entrega jugable probada; no injertar fieldLayout fresco sobre excavaciones ni usarSolconsultivo como posición.
