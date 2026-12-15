# Voyager 1.0 · Diseño de la expedición multijugador

> Archivo de la serie 1.0. [Proyecto activo](PROYECTO-ACTIVO.md) · [Ruta posterior y decisiones del autor](voyager/docs/RUTA-MULTIJUGADOR-1.X.md).

| Línea | Estado |
|---|---|
| **Oficial al cierre de esta serie · 1.0.0 — Voyager 1.0** | [XDC](entregas/1.0/voyager-1.0.0.xdc) y [ZIP](entregas/1.0/voyager-1.0.0-proyecto.zip) · [Animaciones en directo](voyager/docs/ANIMACIONES-1.0.md) · [Pruebas](voyager/docs/PRUEBAS-1.0.md). |
| **Oficial anterior · 1.0.0-alpha.6 — Alfa 6** | [XDC y ZIP en Drive](PROYECTO-ACTIVO.md) · [Guía de Pausa y avisos](voyager/docs/AVISOS-ALFA-6.md) · [Pruebas](voyager/docs/PRUEBAS-ALFA-6.md). |
| **Oficial anterior · 1.0.0-alpha.5 — Alfa 5** | [XDC y ZIP oficiales](PROYECTO-ACTIVO.md) · [Guía de conversaciones personales](voyager/docs/PERSONAL-ALFA-5.md) · [Pruebas](voyager/docs/PRUEBAS-ALFA-5.md). |
| **Oficial anterior · 1.0.0-alpha.4 — Alfa 4** | [XDC y respaldo en Drive](PROYECTO-ACTIVO.md) · [Distintivos de EVA y Alondra](voyager/docs/FRANJAS-ALFA-4.md). |
| **Oficial anterior · 1.0.0-alpha.3 — Alfa 3** | [XDC y ZIP en Drive](PROYECTO-ACTIVO.md) · [Chat y presencia](voyager/docs/RADIO-ALFA-3.md). Incluye las mecánicas de Travesía. |
| **Oficial anterior · 1.0.0-alpha.1 — Punto de encuentro** | [XDC y respaldo oficiales](PROYECTO-ACTIVO.md), sin cambios. En esta edición se juega a pie en la estación. |
| **Candidata archivada (no oficial) · 1.0.0-alpha.2 — Travesía compartida** | [Guía y aceptación en chat](voyager/docs/TRAVESIA-COMPARTIDA.md) · [Acta de ensayos](voyager/docs/VERIFICACION-TRAVESIA.md). Añade Alondra personal, minería compartida, rumbos voluntarios y colonias. Un mensaje nuevo para probar; no promocionar sin entrega entre dos clientes reales. |

## Decisiones de 1.0 · animaciones en directo

- **`fisura`**: brazo, broca y haz sobre la roca concreta; la fisura refleja el progreso del minero. La pose no extrae, no cobra y no reproduce golpes pasados.
- **`incluye_muelle`**: llama y postura de la mochila EVA; inclinación, empuje y tren de Alondra en superficie, aproximación, atraque y salida desde el mismo muelle. No se dibujan naves en tránsito interestelar ni pilotos en otra escena.
- **`margen_breve`**: fin recibido inmediato. Con 500 ms sin otra muestra se apagan el haz y los chorros; la roca y la posición no avanzan por cuenta del observador. Mantener aparte la caducidad del avatar y el aviso de presencia.
- Entrega solicitada: **1.0** (`1.0.0`, sin sufijo alfa). Individual y todas las reglas de propiedad, excavación y chat siguen vigentes.

## Decisiones de Alfa 6 · pausa y avisos

