# Ronda068 — visita mecánica al astillero y enlace RI-01

## Estado y frontera de entrega

Dos módulos nuevos: `yard_visit.hpp` y `yard_reactor.hpp`. Preparación mecánica CPU, **no escenaApp ni nueva entrega jugable**. Las fuentesApp siguen066, fuentes de control068, binarios048/último paquete jugable058 preservados. No código preexistente de src se modifica: save/recetas24–29, inventario, cabina de superficie, atlas y generación quedan byteidénticos a067. No se registra ningúnNative30 ni se escribe un sidecar de visita.

Completa el modelo mecánico de la visita a un **astillero ordinario**, no su entrada desde órbita ni su dibujo enSDL. El atlas no se convierte en un acceso al taller. La compra nueva requiere que el modelo de visita pase por captura, desembarco, puertaD0→M-01, recorrido hasta el fixture y acción de mostrador; ese recorrido ocurre en los tests/modelo, **todavía no en la partidaApp**. No añadir un botón de compra a los planos consultivos.

## Autoridad

Original1.6.11 `yard_visit.js`, `yard_plan.js`, `eva_upgrades.js`, `util.js`, y geometría de `alondra_model.js` con `eva_model.js` reales se cargan sin editar medianteVM. El oráculo no reescribe movimiento, tiempos, interpolación, prioridades ni restauración. Se ejecuta la claseYardVisit original.

Exclusión expresa: fortalezas, guarnición y cofres. Los imports `fort_inside` no usados están denegados; el adaptador `fortNear` sólo deja pasar el retorno temprano `null` cuando `def.fortress` es falso y falla para fortalezas. No es evidencia de combate/interiores hostiles. `paintBand` se deniega; se carga la geometríaAlondra original, no se llama aCanvas ni se dibujan sprites. El manifiesto lista los hashes de todos los módulos originales realmente cargados, recuentos y SHA256 del corpus. Ningúnstub genera planos, stock o resultados de movimiento.

El generador nativo de planos preexistente no cambia. La batería histórica de catálogos1.6.7 permanece con su etiqueta. No se pudo repetir: sus corpus grandes fueron podados en una ronda anterior (se conserva el fallo inicial enqa/regression68-initial-blocked.log). No se regeneran ni se cambian de versión; se excluye ese target de la regresión final y se añaden128planos completos obtenidos de yard_plan1.6.11 al oráculo propio068. Así se cotejan los planos usados por la visita sin fingir un PASS histórico.

## Visit por valor

`Visit(systemSeed, crew, visited, levels)` genera y posee suStation ordinaria; no admite unStation arbitrario ni unflagfortress. Referencia const de definición, sinWorld/Planet, recursosGL, archivos niPRNG global. Cada copia es una visita aislada. Coordenadas lógicas de cubierta, botas en y0, no coordenadas de terreno ni layout de la consola.

- Siete etapas originales: hold/capture/berth/exit/walk/board/release. Duraciones3.4/1.55/1.55/2.8s. El exceso de dt completa sólo una transición y no reutiliza botones ni acarrea tiempo a la siguiente. Enberth, B/desembarcar prevalece sobreA/despegar.
- Fachada de nave: phase, aboard, canNavigate (sólohold y fuel>0), free, doorFoot, x, fuel. El fuel es el de maniobra, no cargaRI-01; la visita no descuenta combustible de salto ni reactor.
- Geometría original: escala0.7, footX−96, hatchX−38, sill24. Pose de tren, compresión, piloto, escotilla/rampa, motor y altitud. Interpolación suave original durante salida/entrada, pasos/cara/fase de marcha.
- Estadísticas de traje por niveles originales0–3 para salud/escudo/tanque/marcha/vuelo. No se implementa compra de mejoras aquí; se leen estadísticas de entrada y crew finito confallback/recortes originales.
- Marcha a100*walkFactor px/s; move recortado−1..1, x entre15 y ancho−15. Prioridad de proximidad original: nave enD0 a≤25; servicio juntofixture-01 a≤30; primera puerta en orden a≤25. Puertas acoordenadaarrive real, seen en orden de inserción y cerrojodoorFlash0.26. No usar el simple cambio de cursor de plano como movimiento de cubierta.
- Acciones originales A/B, destinos y etiquetas; abre panel shop/workbench/mineralMill/shipyard/armory. De esos servicios sólo la compraRI-01 se enlaza en esta ronda; no se anuncian comercio/reciclaje/armas/mejoras funcionales por el hecho de devolver sus nombres.
- Shop respeta saleTime: sin prompt ni apertura durante cooldown. Se decrementan millTime/saleTime/doorFlash como original, incluso al principio de etapas que luego salen temprano.

Límite nativo de tick: dt finito0<dt≤3600 y move finito; inválidos se rechazan antes de tocar nada. El original no tiene esa guarda y puede producirNaN con dt0: **se documenta como defensa nativa, no paridad fuera del dominio válido**. Loscampos públicos deVisit son estado interno para el futuro dueño; no son un parser de mensajes ni autenticación de acceso. El wrapperReactorVisit no expone mutación delVisit.

