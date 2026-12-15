# Voyager 1.0 · Lo que ve otro piloto

**Minería y vuelo en directo:** misma expedición y mismo escenario. Brazo, broca, haz y fisura; postura y llama de la mochila; maniobras de Alondra en superficie y en la estación. La representación de cada piloto no es otro actor físico. Una muestra de radio no rompe un bloque, no mueve una nave ni concede botín. Al faltar 500 ms de señal se apagan los efectos activos, no se declara que el piloto haya salido. [Guía y capturas](ANIMACIONES-1.0.md) · [Verificación](PRUEBAS-1.0.md).

---

# Alfa 6 · Pausa y avisos del HUD

En Multijugador, las entradas de **Atlas de la expedición** y **Chat** en Pausa tienen pictogramas distintos. Ya no hay botón de chat en el HUD ni J / LB + RB para abrirlo directamente. El selector no lee el grupo ni anuncia «chateando». Los avisos y el resumen son locales: ningún permiso, estado de lectura, detalle del aviso o preferencia de silencio se transmite al mensajero. [Guía ES/EN](AVISOS-ALFA-6.md) · [Pruebas y aceptación física pendiente](PRUEBAS-ALFA-6.md).

---

# Alfa 5 · Solicitudes personales

**Una expedición por XDC, una conversación personal por pareja y un solo dispositivo activo de cada interlocutor.** Solicitudes duraderas sin texto libre, aceptación explícita y comprobación mutua del código por otra vía. Un cambio de clave no reemplaza un contacto por su apodo o su cuenta. El grupo no recibe ni el texto en claro ni avisos de apertura del canal personal. Individual no publica claves. [Guía y límites](PERSONAL-ALFA-5.md) · [Acta y pruebas del XDC](PRUEBAS-ALFA-5.md).

A partir de esta edición, **Chat es un selector neutro**: el aviso de Alfa 3 y la lectura del grupo sólo ocurren al elegir **Grupo**. La documentación precedente se conserva como historial.

---

# Alfa 4 · Identidad visual de cada piloto

**Automática, sin espera y fija por expedición.** Franjas estrechas en el traje EVA y en la Alondra de su propietario, con **color + motivo + nombre** para reconocer otros pilotos. Se permiten colores repetidos. No hay selector, confirmación, lista de inscritos, desempate, responsable ni voto de colores. El acuerdo de origen y los votos de colonia no cambian. En Individual se conserva el dibujo clásico. [Guía](FRANJAS-ALFA-4.md) · [Acta](PRUEBAS-ALFA-4.md).

`pilot_livery.js` define el contrato v1 para convertir el identificador de origen y la identidad opaca del piloto en un tono y un patrón inmutables. No depende de la semilla por sí sola, el reloj, el orden de entrada, el nombre ni el identificador efímero de radio. No abre un canal ni envía una operación; ambos extremos calculan la misma librea. `pilot_tags.js` coloca marcas y nombres sin desplazar entidades físicas. **Nunca se usa la pintura como clave** de cuenta, embarque, recurso, presencia, crédito, mensaje, ni propiedad.

---

# Alfa 3 · Comunicación de la expedición

El texto del grupo es duradero; la presencia y el estado «está chateando» son exclusivamente en vivo. No se publica quién ha leído o qué está tecleando. El canal escrito multiplexa con el origen, los rumbos y los túneles en **el mismo receptor webxdc**. El panel detiene sólo la simulación local, no el receptor ni las bandejas de salida. [Reglas y guía](RADIO-ALFA-3.md) · [Pruebas](PRUEBAS-ALFA-3.md).

---

# Travesía compartida · Reglas heredadas de alpha.2

Las reglas vigentes, el límite entre estado compartido y personal, el acuerdo de las colonias y las instrucciones de validación física están en **[Travesía compartida](TRAVESIA-COMPARTIDA.md)**. Véase [la verificación de la candidata](VERIFICACION-TRAVESIA.md).

## Implementación

