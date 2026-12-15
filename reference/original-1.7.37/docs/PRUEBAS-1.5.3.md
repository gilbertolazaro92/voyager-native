# Voyager 1.5.3 · Facciones: fundar, invitar, expulsar

**Paquete:** `voyager-1.5.3.xdc` (706 509 B, SHA-256 `568ae0234d2624d38b4b26b0aa2dc80419b9ccf3f92ae63ac482096396b2b9ca`); proyecto editable (16 555 328 B, SHA-256 `bb67a64d8d079cc3e76da25bee9fb1195d0ae14bf2805cbb3dbe6bdc3511d047`). Manifiesto `1.5.3`, nombre de adjunto **Voyager: 1.5** (la serie no cambia de nombre). Sin cambios en el esquema de guardados: 1.5.2, 1.5.1, 1.5.0 y 1.1.0 las siguen leyendo. El libro nuevo (`voyager.factions.v1/<identidad>`) es aditivo y no toca nada anterior.

## Lo que trae

| Pieza | Qué hace | Dónde |
|---|---|---|
| **Fundar** | Con **dos amistades ya hechas** (no dos invitaciones) el piloto funda una facción: nombre de **3 a 18** caracteres con el mismo filtro que las placas, y **bandera sorteada** —color de 16 y patrón de 6— en el momento de fundar. Se sortea para que nadie monopolice «el rojo con rombo». | `faction_log.js` → `factionName`, `rollFlag`; `faction_desk.js` → modo `found` |
| **En formación** | Fundar **no** es tener facción: queda en formación hasta que **tres miembros han aceptado**. Mientras tanto no hay librea de facción ni territorio, y la pantalla lo dice. | `faction_log.js` → `MIN_MEMBERS`, `formed` |
| **Capitán único** | El que funda es el capitán y el único que invita, expulsa y cancela. Un miembro que lo intente recibe `faction-captain`. | `faction_port.js` → `act`; `faction_log.js` → `factionEvent` |
| **Invitación** | Se manda a un **amigo** y caduca a los **3 días de juego**. Sólo cuenta el sí del invitado, y ese sí va atado al reloj de la invitación (`ask`): un sí suelto no vale. | `faction_log.js` → `INVITE_MS`, `factionEvent` |
| **Expulsión** | El capitán expulsa con **motivo corto** y el anuncio va al grupo con los nombres. El expulsado queda **desterrado de esa facción 3 días de juego**: no puede volver aunque lo inviten, y el capitán ve el motivo `faction-exiled` en vez de un botón que no hace nada. | `faction_log.js` → `EXILE_MS`; `faction_port.js` → `act` |
| **Topes de la expulsión** | El capitán no puede expulsarse a sí mismo (`faction-self`) ni expulsar a quien tiene una **entrega en mano abierta** (`faction-pending`). | `faction_port.js` → `act("expel")` |
| **Rangos** | Etiqueta de **2 a 12** caracteres delante del nombre en el diario, la radio y el menú. **No da permisos**: no cambia quién invita ni quién expulsa. | `faction_log.js` → `factionRank`; `flight_radio.js` → `tag` |
| **Librea** | Mientras perteneces a una facción **fundada**, traje, nave y etiquetas llevan el color y el patrón de la bandera; al salir recuperas la tuya. Se **deduce** de la pertenencia y nunca se guarda. Viaja en la pose de radio (`lh`/`lm`/`ls`) para que los demás te vean igual, con la misma semilla: sin ella el mismo color salía con otro tono. | `faction_port.js` → `livery`, `liverySeed`; `pilot_livery.js` → `liveryOf`; `flight_radio.js` |
| **Pantalla en Pausa** | «Facciones» en el menú de Pausa multijugador, con `<dialog>` como los demás paneles: bandera, miembros, capitán y **sólo los botones que se pueden usar**. Sin facción el botón se **ve desactivado con su motivo** («Funda una facción primero» / «Desterrado de una facción»). | `faction_desk.js`; `panel_ink.js` → `actionKey` (rama `off`); `hud.js` → `renderPause` |
| **Hilo privado** | Bajo la relación del contacto: facción y rango, o «Desterrado de …» si lo echaron de la tuya. El capitán tiene ahí «Invitar a mi facción», desactivado **con su motivo** cuando no se puede. | `channels_desk.js` → `factionLine`; `faction_port.js` → `canInvite`, `factionLine` |
| **Sin texto libre en el grupo** | Los sucesos viajan **fuera** del cifrado, como los de amistad: identidad de instalación, acto y reloj. El anuncio del grupo lleva los nombres, nada más; el nombre de facción y el rango son texto visible, no secreto. | `faction_log.js` → `factionNews`; `faction_port.js` → `deliver` |
| **Nada se repite** | Cada evento lleva `origin` + `seed` y se rechaza repetido o de otro adjunto; el reenvío de los 30 s **no reanuncia** (`deliver(..., false)`). | `faction_log.js` → `factionEvent`; `faction_port.js` → `resend` |

