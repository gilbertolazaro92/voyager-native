# 118 — Navegación local natural con superficies visitadas completas

**Guía1.6.14, fuentes0.118.0.** Primer bloque acotado de navegación entre cuerpos, no campaña completa. El nuevo consumidor es el host de expediciones; no un atlas que se hace pasar por presencia ni otra fábrica de partidas independientes.

## Frontera de autoridad

Sólo desde una **órbita física ligada**, con dueño inicial completo activo, cabina sellada, piloto sentado, combustible positivo y sin recuperación en curso. Deben ser naturales y pacíficos tanto el origen como el destino: riesgo0, sin fortaleza; mismo sistema y distinto cuerpo. Las listas del panel son proyecciones informativas; `Journey::bodyTravelReason` vuelve a consultar el dueño real al ejecutar y al reconstruir el guardado.

No se habilita cambiar de cuerpo desde ReturnFlight/equipo comprado, vuelos iniciales de sólo frame sin activar suelo, astilleros, saltos interestelares o destinos hostiles. El circuito previo de astillero/compra/regreso sigue funcionando; sus superficies estacionadas se conservan, pero no se promete todavía salir de ese regreso pagado hacia otro planeta. No se inventan victorias, fases de bloqueo orbital, presencia Sol/G00 ni consumo RI-01.

## Recorrido del jugador

1. Crear/importar la expedición completa, embarcar y ascender normalmente hasta órbita. Guardar los cambios antes de cambiar de fase.
2. En el panel del host, elegir **Viaje natural: ID / nombre / nuevo o VISITADO**. Sólo se ofrecen destinos pacíficos. Hay paginación de acciones; no se añade otro navegador de ficheros.
3. Confirmación aparte, con **CANCELAR predeterminado**. Elegir/previsualizar no genera un planeta ni escribe progreso. B/Esc/contexto, Tab o pausa cancelan; F5/herramienta/libro no se filtran a otra acción. Foco/dispositivo/resize y entradas mantenidas respetan generaciones/revisión/barrera de liberación.
4. Confirmar prepara el candidato completo antes del primer commit. El tránsito dura **1,7s**, como la duración local del original. La tripulación y ambos entornos no simulan durante ese intervalo; no se regenera salud, escudo, jet o combustible. El panel conserva su semántica de suspender mundo mientras tiene el foco; Tab lo devuelve a la simulación.
5. Puede cancelarse antes de finalizar, sin marcar una visita falsa ni cambiar el origen. Al finalizar, guardar y aceptar llegada explícitamente desde el panel. La partida durable ya contiene la órbita y el entorno destino completos cuando cambia el dueño vivo.
6. Descender con la física existente, abrir cabina y desembarcar. Una vuelta posterior restaura el terreno/hábitat persistente visitado, no vuelve a sembrarlo. Puede guardarse y reanudarse en tránsito, llegada, vuelo o en el circuito previo de astillero/regreso.

Los recursos de la tripulación son únicos: mochila/bodega con favoritas y épocas, salud, escudo y demora de recarga, jet, combustible, libro y estado actual de la herramienta proceden del dueño de salida. Elegir otra superficie no concede stock de su receta inicial. No hay coste nuevo de combustible ni reabastecimiento durante el salto local pacífico; el ascenso/descenso y los servicios conservan sus costes físicos existentes.

La llegada coloca una nueva **órbita autorizada del cuerpo destino**, con cabina sellada y movimiento reiniciado, desde el tránsito completado. No es un setter público para convertir coordenadas de catálogo en presencia. La superficie mantiene el ancla geológica/cilíndrica de su Native, y el descenso y la EVA se realizan después por los controles físicos existentes. No se aterriza cambiando el ancla de un terreno previamente excavado.

## Propiedad y persistencia

`Journey` conserva un mapa privado acotado a24entradas de entornos estacionados; sólo una superficie/vuelo o el dueño previo de estación/regreso tiene recursos portátiles gastables. Un `BodyLeg` privado mantiene destino/tiempo y candidato completo. El siguiente mapa se prepara con el origen suspendido y quitando el destino reactivado, sin tocar el mapa publicado. Cancelar destruye sólo ese candidato privado. Aceptar intercambia vuelo/mapa mediante swaps antes de destruir el anterior.