- El historial persistente de webxdc alimenta un receptor: orígenes, `voyager.excavations.v1` y `voyager.fleet.v1`. Puertas, EVA y naves usan radio efímera por expedición, estrella, cuerpo y sala; las réplicas nunca se introducen en la física.
- Un solo `setItem` del piloto contiene el regreso, economías, reserva de salto, reservas/reembolsos de kits, cambios conocidos y bandejas pendientes; una copia recibida del chat nunca contiene una partida. Un origen previamente confirmado se conserva para un regreso sin lectura del mensajero. Si se descubre una disputa de origen se vuelve a bloquear la entrada, como en la alfa anterior.
- `crew_link`, `jump_drive`: al cerrar durante el cruce se conserva el origen y el avance. Al iniciar se guarda el único débito **antes** de salir. Al terminar se compromete la llegada sin esa reserva en un reemplazo atómico; Individual conserva su propio diario.
- `expedition_digs`, `dig_port`: unión idempotente de índices por geometría. Se enlaza el terreno al generarlo/restaurarlo, antes de resolver apoyos. La recepción no llama a las funciones de premio. Un golpe que no se puede guardar se revierte.
- `fleet_log`, `fleet_port`, `fleet_console`: cada N-01 tiene un recibo personal; el Atlas lee reclamaciones, votos y placas, nunca el inventario de otro. Una vuelta se identifica por cuerpo, conjunto exacto de reclamaciones y número. Los votos de vueltas posteriores recibidos antes de la prueba de desacuerdo no se consuman. Un piloto no promete el mismo kit en dos rondas todavía viables. Las solicitudes tardías no reactivan reclamantes que ya cedieron.
- La marca voluntaria de un piloto es privada y permanece aunque se retire el aviso. No se confunde «Sin directo», «pendiente de anotar» y «entregado a otro dispositivo».

---

**Lo que sigue es la especificación histórica de alpha.1, no el estado de esta candidata.**

# Voyager 1.0 · Diseño de la expedición multijugador

**Archivo histórico: hito 1 jugable · `1.0.0-alpha.1` — Punto de encuentro.** [Cómo reunirse y repetir la prueba](PUNTO-DE-ENCUENTRO.md). Este diseño separa las reglas aprobadas para la 1.0 de las funciones que ya están en el paquete. Vuelo, terreno compartido y colonias todavía no se han implementado.

## Reglas acordadas

| Tema | Decisión del autor |
|---|---|
| Instancia | **Una sola expedición por cada XDC enviado al chat.** Ante propuestas de creación simultáneas: detener la entrada cuando se conoce el choque y esperar el acuerdo de sus proponentes. No dos salas, sorteo ni arbitraje del remitente. |
| Primera entrega | Recorrer todas las salas a pie, nombres del chat sobre los compañeros, regreso automático por piloto y dispositivo; Alondra sigue atracada. **Sin directo** permite entrar sin avatares remotos. Serie de archivo **1.0**, primera entrega **1.0.0-alpha.1 · Punto de encuentro**. |
| Modos | **Individual** conserva su inicio actual. El nuevo flujo es **Multijugador → Crear expedición / Unirse**. |
| Creación y semilla | **Cualquier integrante del chat** puede ser quien cree la expedición, no sólo quien envió el XDC. El creador puede escribir o sortear la semilla y confirmarla. Los que se unen reciben la misma; no sortean otra. |
| Inicio y regreso | En la primera entrada, **EVA a pie en el muelle D0** de la estación solar inicial (`G00/S0`). Al volver se retoma la última posición de ese piloto, no se reinicia en D0. |
| Naves | **Cada piloto lleva su propia Alondra**. Pueden verse despegar, elegir el mismo destino o separarse. Viajar juntos no arrastra al compañero ni lo embarca como pasajero. |
| Encuentros | Los jugadores deben **verse, viajar juntos y modificar el mismo mundo**. Dos copias con coordenadas iguales pero con túneles diferentes no cumplen el objetivo. |
| Ausencia del creador | La expedición **continúa**. Los demás pueden jugar y fundar colonias sin mantener abierto el juego del creador. |
| Fundación | El acto que coloniza es **instalar el hábitat existente**. Estar en órbita, aterrizar o previsualizar una obra no funda una colonia. |
| Titularidad | **Un fundador por planeta**. Los demás pueden visitarlo; no se instala una segunda colonia en ese planeta. |
| Peticiones simultáneas | Si se detectan dos instalaciones concurrentes antes de conocer la otra, el planeta queda **en disputa**. Los implicados eligen **de común acuerdo** quién funda. Ninguno pierde un kit por el conflicto; ni un reloj, ni el orden de entrega, ni el creador proclaman un ganador. |
| Atlas | Las fichas de los planetas muestran si hay colonia y quién la fundó. No debe confundirse con la bandera personal de visita orbital o aterrizaje. |

