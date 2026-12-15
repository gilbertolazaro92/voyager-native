# Voyager 1.5+ · Amigo o enemigo

Diseño de coordenadas compartidas, relaciones (neutral / amigo / enemigo), facciones, intercambio, robo y derrota.

**Estado al 18 Nov 2026:** la **1.5.0 · coordenadas** (sección 2), la **1.5.1 · relaciones** (sección 3, sólo amistad) y la **1.5.2 · intercambio** (sección 4) están publicadas y verificadas; el resto sigue siendo diseño. Cada entrega se marca abajo cuando se sella, para no confundir lo escrito con lo hecho.

---

## 1. Lo que ya existe y se puede reutilizar

| Pieza | Dónde | Qué aporta |
|---|---|---|
| Hilo privado cifrado | `private_port.js`, `channels_desk.js` | Menú, envío, bloqueo, verificación bilateral. El texto y los adjuntos privados ya viajan por sobres. |
| Poses de radio con posición | `crew_link.js` (estrella, cuerpo, `x`, `y`, `ids` de tiles) | Permite comprobar distancia real entre dos pilotos **en el mismo cuerpo**, sin preguntar. |
| Coste de viaje por bandas | `galaxy.js` (`fare`), `jump_drive.js` (`jumpQuote`) | El cálculo de combustible ya existe y es el mismo para todos. |
| Registro replicado con reclamaciones | colonias 1.1 (`colony_chart.js`, eventos del adjunto) | Mismo patrón para relaciones y facciones: eventos ordenables, sin servidor. |
| Librea de piloto (color + patrón) | `pilot_livery.js` | 16 colores × 6 patrones; sirve tal cual para banderas de facción. |
| Cofres de base | `vestige_chest.js` | Ya tiene permisos y capacidad; el robo es un cambio de regla, no un sistema nuevo. |
| Combate de campo | `field_combat.js` | Guardianes; el PvP necesita las mismas armas pero otra autoridad (abajo). |

**Regla que atraviesa todo el diseño:** el mensajero no es un servidor. Cada afirmación (`estoy a 4 bloques`, `te di`, `soy fundador`) se comprueba en el cliente que la sufre, o no se cree. Nada de `notify`, ni de firmar con apodo, ni de aceptar un `by` como permiso.

---

## 2. Coordenadas en el chat privado · **HECHO en 1.5.0**

Lo que sigue es el diseño; al final de la sección está la lista de lo que efectivamente se implementó, con sus diferencias.

**Menú del hilo privado (☰)**, no botones sueltos en la barra:

```
☰  Personal · Iria
   ┌─────────────────────────────┐
   │ Enviar coordenadas          │
   │ Relación: neutral ▾         │
   │ Bloquear                    │
   └─────────────────────────────┘
```

### Qué se envía

Una **tarjeta**, no texto: estrella, cuerpo, `x`/`y` y la hora del envío. Se envía dentro del sobre privado que ya existe (cifrado, verificado). El receptor la ve como una fila más del hilo:

> **⌖ G00 · P0 · hace 2 min** — «la veta está aquí» · *Ir*

### Qué pasa al pulsarla

1. **En tierra** (`!s.ship.free` o `!p.onGround` en órbita baja, es decir, no en órbita): aviso en el juego — «Sube a la órbita para trazar el rumbo» — sin gastar nada y sin cerrar el chat.
2. **En órbita, mismo sistema:** se abre la carta con el cuerpo ya seleccionado y el coste local calculado con las bandas de siempre (`fare`, `BAND_CHARGE`). Confirmar = viaje normal.
3. **En órbita, otra estrella:** dos tramos, como cualquier viaje: salto (`jumpQuote`, con su `why` real: `range`, `short`, `core`, `closed`) + tramo local. Se muestra el total antes de confirmar.
4. **Sin combustible o sin reactor:** se dice el motivo concreto que ya devuelve `jumpQuote`; no hay viaje gratis ni descuento por venir de un amigo. *(La amistad no abarata el viaje: si abaratase, el combustible dejaría de ser una decisión.)*

