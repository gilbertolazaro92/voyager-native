# Controlador, recuperación y entrada normalizada — 079

**Fuentes preparadas SIN COMPILAR.** Se mantiene «No compiles». C++075–079, pruebas IO, concurrencia y sanitizadores no se ejecutaron. Las propiedades siguientes describen intención y código, no garantías comprobadas por ejecución.

## Bloque integrado

`JourneyController` consume Journey/Archive/Repository078. Posee el único `unique_ptr<Journey>` vivo y su token exacto de revisión; el consumidor externo sólo obtiene una vista const. No añade inventario, formato, getter mutable de recursos, setters de stock, importación arbitraria de tokens ni callbacks de publicación.

Agrupa cuatro partes necesarias para el futuro adaptador de escena: creación/reanudación explícitas, control de cambios sin guardar, recuperación ante fallos/conflictos y despacho de entrada/comandos. **App no lo instancia todavía** y no hay controles físicos SDL, render ni audio nuevos.

## Creación y recuperación

- `create(directory, native, fault)` sólo crea un registro inexistente. Valida el dueño y guarda antes de devolver el controlador. No sobrescribe un archivo anterior, ni siquiera corrupto. DirectorySync incierto devuelve un controlador cuyo View señala Uncertain, no un falso error de creación que invite a repetirla.
- `resume(directory)` carga el único registro078. Ausencia, corrupción, vínculo inseguro o error IO lanzan; nunca se convierte ese fallo en partida nueva desdeNative.
- El directorio lo proporciona el llamador y debe existir. No se crean rutas de usuario ni se escanean/mezclan slots o archivos experimentales antiguos.
- `recover(KeepLocal)` sólo recarga si no hay estado sucio ni bloqueo. Si existen, exige `DiscardLocal` explícito.
- La carga prepara dueño y token antes de sustituirlos. Si falla incluso después de autorizar descarte, el dueño anterior válido se conserva y queda bloqueado. Un éxito revoca entradas pendientes y autoridad modal por los codecs existentes; no vuelve a instalar stock histórico.

La vista expone phase/dirty/blocked/focused/paused/armed/durability/generation/lastCommand, sin copiar inventarios ni permitir mutarlos.

## Dirty, bloqueo y durabilidad

Cada tick o servicio marca dirty ANTES de una posible mutación/asignación del modelo. Es conservador: una operación denegada puede dejar dirty aunque los bytes duraderos no hayan cambiado. No significa que toda llamada haya comprado algo.

Los cambios locales de vuelo/tránsito/servicios no escriben por frame. `checkpoint` guarda el dueño actual con el token que posee el controlador. Sólo tras published cambia token, limpia dirty/bloqueo y registra durabilidad. No reejecuta la compra ni clona el estado vivo para guardarlo; por eso conserva un modal legítimo del proceso mientras sus recursos se guardan. Una futura carga sí revoca ese modal, conforme071.

Un fallo en la ruta de almacenamiento conserva estado local y token anterior, activa blocked y vuelve a lanzar. Mientras blocked, ni frames ni comandos pueden seguir modificando el juego. Opciones: reintentar checkpoint con el MISMO token/estado, o recuperación con descarte explícito. Si otro escritor ganó, el retry sigue fallando; nunca se refresca el token y se impone encima un inventario local viejo.

Durability:

| Valor | Significado |
|---|---|
| Confirmed | el último guardado propio devolvió published=true,durable=true |
| Uncertain | hubo publicación, pero fsync del directorio no se confirmó |
| Unknown | se cargaron bytes; una lectura NO confirma durabilidad ante corte eléctrico |

DirectorySync incierto actualiza dueño/token en memoria, limpia dirty y conserva Uncertain. Un checkpoint posterior puede confirmar el registro actual sin repetir una operación económica o la llegada. El código no promete recuperación de acciones posteriores al último guardado ni atomicidad con archivosApp externos.

## Fronteras de fase

Comandos: BeginTransit, CancelTransit, AcceptArrival, AcceptDeparture y DockAgain. Requieren fase adecuada y dirty=false. Si quedan ticks/servicios pendientes, devuelven NeedsCheckpoint sin ocultar un autosave ni perderlos; el llamador guarda y emite un comando nuevo. BeginTransit verifica antes la observación orbital ligada y el destino real, de modo que una navegación no disponible se rechace sin activar un bloqueo de almacenamiento.

Las fronteras usan las transacciones078 existentes, con clon, validación, escritura del mismo archivo y swap sólo tras publicación. El controlador conserva el nuevo token internamente. Los errores de validación/codec dentro de esa ruta también bloquean conservadoramente; no se clasifican como recuperables automáticamente.