El alcance de combate cooperativo, los derechos sobre los almacenes y la colonización de lunas **no** se deducen de estas respuestas.

## Propuesta técnica

- **Partida y mundo son identidades diferentes.** Publicar un registro de creación con identificador de expedición, semilla raíz, versión de generación y parámetros que afecten al mundo. Usar estrella y cuerpo como dirección, no el nombre del planeta. Dos expediciones que reutilicen una semilla no deben mezclar sus jugadores ni sus fundaciones. Recibir el registro antes de generar la escena multijugador.
- **Lo que ocurre ahora.** Dibujar las poses remotas de EVA y Alondra en el lugar adecuado (estrella, cuerpo y sala o superficie). Para ello, enviar muestras de posición por el canal efímero si está disponible, interpolar entre muestras y descartar posiciones antiguas. No escribir el movimiento continuo en el historial del chat. Sin canal se indica «Sin directo» y se puede seguir recorriendo la estación.
- **Lo que debe seguir ahí mañana.** Un solo receptor de actualizaciones persistentes por instancia, en lugar de un segundo receptor que desplace el actual de avisos orbitales. Registrar cambios compartidos en lotes con identidades estables. Combinar copias, ignorar duplicados, recuperar faltantes y verificar el estado al reabrir. Nunca reemplazar el mundo colectivo con la ranura completa de un jugador. La semilla define el terreno original; el registro compartido define, por ejemplo, qué bloques dejaron de existir.
- **Hábitat y Atlas leen el mismo dato.** La superficie y la ficha deben estar de acuerdo sobre el lugar de la obra y su fundador. El hábitat del juego ya comprueba el terreno y consume un kit; su estado actual es local. En multijugador hay que representar por separado solicitud, disputa y titularidad. Una disputa no convierte dos viviendas en definitivas ni dos kits en gasto firme. Para la implementación habrá que distinguir una solicitud concurrente de una solicitud posterior a una colonia que el jugador ya conoce. El detalle de cuándo se reserva el kit y cómo se recoge el acuerdo se consultará.

**Puntos de entrada del proyecto:** `src/main.js` (semilla y puente webxdc), `galaxy.js` y `starsystem.js` (generación), `yard_visit.js` (atraque y movimiento por el muelle), `habitat.js` (fundación), `atlas_chart.js` (ficha) y `saves.js` (partida del piloto). Los módulos de juego están en `src/game/`. El puente anterior sólo anunciaba órbitas; esta alfa mantiene ese uso separado y añade registro de expedición y presencia en cubierta. Todavía no comunica excavaciones ni fundaciones.

## Orden de trabajo propuesto, con una prueba jugable por hito