- Sólo en Multijugador: los botones de **Atlas de la expedición** y **Chat** deben tener un icono visible en Pausa. Retirar el botón de Chat del HUD: el acceso queda en el menú de pausa. Es un cambio explícito respecto a las alfas 3–5.
- El HUD avisa al destinatario al llegar un mensaje personal y avisa de los mensajes de grupo salvo que el jugador los silencie. No debe solaparse con los demás elementos. Permanecen las reglas anteriores: no mostrar contenido sobre el juego, no marcar leído al recibir un aviso y no anunciar al grupo el uso de Personal.
- **Aviso breve y luego contador:** aviso visual local de 4 segundos sin sonido, nombres ni texto del mensaje. Agrupar ráfagas y dejar después una marca pequeña con el número sin leer. Ningún aviso es un botón. Se lee sólo el canal o hilo abierto.
- **También las solicitudes entrantes**, identificadas como «Solicitud personal», no como mensaje. No notificar tarjetas, ecos, confirmaciones de clave, mensajes propios ni cambios de permiso.
- **Al volver al mismo adjunto**, un único resumen de novedades desde la última visita, sin repetir el historial ni incluir mensajes de grupo si está silenciado.
- **Silencio del grupo hasta reactivarlo**, local a este piloto, expedición y dispositivo, accesible en el selector neutral. No altera historia, no leídos, presencia, otros pilotos ni Personal. Por defecto los avisos públicos están activados en una expedición nueva.

## Decisiones de Alfa 5 · solicitudes personales

- **Dentro de Voyager** y sólo entre dos pilotos de la misma expedición. Antes de escribir por primera vez, los dos cotejan un código por una vía de confianza ajena al grupo, por ejemplo su conversación individual en Delta Chat. Ocultar texto en pantalla no basta: ningún mensaje privado puede viajar legible en la radio grupal, ni como alternativa si falla el cifrado.
- **Solicitud pendiente**: se puede invitar a alguien que ya haya habilitado las solicitudes aunque no esté jugando. Al volver puede aceptar o rechazar. No hay texto libre antes del consentimiento y la verificación.
- **Permiso e historial duraderos en el dispositivo vinculado**: se puede retomar el mismo adjunto y reintentar lo pendiente sin duplicados. Cualquiera puede cerrar el contacto para el futuro.
- **Sin aviso de privado al grupo**: no se anuncia «está chateando» ni se muestra el estado público al abrir la conversación personal. No cambian los avisos normales de conexión ni el comportamiento del chat grupal. Esta regla no promete anonimato del tráfico frente al mensajero.

- **Entrada neutra:** un botón **Chat** abre el selector **Grupo / Personal** con contadores separados. Sólo elegir Grupo lee el historial grupal y emite «chateando». Entrar en Personal no marca los mensajes del grupo como leídos.
- **Habilitación automática al entrar en Multijugador**, si pueden generarse y conservarse claves en el dispositivo. Cada pareja mantiene su propia aceptación, verificación, historial y contador. Pueden coexistir varias conversaciones de dos, nunca una sala personal de tres.
- **Rechazar** sólo esa solicitud; **bloquear** impide solicitudes nuevas de ese piloto en la expedición hasta que se desbloquee. No cambia el chat general.

- **Sustitución explícita:** un solo dispositivo activo por cada pareja. Una segunda clave de la misma cuenta no interrumpe el anterior, no hereda historial ni permiso y no abre un segundo chat. Cerrar el contacto anterior, iniciar uno nuevo y cotejar el nuevo código. El historial anterior sigue disponible donde ya se podía leer.
- Nombre elegido para la entrega: **Alfa 5** (`1.0.0-alpha.5`). Conservar en Drive el XDC y ZIP de cada publicación anterior.

## Decisiones de Alfa 4 · identificar al piloto

- Sólo **Multijugador**. Desde la primera entrada de cada piloto en una expedición, su EVA y su Alondra comparten **franjas de identificación**, no un repintado completo. En otra expedición puede tocarle otra combinación. Individual queda aparte.
- La decisión final es **asignación automática, sin esperas**. Reemplaza el selector, la reserva exclusiva y la propuesta de unanimidad para colores. No hay que votar ni pedir permiso al creador. El acuerdo sobre origen y viviendas no cambia.
- **Color + marca + nombre**. Se permite una coincidencia de tonos: nadie pierde ni cambia su pintura al reunirse. La combinación depende de la identidad estable del piloto y del identificador del origen acordado; no del apodo, la semilla sola ni quién llega primero. No crea presencia fuera de la radio ni concede acceso a una nave.