Una Arrival pendiente no expone servicios. El frame que alcanza Arrival requiere checkpoint y corta la entrada retenida. Después de guardar y aceptar la llegada, puede iniciarse la visita1 por sus controles físicos. Un hold asentado no recibe ticks de sesión activa. No se añade reset de vuelo a la interfaz del controlador ni ruta de estación hacia el inventario anterior del planeta.

## Entrada normalizada y comandos

`JourneyInput` no utiliza SDL ni asigna teclas o botones físicos. Su consumidor entrega un Frame con generación actual, dt en(0,1], ejes finitos[-1,1] y acciones a/b. El futuro adaptador usará teclado/ratón/mando y los controlesPC existentes. No hay implementación de dispositivos o interfaz visible en esta ronda.

- Cada creación de puerta y cada fence obtiene una generación única en el PROCESO con contador atómico sin wrap. Una cola vieja de otro controlador reemplazado dentro del proceso no coincide con el nuevo. No es un token criptográfico ni identidad persistente entre ejecuciones.
- Creación, recarga, guardado efectivo, intentos de frontera, cambios de foco/pausa y llegada requieren liberar botones y ambos ejes hasta zona neutra .18. El primer frame neutro arma sin simular. Las muestras de generaciones anteriores se rechazan.
- Pausa o pérdida de foco detienen la simulación. Recuperar foco no cuenta el tiempo transcurrido fuera. No se acumula dt para ejecutar ticks tardíos.
- Sólo se envían flancos a/b; mantener el botón de captura no vuelve a disparar liberación al llegar a berth. En vuelo b es contexto y tiene prioridad sobre a (acción primaria). En estación a/b se despachan a las acciones existentes. Los ejes se filtran con zona muerta .18.
- Comandos tipados incluyen generation y serial positivo creciente. Un serial repetido/antiguo o generación obsoleta no se aplica. El serial se consume ANTES de la mutación, aunque el modelo pueda negarla. Tras NeedsCheckpoint el llamador debe guardar y construir un comando nuevo, no reinyectar la misma petición.
- Deduplicación sólo local a generación/proceso: NO es ledger duradero ni defensa contra replay externo entre procesos. No hay endpoint de red ni promesa de entrega exactly-once distribuida.

Servicios tipados: cerrar panel, abrir/cerrar intercambio, cambiar página de entorno, kit, reciclaje, mejora, liner, prensa y compra de núcleo. Sus permisos y precios siguen siendo los del modelo actual; el controlador no permite inventar un modal/contexto. IDs/batch acotados, mezcla de prensa como int0..8 sin JSON arbitrario. Los resultados incluyen mensaje/cantidad/MillResult. Un fallo de servicio no se transforma en crédito por pasar por el controlador.

El controlador es de UN hilo de juego, no thread-safe. La unicidad atómica de generaciones no sincroniza sus recursos. Las vistas prestadas caducan al cargar o publicar una frontera. Si una acción de frame ya se aplicó y una asignación posterior falla, dirty queda señalado: no se promete rollback de todo un frame compuesto; el modelo conserva sus transacciones locales. Las fronteras duraderas sí usan staging078.

## Qué no cambia

Journey078 y sus formatos/repositorios, física, codecs071/076, Session, IO, Native1–29 y App permanecen intactos. Tampoco se implementan nuevas rutas, regreso desde estación a planeta, supervivencia en vuelo o Native30. No se genera ejecutable.

## QA preparada y puerta de uso

`tests/journey79_tests.cpp` prepara controles normalizados, seriales/generaciones, reemplazo de controlador, pausa/foco/liberación, creación/reanudación, conflictos/corrupción, seis versiones24–29, guardado fallido con estado local pendiente, retry, fronteras de tránsito/llegada/hold/revisitas, recursos adquiridos por servicios, deduplicación de compra/venta y recuperación explícita de otro escritor. Pruebas de creación/fallos previos a publicación/DirectorySync también escritas. **Nada compilado ni ejecutado.**

QA real de079: estática/Python, hashes/allowlists/includes/balance léxico/ASTPython y comprobación de preservación de fuentes previas; herramienta común de cierre y extracción del paquete sin build. No evidencia de tipos C++, IO, input físico, rendimiento o hardware.

Puerta obligatoria antes de activar App: autorización de compilar, QA acumulada075–079 y dependencias070–074 afectadas/oráculos físicos, corrupción/límites/continuidad, fallos/asignaciones/reinicio/crash/concurrencia, ASan/UBSan/i686. Después, adaptador/escena/input real/render/audio y QA propia. Este bloque se detiene deliberadamente en el controlador para no acumular una escena activa sobre cinco rondas C++ aún no verificadas.
