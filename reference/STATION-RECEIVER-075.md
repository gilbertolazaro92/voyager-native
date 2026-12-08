# Receptor075 — salida real, recursos vigentes y nueva visita ordinaria

**Estado: fuentes preparadas, SIN COMPILAR por instrucción expresa del usuario.** Ninguna garantía C++ de este documento se presenta como probada en075. No se ejecutaron tests nativos, sanitizadores, regresiones ni AppSDLGL. Se requiere esa QA antes de activar o declarar estable el cambio.

## Dependencia integrada

074 termina conSurfaceFlighthistórico congelado ySession070 en destino; aceptar recursos de salida no podía reactivar el vuelo histórico. 072 tenía aceptación conjunta de su propio registro pero su binding compara combustible/locker con el snapshot de superficie de entrada. El vuelo real consume combustible y el locker ahora pertenece aS0, de modo que cargar ese registro072 directamente sería una asociación falsa. No se debilita el binding072.

Se extrae su transacción candidata en `yard::DepartureCommit`: rechaza fuente ausente/asentada, destino ocupado y salida incompleta; clona/validaSession071, obtieneDeparture opaca en candidato, publica sesiónasentada y entrega con movimientos sin asignación. Handoff072 usa esta primitiva conservando su contrato. Su transacción de repositorio sigue guardando el registro candidato completo antes del swap de memoria; el helper por sí solo NO publica nada a disco.

`StationExpedition::accept(unique_ptr<YardTransit>&)` consume el dueño074 real tras comprobar destino ordinario y salida físicamente completa. No aceptaPresencecopiada, cursor del atlas, Nativevueltoaleer, supply::State suelto ni unSessionfabricado. La superficie/excavaciones se mueven como historia inmutable, sin regenerarlas. El receptor está en HOLD de la MISMAESTACIÓN, no en órbita del planeta histórico.

## Autoridad y mutaciones

Enhold: Sessionasentada yDepartureconst como vista autoritativa de recursos. No hay copia mutable pública ni callback de inventarios. Durante nueva visita: sóloSessionnueva activa; se retira la vistaheld. Lecturas de origen se llaman `retainedSurfaceHistory()` para no sugerir stockactual. No se expone gettermutable deSession/SurfaceFlight, reset/restore/takeDeparture ni cambio arbitrario de destino.

`dockAgain()` sólo reentra en la misma estación ya alcanzada, prepara todo antes de retirarhold y crea nuevo origen/linaje de visita. La fábrica es privada deSession y sólo accesible por el dueño. No vuelve a llamar aSurfaceFlight::open ni inicializaCR/mejoras/reactor/prensa/locker desdeNative24–29. Se copian inventarios/épocas/favoritos/estacionesremotas, cuenta/mejoras/filtros/reactor/carga, contadorprensa, salud/escudo/retraso/jet y combustible de la entregaactual. Se conserva historial de salas, relojlive y cooldowns. Elorigin de esta visita cumpleclock=timer=0 exigido porArchive071; no se modifica elcodec para acomodar estado inválido.

La herramienta actual se copia, evitando normalización del constructor guardado: una herramienta mejorada puede tenerheat8/cap10/lock1.75 válidos, sin inflarheat a10. Se conserva modo/cap/calor/bloqueo/retraso; se interrumpeentrada/flash al cambiar de dueño. No hay simulación térmica/supervivencia nueva. `acceptDeparture()` sólo acepta elreleasecompletado de ESA visita y es una sola vez por ciclo.

Toda asignación potencialmente fallable se sitúa antes del commit. Vistas prestadas deTransit/Session/recursos caducan al transferir dueño o reentrar; no conservar referencias entre esas operaciones. Es protocolo cooperativo en un hilo, no seguridad contra código que useconst_cast, carreras de datos, inventarios fabricados o reimportación manual de partidas antiguas.

## Pruebas preparadas, NO ejecutadas

`tests/station75_tests.cpp`: helper con fuenteausente/receptocupado/temprana/duplicada; cinco versiones25–29 con ascenso físico, tránsito, servicios mediante puertas y salida; receptor en estación y mismaasignación delWorld; tresrevisitasporversión con estadoextendido/heatcap/linaje/colecciones/rechazos conservados. Includesy delimitadores revisados léxicamente; ESO NO verifica sintaxis, tipos ni comportamientoC++.

TargetsMakefile preparados, no invocados. Antes de usar: compilar normalmente y parai686 con QAescalonada, ejecutar075+072+074+070/071, ASanUBSan, codec071 en cada nueva visita y fallos deasignación/ownership. Los resultados074 NO validan075.

## Exclusiones

No codec deexpedición completa, guardado de vuelo/tránsito/hold/revisita, repo deStationExpedition, regreso/aterrizaje enplaneta, nuevoNative30, modificación deanchorgeológico o fieldLayout sobre excavaciones. No escenaApp/input/render/audio/fortalezas/contactos/combate/rutas originales. Sin oráculo nuevo de esta coordinación nativa; corpus originales existentes se cotejan sólo por hashes. La próxima dependencia es persistencia conjunta de todos los dueños vigentes; no guardar una sesión suelta como si resolviera eso.