## Snapshot/restore de visita, no guardado nativo

Snapshot original schema1, semilla de plano, etapa/sala/x/y/cara/timer/clock/seen y saleTime sólo si positivo. No guarda inventario, reactor, créditos, fauna ni terreno. Restore exige exactamente semillanumérica yschema1; si no coinciden deja íntegra la visita. Etapa desconocida→hold, node sólo aceptado durantewalk, resto→D0; x/y/timer/clock/saleTime se recortan o usanfallback como original; seen se une conservando orden e ignorando salas inexistentes. Timer para etapas sin duración usa límite1e9, clock1e10; saleTime sóloA-01 y≤2.1.

Es una restauración **tolerante del modelo original**, no validación suficiente para unNative30 futuro: no demuestra procedencia orbital ni un cruce persistido. Fase de marcha, doorFlash, salud, fuel y millTime no pertenecen a ese snapshot; no inventar una reanudación visual/dinámica bitidéntica a partir de él ni afirmar escritura atómica en disco. Restaurar unregistro no instala ni entrega una pieza.

## ReactorVisit: transacción ligada a visita real del modelo

Dueño por valor deVisit+reactor::State067 y modal/page transitorios. No permite inyectar strings de sala/proximidad ni escribir el modal desde fuera. Sólo `step` puede abrir unpanel tras una interacción al alcance. Mientras haypanel, el deck y susrelojes quedan parados; `close` revoca el servicio.

`buy` recalcula cerca/sala/walk delVisit const y panel actual, crea una copia del estado067 y ejecuta el `buyCore` ya contrastado. Si deniega no cambia recursos. Si acepta sólo publicaEVA y créditos; cargo/locker/progresos/reactor no cambian y el contextoService que trajera la entrada no concede permisos. Compra30iolitas no favoritas+20CR; entrega una pieza, no la instala ni carga. Segunda compra bloqueada por propiedad. `quote` es sólo cesta pura; que haya una oferta válida no concede acceso al mostrador.

El dueño poseído no se sincroniza todavía con inventarioApp ni repositorio; atomicidad en memoria de este modelo, no estado concurrente, red o archivo. Las otras acciones067 (instalar/recargar) no reciben UI nueva en068. SincompraShrike: el modalshipyard abierto aquí empieza enreactor y no se implementa una pestañaShrike.

## QA reproducible y resultados

- `sh tools/check-yard68.sh`: originales/corpus porSHA256, motivos/etapas y CPU64 optimizada.
- `sh tools/check-yard68-sanitizers.sh`: CPUASan+UBSan y CPUi686 completa. No juego32.
- `sh tools/yard-regression68.sh`: reactor067CPU, atlas066CPU. NoAppQA nueva al no cambiar fuentesApp.
- Regenerar sólo desarrollo: `node --no-warnings --experimental-vm-modules tools/export_yard68.cjs`. No dependenciaJS de ejecución.

Oráculo12448filas:128planos completos,512constructores,4096restauraciones,7712trazas; **84186ticks** comparan estado completo de snapshot/EVA/pose/fachada/near/acciones, además de todos los eventos devueltos. Cubre siete etapas y cinco paneles, bordesexactos±25/±30 y epsilon, cooldown0.26, saleTime, botones simultáneos, movimiento/recortes, entradasmalformadas de registros y vuelta completa a nave. Comparador estructural con tolerancia numérica2e−12 relativa; error absoluto máximo observado se imprime en log, sin redondear entradas para encajar.

Añadidosnativos:64recorridos completos con compraRI-01 desde modelo real de captura/puerta/banco/mostrador y regreso; cotizar no compra, sala sin cercanía no permite comprar, cercanía sin modal tampoco, panel congela visita, cerrar revoca, compra doble se deniega, favoritas/bodega no se consumen, pieza sigue sin instalar al salir. Guardsdedt/move, rechazo de semilla ajena sin cambios, copias aisladas y no transición doble por overshoot.

Resultados finales en qa/focused68.log, qa/sanitizers68.log, qa/regression68.log; auditoría deaislamiento en qa/change-audit68.json. ZIP conCRC/miembros idénticos y reconstrucción desde extracción; respaldo de cuatroarchivos verificado independientemente antes de limpieza de propios artefactos.

## Pendiente antes de activación enApp

Dueño galáctico de expedición y llegada real a unaestación, entrada/salida transaccional, escenaSDL de cubierta, mapa/controles y pausa/foco/mando, guardado consciente de visita/expedición/reactor y restauración ante fallos, y enlace de piezas/sistemas a inventario real. No activar reactor con un objetoScene ficticio ni asumir que unplan consultivo equivale a visita. Fortaleza/render/otros servicios/viaje completo no implementados. No FPS/hardware/global/fullgame32 ni nueva entrega ejecutable.