**Qué NO hace:** no teletransporta, no mueve la nave, no anota visita, no cambia tu rumbo guardado y **no es un radar**. La tarjeta está fechada («hace 2 min») y nunca dice «está aquí»: es una invitación a un sitio, no una prueba de presencia. La presencia viva sigue siendo el radar de 1.3.

**Límites y abusos:** una tarjeta por mensaje, máximo una cada 20 s por pareja; caducidad visual a los 30 min (el texto se queda, el botón *Ir* se apaga y se puede volver a pedir); un bloqueado no recibe ni envía tarjetas. Si el destino está en una facción enemiga, la tarjeta lo advierte («territorio enemigo»), porque con robo y PvP activos una invitación también puede ser una emboscada.

### Lo implementado en 1.5.0

| Diseño | En el código |
|---|---|
| Tarjeta estrella + cuerpo + `x`/`y` + hora | `place_card.js` · `placeCard(s)` → `{star, body, x, y, at}`; `x`/`y` con un decimal, `at` en milésimas de minuto (entero, `< 2^48`). |
| Dentro del sobre privado | Operación `place` de `private_port.js`: `mine, theirs, star, body, x, y, at[, text]`. Ids de piloto `/^[A-Za-z0-9]{1,12}$/`, `|x|,|y| < 1e7`, `text` ≤ 60. Se rechaza si el hilo no está verificado. |
| Menú ☰ | `<details class="pm-menu">` con `summary` «Opciones del contacto»; dentro, «Enviar coordenadas» y «Bloquear». El estado (verificado / bloqueado / pendiente) sigue a la vista arriba. |
| Botón *Ir* con la carta de siempre | «Ir con la Alondra» llama a `useCard(card)`: mismo sistema → `empezarViaje(body)`; otra estrella → atlas con esa estrella ya elegida y validación por `planCard(..., jumpQuote(...))`. |
| En tierra no hay rumbo | `planCard` → `{ok:false, why:'orbit'}`; sólo un toast: «Sube a la órbita para trazar el rumbo.» No se abre mapa ni se gasta. |
| Caducidad 30 min, una cada 20 s | `CARD = {gap: 20000, fresh: 1800000, text: 60}`; `cardState(c, now)` → `fresh` / `stale`; la fila pasa a «Caducada» y el servidor rechaza el segundo envío con `private-state`. |
| No es un radar | `cardLabel` dice «G00 · P1 · hace 2 min», nunca «está aquí». El radar de 1.3 sigue siendo la única presencia viva. |
| Bloqueado | Un contacto bloqueado no envía ni recibe `place`: el hilo ni siquiera se abre. |
| Cuerpo estación sin tarjeta | Corregido sobre el diseño: de pie en un muelle **no** hay tarjeta (`c.kind === 'estacion'`), porque una tarjeta a la estación no tiene sentido de viaje. |
| Aviso de territorio enemigo | **Pendiente**: llega con 1.5.4 (cofres), cuando exista territorio enemigo que advertir. |

**Corrección de diseño encontrada al probar:** la condición «en órbita» del diseño (`!s.ship.free`) era errónea. Despegado y en vuelo, `free` es `false`, así que el botón se habría apagado justo cuando el jugador sí está en órbita. La condición real es `s.ship.canNavigate` (altura ≥ `SPACE_ALT`), y `free` no interviene.

**Cómo se prueba:** `test/coordenadas_web.py` (tres pilotos, mensajero de prueba, seis bloques: menú, tarjeta recibida y viaje, en tierra, caducidad, límite de 20 s, bloqueo) y `test/coordenadas.js` (reglas puras, dentro de `npm test`).

---

## 3. Relaciones · **AMISTAD HECHA en 1.5.1; enemistad aplazada a 1.5.4**

Decisiones cerradas: **amistad bilateral** (una propuesta no es amistad hasta el sí del otro), **neutral por defecto** sin ningún acto que lo declare, y **la amistad persiste**: lo que caduca a los 7 días de juego es la propuesta sin responder, no el pacto. La entrega se hizo por los **dos caminos** decididos: sobre del mensajero del adjunto más copia de texto en el grupo para que un tercero pueda atestiguarlo.

