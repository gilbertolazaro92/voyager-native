# Custodios y contraseña — fuentes056

Autoridad: `original-1.6.7/src/game/guardian_gate.js` (`gateCodes`, `softMotion`, `gateEnter`, `gateStep`) y `watch_room.js` (`guardOf`, runtime/shape/break). Implementación `src/guardian_gate.hpp`, namespace `vy::gate`.

## Frontera y propiedad

Núcleo C++17 de selección del custodio y ciclo de diálogo PC, conectado a los tipos/operaciones de vigilancia054. Recibe snapshots de entrada, no muestrea SDL. Eventos de audio y señal de requireRelease como datos: no reproduce/limpia sonido real ni llama al sampler del juego. **No panel rasterizado, retrato, render, hit-testing, App, escenas/interiores visitables, viajes, navegación, IO de ranuras o multijugador nuevos.** Sin táctil y sin interfaces pendientes de táctil. No se porta gatePanel ni se declara equivalencia visual.

`Inside` representa sólo los campos necesarios del interior abierto: site/orbital/room/moor/x y Runtime de vigilancia por instancia. No sustituye el estado de escenas existente de App. `Wreck` es un contenedor prestado de custodios orbitales ya construidos; no genera/restaura pecios ni sus salas. `Context` toma referencias al dueño actual, residentes053, herramienta054 y State modal056. `guardOf` devuelve un puntero prestado: no conservarlo tras mutar/reemplazar contenedores. Se vuelve a resolver en cada operación.

El dueño debe cerrar el modal al sustituir expedición, sala o herramienta; no hay token persistente de escena ni bloqueo de identidad añadido al original. No mezclar un modal de un dueño con un custodio de otro. Tool/Guard/Runtime/Modal son estructuras confiables producidas por sus dueños, no entradas deserializadas arbitrarias. Strings de sitios y salas son UTF8 válido; Identity/gateCodes usa UTF16 explícito. State/Modal/Inside.watch no se guardan ni introducen formato de partida nuevo.

## Resolución del custodio

- Sin interior o con moor: null.
- Si hay orbital, tiene precedencia: sólo el pecio de id igual y su guardia de room. Un pecio ausente, id distinto o sala sin guardia **no** cae al sitio local.
- En otro caso, primer residente con id==site y kind==room; guardia por referencia, también si está muerto/contestado. Sin búsqueda por mera cercanía ni copia/recreación.
- Las trazas de diálogo usan lab/dome locales y loom/spool en el contenedor orbital correspondiente. La tabla exhaustiva de resolución utiliza contenedores sintéticos identificados, no visitas reales a un pecio.

## Códigos e identidad

Clave `[star, body, site || orbital, room].join('/')`, sin normalización/inferencia ni omitir componentes vacíos. El hash uint32 hace XOR con0x6a3ed279 e imul por16777619, seguido de makeRng/mulberry32 original y Fisher–Yates sobre12palabras; devuelve tres etiquetas distintas con sufijos10..99 y el índice correcto0..2.

Se conserva una sutileza Unicode: el original itera code points con for-of pero aplica charCodeAt(0), por lo que sólo incorpora el primer code unit de un par sustituto válido. No se cambia por un hash UTF8 ni por todos los code units. Se prueban ASCII, acentos, CJK, astrales y sustitutos aislados. No se publica una pista o una nueva interfaz jugable para consultar la respuesta correcta; Codes es estado mecánico interno.

## Entrada y movimiento reducido

Bloquea si no hay guardia, HP0, respuesta previa, modal propio/ajeno, pausa, inventario, retorno, viaje, mapa abierto o mundo oculto. No inventa distancia de interacción, coste o requisito de salud adicional.

Al admitir, crea age0/focus−1/armedfalse, etiquetas/respuesta/modelo/soft; interrumpe herramienta sin enfriar/reiniciar calor, cadencia o memoria de mira055. La preferencia Reduce siempre reduce; Full ignora la preferencia del sistema; Auto aplica systemReduced. Wake sólo en movimiento completo, nivel.69/pan−.12. Las llamadas táctiles originales se excluyen, sin reemplazarlas por nueva mecánica.

## Paso modal PC y prioridad