Cada entorno estacionado contiene **todo el contrato ambiental persistente Native24–30**: terreno natural e historial de excavaciones, identidad/receta, ecología, flora, líquidos, calor/escarcha/lava, patrullas, geología/presencia/ausencia, pradera/sondas, reloj, recuperación y cargas selladas locales. No se crea un Native parcial ni se aplica `fieldLayout` nuevo sobre edits. Las cargas perdidas pertenecen al cuerpo donde quedaron; no son otra mochila transportable.

Antes de estacionar se vacían mochila/bodega y libro del entorno, se ponen salud/escudo/jet base sentinela y herramienta neutra. Los recursos reales pasan al único dueño destino; un entorno con recursos portátiles inyectados se rechaza aun con CRC externo válido. En una revisita se usan las existencias actuales, nunca los ceros sentinela ni el stock histórico retenido de una estación. Se conserva también la ausencia geológica de una receta1 recomendada al volver, en lugar de convertirla silenciosamente en receta2 explícita.

### Journey6, no Native31

El formato6 es un sobre **completo y conjunto**: `base` contiene el payload previo1–5 del único dueño actual, `worlds` contiene los Native completos inertes con orden/IDs únicos, y `leg` es nulo o destino/elapsed. La llegada privada se deriva de ese origen actual y del entorno estacionado o receta fresca válida; no se serializa otro inventario para el candidato. La fase declarada debe coincidir con los dueños y el tiempo reconstruidos.

Journey1–5 sin navegación conservan su formato/bytes previos. El primer inicio de navegación natural crea Journey6 incluso antes de la primera llegada. Cancelar ese primer viaje sin visitas vuelve al payload5 exacto. Si ya hay visitas, el sobre6 permanece también alrededor de los estados previos de estación/regreso, sin alterar sus codecs internos. El límite total sigue siendo12MiB y cada Native <=4MiB; se rechazan exceso de mundos, identidades de otro sistema, duplicados, mundo actual duplicado, sobre6 recursivo y recursos portátiles en aparcados.

No se añade un segundo archivo de campaña. `JourneyTransaction` y el repositorio existentes preparan/validan/serializan todo antes del rename y sólo entonces intercambian el dueño vivo. Un fallo de escritura o token obsoleto no cambia el mundo/stock/mapa vigente. Si el fsync final es incierto, el nuevo registro completo sigue publicado con su advertencia; no se revierte sólo una mitad ni se repite el viaje usando el token anterior. El gestor detecta/importa/exporta Journey6 como copia exacta.

## Comparación y QA

- `tools/oracle-local118.cjs` ejecuta el método original1.6.14 `empezarViaje` sin editarlo, bajo seis contextos acotados sin combate/multijugador. Contrasta gates de partida/órbita/cuerpo, duración1.7, conservación de progreso incluyendo fases y ausencia de recarga de salida. No declara paridad del combate orbital/tickets ni de todo el render de tránsito.
- CPU118: fuente generada, ascenso físico, viaje lunar, cancelación exacta, suspensión/carga intermedia, mochila/bodega/favoritas/salud/escudo/jet/fuel únicos, identidad/geología destino, ida/vuelta con terreno editado y ausencia histórica, descenso/EVA/reascenso real, corrupción estructurada con CRC recalculado, OOM muestreado, IO/token/fsync, copia del gestor, estación y regreso pagado con mapa conservado.
- La edición profunda y el stock inicial de las fixtures se etiquetan como tales; **no se presentan como mineral ganado por el jugador**. La prueba sí realiza las trayectorias y la EVA con el dueño real, sin fijar poses de vuelo.
- Regresión inmediata117/116 incluida en CPU; regresión111 separada de escena/recursos del regreso usando helpers110. SDL118 real comprueba elegir/cancelar/confirmar con teclado/ratón/mando virtual B, foco/held, modal/F5, resize, tiempo, llegada y reanudación. SDL117 y111 cubren entrada al gestor y suelo regresado.
- Matrices por riesgo en `qa/evidence118/`, resultado agregado `qa/validation-records118.json` y acta118. Las pruebas escritas no equivalen por sí mismas a PASS. CPU LSan habilitado; SDL ASan/UBSan sin LSan sólo por teardown externo Mesa/DBus.

Persisten los reinicios transitorios del contrato Native: no se promete snapshot exacto de proyectiles/clima/input tras carga o revisita. No paridad completa de `fieldLayout`, interiores/fortalezas, combate orbital, saltos de reactor, múltiples estrellas, campaña o coste/fps físico en Atom. Sin JS de ejecución ni táctil; sólo PC teclado/ratón/mando. Últimos ejecutables distribuidos siguen115x86_64/108i686, no un nuevo jugable118.