## Decisiones de Alfa 3 · chat de la expedición

- Una conversación por expedición, entre todos sus pilotos, estén donde estén. Historial desde el principio, escritura duradera antes de enviar, cola que sobrevive al cierre y un solo mensaje lógico al llegar los ecos. El contador incluye los ajenos anteriores a la primera visita; abrir marca leído únicamente en ese dispositivo.
- Botón con contador, sin el texto de los mensajes sobre el juego. Al abrir se pausa solo ese piloto. Con directo se anuncia una vez «Mar está chateando» y queda el estado junto a la piloto visible y en el panel mientras siga abierto. Jamás se transmiten las teclas ni el borrador.
- Entradas, salidas y pérdida/recuperación: avisos breves, **no** líneas del historial. Tras una despedida expresa se indica desconexión. Si pasan 60 s sin señal de alguien ya visible, se informa de pérdida de enlace; regresar no repite la entrada. Sin directo no se emite ni infiere presencia a partir del historial. Minimizar no equivale a pulsar Salir.
- El autor autorizó publicar **alpha.3 y las entregas siguientes** en la carpeta oficial de Drive (XDC y respaldo por versión). Conservar los archivos anteriores. Separar siempre pruebas automatizadas de aceptación física.

## Reglas acordadas

| Tema | Decisión del autor |
|---|---|
| Instancia | **Una sola expedición por cada XDC enviado al chat.** Ante propuestas de creación simultáneas: detener la entrada cuando se conoce el choque y esperar el acuerdo de sus proponentes. No dos salas, sorteo ni arbitraje del remitente. |
| Primera entrega | Recorrer todas las salas a pie, nombres del chat sobre los compañeros, regreso automático por piloto y dispositivo; Alondra sigue atracada. **Sin directo** permite entrar sin avatares remotos. Serie de archivo **1.0**, primera entrega **1.0.0-alpha.1 · Punto de encuentro**. |
| Modos | **Individual** conserva su inicio actual. El nuevo flujo es **Multijugador → Crear expedición / Unirse**. |
| Creación y semilla | **Cualquier integrante del chat** puede ser quien cree la expedición, no sólo quien envió el XDC. El creador puede escribir o sortear la semilla y confirmarla. Los que se unen reciben la misma; no sortean otra. |
| Inicio y regreso | En la primera entrada, **EVA a pie en el muelle D0** de la estación solar inicial (`G00/S0`). Al volver se retoma la última posición de ese piloto, no se reinicia en D0. |
| Naves, EVA y mejoras | **Cada piloto embarca y pilota exclusivamente su Alondra.** Las mejoras de esa nave y las del traje EVA pertenecen a ese piloto: instalar una no equipa a los demás. Pueden verse despegar, elegir el mismo destino o separarse; nadie mueve al compañero. Un piloto puede explorar por su cuenta el sistema solar y la galaxia, con los demás en otra parte o desconectados. La progresión inicial y la economía personal se detallan más abajo. |
| Regreso al mundo compartido | Quien reabre **el mismo adjunto**, incluido el creador, retoma su situación personal y recibe los cambios del mundo hechos en su ausencia. Por ejemplo, el túnel abierto por otra persona debe ser transitable al llegar aunque su autora ya no esté conectada. Volver con un guardado anterior no deshace el túnel, no copia equipamiento de otro piloto y no devuelve a nadie al muelle. La ausencia de compañeros no es lo mismo que la imposibilidad temporal de enviar o recibir cambios desde el dispositivo. |
| Encuentros | Los jugadores deben **verse, viajar juntos y modificar el mismo mundo**. Dos copias con coordenadas iguales pero con túneles diferentes no cumplen el objetivo. |
| Ausencia del creador | La expedición **continúa**. Los demás pueden jugar y fundar colonias sin mantener abierto el juego del creador. |
| Fundación | El acto que coloniza es **instalar el hábitat existente**. Estar en órbita, aterrizar o previsualizar una obra no funda una colonia. |
| Titularidad | **Un fundador por cuerpo**, sea planeta o luna. Los demás pueden visitarlo, pero no instalar una segunda colonia en él. |
| Peticiones simultáneas | Si se detectan dos instalaciones concurrentes antes de conocer la otra, el planeta queda **en disputa**. Los implicados eligen **de común acuerdo** quién funda. Ninguno pierde un kit por el conflicto; ni un reloj, ni el orden de entrega, ni el creador proclaman un ganador. |
| Atlas | Las fichas de los planetas muestran si hay colonia y quién la fundó. No debe confundirse con la bandera personal de visita orbital o aterrizaje. |

