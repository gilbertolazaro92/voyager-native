# Dueño y registro unificados de la cadena soportada — 078

**PREPARADO SIN COMPILAR.** Continúa la indicación «No compiles». Nada de 075–078 queda validado por ejecución C++ en esta ronda. Este documento describe diseño y fuentes, no garantías de comportamiento demostradas.

## Unidad y consumidor

`Journey` integra los dueños existentes073/074/075. Mantiene exactamente uno de SurfaceFlight, YardTransit o StationExpedition; el tránsito puede estar viajando o ya llegado antes de su aceptación. Ofrece mandos de vuelo, transición local y fachada de estación, pero sólo vistas const de los hijos. No hay setters de frames, getters mutables de sesión ni callbacks públicos de publicación.

El consumidor de `JourneyArchive` y `JourneyRepository` es ese mismo dueño, no un inventario independiente. `JourneyTransaction` prepara cambios del dueño entero y reemplaza UN registro para comenzar/cancelar/avanzar tránsito, aceptar llegada, aceptar salida y reatracar. Se enlaza la cadena existente, sin activar App.

La ruta soportada es:

`Native24–29 → acceso/vuelo073 → [sólo25–29 ligados] tránsito local074 → llegada pendiente → visita activa075 → hold/revisitas`.

Se puede persistir cualquiera de esas fases, incluida la superficie inicial, fases intermedias de vuelo y tránsito incompleto. **No significa expedición completa del juego:** no implementa retorno de estación a vuelo/planeta, otros destinos, supervivencia en vuelo ni escenas faltantes. No modifica Native1–29 ni crea un Native30 parcial.

## Formato separado

`journey.vyjourney`, lock `.journey.lock`, temporales `.journey-…`; envelope `VY-JOURNEY-1`, longitud decimal canónica y CRC32, JSON canónico cerrado. Límite exterior12MiB, profundidad8 y256nodos. CRC detecta corrupción, no autentica ni evita rollback manual.

Objeto raíz de cuatro claves: format/version/phase/state. Ramas:

| phase | state |
|---|---|
| flight | nativeSurface, frame |
| transit | nativeSurface, frame, destination, elapsed |
| arrival | igual a transit, con elapsed >=1.7 |
| station | registro076 completo como string |

En viaje elapsed es [0,1.7); llegada [1.7,2.7). Esta última cota corresponde al último paso máximo1s del tránsito074. Una llegada pendiente sólo se vuelve estación mediante aceptación explícita; puede cargarse o reintentarse sin inventar otra visita. Native24 admite vuelo, pero conserva la falta de contexto orbital ligado y no obtiene un sistema ficticio.

El archivo estación076 anterior NO se carga automáticamente como archivo078 ni se borra. No se hace migración silenciosa o elección entre dos ficheros experimentales: el nuevo consumidor usa únicamente journey.vyjourney durante toda su vida. No operar a la vez los repositorios independientes sobre la misma partida y prometer atomicidad global.

## Superficie, vuelo y reset

Native histórico queda byteidéntico, con recetas/excavaciones validadas por parse/planetForRecord/apply originales. Frame actual se guarda aparte usando las mismas tablas explícitas076 (26 doublesFlight/Access y21Passenger/Player/Actor, más fase/banderas/facing/iceApex). No se recalcula geología/fieldLayout sobre el terreno restaurado ni se sustituye el ancla nativa por la posición de aterrizaje.

El loader de vuelo es PRIVADO dentro de JourneyArchive, distinto del validador de origen orbital congelado076. La validación de historia de estación no se relaja para aceptar vuelo arbitrario. Se comprueban forma/tipos/campos finitos, fases conocidas, coordenadas/controles/combustibles/animaciones acotados, dimensiones, velocidades, altitud/spaceBlend y coherencia básica de pasajero a bordo. Se conserva histéresis inOrbit dentro de la banda890–1150; fuera se exige coherencia con los límites originales.

Bounds de seguridad adicionales: |y/targetY/fallStartY|<=1e9; |velocidades|<=10000; fase de zancadaPlayer<=1e8 para no alimentar conversiones aint fuera de rango. Otros escalares finitos limitados a1e12 y controles según sus rangos. Son límites del formato experimental: no se promete aceptar todos los valores extremos que el dueño073 de memoria permitía. Se rechaza un registro fuera de los límites antes de sustituir el dueño. Validación de seguridad/coherencia NO es prueba criptográfica de una trayectoria histórica.

