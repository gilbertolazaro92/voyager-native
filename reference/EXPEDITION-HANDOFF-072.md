# Puente superficie–salida de astillero — fuentes072

## Qué integra y por qué

Integra los codecs nativos de superficie25–29, Session070, SessionArchive071 y un destinatario de recursos en **un registro de aceptación separado**. Resuelve la publicación indivisible de la salida mecánica y su receptor **dentro de este registro**. Es un paso hacia la cadena de expedición, no el dueño completo de una expedición ni un formato de partida jugable nuevo. No se llama a App ni se modifica su guardado.

El siguiente consumidor debe ser un dueño de expedición completo con presencia orbital auténtica, mundo/escenas y restauración de sus recursos extendidos. Hasta que exista, no conectar este puente a un botón de consulta, al acceso de superficie, a un slot `.vyn` o al atlas. El rótulo `native-system-seed:N` sólo vincula el origen de un snapshot; NO representa posición orbital ni permiso de entrada. G00 consultivo no se adopta como ubicación.

## Dueños y entrada

`Handoff::prepare(nativeSurface, unique_ptr<Session>&source)`:

1. Decodifica y valida una candidata completa071, sin modificar la fuente.
2. Parsea el snapshot nativo y ejecuta `planetForRecord` + `applyPrototype` en un mundo candidato. Reutiliza la receta histórica; valida identidad, colocación y ledger de celdas rotas. No instala `fieldLayout` ni reemplaza excavaciones por un mundo fresco.
3. Exige native25–29 con origen, EVA16/bodega32, acceso, recuperación y combate; vincula semilla de sistema/cuerpo, posiciones de slots/cantidades/favoritas, salud/escudo/demora/jet, combustible de nave y herramienta modo/calor/bloqueo/demora/capacidad8 del **origen** de Session. StockEpoch es metadato de concurrencia no representado en `.vyn`; no es material adicional.
4. Rechaza recursos extendidos de entrada que estos codecs no representan: cuenta distinta de0, mejoras/filtros, reactor instalado/cargado, serial de prensa, hábitat/locker/progreso distante. Los objetos en EVA/bodega que sí representa el snapshot se conservan, no se inventan.
5. Sólo tras todas las validaciones transfiere la fuente, dejándola nula. Un rechazo conserva el dueño de entrada byteidéntico; una segunda preparación sin dueño falla.

El snapshot se conserva **byte por byte como historia retenida**, incluyendo miniatura, identidad, geología, excavaciones y continuaciones. Sus antiguos inventarios NO son la autoridad de recursos actuales y no se ofrece un método para cargarlo como una partida vigente del puente. La superficie retenida no es un segundo destinatario. No se promete impedir que un llamante use una copia antigua por fuera de esta API; CRC no autentica ni bloquea rollback.

## Visita y aceptación

El puente delega los comandos de visita/servicio en el mismo dueño070. No permite inyectar un modal, saltar puertas ni editar inventarios/recursos por referencia. La sesión visible es const. Las pruebas recorren físicamente puertas y fixtures del modelo, no teletransportan al mostrador.

`HandoffTransaction::acceptInto(live, repository, expected, fault)`:

- Clona y valida una candidata, y pide `takeDeparture()` a esa candidata. Si falta completar salida física, no publica nada.
- Conserva como **destinatario** el mismo dueño de recursos ya asentado. No ejecuta un callback aApp ni guarda otro fichero con inventarios distintos. No copia la entrega a un segundo stock mutable.
- Guarda el registro candidato completo bajo bloqueo y token exacto, con temporal exclusivo0600, fsync y rename. Antes de rename, un error deja memoria y disco pendientes y sin receptor.
- Sólo si `published=true` cambia `live` por swap no lanzable. Si ya se publicó pero falla sincronizar el directorio, informa `published=true,durable=false` y conserva el estado aceptado, nunca aconseja repetir como si no hubiera ocurrido.
- Tras recarga, `accepted` y `Session.settled` deben concordar. `recipient()` entrega una vista por valor de los recursos asentados, sin permisos de servicio ni solicitudesfit. Herramienta viva/capacidad/calor, combustible y visita permanecen en el mismo Session asentado. No autoriza mutaciones posteriores de la visita ni una segunda aceptación.

La garantía es **una publicación aceptada por token/ruta entre escritores cooperativos**. No es exactly-once global ante copias de archivos, rollback deliberado, guardar dos repositorios, consumo externo de la vista por valor o cortes eléctricos físicos. Un proceso que muere tras rename debe recargar el único registro: no hay un receptor separado que conciliar. No hay aún un commit conApp ni restauración a escena activa.

## Archivo y repositorio

- `expedition.vyhandoff`, envoltura `VY-EXPEDITION-HANDOFF-1`, longitud decimal canónica + CRC32 y JSON canónico de6campos: format/version/phase/surfaceRole/surface/yard.
- Máximo8MiB por registro, superficie nativa4MiB y archivoSession2MiB, con sus propios límites y validadores. La suma escapada que no cabe se rechaza; no se trunca. Profundidad4/32nodos en la envoltura;071 mantiene32/50000 internamente.
- Fases `pending` y `accepted`; `surfaceRole=retained-history-not-current-stock` obligatorio. Claves extra/duplicadas/no canónicas, tipos/fases, CRC/longitud y archivos internos corruptos se rechazan antes de sustituir el dueño válido.
- `AtomicRecordRepository<Codec>` extrae las mismas operacionesIO071 para reutilizarlas. `yard::Repository` mantiene nombres, límites, tipos públicos y comportamiento a través de su codec. Rechaza symlinks/hardlinks/FIFO/tamaños indebidos, no sobrescribe un archivo anterior corrupto ni siquiera con token coincidente. Lock/token no autentican.
- No toca slots nativos, bancos de intercambio ni rutas de usuario automáticamente: el llamante debe proporcionar directorio del modelo.

## Evidencia y reproducción

`reference/handoff-native-072/native24..29.vyn`:6snapshots generados desde **Appsrc066 real** bajo SDL/OpenGL1.4 softwareGL, con tres excavaciones y stocks/vitales explícitos de prueba. `manifest.json` fija hashes del generador y deApp/state. No son goldens del original ni adquisiciones jugables nuevas. El24 sin origen se usa para comprobar rechazo, no para inventarle un sistema.

- `sh tools/check-handoff72.sh`: integridad de fixtures +5recorridos nativos25–29, compras/mejoras/filtros/prensa/core desde materiales, roundtrips y terreno exacto, fallos decommit/corrupción/owner de entrada y escritoresfork.
- `sh tools/check-handoff72-sanitizers.sh`: mismo puente con ASanUBSan/CPUi686; no juego completo32.
- `sh tools/handoff-regression72.sh`: archivo/repositorio071 completo + oráculos originales070(herramienta)/069(economía). No se regenera ningún golden con otra versión.
- Si se desea regenerar fixtures: `make bin/handoff72-fixture-game` y `MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy MESA_SHADER_CACHE_DISABLE=true xvfb-run -a ./bin/handoff72-fixture-game`; comparar antes de reemplazar el manifiesto. La reproducciónCPU normal sólo lee los fixtures ya fijados.

NoAppQA de una escena nueva, vuelo/llegada, hardware/FPS/Void, powercut ni regresión histórica global. El corpus048 que fue podado sigue sin ejecutarse: no se declaraPASS ni se regenera. Fuentes072 ≠ Appsrc066 ≠ ejecutables048 ≠ paquetejugable058.