**La enemistad queda aplazada a 1.5.4**, junto al robo de cofres que es su primer efecto real: declararla antes sería un botón sin consecuencias. Cuando toque: declaración **unilateral** con efecto mutuo y **reconciliación bilateral** (hacen falta los dos), como estaba decidido.

| Diseño | En el código (1.5.1) |
|---|---|
| Menú ☰ con la relación a la vista | `.pm-rel` encima de «Enviar coordenadas»: neutral / amigos / pide amistad / amistad pedida / caducada. |
| Sólo lo que cambia algo | `relationActions()` decide los botones: con amistad hecha no ofrece ninguno; con propuesta recibida, aceptar y rechazar. |
| Bilateralidad estricta | `relationOf()` empareja la respuesta con el `ask` de la propuesta y exige que el reloj sea posterior; un `yes` suelto no vale. |
| Caducidad | `OFFER_MS` = 7 días de juego, medido con el reloj de la partida; sin reloj (0) nada caduca. |
| Entrega | Sobre `voyager.expedition` con `op:"friend"` (no abre canal nuevo) + anuncio en el grupo. Repetición cada 30 s por el presupuesto de envío. |
| Sin lista pública | El grupo ve cada pacto, no un censo de amigos. |
| Identidad | El libro va por identidad de instalación (`by`), no por clave: cambiar de aparato no rompe la amistad. |

**Neutral es el estado por defecto y no se declara.** Sólo existen dos actos:

| Acto | ¿Necesita al otro? | Efecto |
|---|---|---|
| **Proponer amistad** | Sí: pacto bilateral. Se propone en el hilo privado, el otro acepta o rechaza. | Amistad. Sin amistad no hay intercambio ni facción compartida. |
| **Declarar enemistad** | **No**: se declara. *(Recomendado; ver pregunta 1.)* | Enemistad mutua en sus efectos: ambos pueden robarse cofres y combatir. |
| **Rechazar una propuesta** | — | Se queda en neutral. No hay «tercera» respuesta y no se anuncia al grupo. |

Consecuencias de diseño que propongo:

- **Enemistad no rompe Personal.** Un enemigo no lee tu hilo ni tus sobres; se puede seguir escribiendo o bloquear. La enemistad es una regla de mundo, no un permiso de lectura.
- **Amistad no otorga permisos de colonia.** Fundar, nombrar placas y votar siguen siendo de quien fundó.
- **Sin «te ha declarado enemigo» público.** El afectado lo ve en su propia ficha del otro piloto y en el menú del hilo; el grupo no ve una lista de enemistades. (Una lista pública de rencores es un arma social, no una mecánica.)
- **Reconciliación:** volver a neutral exige que **ambos** lo acepten; si no, la enemistad sigue. Salir de una facción como enemigo (punto 5) no puede deshacerse en solitario.
- **Transporte y orden:** cada cambio es un evento del adjunto con `origin` (identidad opaca de la instalación) y contador monótono; se resuelve por **último evento válido por pareja**, con desempate estable por contador y luego por identidad. Los eventos repetidos o anteriores se descartan, como en las colonias. El estado se puede reconstruir desde cero y se puede leer sin conexión.

---

## 4. Aliados: intercambio a distancia corta (≤ 5 bloques) · **HECHO en 1.5.2**

Decisiones cerradas: distancia real ≤ 5 bloques, medida en el cliente que **recibe**; entregar exige amistad o misma facción; el «dar a un neutral» queda fuera por ahora.

No hay «enviar objeto» a distancia: **hay entrega en mano**, y se verifica.

1. El dador abre **Mochila → Entregar** con el aliado seleccionado (sólo aparece si la relación es amistad o misma facción) y elige objeto o créditos.
2. El receptor recibe una propuesta con el remitente, el objeto y su **propia** comprobación de distancia: su cliente mira la pose del dador (misma estrella, mismo cuerpo, distancia ≤ 5 bloques). Si no se cumple, la propuesta caduca sin mover nada.
3. Acepta → se escribe un único evento de cesión (dador, receptor, objeto, contador). El objeto sale de un inventario y entra en el otro **una vez**: un evento repetido no duplica.
4. Si al receptor no le cabe, no se acepta a medias: se le dice qué falta de espacio y el objeto sigue en el dador.