En esta candidata no se comparten el combate ni los botines ajenos a la minería; los permisos y el acuerdo de las colonias se detallan abajo.

## Vuelo personal y regreso al mundo · decisiones posteriores a alpha.1

Estas reglas, incorporadas en alpha.2, están también en la entrega oficial alpha.3:

| Situación | Regla acordada |
|---|---|
| Primer embarque en D0 | Alondra inicial para explorar Sol. **No se regala el salto galáctico:** cada piloto consigue, instala y carga su propio RI-01 como en Individual. No depende de los equipos de otros. |
| Comprar, recoger y gastar | **Créditos, mochila, bodega, combustible y munición son personales**, igual que las mejoras del traje y de la nave. No hay caja común ni efecto sobre el saldo o el equipo ajenos. Cada piloto conserva lo que él mismo llegó a extraer de una casilla aún intacta en su copia; ver la regla de minería concurrente. |
| Cerrar en pleno salto entre estrellas, sin encuentro hostil | El piloto **retoma el mismo salto en el punto donde lo dejó**; no aparece directamente en destino, no vuelve a iniciar el trayecto ni avanza durante su ausencia. No se cobra otra vez la energía, no se duplica la llegada y los demás siguen a su propio ritmo. |
| Excavar sin poder enviar | La excavación tiene efecto físico local y queda **pendiente de compartir**. La cola ha de sobrevivir al cierre de la app. Se envía al recuperar el enlace y las repeticiones no vuelven a excavar el bloque. Sin canal en vivo pero con historial disponible no hace falta esperar a otra EVA conectada. |
| Reabrir tras una ausencia | Se conserva la posición o el trayecto **de ese piloto** en esa cuenta y dispositivo. Se incorporan los cambios colectivos disponibles para esa expedición sin importar quién la creó ni quién está conectado ahora. Si la persona que hizo un cambio nunca pudo enviarlo, ningún otro dispositivo puede conocerlo hasta que se transmita. |

### Minería concurrente y encuentros · siguiente ronda confirmada

| Caso | Decisión |
|---|---|
| Dos extracciones sin conocerse | Si dos pilotos completaron legítimamente el golpe antes de recibir el hueco del otro, **ambos conservan su rendimiento normal**. El terreno se abre una sola vez. Un intento que no llegó a romper el bloque no cobra. Una tercera persona que ya lo ve vacío, un reenvío o una recarga no recibe premio. No se retira material ya gastado. **Sólo minería**, no una regla general de botín o propiedad. |
| Coincidir en cubierta, en una toma o sobre el suelo | **Ni las EVA ni las Alondras de jugadores distintos se bloquean entre sí**: EVA con EVA, nave con nave y EVA con nave ajena. La rampa y el embarque de tu propia Alondra siguen funcionando. Esto no anula las colisiones con paredes, roca ni suelo. |
| Compartir rumbo | Botón voluntario para indicar estrella y destino. El receptor decide si lo marca en su mapa. Aceptar la marca no arranca motores, no gasta combustible ni arrastra a nadie. La expedición conserva el último aviso de cada piloto; el emisor puede sustituirlo o retirarlo sin quitar una marca ya aceptada. |
| Se excavó el apoyo de EVA mientras estaba ausente | Mantener sus coordenadas y el mundo excavado. **Sólo la primera caída causada por esa pérdida de apoyo al recuperar el control no causa daño de impacto**. No hay inmunidad general ni restauración del bloque; no se extiende a saltos voluntarios o a otras clases de daño. |