SurfaceFlight nunca cambia origin_ después de abrir Native. Por eso su origen de reset se reconstruye de ese mismo Native, no se guarda otro inventario/frame de origen arbitrario. Épocas/checkpoints adquieren linaje nuevo tras cargar y Journey no publica su API de restore. Eventos de feedbackPlayer son efímeros y se limpian, no se replayan. No se promete misma dirección de memoriaWorld al cargar; datos y excavaciones sí deben preservarse.

`resetFlight` sólo existe en faseflight. Una vez aceptada la estación no hay ruta de reset/cancelación/restore a la superficie histórica para recuperar stocks anteriores a los servicios.

## Recursos de tránsito sin duplicación

Journey no permite mutar la sesión interna074 antes de aceptar la llegada. Esa sesión no avanza ni recibe servicios durante el tránsito. Se reconstruye con `YardTransit::depart` desde el MISMO frame actual y Native retenido, destino real y catálogo del sistema; elapsed se restaura después. Recursos actuales incluyen el combustible de vuelo/suit actual y los metadatos propios de la superficie anterior al primer servicio.

No se guarda una segunda copia JSON de ese inventario derivable. Al codificar se reconstruye un tránsito candidato y se cotejan la identidad y la sesión071 completa; cualquier futura divergencia se rechaza en vez de perder modificaciones silenciosamente. Si se añade supervivencia/recompensas/mutación durante tránsito, este contrato requiere nueva representación/versionado, no reimportar la base histórica.

Después de aceptar la llegada, los recursos vigentes son exclusivamente los del registro076 anidado. Ya no se deriva ni se instala stock desdeNative. Se mantienen sus origen de visita, contador, recursos extendidos y receipt dehold derivado de la única sesión asentada. Modales/autoridad de entrada se revocan al clonar/cargar según071.

## Publicación y recuperación de una sola autoridad

JourneyRepository reutiliza AtomicRecordRepository sin cambiar su IO. Para iniciar una partida experimental, abrir Journey desdeNative y `repo.save` con tokenvacío. Para cargar, `repo.load/loadInto`; se obtiene exactamente una rama sin consultar otro archivo de viaje/estación. `JourneyArchive::replace` valida candidato antes delswap.

Las seis transacciones públicas de JourneyTransaction no aceptan callbacks de usuario. Clonan el registro completo, aplican una operación fija al candidato, guardan con el token anterior exacto y sólo si published hacen swap del dueño. Antes derename un error debe mantener memoria y registro previos. DirectorySync fallido sigue siendo publicado, con aviso de durabilidad incierta y memoria actualizada; no reintentar con tokenviejo.

Al aceptar llegada se reemplaza, en EL MISMO archivo, arrival por station. Al reiniciar se carga esa rama publicada; no hay viejo fichero de tránsito que el controlador deba borrar o volver a consumir. Dos escritores cooperativos con el mismo token compiten bajo el lock existente y sólo uno puede reemplazarlo. Esto no es protección contra copias/rollback manual ni atomicidad con los slotsApp u otros archivos.

Los ticks de vuelo y servicios de estación siguen siendo cambios en memoria hasta `repo.save`; no hay autosave por frame ni crash-durability para acciones posteriores al último guardado confirmado. Las transacciones de tránsito sí ofrecen publicación por paso cuando el llamador la solicita. Suspensión o transición no disponible no publica. Guardar cada paso puede ser costoso: no hay medición de rendimiento/latencia de este código ni garantía Atom/GMA950.

## QA y puerta de uso

TestsC++078 preparados: Native24–29, roundtrips en fases físicas de acceso/ascenso/descenso/desembarco/reset; continuación exacta después de carga; rechazo de tránsitoNative24; publicación/cancelación/avance/llegada/servicios/revisitas en un registro; fallos previos a publicación en cuatro fronteras, tokenstale, DirectorySync, dos escritores y corrupción conCRCválido/longitudes/límites. Ninguno compilado ni ejecutado.

QA real de la ronda: Python puro, hashes/allowlists/includes/balance léxico/ASTPython, fragmentos históricos preservados y miembros del esquema; testsPython del cierre; pack/extracciónstatic-only. No prueba de tipos C++, IO, memoria, concurrencia, durabilidad o continuidad física ejecutada.

Antes de usar: autorización decompilar;075–078 y regresiones070–074 afectadas; oráculos físicos existentes sin regenerarlos; ASan/UBSan/i686; corrupción/límites/roundtrips; IO/fallos/concurrencia y crash/reinicio; rendimiento de codecs/staging en hardware objetivo. Después integraciónApp/controlador/input/escenas con su propiaQA. Hasta entonces, todas estas rutas son fuentes experimentales preparadas.