**Por qué así:** si la distancia la afirmara el dador, se podría «entregar» desde otra estrella. Las poses de radio ya dan la distancia real y las dos partes la ven. Créditos: se transfieren como número con el mismo evento, con el mismo control de cercanía.

**Cómo quedó en 1.5.2** (cuatro decisiones del autor, cerradas al implementar):

| Duda | Decisión |
|---|---|
| Cuánto se entrega | **La pila entera** del hueco, sin selector de cantidad. En créditos sí hay importe (de uno en uno), porque es un número y no un hueco. |
| Créditos | **Entran en 1.5.2**, con botón propio en la mochila y el mismo control de ≤ 5 bloques. |
| Si el dador se aleja | **La oferta se retira** en los dos lados. Lo decide el dador con su propia pose (la del receptor es una copia por radio y puede ir con retraso); se anuncia con un «dejar pasar», así que no queda oferta fantasma ni revive al reemitirse. Quien recibe vuelve a medir al aceptar: si ya no llega, `trade-far`. |
| Si el «sí» se pierde | **Nada se descuenta.** El dador sólo resta cuando consta la respuesta `take`; el receptor aplica lo recibido una sola vez por marca. Puede quedar un hueco sin cerrar, pero nunca se destruye ni se duplica nada. |

**Recomendación extra:** que el intercambio funcione también con **neutrales** que acepten en el momento sería más amable socialmente, pero abre la puerta a cuentas mula. Propongo exigir amistad o facción, y dejar el «dar a un neutral» para más adelante si lo pides.

---

## 5. Facciones · **DECIDIDO, se implementa en 1.5.3**

Decisiones cerradas: **capitán único** que invita; para cambiar de capitán, **moción de confianza de 2/3** con plazo acotado; el capitán puede expulsar avisando a todos los miembros; nombre y bandera (color + patrón) **al azar**; al salir se elige **neutral o enemigo** (y enemigo convierte en enemigos a todos los miembros); los **rangos** son etiqueta visible delante del nombre; el territorio es la **unión de las bases** de los miembros y puede ser no contiguo. El botón de Pausa del multijugador queda **desactivado con su motivo** hasta pertenecer a una facción.

### Formación

- **Mínimo 3** miembros con amistad previa entre ellos (cada par debe tener su pacto: no se puede arrastrar a un desconocido a una facción).
- La facción nace con un evento fundacional: nombre, bandera, y la lista inicial. Los tres firman con su identidad de instalación, no con su apodo.
- **Tope recomendado: 8 miembros.** Más allá, el registro crece en cada evento y el territorio deja de leerse. (Se puede subir, pero conviene decidirlo ahora.)

### Bandera, nombre y colores

- Nombre: 3–18 caracteres, mismo filtro que las placas de colonia (`nfc`, sin caracteres de control ni direccionales).
- Bandera: **color + patrón asignados al azar** en la fundación, con las 16 libreas × 6 patrones que ya existen. Al azar para que nadie monopolice «el rojo con rombo» y para que la bandera no sea una identidad elegida a posteriori; el nombre sí es libre.
- Mientras perteneces a la facción, **tu librea de piloto pasa a ser la de la facción** (misma pintura en la pose, la etiqueta y los mapas). Al salir, recuperas tu librea personal, que nunca se borra.
- **Pantalla de facción** (nombre, bandera, miembros, rangos, territorio): botón en **Pausa** del multijugador, **desactivado con su motivo** hasta que perteneces a una. Reutiliza el patrón de los paneles de Pausa que ya existen (`<dialog>`), no una pantalla nueva de cero.

### Territorio