1. Sin modal o mundo oculto: no-op, incluso dt inválido o pérdida de mando. Si el custodio ya no existe, cierra sin requireRelease ni consoleHeld.
2. Con modal/custodio visible se exige dt finito[0,1] antes de modificar estado. El resto del estado modal procede de gateEnter/step, no hay validador para objetos arbitrarios.
3. Pérdida de mando: hold=true, armed=false, evento clear. Tiene precedencia sobre pausa. Menu/back/hit pausa alterna hold, desarma y emite clear. Sin avanzar edad.
4. En hold, resume/confirm sólo reanuda y desarma; no avanza ni responde.
5. Avanza edad. RelayReady sólo una vez al cruzar.24s (soft) o1.6s (full), si no hay resultado.
6. Con resultado, sólo avanza/retira burst al alcanzar.43; no avanza reloj de combate, pulsos, loot o herramienta. Cierra con edad **estrictamente mayor** que.38/.9, emite requireRelease y pone consoleHeld. El llamador deberá aplicar ese requireRelease al sampler PC real.
7. Antes de readiness no atiende elección. Desarmado espera un sample sin teclas mantenidas Enter/Espacio/E/X, botones estándar0/2 ni ratón pulsado; ese sample únicamente arma, no responde en la misma llamada.
8. Navegación explícita prevalece; en su ausencia, flechas izquierda/derecha/arriba/abajo por ese orden. Primer movimiento desde focus−1 selecciona0; izquierda/arriba resta y el resto suma sobre3.
9. Elección por prioridad1→2→3, luego hit que empiece por code usando **sólo el quinto code unit** convertido con Number, luego confirmar focus. Un hit code inválido no cae a confirmar. Se conserva incluso `code `→0 y `code2junk`→2. Índice fuera0..2, falta de entero o respuesta previa: ignorar.

El adapter exige el snapshot PC ya resuelto: `keyHeld` equivale exactamente al anyHeld de esas cuatro teclas, no a cualquier tecla. No redefine bindings del juego. La pérdida de mando abre espera; no se anuncia reconexión automática.

## Consecuencias y continuación

Respuesta única en Guard.answer, modal.result/age0/armedfalse. Acertar emite passAccept y usa breakWatch054 con dialogue=true: autodestrucción, triple chatarra (6/9), un hierro y un cobre, demora de caída y sin premio directo en inventario. Se conserva la protección de duplicado sólo en burst.t==0, no se promete idempotencia global. Fallar emite passReject y sólo orienta el custodio al jugador (empate→+1); no lo mata, no crea botín ni lo tranquiliza.

El dueño modal debe suspender el combate durante la conversación. Las pruebas hacen este dispatch explícito, y al cerrar continúan mediante sight/step055, daño/recogida054 y persistencia local053. **No se ha instalado ese dispatch en App.** El tiempo de pose externa lo prepara el llamador; gateStep no lo avanza. Las banderas de entrada (pausa/inventario/viaje) no se vuelven filtros inventados de gateStep: sólo worldVisible lo es en el original.

Guard.answer persiste por053/newWatch. Se comprueba saveVestiges/fillVestiges local después de diálogo y combate, incluyendo respuestas y ausencia de premios retroactivos. No hay IO ni nueva garantía de roundtrip: siguen los recortes heredados de pose/restos descritos en WATCH-1.6.7.md. Órbita usa snapshots, no nueva persistencia de pecios.

## QA enfocado

`npm ci --ignore-scripts; node --experimental-vm-modules tools/export_gate.cjs` ejecuta módulos originales intactos, sin extraer/reimplementar su lógica en JS ni añadir exports privados. `sh tools/check-gate.sh` compila sólo gate-testsCPU64; `sh tools/check-gate-sanitizers.sh` usa ASan/UBSan.

Corpus propio056:8.192códigos,256resoluciones,4.096combinaciones de admisión y192secuencias.22.080samples de diálogo y16.320samples de continuación;15.300avances reales de combate, el resto suspendidos por modal. Cotejo de modal, guardia, herramienta, reloj/proyectiles/burst/loot, traje, inventario y eventos; errores, bordes temporales exactos, prioridades y señales de release adicionales. Resultado y contadores efectivos en qa/focused56.log. Doble exportación byteidéntica, CRC/miembros del ZIP, test desde extracción y restauración de4corpus→retest→repoda.

No recompila juego, no ejecuta cadena histórica, GL, i686 ni hardware056. Binarios048, save24 y todos los fuentes previos/originales/recursos intactos. El reporte positivo del usuario en hardware sólo corresponde a0.46. Fuente0.56.0, no una nueva entrega jugable ni garantía de port completo.
