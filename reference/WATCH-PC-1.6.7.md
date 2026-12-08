# Puntería PC de vigilancia interior — fuentes055

Autoridad: `original-1.6.7/src/game/watch_room.js` (`deckPose`, `sight`, orden de `stepWatch`), `foot_aim.js`, `eva_model.js` (`joints/grip`), `tool.js` (`puntaHerramienta`). Archivos originales intactos. Código nuevo: `src/watch_pc.hpp`, namespace `vy::watchroom::pc`.

## Frontera

Núcleo C++17 CPU: snapshot de controles PC → dirección/mano/ángulo/boca → `stepWatch`054. **No es conexión nueva del sampler SDL ni de App**. No `guardOf`, selector de custodios, escenas, interiores visitables, render, HUD, reproducción de audio, diálogos, navegación o IO de partidas nuevos. El llamador entrega el custodio y su sala correctos, el estado mecánico válido y el snapshot ya muestreado. No táctil ni interfaces pendientes de táctil. No dependencias de JS en ejecución: Node/canvas sólo generan QA.

`Deck` contiene posición, reloj de pose ya avanzado, fase, caminar y dirección ±1. `Viewport` distingue dimensiones del renderer de dimensiones mundiales, todas positivas. `Controls` usa únicamente `vy::pc::Mode::{Keys,Mouse,Pad}`, stick derecho normalizado por eje [-1,1] (no normalizado por magnitud), puntero opcional en coordenadas de renderer y flags explícitos de botón/cambio/disparo/visibilidad. `Memory` contiene sólo la dirección de mando retenida, no se serializa.

Las entradas son instantáneas de un dueño confiable, dentro de las magnitudes normales del juego; no se ofrece saneamiento arbitrario de doubles extremos ni de estructuras deserializadas. Se rechazan no finitos, direcciones inválidas, dimensiones no positivas y ejes fuera de [-1,1]. La mecánica añade las precondiciones de `WATCH-1.6.7.md` (dt finito [0,1], herramienta/inventario válidos, etc.). No es un nuevo formato de guardado.

## Comportamiento conservado

- Mando: actualizar memoria sólo si `Math.hypot(ax2,ax3) > .22`, retener al soltar. Fuera de modo mando se limpia únicamente cuando se calcula sight. Cambiar broca/fuego limpia memoria incluso al desarmar, pero no durante pasos ocultos. `stickLength` reproduce la suma escalada compensada de Math.hypot, evitando la diferencia de una ULP de std::hypot justo en .22. El stick interior se conserva tal cual; no se importa la normalización de puntería exterior.
- Ratón: puntero activo si no hay mando y existe posición, con botón pulsado o modo Mouse. Conversión renderer→mundo→sala con escala/origen/suelo. Un puntero sólo recordado en modo Keys y sin botón no sustituye el disparo histórico.
- Teclado: apuntado histórico al custodio que está delante, incluso si ya murió; no es la asistencia angular limitada del mando. Nunca se elige un objetivo al otro lado de la pared por envoltura cilíndrica.
- Dirección cambia sólo si |dx|>.01; la mano se calcula después del cambio, con `Math.round(playerX)` y pose EVA armada a escala .74. Reutiliza grip nativo, sin generar sprites.
- Ángulo bruto atan2(dy,abs(dx)); la asistencia sólo de mando y custodio vivo exige delante de la mano, distancia positiva ≤208, error estricto <12°, objetivo visible. Tirón máximo6°, factor .78, atenuación en4° del borde. Un solo candidato del interior: no hace falta desempate entre varios objetivos. Bordes de pantalla: izquierda/suelo inclusivos, derecha/techo exclusivo según las coordenadas originales.
- Rejilla angular2° con redondeo JS, sin envolver gap. La boca usa el extremo rotado (14,-2) y origen(24,26), mano redondeada y reflejo horizontal; mismo clamp±90° del sprite. Consulta sin rasterizar ni llenar cachés. QA también contrasta contra `tool::weapon/tip` en frío/caliente/bloqueo.

## Orden y propiedad

`sight` actualiza Deck.direction y Memory y devuelve Aim por valor, sin avanzar relojes ni disparar. `step` calcula encuadre con rendererHeight y dimensiones mundiales; si visible/armado tras cambio, calcula la forma con reloj de vigilancia t+dt y posición anterior al ataque, como el original. Pasa esa Aim al núcleo054, sin suministrarla desde el oráculo. Devuelve frame, Aim opcional y eventos de datos; confirma dirección/memoria tras pasar las validaciones mecánicas. El reloj `Deck.time/phase/walk` lo prepara el llamador; `step` sólo avanza Runtime054 una vez.

Sin custodio, no-op antes de validar (incluido dt). Oculto: conserva memoria de mira, no atiende toggle ni avanza reloj de vigilancia, e interrumpe/limpia ataque según054. Desarmado: no calcula sight; no inventa seguimiento. Tool, Memory y Runtime deben pertenecer al dueño correcto. **Al sustituir/reconstruir la herramienta, el dueño debe resetear también Memory.** Al cambiar de interior debe aplicar la política original correspondiente y reiniciar Runtime incluso entre salas del mismo kind; este adapter no administra viajes o lifetimes de escenas. No mezclar toggles externos con Memory antigua.

Todas las limitaciones de daño/loot/restauración de054 siguen vigentes: pose/restos pueden sufrir el recorte heredado al restaurar; Runtime no persistente, sin garantía nueva de roundtrip, ABI o migración.

## Pruebas enfocadas y reproducibilidad

- `npm ci --ignore-scripts; node --experimental-vm-modules tools/export_watch_pc.cjs`.
- `sh tools/check-watch-pc.sh`: sólo CPU64 (sin SDL/App/GL).
- `sh tools/check-watch-pc-sanitizers.sh`: ASan+UBSan del mismo núcleo nuevo.

Exportador ejecuta funciones originales; para consultar sight privada añade `export { sight }` únicamente al texto cargado en la VM, sin editar el archivo original. No reimplementa sight en JS.72secuencias×220pasos =15.840 pasos con los tres modos y cambios/release/ocultación, estados/eventos/bolsas/daño comprobados;12.022 consultas sight (escalas renderer/mundo .5/1/1.5/2, umbral del mando, memoria, poses, caras, muerte, bordes y umbral de dirección);440 casos de cono/rango/vida/visibilidad contra footAngle/barrelAngle originales. Resultado exacto en `qa/focused55.log`; enteros/recursos exactos y tolerancia absoluta2e-8 para flotantes, sin prometer identidad binaria entre libm.

Dos exportaciones completas byteidénticas, corpus055 propios `sequences/sights/feet.jsonl.gz` y manifiesto con huellas. No requieren restaurar corpus054 para este arnés; no sustituyen su batería completa. ZIP propio incluye corpus055, no corpus históricos ya podados. Tras respaldo remoto verificado, restauración de3corpus→retest→repoda; receta `qa/pruned55.json` y verificación externa.

Esta ronda no recompila juego ni i686, no repite regresión histórica, no ejecuta GL ni hardware objetivo. Binarios048 y guardado24 intactos; validación positiva del usuario sólo corresponde a0.46. Sólo fuentes0.55.0, no nueva entrega jugable.
