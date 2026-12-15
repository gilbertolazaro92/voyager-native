# Voyager 1.5.5 · Enemistad declarada y cofres enemigos

**Paquete:** `voyager-1.5.5.xdc`. Manifiesto `1.5.5`, nombre de adjunto **Voyager: 1.5** (la serie no cambia de nombre). **Última entrega de la serie 1.5.** Sin cambios en el esquema de guardados: 1.5.4, 1.5.3, 1.5.2, 1.5.1, 1.5.0 y 1.1.0 las siguen leyendo. Lo nuevo son **libros y actos aditivos**: una partida de 1.5.4 se abre tal cual y estrena enemistad en cuanto alguien declara.

## Lo que trae

| Pieza | Qué hace | Dónde |
|---|---|---|
| **Declarar enemistad** | **Unilateral y de efecto mutuo.** Uno declara desde el menú del contacto y los dos son enemigos desde ese instante: si la víctima pudiera negarse, robar su cofre no tendría consecuencia. | `foe_log.js` → `foeOf`, `foeEvent`; `foe_port.js` → `declare`; `relation_log.js` → `declareFoe` |
| **Rompe la amistad** | No se puede ser amigo y enemigo a la vez. Declarar **corta** la amistad en el mismo acto: el libro de relaciones recibe el **reloj del corte** y deja de ver lo anterior. Con un enemigo no se ofrece amistad ni entrega en mano. | `relation_log.js` → `relationOf(…, cut)`; `friend_book.js` → `of`, `friends`; `friend_port.js` → `cut`, `friendList` |
| **Volver exige a los dos** | Uno **propone la paz** y el otro **acepta**; rechazarla deja las cosas como estaban. Una enemistad rota **no resucita** la amistad anterior: para ser amigos otra vez hay que proponerlo, y ese sí lleva reloj posterior al corte. | `foe_log.js` → `foeOf` (`peace-out` / `peace-in`); `channels_desk.js` → `offerPeace`, `acceptPeace` |
| **Alcanza a la facción** | La facción declara por **moción de dos tercios**, igual que cambia de capitán: cualquier miembro la abre, cada miembro vota, y en **7 días de juego** quien reúne el umbral decide. Ganada, **las bases de todos** los miembros de la otra parte son enemigas. | `faction_log.js` → acto `feud`, `factionView`, `factionTeam`; `foe_log.js` → `feudMotions`, `feudFoes`; `foe_port.js` → `openMotion`, `voteMotion` |
| **Salir no es ser enemigo** | La paz es el estado por defecto, como en las relaciones: dejar la facción **no** vuelve enemigo a nadie. Sólo la declaración abre la guerra. | `faction_log.js` → `leave` |
| **Cofres enemigos** | Sobre el cofre de ruinas que cae dentro de una base enemiga, **mantener la herramienta**: **3 s de juego** de fuerza bruta con barra a la vista. Soltar **interrumpe** y no deja rastro. Al ceder, el cofre se abre **como cualquier otro**: pila a pila, con las reglas de capacidad de siempre, y lo que no quepa se queda dentro. | `foe_siege.js` → `FORCE_SECONDS`, `stepForce`, `forceReason`; `scene_game.js` → `forceTarget`, `forceChest`, `drawForce` |
| **El armario personal no** | El locker de una base ajena **no** se puede forzar, y se dice por qué: su contenido sólo existe en el juego de su dueño, así que prometerlo sería mentir. Los cofres de ruinas se derivan de la semilla del sistema y los ve todo el mundo igual. | `foe_siege.js` (alcance), `vestige_chest.js` → `boxAt` |
| **Aviso al dueño** | Al volver a su juego, el dueño lee **Pausa → Facciones → Cofres forzados**, con la base, el cofre, la **hora de juego** y el **autor** si consta. Nada de notificaciones del mensajero: si el aviso se perdió, no se inventa. | `foe_port.js` → `robbery`, `robberyNews`, `sendRob`; `faction_desk.js` → `robberyBox` |
| **Conflicto interno** | Dos miembros que se declaran enemistad **no se resuelven solos**: la facción vota **cuatro opciones por separado**, cada una con dos tercios —echar a uno, echar al otro, echar a los dos, o que se queden—. Gana lo primero que alcanza el umbral; sin umbral en 7 días, **los dos siguen dentro**. Echar usa el destierro de siempre. | `foe_log.js` → `feudsOf`, `conflictsOf`, `FEUD_KINDS`; `foe_port.js` → `feuds`, `voteFeud`, `exilesFor`; `faction_desk.js` → `conflictBox` |

**Lo que no trae:** **PvP y derrota**, fuera de esta tanda por decisión del autor. El diseño queda escrito en la sección 7 de `docs/DISENO-1.5-FACCIONES.md` para cuando toque.

## Las cinco decisiones de diseño