**Antecedente técnico (antes de integrarlo en la candidata):** la regla de premios y huecos se ensayó en [el cambio de minería en desarrollo](https://drive.google.com/file/d/1U-E5dHmRF-uUkpai0PvVRBxBukN0taVM/view), sin tocar la alfa ni sus respaldos. Dos extracciones de una misma veta de termoxita: 5 y 5; tras gastar 2, cerrar, reabrir y mezclar lotes repetidos quedó **3 / 5 / 0** (tercer piloto tardío). Tres vistas obtuvieron una matriz física idéntica, con una galería transitable. Perfiles aislados y puente simulado; el arnés preparó la llegada al planeta. Ese ensayo aislado no probaba embarque, rumbos o caída; la prueba posterior, ya sobre el XDC completo, está en el acta de Travesía compartida.

**Prueba de aceptación propuesta:** dos pilotos salen de D0 en sus respectivas naves. Uno mejora su EVA y esa compra no altera el equipo ni el saldo del otro. Uno abandona el mismo adjunto a mitad de un salto RI-01; el otro abre un túnel sin conexión, cierra, vuelve a abrir, consigue enviar el cambio y sale. El primero regresa solo, termina su salto desde el punto guardado con un solo débito y, al visitar el planeta, atraviesa el túnel con las colisiones reales. Invertir el papel del creador no cambia el resultado. Separar esta prueba de una prueba en dos clientes reales de mensajería.

## Decisiones de Travesía compartida confirmadas por el autor

| Tema | Regla vigente |
|---|---|
| `ultimo` · Rumbos | Una invitación persistente por piloto para todo el grupo, con estrella y cuerpo. Marcarla es privado. No se inicia ni se paga el viaje. |
| `reserva` · Instalaciones concurrentes | Al **confirmar** se compromete un N-01. Ante competencia no hay vivienda definitiva ni caducidad. Sólo el fundador acordado gasta su kit. Se devuelve el resto incluso más tarde; la mochila llena aplaza, no descarta, la devolución. |
| `vueltas` · Acuerdo | Cada reclamante emite **un voto firme por vuelta**, en la ficha del Atlas. Si constan elecciones distintas se repite la votación sin volver a reservar kits. Unanimidad sin acta ni firma posterior. El reloj, el creador y el orden de llegada no desempatan. Esto no modifica las reglas del **origen de la expedición**. |
| `tambien_lunas` · Titular y visita | Un fundador por planeta **o luna**, independiente de los demás cuerpos. Todos pueden entrar y recorrer el N-01; sólo el fundador usa su almacén y cambia la placa. Leer el fundador en el Atlas no concede visita personal. |
| `pilotes` · Terreno | Si otro piloto ya conocía la instalación, no puede perforar sus cimientos. Un túnel paralelo excavado sin saberlo no se rellena al llegar la casa. El hábitat conserva posición y acceso con soportes propios. |
| `finalistas` · Instalación que llega tras el acuerdo | Votan el fundador acordado y quienes todavía reclaman. Quien cedió no compromete otro kit. Un reclamante ausente no pierde su lugar por tiempo. |
| `umbral` · Interior en disputa | Una EVA que estaba dentro reaparece junto a la puerta, no bajo el edificio ni en su almacén. El dueño que cede recupera su contenido privado en la mochila cuando tenga sitio. |
| `acotar` · Límite del mundo común | Enemigos, guardianes, botín no minero, vegetación y simulación de líquidos siguen siendo locales. Sin daño entre pilotos. No aplicar el doble premio minero a los cofres. |
| `candidata` · Entrega | XDC y proyecto de **1.0.0-alpha.2**, originalmente locales y ahora [archivados por separado](https://drive.google.com/drive/folders/1JwqR5u3rHaP_Ske6QvLE3me_0B3O_XrO), no oficiales. Se prueba abriendo una única copia enviada en **otro mensaje**. No sustituir alpha.1 ni su respaldo. |

**Indicador del mapa:** la disponibilidad del directo no es la de la cola duradera. Se muestra cuántas excavaciones faltan por compartir, sin interrumpir cada golpe. Cero indica que el mensajero las anotó en el historial conocido, no una confirmación de recepción en los demás dispositivos.

**Implementación y ensayos:** [registro personal y protocolos](voyager/docs/MULTIJUGADOR-1.0.md) · [viaje con los papeles de creación invertidos, terreno y acuerdos](voyager/docs/VERIFICACION-TRAVESIA.md). No se deshace el mundo al leer un regreso, ni se usa la ranura de Individual como partida de la tripulación.

## Antes de la alfa: comprobación sobre el XDC pre-1.0.8

Se abrió el XDC **pre-1.0.8 sin modificar** en dos perfiles aislados, Chromium con teclado y WebKit con controles táctiles. Un arnés de pruebas suministró a ambos la semilla `123456789` y un inicio preparado a pie en `G00/S0/D0`.

- Los perfiles generaron la misma estación **COBRE-29**. El primero entró al vestíbulo H0, guardó y recargó; retomó su posición `x=195` en H0 mientras el otro seguía en D0.
- Cada uno embarcó y pilotó hasta **HELIRA-307** (`G00/P3`). Los **67.392 bloques** (288 × 234) tenían idéntico contenido en ambos motores. SHA-256 inicial de la matriz: `83f23b923134dc2839672365bc9d7a1627a7c15daf4f0f1219405b7a59506748`.
- El arnés excavó tres casillas en el primer motor y trasladó las tres coordenadas al segundo, que las recibió **dos veces**. Ambos acabaron con tres huecos físicos, no seis; las matrices completas volvieron a coincidir (`87f9b90474bd3c84de48508a7541873b05d6b841d9cec617fe78abffeafcf195`). No hubo errores JavaScript.

**Límite de la prueba:** el traslado fue manual por el arnés, sin canal de red ni avatares remotos. Verifica que se pueden reutilizar el muelle, el guardado y la geometría de esta edición; **no** el transporte. Las pruebas posteriores del transporte de la alfa están documentadas en [Punto de encuentro](voyager/docs/PUNTO-DE-ENCUENTRO.md).

## Prueba pendiente

Para 1.0, comprobad en dos dispositivos el [circuito de la broca, la mochila y el muelle](voyager/docs/PRUEBAS-1.0.md).

Para la Alfa 6, comprobad en el mismo mensaje de un grupo real los [avisos, el resumen al volver y el silencio por dispositivo](voyager/docs/PRUEBAS-ALFA-6.md).

Para la Alfa 5, la [lista de aceptación del chat Personal](voyager/docs/PRUEBAS-ALFA-5.md#aceptación-pendiente-en-delta-chat-real) distingue las pruebas del navegador de una entrega real. Incluye solicitar a un piloto ausente, verificar el código por otra vía y comprobar en un tercer dispositivo que no aparece el texto privado.

Dos instalaciones reales de Delta Chat deben abrir **el mismo mensaje** y confirmar entrega tras desconexión, reingreso y aplicación de los cambios. No se equipara el puente simulado a una prueba real, ni se presupone almacenamiento común entre mensajes o dispositivos. Los cambios posteriores de reglas o de alcance se consultarán antes de aplicarlos.

**Referencias del transporte:** [2](https://webxdc.org/docs/spec/sendUpdate.html) (límites de envío), [1](https://webxdc.org/docs/spec/joinRealtimeChannel.html) (canal efímero y opcional), [3](https://webxdc.org/docs/shared_state/index.html) (orden de entrega) y [5](https://webxdc.org/docs/faq/storage.html) (recuperación del estado).
