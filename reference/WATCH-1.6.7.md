# Vigilancia interior · núcleo mecánico054

Autoridad intacta: `original-1.6.7/src/game/watch_room.js`, ScrewUnit de `field_combat.js`, Player.takeHit y suitHitCue. Nuevo `src/watch_runtime.hpp` (namespace watchroom), reutiliza Guard/Shape/Frame053 e Inventory nativo previo. Es un núcleo CPU con entradas explícitas, no una instalación de interiores en App ni port completo de watch_room.

## Frontera de entrada

`stepWatch(Guard*, optional<Runtime>&, Tool&, Suit&, Inventory&, playerX, Room, Frame, height, dt, Input, nombres)` trabaja por referencias prestadas síncronas. Guard nulo no hace nada. El dueño futuro resuelve guardOf/sitio/sala/orbital/amarre y mantiene **un Runtime por interior**, reemplazándolo al cambiar de dueño aun si la familia coincide. runtime() conserva el reloj si kind coincide y reinicia si cambia la familia; no es un administrador de escenas.

- dt finito en[0,1], coordenada x finita, ancho≥80 y encuadre/altura finitos positivos; inventario válido y Tool cap8..64 con calor/bloqueo/retardo válidos. Se rechazan entradas de borde inválidas antes de mutar estado; Runtime/Guard/Suit propios se esperan producidos/validados por sus dueños, no structs arbitrarios deserializados. Estas guardas son frontera C++ documentada, no una nueva política temporal del original.
- Input contiene visibilidad, cambio de modo y gatillo, además de **Aim explícita** (mano, boca, ángulo, dirección±1). Si el resultado del cambio deja la herramienta armada y la escena visible, hace falta Aim actual y finita. No reutilizar una mira de otra escena.
- No se porta sight(), deckPose(), el muestreo de mouse/teclado/mando, el cálculo de agarre/boca ni su asistencia angular PC. El exportador ejecuta estas funciones **originales** y registra su resultado como dato de entrada, no como predicción nativa. Esto valida la mecánica condicionada a esa mira, **no** paridad nativa de puntería o controles. No hay controles táctiles ni deuda táctil.
- Frame viene de la consulta053, con el mismo zoom/recorte que tendrá el dibujo futuro; el motor no llama renderer. Se esperan referencias vivas durante la llamada, sin realocar dueños/contenedores y sin concurrencia con cambios de escena.

## Mecánica portada

Familias lab/dome/loom/spool. Reloj de sala, scan→wind→rest, marca fija de suelo anunciada, movimiento continuo de riel/pose de persecución, alcance204/224 y visibilidad real del encuadre; puertas ground/collar/loom/spool a≤25 cancelan aviso/pulso. Cofres y paredes laterales no son refugio. Pulso velocidad420, llegada a la marca (no persecución), radio propio, escudo/vida/gracia/aboard y prioridad sonora shieldBreak/suitHit/shieldHit. El motor no avanza regeneración de escudo/gracia ni retorno letal: son responsabilidades externas, como en el orden del juego original.

Tool es estado compatible para este núcleo, sin sustituir combat::Unit del juego: cap8..64, disparo345, cadencia0.18, calor/enfriamiento3.2/bloqueo2s, cambio/soltar y enfriamiento; no instala mejoras ni economía/taller y no agrega IO propio. El adaptador entrega un estado validado, no se declara portada toda la construcción/fit/save de ScrewUnit.

Disparo con mano/boca reales suministradas, segmento/elipse con primer contacto y sin envolver la sala. Brotes de impacto/pose inicial y persecución; daño3, bordes de proyectil, expiración y orden inverso de resolución. La forma se evalúa en el mismo punto temporal que el original; no anticipa el movimiento del custodio.

breakWatch genera chatarra2/3 según familia y hierro/cobre1 al caer; variante diálogo triple chatarra, no triple mineral. Repetir breakWatch cuando burst.t===0 no duplica el evento. **No es una operación globalmente idempotente:** el original permite otra llamada cuando ese tiempo ya avanzó. El futuro dueño de diálogo/combate debe llamarla sólo en la transición correcta; esta ronda no implementa contraseñas o rendición.

Recogida tras0.36s, distancia≤13 y salud>0; capacidad/favoritos de destino protegidos, sólo se descuenta lo admitido, restos sobrantes conservados. Recibo1.45 y textos a partir de nombres suministrados (el núcleo no importa el catálogo i18n). Una escena no visible congela el reloj, elimina proyectiles/pulso y exige soltar la herramienta; no se cobra ni se simula combate fuera de pantalla.

Las llamadas de sonido se devuelven como Events de datos con sus parámetros originales; no hay audio real ni dibujo, ni afirmación de equivalencia de píxeles.

## Persistencia y límite heredado

Guard persiste mediante el bloque053; el Runtime de aviso/proyectiles/recibos no se serializa aquí ni es un nuevo formato de partida. Los tests contrastan también el resultado de **newWatch original** al restaurar el Guard final, no presuponen roundtrip sin cambios.

Particularidad original conservada: la persecución en una sala de400 puede alcanzar x360, mientras newWatch limita pose.x a336 al restaurar. Ese ajuste también puede invalidar restos que sólo quedaban próximos a la pose previa. **No se corrige silenciosamente ni se promete continuidad sin pérdida/migración en esos casos.** La comparación usa exactamente la restauración original y documenta la frontera, no cambia053 para ocultarla.

## QA y exclusiones

Dos corpus gzip: sequences y breaks, doble exportación byteidéntica de fuentes originales.72secuencias×220pasos para cuatro familias, cambios de lado, puertas/cofres, muertos, escudo/gracia/aboard, pose/riel, zoom estrecho, pausas de visibilidad, capacidad parcial/favoritos, modo/calor/cap64 y pasos0/variables/0.5.20casos de caída por diálogo y llamada duplicada, demora, bloqueo por muerte/capacidad/visibilidad. Instancias de laboratorio sintéticas; no son visitas o interiores activados en App. Tool/Player.takeHit originales sí se ejecutan en el oráculo; adaptadores de mira y encuadre son entradas explícitas.

`sh tools/check-watch.sh`: sólo CPU64 nuevo; `sh tools/check-watch-sanitizers.sh`: ASan/UBSan. Se comparan todos los estados/eventos de cada paso, recursos enteros exactos y flotantes con tolerancia documentada del test; error máximo efectivo en qa/focused54.log. Invariantes de conservación y entradas inválidas atómicas adicionales. Sin recompilar juego, cadena histórica, GL, i686 o hardware054; diferidos a control de integración. El reporte positivo del usuario en hardware vale para0.46, no garantiza054 ni aporta métricas nuevas.

No guardOf/gestión de interiores, interfaz gráfica, arte/audio/controlesPC nuevos, puntería nativa completa, diálogo/contraseñas, escenas orbitales/fortalezas visitables, viajes, slots o integración de combate en App. Binarios048 y guardado24 intactos, sin nueva garantía de ABI/migración. Entorno/env_gear pasivo: ningún dañoHP ambiental inventado ni tallergratis. Objetivo PC Linuxi686/SDL2/OpenGL1.4, sin navegador/JSruntime/shaders/FBO/multijugador.

Restaurar sólo2gzip con ZIP054 y qa/pruned54.json después de poda; regenerar con `npm ci --ignore-scripts; node --experimental-vm-modules tools/export_watch.cjs` (Node/canvas sólo desarrollo). Evidencia final en qa/oracle54.json, focused54.log, sanitizer54.log, source-package54.json y closure54.json al cierre efectivo. No modificar cierres ni respaldos históricos.
