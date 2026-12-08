# Servicio del traje durante el regreso — 106

## Consumidor y comportamiento nuevos

`ReturnFlight::step` ya no deja congelados el escudo y el estado térmico de la herramienta mientras avanza la física de regreso. El dueño de recursos asentado calcula el servicio sobre **sus valores actuales**, con las capacidades del equipo comprado:

- La demora del escudo disminuye hasta0; la recarga de25unidades/s comienza en el tick siguiente a aquél en que se agota la demora, igual que `Player.service` del original1.6.11. No se aprovecha una fracción residual del tick para regalar recarga.
- La herramienta se interrumpe y enfría/desbloquea mediante `screw::Unit::step(dt,false)`. No dispara desde la cabina, no compra munición, no cambia de modo, no vuelve a ajustar el cargador ni reconstruye el estado por un constructor que normalice su calor.
- No se cura salud, no se repone jet ni se alteran inventarios, créditos, mejoras, filtros, reactor, reservas o almacenes.
- El paso inicial de regreso, los modales y la suspensión del host no acumulan mantenimiento retroactivo. Las entradas inválidas se rechazan antes de preparar/publicar.

El consumidor es el Journey actual a través de su `stepFlight`, controller y host existentes; no hay nueva UI, token público ni método para importar recursos arbitrarios.

## Una publicación para física y recursos

ReturnFlight prepara primero el Frame físico y su copia de Access. La Session prepara, sólo cuando el servicio cambie algo, su candidato vivo, origen de recursos y recibo asentado. A continuación se prepara la pequeña proyección Current del State.

**Todos los pasos que pueden lanzar terminan antes del primer commit.** Después se publican Session/origen/recibo, proyección de recursos y Frame/pose mediante operaciones no lanzables ya verificadas. Si una asignación falla antes, no se publica ni la física ni el servicio. Si el traje está estable y frío se evita preparar otra Session; no se duplica el mundo ni sus contenedores por un tick.

El origen rebasa todos los recursos como en104; no revive escudos/calor/bolsas anteriores al volver a una visita o al cargar. El combustible de nave conserva su autoridad física previa: no se introduce aquí otro recurso importable ni otra política de combustible.

## Archivo y compatibilidad

Se reutilizan Session1, Station1 y Journey1–3. El recibo vivo contiene los valores servidos; los codecs existentes los guardan conjuntamente con la física. Al cargar se reconstruye la proyección actual, nunca se toma el stock Native histórico como gastable.

Se mantienen los límites más amplios de Session1: demora de escudo hasta99 y calor bloqueado dentro de0..cap, aunque no coincidan con el exportador Native estricto. La simulación evoluciona esos valores aceptados, no los rechaza ni normaliza al entrar. Las pruebas no confunden una fixture de codec aceptada con daño ocurrido en una EVA de Journey todavía deshabilitada.

## Oráculo y QA por riesgo

`reference/return-service-106/` contiene un corpus nuevo e inmutable, ejecutado desde métodos literales del original1.6.11: `Player.service` y `ScrewUnit`.24casos/7200ticks con perfil base y comprado, demoras0/.05/4.25/99 y distintas combinaciones calor/bloqueo. FX/huellas se sustituyen por stubs; no es oráculo de movimiento, render, supervivencia o expedición completos. Los originales y corpus anteriores no se modifican.

La batería106 verifica en CPU64/i686/sanitizadores los valores del recibo y proyección, conservación de recursos ajenos al servicio, backing ambiental estable, roundtrip, fallos reales de asignación antes del commit, rechazo sin mutación, IO fallida y reintento/resume. La arquitectura principal añade el consumidor SDL real, foco/modal/guardado y controlesPC; los kernels gráficos y de entrada no cambian. No se recompila el juego completo por rutina.

Las regresiones096 conservadas asumían que el traje quedaba congelado a lo largo del vuelo. Un adaptador de pruebas excluye **sólo escudo/demora/herramienta** de esa antigua comparación entre instantes distintos; el oráculo106 valida explícitamente esos campos nuevos. Las comparaciones de bolsas, salud, jet, economía y entorno no se recortan. Los tests originales permanecen intactos. Los recibos especifican cualquier prefijo de regresión ya aprobado que se reutiliza sin repetirlo.

## Alcance que NO se cierra

No se habilita EVA libre ni se simula el ambiente retenido del regreso. Falta el candidato completo de superficie, sus diferencias ambientales y la publicación/archivo conjuntos con recursos actuales antes de desembarcar. No hay Native30/Journey4 parciales, generación fresca sobre excavaciones ni otra distribución jugable. Esta corrección funcional del viaje existente no sustituye ese hito ni justifica por sí sola subir el porcentaje global del informe.
