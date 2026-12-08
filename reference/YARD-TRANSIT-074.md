# Frontera074: vuelo físico a sesión ordinaria de astillero

`expedition::YardTransit` consume el `unique_ptr<SurfaceFlight>` real073, no un Presence copiado ni una selección del atlas. Se exige órbita física con origen nativo vinculado y estación ordinaria del MISMO sistema. Native24 sin origen, cuerpo actual, planetas, fortaleza y destinos ajenos se rechazan antes de mover el dueño. La superficie excavada y sus metadatos se conservan en la misma asignación, inmutables.

La sesión070 candidata se valida/crea antes del movimiento de origen. El tránsito dura1.7s de tiempo activo, sin ticks de nave, regeneración o repostaje. Sólo al llegar se expone la sesión real (hold→captura→salida de cabina→cubierta). Llegar no es permiso de compra; mostradores/puertas y recursos siguen bajo las validaciones070. El tick admite(0,1], finito; suspensión no suma tiempo. Antes de llegar se permite cancelar y devolver EXACTAMENTE el dueño original; nunca después de publicar recursos. Los checkpoints externos quedan sin receptor mutable de origen tras llegada, evitando rebobinar combustible después de recibir servicios. El origen queda sólo histórico, no continuación reactivable.

## Recursos y migración inicial

Esta frontera sólo recibe dueños073 abiertos desdeNative24–29, sin simulación de supervivencia o servicios previa. Inventario/cargo, favoritos, salud, escudo/retraso y herramienta proceden de los metadatos inmutables de ESTE dueño; no se recarga otro fichero. Combustible de nave y jet se toman delFrame actual, no del snapshot de despegue. No reutilizar esta conversión en una futura expedición con recursos extendidos ya vivos.

Native24–29 no representan créditos, mejoras, reactor, contador de prensa ni locker de estación. Es primera migración al modelo: ceroCR/mejoras/prensa, reactor no instalado/carga0, locker vacío8slots; ubicación del locker vinculada al seed del sistema y estación. No se otorgan existencias ni se consulta Sol por defecto. No admite una sesión con progreso extendido previo y no garantiza ida/vuelta de expedición completa. La herramienta se transforma de combat::Unit a ScrewUnit(capacidad base del traje sin mejoras); semántica de consumos enSession070.

## Oráculo y QA

`tools/export_transit74.cjs` extrae y ejecuta VERBATIM `updateViaje` original1.6.11. Cuatro ritmos .01/.025/.1/1;303ticks incluyendo pausa comparan umbral/tiempo/publicación con el nuevo dueño. Stubs al finalizar: registro de carta/toast/cargarCuerpo. Sólo rama local SIN ticket/contacto: NO se declara paridad de flight_route, bloqueo, combateAC01, contactos, crew seal o guardado de ruta. Validaciones de origen/ownership son contrato nativo nuevo, no comparación con un supuesto formato original.

`sh tools/check-transit74.sh`: compila EXCLUSIVAMENTE i686 y coteja hashes de originales/corpus. Cinco recorridosNative25–29 con despegue físico, cancelación, llegada y salida completaSession;24sinorigen rechazado. No mutación, pérdida/duplicación, inventarios y combustible actual. Sanitizadores también32: `sh tools/check-transit74-sanitizers.sh`. Regresión inmediata073/072i686. Scripts históricos conservados pueden construir64; NO ejecutarlos en esta excepción.

## Frontera pendiente

Session.takeDeparture() sigue siendo entrega en memoria. Este dueño todavía NO consume el receptor072, no produce expedición reanudable, ni contiene codec conjunto vuelo/tránsito/recursos/superficies. NoNative30, no cambio al anchor geológico ni regeneraciónfieldLayout, ninguna nueva escena/input/audioApp. Se necesita persistencia conjunta y receptor antes de reactivar vuelo tras servicios. El paquete ejecutable074i686 recompila App066, no expone este modelo en la interfaz.