**Lo que no trae (a propósito):** moción de censura de dos tercios y territorio (1.5.4); enemistad declarada y cofres enemigos (1.5.5); ningún permiso ligado al rango; **nada de PvP**, aplazado indefinidamente.

## Las cuatro decisiones de diseño

Se preguntaron antes de implementar, y así quedaron:

| Duda | Decisión |
|---|---|
| Alcance | **Partirlo en dos entregas**: 1.5.3 fundar, invitar, expulsar, rangos, librea y pantalla; 1.5.4 moción y territorio. |
| Tope de miembros | **Sin tope.** |
| Volver tras ser expulsado | **3 días de juego** sin poder entrar en esa facción, y se avisa al expulsar. |
| Librea | **La de la facción sustituye la tuya** mientras perteneces, y se recupera al salir. |

## Lo que la prueba encontró

Siete cosas que no eran como parecían:

1. **La fundación se perdía al validarla** porque `factionEvent` se llamaba con `fid` vacío y devolvía `null`: el `clock` y el `factionId` se calculan ahora **antes** de validar.
2. **El invitado recibía la invitación sin la fundación** y `put` la tiraba. La fundación viaja como `packet.found` y la invitación como `packet.invite` en el mismo sobre, y el invitado devuelve **las dos** en su `join`.
3. **Los anuncios salían sin nombre** («Mar ha fundado la facción una facción»): faltaba pasar el nombre al `deliver` de la fundación.
4. **El reenvío de los 30 s repetía el anuncio**: `resend()` llama ahora a `deliver(..., false)`.
5. **La semilla de la librea no viajaba**, así que el receptor reconstruía el mismo color y patrón con otro tono. Ahora la pose lleva `ls` y sólo se anuncia la librea **de facción**: la personal se sigue derivando de la identidad.
6. **Al salir, la librea se quedaba pegada**: la caché la devolvía y nadie la reaplicaba. `leave` y `afterJoin` llaman a `applyLivery()`. La aserción correcta es `livery() === null`, no `paint` — `paint` puede seguir devolviendo la personal.
7. **La pantalla se comía lo que acababas de crear**: tras fundar caía en la lista de invitaciones y escondía la bandera. Ahora vuelve al estado, con la bandera, la lista y los botones.

## Cómo se prueba

- **`test/facciones.js`** (dentro de `npm test`, 16 casos): nombre y rango con sus límites, la bandera sorteada en rango, la fundación que necesita tres, el capitán único, la invitación que caduca a los 3 días, el destierro que impide volver, el rango que no da permisos, el evento repetido o de otro adjunto que no cuenta y los textos del anuncio.
- **`test/facciones_web.py`** (tres pilotos, radio viva, capturas): sin amigos no se funda **y se dice**; con dos síes la facción nace en formación; el botón de Pausa está desactivado **con su motivo** hasta pertenecer a una; aceptar no es pertenecer mientras falte uno; la librea de facción sustituye a la personal **y se ve igual** en la pantalla del otro; el rango se pinta delante del nombre sin dar permisos; el no-capitán es rechazado; la expulsión destierra 3 días y el botón de invitar del hilo lo dice; al salir vuelve la librea personal; y los anuncios de facción del grupo se dicen **una sola vez**.

```
1.5.3 · facciones: sin dos amigos no se funda y se dice, la facción nace en formación y
necesita el sí de dos, el botón de Pausa está desactivado con su motivo hasta pertenecer a
una, sólo el capitán invita y expulsa, el rango se pinta delante del nombre sin dar
permisos, la expulsión destierra 3 días de juego, la librea de facción sustituye a la
personal y desaparece al salir; 0 errores.
```

## Regresión completa

`python3 scripts/verificar_1_5.py`: **18 suites de navegador** (facciones incluida), **sintaxis** (217 módulos) y **553 comprobaciones de lógica**, con el XDC comprobado entre suites. Todo verde. XDC SHA-256 `568ae0234d2624d38b4b26b0aa2dc80419b9ccf3f92ae63ac482096396b2b9ca`.

- **Franjas** pedía la versión exacta: ahora pide `1.5.3`, y `ajuste_web` la conoce.
- **Intercambio** (1.5.2) sigue verde: la expulsión consulta la entrega abierta pero no la toca.
- **Relaciones** (1.5.1) sigue verde con la fila de facción en el hilo.

## Publicación

Los tres archivos —XDC, proyecto editable y sumas— están en la carpeta oficial **1.5** (`1SPrG26nzcImSdJCaLl_z0doUu9qskbCk`), y su tamaño y SHA-256 figuran en `PROYECTO-ACTIVO.md` y en el `.txt` de sumas: los tres se descargaron de Drive y se cotejaron byte a byte con el sello (`cmp`). Nada borrado.