- El área de la facción es **la unión de las bases fundadas por sus miembros** mientras pertenecen a ella; puede ser no contigua. No se pinta un polígono continuo: se marcan las bases y su radio (el mismo criterio que ya usa el mapa para las colonias).
- Al salir un miembro, **su base deja de contar** para la facción (con su placa intacta: la colonia sigue siendo suya). Si vuelve, vuelve a contar. Regla simple y sin estado oculto.
- El territorio no bloquea el paso, no impide aterrizar y no da bonus de combate en esta entrega. Marca pertenencia y es lo que se usa para decidir qué cofre es «de base enemiga».

### Rangos

- Etiqueta **delante del nombre**, 2–12 caracteres, elegida por cada jugador; visible en el rótulo del piloto, en la lista de activos y en la ficha de facción. No concede permisos por sí misma: es texto. (Si algún día un rango manda algo, será un rol aparte, no la etiqueta.)

### Salir

- **Como neutral:** dejas la facción; tus bases salen del territorio; nadie se vuelve enemigo.
- **Como enemigo:** sales y **todos los miembros actuales pasan a enemigos tuyos y tú de ellos**. Es una decisión deliberada, con confirmación explícita («esto no se deshace solo»).

---

## 6. Añadir y expulsar miembros (la pregunta)

Cinco opciones reales, con lo que cuestan y lo que evitan. Todas comparten dos reglas: **nadie entra sin aceptar** y **toda salida o expulsión queda escrita** con quién y cuándo.

| | Cómo entra | Quién expulsa | Riesgo | Encaje con el juego |
|---|---|---|---|---|
| **A · Capitán único** | El capitán invita; el invitado acepta | El capitán | Un capitán ausente congela la facción; tiranía fácil | Muy simple de probar; encaja con «fundador» de colonias |
| **B · Capitán + oficiales** | Capitán u oficial invitan | Capitán u oficial (no a un igual) | Dos niveles que explicar | Medio |
| **C · Consejo (voto)** | Cualquier miembro invita, entra al aceptar | Voto: mayoría simple | Votos que nunca cierran si faltan miembros | Bueno para grupos grandes, malo con gente desconectada |
| **D · Puerta abierta** | Cualquier miembro invita | Voto de 2/3 | Entra cualquiera con un amigo; expulsar es lento | Social, pero deja la facción indefensa |
| **E · Capitán con moción** | Capitán (o quien él nombre) invita | Capitán expulsa **con aviso a todos**; los miembros pueden abrir una **moción de confianza** para cambiar de capitán con 2/3 de los miembros, resuelta cuando llegan los votos o al vencer el plazo | Hay que explicar dos mecanismos | **El que recomiendo** |

**Recomendación: E, en versión ligera.**

1. La fundación crea **un capitán**: el fundador que envió el evento inicial (identidad de instalación, no apodo).
2. **Invitación:** el capitán invita desde la pantalla de facción (o desde el hilo privado). El invitado ve la propuesta en Pausa → Facción; **acepta o rechaza**; si no contesta, caduca a los 3 días de juego y no pasa nada.
3. **Expulsión:** el capitán expulsa; se escribe un evento con motivo libre corto y **todos los miembros lo ven** en el registro de la facción («Nora expulsó a Leo · 18 Nov»). El expulsado elige neutral o enemigo, como cualquiera que se va.
4. **Moción (hecha en 1.5.4):** cualquier miembro la abre y **se vota a un candidato**; se resuelve con 2/3 de los miembros actuales, contando el voto **vigente** de cada uno. Los votos se acumulan sin bloquear el juego. Si en 7 días no hay 2/3, caduca y no se repite hasta pasados 7 días más. **El capitán saliente sigue siendo miembro** con su rango y sus bases (decisión del autor): perder una votación no es una falta.
5. **Nadie puede ser expulsado ni ascendido por un evento repetido o de otro adjunto:** mismo control `origin` + `seed` que el resto.
6. **Protección mínima:** el capitán no puede expulsar a alguien que está desconectado **y** cuyo último evento fue una cesión de objetos pendiente (evita que te quiten lo dado). Y el capitán no puede expulsarse a sí mismo: para eso está la moción.

