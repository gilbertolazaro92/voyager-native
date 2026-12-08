#114 — biblioteca de campo del dueño actual

## Frontera y capacidades

El Field existente dentro del State vigente es el único registro de materiales conocidos/no leídos. La biblioteca se ofrece en Journey inicial113 o regresado110 **activos**, con nave realmente sentada en fase terrestre estable y sin rescate. Regreso requiere además llegada completa, sin tránsito repetido ni tarjeta RI-01 abierta. No basta tener una fila habilitada en el panel ni una vista histórica. Los dueños revalidan estas condiciones antes de leer; en EVA, rampa o vuelo se rechaza sin alterar el libro.

No activa por sí sola el modo completo ni importa un libro desde otra partida. Los recorridos de sólo frame siguen disponibles sin añadirles una copia mutable parcial del entorno. Tampoco se abre en la estación: su Session no tiene otro libro autoritativo; el consumidor actual está a bordo de Alondra en suelo, no en el vestíbulo de la estación.

## Lectura transaccional sin copiar el planeta

`readBook(id)` sólo admite IDs válidos ya conocidos. Si no está entre los no leídos devuelve sin cambios, aunque la UI puede abrir su ficha. Si necesita marcar lectura, copia `book::Field`, elimina el ID de unread, valida su Record y publica por movimiento no lanzable. Inicial también invalida su época de checkpoints. No se cambian inventarios/épocas de stock, vitales, frame, mundo ni Session/recibo: el libro no es recurso económico y no precisa crear una transacción ficticia del astillero.

Todas las asignaciones suceden antes de publicar. No existe getter mutable para State/Field ni importación pública de lectura. Controller valida ID/fase, fence de generación/serial y autoridad física; marca dirty sólo si realmente cambia unread. Una ficha conocida reabierta emite el evento efímero de lectura aceptada, pero no vuelve a alterar el registro. Una desconocida no enseña su ficha ni dispara pageTurn.

## Persistencia y continuidad

No hay nuevo formato ni campos parciales. `State::capture` y los codecs existentes ya conservan Field completo. Journey5 inicial mantiene el registro actual y lo congela en la frontera del primer tránsito real; la historia completa llega a Session/regreso. Journey4 conserva el libro ambiental con recursos exclusivamente actuales del regreso. Leer no vuelve a importar material viejo ni cambia el contrato de reinicio de transitorios110/113.

El modal, selección, ficha, mensajes y sonidos son efímeros: cargar restaura conocidos/no leídos, no reabre el panel ni reemite entradas/lecturas. F5 se consume mientras está abierto, como contexto modal; cerrar y guardar confirma lecturas. El autosave de suspensión ya existente puede guardar el mismo dueño aun con el panel abierto: no se promete que cerrar sea la única vía de persistencia. Un fallo de IO conserva disco anterior y estado completo actual; el flujo de reintento/discard sigue siendo el del repositorio.

## Presentación y entrada PC

`JourneyBook` contiene sólo navegación efímera. Reutiliza BookUI preparado como renderer de sólo lectura, catálogo de19 materiales, fichas/íconos/usos originales, siete filas por página y sus hitboxes. El host dibuja su raster mediante spans existentes de GL1.4, sin textura nueva, shader, FBO, navegador ni táctil. Los usos corresponden al contenido original, **no prueban que todas las recetas/mecánicas descritas ya estén portadas** (geodas/AC-01/progresión siguen limitados por sus contratos).

K/L3 o botón del panel abre; flechas/stick/cruceta mueven, izquierda/derecha pasa siete posiciones, Enter/A o clic abre ficha; Esc/B o Tab/K vuelve al índice y después cierra. No hay arrastre hacia mundo, acciones sostenidas ni F5 que atraviesen el modal. Cambiar foco/dispositivo, entrar/salir/leer exige liberación; toda acción de mundo se mantiene detrás del fence normal. M/R3 sigue siendo el control global de silencio, no una orden económica. El botón lateral cierra directamente; el botón original «Índice» vuelve una ficha al catálogo.

El HUD técnico muestra conocidos/19 y NUEVO con la cantidad no leída, también fuera de cabina como orientación. A diferencia del navegador original no se añade aquí un nuevo temporizador4.8s de mensaje. Un descubrimiento se detecta por el aumento de conocidos antes/después del tick compartido real, y emite el `logEntry` original una sola vez por tick que descubre. La lectura aceptada emite `pageTurn` incluso si ya estaba leída. Los contadores acumulados son sólo diagnóstico de audio, no datos persistentes ni permisos. Renderizar, abrir/recargar una partida o proyectar un panel no descubre ni hace sonar entradas.

## QA y límites

- Nueva referencia independiente114:600operaciones del `cabinet.js` original con Inventory original y19usos bilingües de `cabinet_ui.js`. Mapeo por nombres: JavaScript insertó Vesperita en3; Native conserva el ID18 anexado. No se comparan esos ordinales como si fueran iguales. Los originales se envuelven para la prueba sin editarse; provenance con SHA256.
- CPU principal/i686/ASanUBSanLSan: autoridad física, conocidos/no leídos, relectura/no revelación, candidatos/OOM en ambos dueños, continuidad primer viaje real/estación/regreso, lectura persistente, corrupción y consumidores113, IO/reintentos/concurrencia y modal/foco.
- SDLGL1.4 real: minería→descubrimiento/logEntry, K/L3, teclado/ratón/A/B/cruceta, ficha original, página, sonido one-shot, no replay, foco, F5 tras cierre y nuevo host; regresiones111–113. SDL ASanUBSan desactiva sólo LSan del teardown externo Mesa/DBus; CPU LSan activado.
- El corpus raw histórico034 de libro no está directo disponible y NO se regenera ni se declaraPASS. Se usa la nueva ejecución de los originales114, se preserva su reporte histórico y el renderer/Field/banco originales siguen byte exactos. No nueva afirmación de todas las PCM/fotogramas034.
- Sin fullgamebuild, nuevo jugable ni validación física Atom/GMA950/FPS/audio/mando. Coste de render/candidatos en hardware objetivo pendiente. No navegación multisuperficie, geodas o campaña completa.
