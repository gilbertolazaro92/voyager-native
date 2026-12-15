# Voyager 1.5.4 · Moción y territorio

**Paquete:** `voyager-1.5.4.xdc`. Manifiesto `1.5.4`, nombre de adjunto **Voyager: 1.5** (la serie no cambia de nombre). Sin cambios en el esquema de guardados: 1.5.3, 1.5.2, 1.5.1, 1.5.0 y 1.1.0 las siguen leyendo. Los actos nuevos del libro de facciones (`vote`) son aditivos: un libro de 1.5.3 se lee tal cual y estrena moción en cuanto alguien vota.

## Lo que trae

| Pieza | Qué hace | Dónde |
|---|---|---|
| **Moción de confianza** | Cualquier miembro la abre desde Pausa → Facciones y **se propone**, o propone a otro del grupo. Cada miembro vota **a un candidato**; quien reúne **2/3 de los miembros actuales** es capitán desde ese instante. Con tres miembros hacen falta dos votos; con cuatro, tres. | `faction_log.js` → `factionMotions`, `factionMotion`; `faction_port.js` → `voteReason`, `openMotion` |
| **El que pierde no paga** | El capitán saliente **sigue siendo miembro**, conserva su rango y sus bases, y **no** puede ser expulsado por haber perdido: perder una votación no es una falta. | `faction_log.js` → `captainOf`; `faction_desk.js` → `motionBox` |
| **Se cierra sola** | **7 días de juego** para decidir. Sin dos tercios, caduca y la facción no puede abrir otra hasta pasados **otros 7 días**. Nada de urnas abiertas para siempre. | `MOTION_MS`, `MOTION_COOL_MS`, `motionReason` |
| **El voto es tuyo** | Mientras la moción esté abierta se puede cambiar de candidato, votar **en blanco** o pasarse a uno mismo: cuenta el **último voto** de cada miembro, no la suma. Un voto que responde a **otra** moción se rechaza (`faction-motion-stale`) y se dice por qué. | `faction_log.js` → `motionKey`, `factionMotions`; `faction_port.js` → `act("vote")` |
| **Capitán recalculado** | El capitán no es un dato guardado: se deduce de la fundación y de las mociones **ganadas**, en orden de reloj. Por eso todos ven al mismo capitán, y una moción caducada no cambia nada. Quien se va deja de mandar. | `faction_log.js` → `captainOf` |
| **Territorio** | Son las **bases fundadas por los miembros** según el Atlas, en cualquier estrella o cuerpo, muchas y **no contiguas**. Una colonia **en disputa no cuenta**: todavía no es de nadie. Si un miembro **sale**, sus bases salen con él; si **vuelve**, vuelven. No bloquea el paso ni da bonus. | `faction_log.js` → `factionBases`; `faction_port.js` → `bases`, `holds` |
| **En la carta** | Las bases de tu facción llevan un **gallardete** con el color y el patrón de su bandera, al final del rótulo para no tapar el nombre. El rótulo pide el ancho que la marca ocupa: no se pinta fuera de su caja. | `colony_chart.js` → `factionFlag`, `flagMark` |
| **En Pausa** | La pantalla de facción enseña la moción (recuento, lo que falta, tu voto, botones por candidato y «En blanco») y el **territorio** con cuerpo y dueño. | `faction_desk.js` → `motionBox`, `territoryBox` |
| **Sin texto libre** | El voto viaja como los demás actos de facción: fuera del cifrado, con identidad de instalación, acto y reloj. El anuncio del grupo sigue sin texto de nadie. | `faction_log.js` → `factionEvent` |

**Lo que no trae:** enemistad ni cofres enemigos (1.5.5), y **nada de PvP**, aplazado indefinidamente.

## Las cuatro decisiones de diseño

| Duda | Decisión |
|---|---|
| A qué se vota | **A un candidato.** Cualquier miembro abre la moción y puede proponerse; varios candidatos conviven sin lío. |
| El capitán saliente | **Sigue como miembro normal**, con su rango y sus bases. Perdió una votación, no lo echaron. |
| Qué bases cuentan | **Todas las colonias fundadas por los miembros**, estén donde estén. |
| Cómo se ve el territorio | **En el mapa**, con la bandera de la facción en sus bases, y en la pantalla de Pausa. |

## Lo que la prueba encontró

Cinco cosas que no eran como parecían:

1. **El recuento sumaba votos viejos.** Al cambiar de candidato, un miembro contaba dos veces. Ahora cuenta **sólo su voto vigente**: dentro de la misma moción, el más reciente.
2. **Un voto de otra moción se colaba en la nueva.** Cada voto lleva el reloj de la moción a la que responde (`mot`), la misma regla que las invitaciones: un sí suelto no vale.
3. **El capitán era un dato fijo del evento de fundación.** Con moción, tenía que ser una **conclusión**: `captainOf()` recorre fundación y mociones ganadas, y por eso el capitán cambia para todos a la vez y desaparece si se va.
4. **El gallardete se pintaba encima del nombre.** Va al final del rótulo, y el rótulo pide el ancho extra que la marca ocupa; si se pidiera el mismo, la marca se salía de su caja y tapaba al vecino.
5. **Una base fundada en la misma partida no viajaba al resto.** El claim se aplica en el libro del Atlas; en el ensayo se entrega a las otras pantallas como hace el correo, sin inventar un camino nuevo.

## Cómo se prueba

- **`test/mocion.js`** (dentro de `npm test`, 10 casos): el listón de 2/3 con tres y con cuatro miembros, el cambio de capitán sin echar al saliente, el voto vigente, cambiarse a tiempo, la caducidad a los 7 días y el bloqueo de otros 7, el que se va y deja de votar, un voto de otra moción, la confirmación del que ya manda, un capitán que se va y el territorio que sale y vuelve con el miembro.
- **`test/mocion_web.py`** (tres pilotos, capturas): sin colonias el territorio está vacío y lo dice; un miembro abre la moción y su voto es el primero; el capitán no pierde nada hasta los dos tercios; el voto de otra moción se rechaza; dos de tres cambian el capitán **en las tres pantallas**; el saliente sigue dentro, con su rango, y el capitán nuevo es el que invita y expulsa; la pantalla enseña el resultado; la colonia de un miembro cuenta como territorio para todos; la carta la marca con la bandera; y al salir el dueño su base sale del territorio y vuelve al volver él.

```
1.5.4 · moción y territorio: dos de tres cambian el capitán sin echarlo, la moción caduca
a los 7 días de juego, el territorio sale y vuelve con el miembro y la bandera marca sus
bases en la carta; 0 errores.
```

## Regresión completa

`scripts/verificar_1_5.py`: **19 suites de navegador** (moción incluida), **sintaxis** (217 módulos) y **563 comprobaciones de lógica**, con el XDC comprobado entre suites. Todo verde. XDC SHA-256 `9dc908dedad5f5155c731077e3b809896041970eded65bc5dce98144144e7d1f`.

- **Franjas** pide la versión exacta: ahora `1.5.4`, y `ajuste_web` la conoce.
- **Facciones** (1.5.3) sigue verde: la moción no toca la fundación, la invitación ni el destierro.
- **Colonias** sigue verde con el gallardete: el rótulo pide más ancho, no cambia de sitio.