**Por qué no C o D:** el juego no tiene servidor ni reloj común; los votos que «esperan» a desconectados son la fuente clásica de facciones zombis. La moción con plazo acotado es el único mecanismo de voto que se puede cerrar siempre.

**Alternativa si prefieres cero política:** A puro (capitán único) y la moción se pospone a una entrega posterior. Es la mitad de código y de pruebas.

---

## 7. Enemigos

**En esta tanda sólo se implementa el robo de cofres (1.5.5).** El combate entre jugadores y la derrota quedan diseñados aquí pero **no se programan**; se retomarán en otra serie.

### Robar cofres de bases enemigas

- Sólo cofres que estén dentro del radio de una base de una facción **enemiga** (o de un jugador enemigo declarado). Un cofre en suelo neutral, o de un neutral, no se abre.
- **El armario personal de una base ajena no se fuerza**: su contenido sólo se carga en el cliente de su dueño, así que el botín no está en tu máquina. Los cofres de ruinas sí, porque se derivan de la semilla del sistema.
- Abrir un cofre enemigo **no es instantáneo**: 3 s de fuerza bruta con la Screw-It-All, con ruido visible en la pantalla del dueño si está allí. Se puede interrumpir.
- El dueño recibe un aviso **en su juego** cuando vuelve («Cofre forzado en COSTA NORTE»), con hora y autor si consta. Nada de notificaciones del mensajero.
- Lo robado sale del cofre y entra en la mochila con las reglas de capacidad de siempre; si no cabe, se queda en el suelo del cofre y se puede volver.

### Combate entre jugadores y derrota

- **Autoridad:** el daño lo cuenta **quien lo recibe**. El tirador envía el disparo (posición, dirección, arma); el cliente del otro decide si le alcanza y aplica el daño sobre su propia salud. Es la única forma honesta sin servidor: si el daño lo decidiera el tirador, cualquiera podría «matar» a cualquiera desde su casa. Consecuencia asumida: un cliente modificado puede **negarse** a morir; no se puede impedir, y conviene decirlo en la guía.
- **Alcance del combate:** a pie, en el mismo cuerpo y con la misma arma de campo. **No** en vuelo ni con Alcaudón en esta entrega (ver pregunta 3).
- **Derrota:** salud a cero → evento de derrota. El derrotado:
  1. **entrega la mitad** de lo que lleva: mitad de cada pila de objetos (redondeo hacia abajo, mínimo 1 por pila que tenga más de 1), mitad de créditos, y **nunca** los objetos marcados como favoritos ni el equipo instalado en el traje o la nave;
  2. aparece **con su Alondra en la estación solar del sistema donde cayó** (misma posición que un atraque normal, sin gasto de combustible por el remolque);
  3. conserva expedición, progreso, colonias, facción, relaciones y claves de Personal. No pierde partida.
- **Límites anti-abuso:** 10 minutos de inmunidad tras una derrota; no se puede saquear a quien ya cayó (el botín lo entrega el juego, no el cadáver); el que cae en su propia base no pierde créditos (sólo objetos), para que perder no sea una quiebra.
- **Si el botín no cabe** en el vencedor: cae al suelo en un contenedor de restos junto al derrotado, con caducidad de 30 min de juego. No se destruye por falta de espacio (sería trivial negar la recompensa).

---

## 8. Orden decidido: todo dentro de la serie 1.5

Una sola serie, una entrega por vez, avanzando el último dígito. Nada de saltar a 1.6: cada paso es pequeño, se sella y se sube por separado.