| Duda | Decisión |
|---|---|
| Qué pasa con la amistad al declarar | **Se rompe en el mismo acto.** No se puede ser amigo y enemigo a la vez; para volver, se propone otra vez. |
| Cómo se vuelve al neutral | **Uno propone y el otro acepta**, con la misma caducidad de 7 días de juego que las propuestas de amistad. |
| Qué cofres se fuerzan | **Sólo los de ruinas** que caigan en una base enemiga. El **armario personal de una base ajena no existe en tu máquina** (su contenido sólo se carga en el cliente de su dueño), así que forzarlo sería prometer un botín que no está. |
| Cuánto te llevas | **El cofre se abre normal**: coges pila a pila lo que quepa, con las reglas de capacidad de siempre; lo que no quepa se queda dentro. |
| Alcance de la enemistad | **Se contagia a toda la facción**: declarada contra un miembro, las bases de todos sus compañeros quedan abiertas. |
| Favoritos en un armario forzado | **También se los llevarían** (decisión tomada antes de recortar el alcance del armario). Hoy no hay armario forzable, así que la regla duerme junto al PvP. |
| Conflicto interno | **Votación de la facción** con cuatro opciones, cada una con dos tercios. |

## Lo que la prueba encontró

Siete cosas que no eran como parecían:

1. **El corte no cortaba nada.** La declaración de enemistad nacía con un reloj **menor** que la amistad que tenía que romper, así que el corte la dejaba pasar. Los tres libros —amistad, facción y enemistad— tienen que compartir una sola línea de tiempo: ahora los tres relojes cuentan todo lo firmado.
2. **La paz resucitaba la amistad.** Al aceptar la paz, la amistad anterior volvía sin decirlo, porque el corte se tomaba de la enemistad **vigente**. El corte es la **última declaración**, haya paz después o no: para ser amigos otra vez hay que proponerlo.
3. **Aceptar la paz, en el módulo puro, sólo valía si la aceptaba quien declaró.** El sí tiene que poder darlo cualquiera de los dos, y basta con que venga de quien no propuso.
4. **Un voto de enemistad se confundía con un voto de capitán.** Los dos usan el acto `vote` del libro de facciones. Ahora el voto de enemistad lleva `feud` con el reloj de su moción, y los dos recuentos no se pisan.
5. **La moción de enemistad nacía con cero votos** si no se contaba el del que la abre. Abrir la moción y votar a favor es el mismo gesto, como en la moción del capitán.
6. **El aviso del cofre no se pintaba para quien no tiene facción**, que es justo quien más lo necesita: el aviso concierne a la **base propia**, no a la pertenencia.
7. **La fuerza bruta no terminaba.** 180 fotogramas de 1/60 no suman 3 justos en coma flotante: el último paso se quedaba a 6·10⁻¹⁵ del umbral. Se compara con holgura, y el tope por paso (0,25 s) impide que un tirón del navegador regale el cofre de golpe.

## Cómo se prueba

- **`test/enemistad.js`** (dentro de `npm test`, 12 casos): declarar unilateral y de efecto mutuo; eventos con basura y «de sí mismo»; la paz con el sí del otro y el rechazo que no cambia nada; el corte de la amistad antes y después; la moción de enemistad de 2/3 con su recuento, el voto que cambia de idea, la caducidad y las declaraciones ganadas; el arrastre a la facción; las cuatro opciones del conflicto interno; los conflictos que sólo son entre miembros; los 3 s de fuerza bruta con interrupción y tope por paso; los cinco motivos de rechazo del cofre, con la distancia medida en el cilindro; los textos en los dos idiomas; el acto `feud` del libro de facciones y la expulsión por conflicto plegada como una expulsión.
- **`test/enemistad_web.py`** (tres pilotos, cuatro capturas): declarar rompe la amistad y no deja ofrecer amistad ni entrega; la paz con dos síes; la amistad de nuevo después de la paz; salir de la facción no vuelve enemigo a nadie; la moción de enemistad se abre **desde el botón** de Pausa → Facciones, con 1 de 2 y el segundo voto del tercero; ganada, la base pasa a `enemyBases()` y su cofre es forzable con la mano encima y no de lejos; el aviso llega **sólo al dueño**, con autor y hora; y el conflicto interno se decide con dos de dos por «que se queden».

```
1.5.5 · enemistad y cofres enemigos: declarar vale en los dos sentidos y rompe la amistad,
volver exige dos síes, salir de la facción no vuelve enemigo a nadie pero su moción de dos
tercios sí abre el cofre de la base, el aviso llega sólo al dueño y el conflicto interno se
decide por votación; 0 errores.
```

## Regresión completa

`scripts/verificar_1_5.py`: **20 suites de navegador** (enemistad incluida), **sintaxis** (220 módulos) y **577 comprobaciones de lógica**, con el XDC comprobado entre suites. Todo verde. XDC SHA-256 `3a3412fd78b5dd370c8d11c101d99c6ea7a6990a2a8f82ab4f4489a94eec34b2`.

- **Franjas** pide la versión exacta: ahora `1.5.5`, y `ajuste_web` la conoce.
- **Moción y territorio** (1.5.4) siguen verdes: la enemistad usa el mismo carril y otra clave, y no toca el recuento del capitán.
- **Relaciones** (1.5.1) siguen verdes: el menú gana «Declarar enemigo» y lo pierde cuando ya son enemigos; con un amigo, lo único que se ofrece es declarar.
- **Facciones** (1.5.3) y **colonias** siguen verdes: el destierro por conflicto se pliega como una expulsión más.

## Capturas

En `docs/capturas/`, serie 65–68: `65-enemistades-faccion`, `66-mocion-enemistad`, `67-conflicto-interno`, `68-cofre-forzado`.
