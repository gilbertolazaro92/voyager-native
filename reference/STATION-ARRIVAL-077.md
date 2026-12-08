# Primera llegada persistida — 077

**Código preparado SIN COMPILAR ni ejecutar.** Continúa «No compiles». Las rondas075/076/077 y sus transacciones C++ no están validadas nativamente.

## Dependencia que se cierra en fuentes

En075 el dueño de estación sólo se obtenía después de completar físicamente una visita y consumir su salida.076 podía archivar visitas repetidas, pero no había consumidor que convirtiera una primera llegada074 en una visita activa archivada antes de interactuar.

077 añade `StationTransaction::arriveInto(live, transit, repository, fault)` al repositorio076. Su consumidor previsto es la frontera de llegada del controlador de viaje: esperar `transit->arrived()`, publicar allí el dueño activo y, sólo entonces, permitir la primera entrada de estación mediante su fachada. No se añade otro formato, inventario ni dueño paralelo a largo plazo. El método antiguo075 `StationExpedition::accept` se conserva para compatibilidad de fuentes/pruebas; NO es la vía recomendada para un futuro arribo persistidoApp.

## Precondiciones

- El destino en memoria debe estar vacío; debe existir un dueño real074 con origen retenido y sesión llegada no asentada, sin candidato de tránsito pendiente.
- La transición local debe haber completado su duración; seed/cuerpo de origen se contrastan con la observación orbital real, y los vínculos de estación/sesión/recursos se validan con el contrato076 existente.
- Ausente, en viaje, cancelado, destino ocupado o sesión asentada: resultado `published=false`, sin consumo ni guardado. Una incoherencia interna, excepción de codec/IO o conflicto de creación puede lanzar, también antes de cambiar dueños.
- El archivo de estación debe NO existir. La operación es **create-only**, sin parámetro de token para sobreescribir una partida de estación anterior. Un archivo previo válido, corrupto o ajeno no se reemplaza por otro arribo. No se elimina automáticamente para reintentar.

## Preparación y frontera de publicación

1. `StationArchive::stageArrival` es PRIVADO y sólo accesible por la transacción. Prepara un candidato075 con contador1, sin heldReceipt y sesión activa; no fuerza captura, atraque, salida ni revisita.
2. Reconstruye superficie histórica desde sus bytes nativos y copia suFrameorbital mediante el mismo validador076. La asignaciónWorld del candidato es nueva: datos/excavaciones deben ser iguales, no se promete misma dirección de memoria.
3. Copia la sesión ACTUAL porArchive071: recursos, combustible, herramienta, progreso de la visita y su origen. No inicializaSession desde stock nativo histórico ni desde la basevacía de la primera migración074. Modales/entrada/eventos efímeros se revocan según contratos existentes; no se replaya un servicio.
4. Guarda UN registro076 en el repositorio existente con token esperado vacío. El lock/create-conflict/temporal/fsync/rename siguen siendo los072 existentes; no se cambia su implementación.
5. Sólo si `published=true`, instala el candidato mediante swap y destruye el tránsito original. No hay asignaciones de inventario, callbacks, serialización o asignaciones de memoria después del guardado. DirectorySync fallido sigue siendo publicación con durabilidad incierta: consume el tránsito y conserva el aviso, NO reintenta con el mismo origen como si no hubiera ocurrido.

Un error antes de publicar debe conservar el tránsito original, sus recursos y la autoridad modal original, y dejar el destino vacío. La creación fallida no deja temporal propio. Éstas son garantías de diseño/pruebas preparadas, **pendientes de comprobación por ejecución C++**.

## Recuperación y límites

Después de una publicación, un reinicio debe cargar el registro de estación ya existente y NO reconstruir/reingerir el tránsito anterior. Los tests preparados comprueban carga inmediata y conflicto frente a un segundo arribo. No hay un cargador globalApp implementado que elija esto por el usuario.

Si falla antes de la primera publicación, esta ronda NO proporciona aún un registro de tránsito previo desde el que recuperar tras apagar el proceso. Si se interrumpe después de rename, el archivo publicado es la única autoridad de estación; una futura integración de guardado de tránsito deberá resolver su retirada/identidad en UN protocolo conjunto. Dos archivos independientes no se convierten en una transacción global por usar este método.

No hay protección contra rollback manual/copia de archivos o reconstrucción voluntaria deotro dueño. Dos escritores cooperativos sólo compiten por la misma creación en el mismo directorio, no por un ledger distribuido. El origen074 mutable no se expone desde el nuevo dueño.

**Sigue faltando:** persistencia de superficie/vuelo mutables y tránsito en curso, selección de recuperación del controlador global, retorno al planeta y escenaApp. No se creaNative30 ni se cambia el ancla geológica o fieldLayout.077 cierra la ingesta inicial dentro del registro de estación, no el guardado de toda expedición.

## QA preparada y disponible

`tests/station77_tests.cpp`, targetMakefile no invocado: cincoNative25–29, rechazo de ausente/en viaje/suspendido/cancelado/asentado/destinoocupado; cincofallosprecommit; conflicto de archivo válido o ajeno; llegadaantesdecaptura/visita1; carga inmediata; rechazo de falsa salida; servicios reales delmodelo; aceptación física/revisita; conservación dehistoria/recursos; DirectorySync; carrera de2escritores y adopción tardía deuna sesión074 ya modificada (sin reimportar stocks). **NO compiladas ni ejecutadas**; no contar sus cadenasCPU_PASS como resultados.

La QAejecutada sólo puede ser estática/Python: hashes/allowlists, fragments históricos, includes, balance léxico, ASTPython, cobertura de miembros del esquema076 y empaquetado con extracción byteidéntica. Ninguno demuestra tipos, lógica C++, IO, concurrencia o durabilidad real. Puerta pendiente: autorización de compilar, regresiones075/076/077 y dependencias070–074 afectadas, ASan/UBSan/i686, corrupción/IO/fallos/concurrencia y recuperación por reinicio/crash. No activarApp antes de resolver y validar el conjunto de estados de viaje.