| Versión | Contenido | Estado |
|---|---|---|
| **1.5.0 · Menú del hilo y coordenadas** | Menú ☰, tarjeta de coordenadas, viaje con coste real, aviso de «sube a órbita» | **Publicada.** 15 suites de navegador, sintaxis y 513 comprobaciones de lógica, todo verde; `coordenadas_web` y `coordenadas.js` incluidos. |
| **1.5.1 · Relaciones** | Amistad bilateral, neutral por defecto, propuesta que caduca; enemistad aplazada a 1.5.4 | **Publicada.** 16 suites de navegador y 527 comprobaciones de lógica, todo verde. |
| **1.5.2 · Intercambio entre aliados** | Entrega a ≤ 5 bloques con comprobación bilateral, objetos y créditos; estrena el evento de cesión. Con la amistad de 1.5.1 ya hay a quién entregar. | **Publicada.** Pila entera, créditos con importe, la oferta se retira si el dador se aleja y no revive; 17 suites. |
| **1.5.3 · Facciones** | Fundación ≥ 3, bandera aleatoria, capitán único, invitación, expulsión con destierro, rangos y librea, pantalla en Pausa | **Publicada.** 18 suites de navegador y 553 comprobaciones de lógica, todo verde. La **partición** dejó aquí lo de gobernar el grupo; la moción 2/3 y el territorio pasaron a 1.5.4. |
| **1.5.4 · Moción y territorio** | Moción de dos tercios a un candidato (7 días para votar, 7 de bloqueo si caduca; el saliente sigue siendo miembro) y territorio como unión de las colonias fundadas por los miembros: no contiguo, sin bloqueo ni bonus | **Publicada.** 19 suites de navegador y 563 comprobaciones de lógica, todo verde. |
| **1.5.5 · Enemistad y cofres enemigos** | Declarar enemistad (unilateral, efecto mutuo), reconciliación bilateral, forzar cofres enemigos y aviso al dueño; la facción declara por moción de 2/3 y un conflicto interno se vota en cuatro opciones | **Publicada.** Última de la serie. 20 suites de navegador y 577 comprobaciones de lógica, todo verde. El armario personal de una base ajena queda fuera y el motivo está escrito: su contenido sólo existe en el cliente de su dueño. |
| ~~PvP y derrota~~ | Combate a pie, mitad del inventario, reaparición en la estación solar | **Fuera de esta tanda**, por decisión tuya. El diseño queda escrito en la sección 7 para cuando toque. |

El motivo del orden no cambia: la cesión de objetos (1.5.2) es la primitiva que el robo (1.5.4) reutiliza, y las facciones (1.5.3) necesitan amistades ya existentes.

Cada versión lleva su arnés de navegador y su entrada de lógica, como 1.2–1.4, y una guía ES/EN. Ninguna activa funciones de la siguiente.

---

## 9. Riesgos que conviene aceptar por escrito

1. **Sin servidor no hay árbitro.** El PvP depende de que el otro cliente acepte el golpe. Se puede documentar, no arreglar.
2. **El registro crece.** Cada relación, invitación, expulsión y cesión es un evento del adjunto. Sin tope de miembros (decisión del autor) el libro no puede podar: con grupos grandes, el reenvío de 30 s crece sin freno. Aceptado por ahora; si aparece en partidas largas, el tope se revisa en 1.5.4.
3. **Enemistad + coordenadas = trampas.** Alguien puede invitarte a un sitio donde le esperan tres. Es juego, pero la tarjeta debe decir siempre quién la manda y cuándo, para que la decisión sea informada.
4. **El territorio es unión de bases, no fronteras.** Se puede rodear una base enemiga con las propias para «cercarla»; no lo impido en 1.8, pero conviene saberlo.
5. **Privacidad:** ni las relaciones ni las facciones revelan el contenido de Personal. Un enemigo no ve tus mensajes; un aliado tampoco.

---

## 10. Preguntas abiertas

Están resumidas en la consulta que acompaña a este documento (4 decisiones). Además, para más adelante y sin bloquear:

- ¿Los neutrales pueden recibir objetos de un aliado sin ser amigos? (Recomiendo que no, por cuentas mula.)
- ~~¿La expulsión debe costar algo?~~ **Resuelto en 1.5.3:** quien es expulsado no puede volver a esa facción en 3 días de juego, y se avisa al expulsar.
- ¿Un enemigo puede seguir usando tus coordenadas antiguas del hilo? (Recomiendo que la tarjeta se apague al declararse la enemistad: el botón *Ir* se desactiva, el texto queda.)