1. **Encuentro en Sol — implementado en alpha.1.** Dos perfiles sin datos abren la misma instancia y eligen la misma expedición. Ambos comienzan a pie en D0, también cuando el creador no es quien compartió el XDC. Se ven en el mismo muelle, cambian de sala y se reencuentran. Si uno entra tarde, no crea otro universo. Probar también qué ocurre sin canal en vivo y con el creador desconectado.
2. **Viaje y terreno común — pendiente.** Ambos llegan al mismo planeta. Uno excava un paso y el otro puede atravesarlo usando las colisiones reales, no sólo un dibujo. Un tercero que llega después reconstruye el mismo paso. Probar mensajes duplicados, fuera de orden y ausentes temporalmente; dos planetas con el mismo identificador local en estrellas distintas no se contaminan.
3. **Fundación y carta — pendiente.** Instalar un hábitat; verlo en la superficie y en la ficha desde otro dispositivo. Repetir con dos solicitudes de fundación, una recarga y el fundador ausente. Los dos dispositivos deben mostrar **en disputa** hasta el acuerdo. Al resolverla ha de quedar **un solo fundador** y ningún kit perdido por el otro piloto. Reabrir no repite el cobro. Probar visita sin colonizar y colonia conocida en un planeta no visitado por quien lee el mapa.
4. **Aceptación de la 1.0 — pendiente.** Acordar y probar guardado personal, reingreso, conflictos de recursos y alcance de enemigos y botín. Mantener ES/EN y controles de teclado, tacto y mando. El puente simulado sirve para regresión y pérdida de mensajes, pero no sustituye una prueba de entrega entre dos clientes reales del mensajero. XDC y ZIP reproducibles, sólo tras validar el hito; sin servidor de juego externo en la propuesta inicial.

## Antes de la alfa: comprobación sobre el XDC pre-1.0.8

Se abrió el XDC **pre-1.0.8 sin modificar** en dos perfiles aislados, Chromium con teclado y WebKit con controles táctiles. Un arnés de pruebas suministró a ambos la semilla `123456789` y un inicio preparado a pie en `G00/S0/D0`.

- Los perfiles generaron la misma estación **COBRE-29**. El primero entró al vestíbulo H0, guardó y recargó; retomó su posición `x=195` en H0 mientras el otro seguía en D0.
- Cada uno embarcó y pilotó hasta **HELIRA-307** (`G00/P3`). Los **67.392 bloques** (288 × 234) tenían idéntico contenido en ambos motores. SHA-256 inicial de la matriz: `83f23b923134dc2839672365bc9d7a1627a7c15daf4f0f1219405b7a59506748`.
- El arnés excavó tres casillas en el primer motor y trasladó las tres coordenadas al segundo, que las recibió **dos veces**. Ambos acabaron con tres huecos físicos, no seis; las matrices completas volvieron a coincidir (`87f9b90474bd3c84de48508a7541873b05d6b841d9cec617fe78abffeafcf195`). No hubo errores JavaScript.

**Límite de la prueba:** el traslado fue manual por el arnés, sin canal de red ni avatares remotos. Verifica que se pueden reutilizar el muelle, el guardado y la geometría de esta edición; **no** el transporte. Las pruebas posteriores del transporte de la alfa están documentadas en [Punto de encuentro](PUNTO-DE-ENCUENTRO.md).

## Decisiones pendientes antes del hito correspondiente

- **Sala:** las reglas de origen, conflicto, nombres, salida y ausencia de directo ya se aplican en alpha.1. Falta una prueba en mensajeros físicos para la aceptación final.
- **Mundo:** economía de una veta que dos personas pican a la vez, objetos de mundo/inventario, agua y cambios que pueden producir resultados diferentes al jugar desconectados. Guardado personal sin rebobinar lo colectivo. Alcance de enemigos, guardianes y botín.
- **Colonia:** lunas, visitantes y almacenes, forma de proponer/aceptar un acuerdo y situación si un reclamante se ausenta. No se ha autorizado caducidad, cesión o arbitraje automático.
- **Entrega:** clientes objetivo, escala de la expedición, prueba en dispositivos reales y nombre/numeración de los hitos antes de publicarlos.

**Referencias del transporte:** [2](https://webxdc.org/docs/spec/sendUpdate.html) (límites de envío), [1](https://webxdc.org/docs/spec/joinRealtimeChannel.html) (canal efímero y opcional), [3](https://webxdc.org/docs/shared_state/index.html) (orden de entrega) y [5](https://webxdc.org/docs/faq/storage.html) (recuperación del estado).
