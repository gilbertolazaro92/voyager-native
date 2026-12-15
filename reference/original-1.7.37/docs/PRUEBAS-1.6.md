# Voyager 1.6 · Fortaleza planetaria — pruebas de la serie

**Cinco entregas, una por vez.** Este documento reúne, en orden, los cinco informes de la serie 1.6, tal como se publicaron: cada uno describe lo que trae su entrega, las respuestas del autor que la cerraron, lo que la prueba encontró y cómo se verifica. Los paquetes siguen en la carpeta oficial de Drive; la edición vigente es la **1.6.4**.

| Versión | Contenido | Estado |
|---|---|---|
| 1.6.0 · Cargador de la herramienta | Sexta rama del taller: 8 → 10 → 12 → 14 disparos | Publicada |
| 1.6.1 · La fortaleza en el Atlas | Al menos una por sistema, nunca el inicio; corona y alerta | Publicada |
| 1.6.2 · Bloqueo orbital | Tres asaltos, escala por mundo, sello y Retirarse | Publicada |
| 1.6.3 · Estación fortaleza por dentro | Abordaje desde la órbita, vigías por sala, cofres propios | Publicada |
| 1.6.4 · Superficie fortaleza | Cupo ×5 por zona, más mazmorras, guarnición que se regenera | **Vigente** |

---
# Voyager 1.6.0 · Cargador de la herramienta

**Paquete:** `voyager-1.6.0.xdc`. Manifiesto `1.6.0`, nombre de adjunto **Voyager: 1.6**. Primera entrega de la serie 1.6, la de las **fortalezas planetarias**, y la única de la serie que no toca ni el mapa ni el combate: sólo el taller, la herramienta y su lectura en el HUD.

**Por qué va primero.** La fortaleza planetaria quintuplica los enemigos de un mundo peligroso y abre una estación interior llena de ellos. Con ocho disparos antes del bloqueo, limpiar una sala así no es difícil: es imposible. El cargador entra antes que la fortaleza porque es su munición, y porque si algo se rompe, se rompe en un sitio pequeño.

## Lo que trae

| Pieza | Qué hace | Dónde |
|---|---|---|
| **Sexta rama del taller** | El banco EVA-01 de B-01 pasa de cinco piezas a seis: **Cargador**, con los mismos tres niveles y los mismos precios 3 / 6 / 9 CR que las demás. | `eva_upgrades.js` → `BRANCHES`, `BRANCH_NAMES`, `CHARGER_STEP`, `SHOT_LIMIT`, `shotLimit` |
| **Más disparos antes del bloqueo** | De **8** de serie a **10, 12 y 14**: dos por nivel. El bloqueo sigue siendo el de siempre (**2 s**) y el ritmo de disparo no cambia (0,18 s): lo que crece es el peine, no la cadencia. | `field_combat.js` → `shotLimit`, `ScrewUnit` (`cap`), `fit` |
| **Instalar no cura** | El calor que llevabas se queda donde estaba. Subir el techo no es un enfriamiento: si estabas a dos disparos del bloqueo, sigues a dos. | `supply_logic.js` → `fitUpgrade` |
| **El HUD cuenta lo real** | Las celdas del selector de herramienta son las del cargador (8, 10, 12 o 14) y el número dice `barras/techo`. El hueco es fijo: si hay más celdas, se estrechan; el resto del HUD no se mueve. | `hud.js` → `selector` |
| **El dibujo del arma no cambia** | La herramienta se dibuja en tres bandas —frío, caliente, bloqueado— sobre ocho unidades. El cargador mueve **cuándo** se alcanza cada banda, no el dibujo. | `field_combat.js` → `appearance` |
| **Rama nueva, ficha vieja** | Una partida de 1.5.5 se abre con el cargador a cero y todo lo demás intacto: la rama es aditiva y el registro de taller la rellena sola. | `eva_upgrades.js` → `workshopRecord` |
| **Cuaderno de equipo al día** | El cuaderno enseña las seis piezas del traje junto a los tres filtros, con el mismo reparto de alto que antes y sin tapar ninguna miniatura a 320, 384 y 480 px. | `gear_panel.js`, `gear_book.js`, `supply_ui.js` |

**Lo que no trae:** nada de la fortaleza. Ni clasificación de planetas, ni bloqueo orbital, ni estación interior, ni enemigos nuevos. Eso son 1.6.1 a 1.6.4, una por una.

## Las cuatro decisiones de diseño

| Duda | Decisión |
|---|---|
| ¿Cuántos disparos más? | **Dos por nivel, con tope en 14.** Ocho de serie se quedan cortos en una fortaleza; catorce dan dos salvas completas antes del bloqueo sin volver la herramienta infinita. |
| ¿Sube también la cadencia o el bloqueo? | **No.** Sólo el peine. El bloqueo de 2 s y el ritmo de 0,18 s son el contrato de siempre y no se negocian con una pieza del taller. |
| ¿Dónde se instala? | **Sexto módulo del banco EVA-01 (B-01)**, no en la armería: es una pieza de la herramienta, y el banco ya tiene la lógica de niveles, precios y cobro. |
| ¿Se puede subir el techo con el arma bloqueada? | **Sí, y no la desbloquea.** El bloqueo se paga con tiempo; la pieza sólo hace que el próximo peine sea más largo. |

## Lo que la prueba encontró

1. **El techo estaba escrito a mano en cuatro sitios.** `8` aparecía en el modelo, en las barras, en el dibujo del arma y en el HUD. Ahora hay una sola fuente (`shotLimit`) y el modelo lleva su `cap`.
2. **El dibujo del arma se rompía con el peine largo.** `appearance` devolvía el calor absoluto, y con techo 14 el arma habría entrado en la banda «caliente» a los cinco disparos en vez de a los nueve. Se escala sobre ocho unidades: la pieza cambia cuánto dura cada banda, no cuándo se pinta.
3. **Un `fitUpgrade` sin `return`.** Al añadir el efecto del cargador se perdió el `return ''`, y el banco habría cobrado la pieza y dado el intento por fallido. Lo cazó la prueba del taller, no la de la herramienta.
4. **El cuaderno de equipo tapaba una miniatura.** Las filas del traje estaban clavadas en cinco; con la sexta, el filtro «Radiación» quedaba debajo. Se reparte el alto disponible entre las piezas del traje que haya y la auditoría de pintura vuelve a pasar a tres tamaños y dos idiomas.
5. **El techo viaja con la ficha, y también la ausencia de techo.** Una partida guardada sin la rama abre con ocho y con todo lo demás igual: la prueba lo comprueba guardando, recargando el navegador y continuando.
6. **El nombre de la edición no se movía solo.** `UPDATE_NAME`, el manifiesto, `editionName` y la descripción del adjunto son cuatro sitios; si uno se queda en 1.5, el título de la ventana y la franja de vuelo mienten. Ahora los cuatro dicen 1.6.
7. **Tres suites pedían la versión exacta escrita a mano.** `franjas_web` ("1.5.5"), `muelle_compartido_web` (manifiesto 1.5) y la lista de ediciones de `ajuste_web` se quedaban atrás en cada entrega. Ahora piden la serie y la versión viva.
8. **`travesia_web` se cae sola por memoria, no por lógica.** Bajo la regresión completa el navegador cierra la página (`TargetClosedError` en `land(b)`, consola limpia); sola pasa. El verificador ahora **repite una vez** la suite caída y deja el primer intento en `*.reintento.log`, en vez de dar la entrega por rota.

## Cómo se prueba

- **`test/equipo.js` · `charger`** (dentro de `npm test`, 3 casos): el taller ofrece seis ramas y el techo de serie sigue en ocho; cada nivel suma dos disparos y se agota igual, con el bloqueo aguantando su cuenta atrás de dos segundos aunque el peine sea de catorce; instalarlo sube el techo sin curar el calor y sin tocar el resto del traje, y un guardado con calor por encima del techo nuevo entra bloqueado en vez de reventar.
- **`test/taller.js`** (1 caso más): la pieza se instala **en el banco de B-01** y el techo de la herramienta sube en el sitio; la ficha se relee con el cargador dentro. La prueba de las seis ramas pasa a 18 compras exactas por 108 CR y comprueba que el techo final es 14.
- **`test/cargador_web.py`** (suite nueva, un piloto de teclado, cuatro capturas): menú → nueva partida → banco, sin instalar nada desde el arnés. Seis filas en el banco (`u0…u5`); el techo sube 8 → 10 → 12 → 14 pulsando la fila y el botón, con el calor intacto en cada compra; catorce disparos reales antes del bloqueo; guardar, **recargar el navegador** y continuar conserva el techo; y una ficha sin la rama abre con ocho.
- **`test/ajuste_web.py`**: once miniaturas distintas (antes diez) y **234 comprobaciones de pintura** por motor, sin tapar ninguna, con el manifiesto y el título de la edición en 1.6.

```
Cargador: seis filas en B-01, techo 8 → 10 → 12 → 14 sin curar el calor,
bloqueo a los catorce, y el techo viaja con la ficha. Sin red ni excepciones.
```

## Regresión completa

`scripts/verificar_1_5.py`: **21 suites de navegador** (cargador incluida), **sintaxis** (220 módulos) y **581 comprobaciones de lógica**, con el XDC comprobado entre suites. Todo verde. XDC SHA-256 `0742f17034557bd92bd001758a08760ec2293bd9a40e1ba25d65b8df04dfcda3`.

## Estado de la serie 1.6

| Versión | Contenido | Estado |
|---|---|---|
| **1.6.0 · Cargador de la herramienta** | Sexta rama del taller: 8 → 10 → 12 → 14 disparos antes del bloqueo | **Publicada.** |
| 1.6.1 · La fortaleza en el Atlas | Clasificación de planetas fortaleza (mínimo uno por sistema) y alerta en la ficha | Pendiente. |
| 1.6.2 · Bloqueo orbital | Tres asaltos del Alcaudón —naves, satélites, cañones—, con botín por fase y lo derrotado aprendido | Pendiente. |
| 1.6.3 · Estación fortaleza por dentro | Abordaje, salas con enemigos, cofres y decoración propia | Pendiente. |
| 1.6.4 · Superficie fortaleza | Cinco veces los enemigos de un mundo peligroso y más mazmorras | Pendiente. |

**Decisiones ya cerradas para la serie:** tres asaltos separados, uno por fase, con salida y regreso entre ellos; al caer se conservan las fases ganadas y sólo se reinicia la que estabas librando, volviendo con el casco mínimo y el Alcaudón reparado. **Cooperativo y PvP quedan fuera**, por decisión del autor.

## Capturas

En `docs/capturas/`, serie 69–72: `69-cargador-banco-es`, `70-cargador-nivel-3-es`, `71-cargador-bloqueo`, `72-cargador-banco-en`.

---

# Voyager 1.6.1 · La fortaleza en el Atlas

**Paquete:** `voyager-1.6.1.xdc`. Manifiesto `1.6.1`, nombre de adjunto **Voyager: 1.6**. Segunda entrega de la serie. La clasificación existe, se ve y avisa; el bloqueo todavía no. En esta versión se puede aterrizar en una fortaleza igual que en cualquier otro mundo.

**Por qué va antes que el combate.** El bloqueo orbital (1.6.2) necesita saber qué mundos lo tienen. Si la clasificación entrara junto con las tres fases, un fallo en el reparto sería indistinguible de un fallo en el asalto. Aquí sólo se sortea, se dibuja y se avisa, sobre las partidas de siempre y sin tocar ni el vuelo ni el suelo.

## Lo que trae

| Pieza | Qué hace | Dónde |
|---|---|---|
| **Sorteo propio** | Sal de fortaleza `0x5be1f0a7`, independiente de la del planeta, la del peligro y la del botín. El mismo sistema esconde siempre la misma fortaleza; volver a entrar no la cambia. | `fortress.js` → `FORTRESS_SALT`, `assignFortress` |
| **Mínimo una, nunca el inicio** | Cada sistema marca **al menos un planeta**. El cuerpo donde empiezas queda excluido del sorteo antes de tirar, no después. | `fortress.js` → `assignFortress(bodies, inicio, seed)` |
| **Hasta dos en sistemas grandes** | Con **cuatro planetas o más** hay una tirada extra al 45 %: unos sistemas tienen dos y el segundo nunca es el inicio. En sistemas de dos o tres, una sola. | `fortress.js` → `SECOND_FROM`, `SECOND_CHANCE` |
| **Sólo planetas** | Lunas y estación solar quedan fuera: la fortaleza es un mundo con suelo donde bajar, no una roca ni un astillero. | `fortress.js` → `assignFortress` |
| **Marca en la carta** | El mapa estelar rodea la fortaleza con un **anillo de cuatro puntos** en rojo, por fuera del disco y sin taparlo. No toca `drawBody` ni la caché de cuerpos. | `starmap_ui.js` → `renderStarMap` |
| **Ficha de rumbo** | Al abrir la ficha de la estrella: «Fortaleza: N planeta(s) con defensas en órbita», en el renglón que antes contaba planetas. No revela cuántas naves ni cuántos cañones. | `galaxy_ui.js` → `sheet` |
| **Alerta en la ficha del mundo** | Al abrir la ficha del planeta: placa roja **FORTALEZA** sobre la miniatura y nota al pie **«Fortaleza: defensas en órbita»**, en vez del renglón de costumbre. | `atlas_chart.js` → `dossier`, `texts.js` |
| **Avisa, no bloquea** | El viaje y el aterrizaje se completan como siempre, con el mismo combustible y el mismo casco. | sin cambios: `scene_game.empezarViaje` |

**Lo que no trae:** ni una nave en órbita, ni un cañón, ni un sello. Las defensas son un cartel, no un obstáculo. Eso es 1.6.2.

## Las tres respuestas del autor

| Duda | Respuesta | Cómo se cumple |
|---|---|---|
| ¿Aterrizar o avisar? | **`avisa`** | La ficha lo dice en rojo y el viaje se permite. El sello llega con el bloqueo. |
| ¿Cuántas por sistema? | **`una_o_dos`** | Una garantizada; en sistemas de 4+ planetas, una segunda por tirada extra. |
| ¿El mundo inicial? | **`nunca`** | Excluido del sorteo, también de la tirada extra. |

## Lo que la prueba encontró

1. **La corona tapaba el disco.** Las cuatro marcas, pegadas al radio del planeta, se comían la mitad del sprite a 320 px. Se separan tres píxeles y se dibujan por fuera del cuerpo, de modo que el dibujo del planeta —y su caché— sigue intacto.
2. **El renglón de la ficha de rumbo se comía la rejilla.** La banda de fortaleza se añadió encima de la de planetas y empujaba los tres recuadros de reserva/ida/llegada. Ahora **sustituye** al renglón de planetas en vez de sumarse: el panel no se mueve ni un píxel.
3. **La lista del sistema no llegaba al mapa.** `sys.fortalezas` se calculaba en `starsystem.js` pero el arranque del XDC trabaja con sistemas ya construidos; la prueba lo detectó en el primer intento (`list is undefined`). Ahora todos los lectores usan `fortresses(bodies)` o el campo del cuerpo, y la lista queda como dato de consulta.
4. **`fortHome` era un texto sin sitio.** Se escribió una nota para explicar que el mundo inicial nunca es fortaleza y no hay hueco en la ficha para ella sin tapar el pronóstico. Se quitó: el manual lo dice, la ficha no miente.
5. **`colonias_web` compara ocho cartas píxel a píxel con 1.0.0.** Su única diferencia legítima es esta corona. La suite ahora **apaga la marca** para el cotejo con 1.0.0 y, aparte, exige que la marca exista en Individual: la regresión sigue siendo estricta y el cambio, explícito.
6. **Versiones clavadas.** `franjas_web` pedía `1.6.0` exacta y `ajuste_web` no conocía la edición nueva. Las dos piden ahora la serie viva, como ya se hizo en 1.6.0.

## Cómo se prueba

- **`test/fortaleza.js`** (dentro de `npm test`, 4 casos): 512 sistemas con al menos una fortaleza y como mucho dos; el inicio nunca marcado; lunas y estación nunca marcadas; la segunda sólo con cuatro planetas o más; los planetas conservan peligro, semilla, tamaño, órbita y tipo; mismo reparto con la misma semilla; `isFortress` responde por id y no se inventa cuerpos.
- **`test/fortaleza_web.py`** (suite nueva, Chromium y WebKit, tres semillas, cuatro capturas): menú → partida → mapa. Comprueba en el **modelo** que hay una o dos fortalezas y que el inicio no está; en la **tinta del lienzo** que la corona está alrededor de la fortaleza y **no** alrededor del cuerpo llano del mismo sistema (lectura de píxeles en los cuatro puntos cardinales, 4/4); pulsa **FICHA** y abre la ficha de rumbo, que cuenta las fortalezas; abre la ficha del planeta fortaleza y del llano, y cierra con **VOLVER**; y **viaja** a la fortaleza: el viaje se completa, el casco no baja y la nave queda navegable.

```
semilla 123456789 · 6 planetas, 1 fortaleza(s) [P4], inicio P0 protegido;
corona 4/4 marcas, ficha con alerta y aterrizaje completo (combustible 100 → 100, casco 100).
```

## Regresión completa

`scripts/verificar_1_5.py`: **22 suites de navegador** (fortaleza incluida), **sintaxis** (221 módulos) y **585 comprobaciones de lógica**, con el XDC comprobado entre suites. Todo verde. XDC SHA-256 `8b441da3b5398ab5a8fd3692ba7ed2e336aa4a399d411937c2d8031bf405c76b`.

`cargador_web` volvió a caer una vez en la pasada completa y pasó sola en el reintento y en dos pasadas sueltas: es la misma caída de memoria ya conocida en `travesia_web` (consola limpia, ninguna excepción del juego). El verificador la repite una vez y deja constancia en `cargador_web.reintento.log`.

## Estado de la serie 1.6

| Versión | Contenido | Estado |
|---|---|---|
| 1.6.0 · Cargador de la herramienta | Sexta rama del taller: 8 → 10 → 12 → 14 disparos antes del bloqueo | **Publicada.** |
| **1.6.1 · La fortaleza en el Atlas** | Al menos una por sistema, nunca el inicio, como mucho dos; corona en el mapa, alerta en la ficha y aterrizaje permitido | **Publicada.** |
| 1.6.2 · Bloqueo orbital | Tres asaltos del Alcaudón —naves, satélites, cañones—, con botín por fase y lo derrotado aprendido | Pendiente. |
| 1.6.3 · Estación fortaleza por dentro | Abordaje, salas con enemigos, cofres y decoración propia | Pendiente. |
| 1.6.4 · Superficie fortaleza | Cinco veces los enemigos de un mundo peligroso y más mazmorras | Pendiente. |

**Decisiones ya cerradas para la serie:** tres asaltos separados, uno por fase, con salida y regreso entre ellos; al caer se conservan las fases ganadas y sólo se reinicia la que estabas librando, volviendo con el casco mínimo y el Alcaudón reparado. **Cooperativo y PvP quedan fuera**, por decisión del autor.

## Capturas

En `docs/capturas/fortaleza/`, serie 73–76: `73-fortaleza-mapa` (anillo de cuatro puntos en el mapa estelar), `74-fortaleza-ficha` (placa y nota en la ficha del mundo), `75-fortaleza-rumbo` (ficha de rumbo del atlas con el recuento) y `76-fortaleza-aterrizaje` (suelo de la fortaleza, ya sin aviso).

---

# Voyager 1.6.2 · Bloqueo orbital

**Paquete:** `voyager-1.6.2.xdc`. Manifiesto `1.6.2`, nombre de adjunto **Voyager: 1.6**. Tercera entrega de la serie. La fortaleza ya no avisa: **cierra su órbita** con tres asaltos separados —naves, satélites y cañones— y no deja aterrizar hasta limpiarlos.

**Por qué va antes que la estación.** El bloqueo es el portero de todo lo que viene después: la estación por dentro (1.6.3) y la superficie con cinco veces los enemigos (1.6.4) sólo tienen sentido si llegar a la fortaleza cuesta algo. Aquí el coste es un vuelo del Alcaudón, tres veces, y un sello que impide bajar mientras falte una fase.

## Lo que trae

| Pieza | Qué hace | Dónde |
|---|---|---|
| **Plan por cuerpo** | Tres fases en orden fijo —`ships`, `sats`, `guns`— con su enemigo propio: nave, satélite y cañón. El plan se deriva del peligro y la extensión del planeta, con una sola tirada extra por semilla. | `blockade.js` → `blockadePlan`, `phaseCounts` |
| **Escala con el mundo** | Naves `2 + peligro + (ancho > 512)`, satélites `2 + (peligro = 2)`, cañones `2 + (ancho > 512)`. Topes de diseño 5/4/4. La semilla mueve **como mucho un enemigo** del total. | `blockade.js` → `CAPS`, `WIDE_TILES`, `extraPhase` |
| **Asaltos** | Cada fase reutiliza el vuelo del AC-01 con la cuenta de la fase en vez del tope fijo de tres: `f.goal` y `goalOf(f)`. Satélite (vida 5, tiro lento, deriva corta) y cañón (vida 6, tiro rápido, sin deriva, sprite grande). | `flight_model.js` → `profile`, `spawn`, `goalOf` |
| **El asedio sale al encuentro** | Al viajar a una fortaleza con defensas pendientes, el contacto está garantizado: no depende del azar de la ruta. El ticket guarda `siege:{body,key}` para reanudar por la fase correcta. | `flight_route.js` → `siegeOf`, `makeContact`, `issueTicket`, `readFrame` |
| **Sello de aterrizaje** | Con la órbita cerrada, la orden de descenso no empieza: aviso en rojo **«Órbita cerrada: limpia las defensas antes de aterrizar»**, tono grave, y **ni casco ni combustible se tocan**. Despegar sigue permitido. | `scene_game.js` → `jumpPressed` |
| **Cuenta en la ficha** | Al pie de la ficha del mundo: **«Defensas: naves, satélites, cañones pendientes»** en rojo, o **«Órbita limpia: puedes aterrizar»** en verde. El HUD no se ocupa. Placa **ÓRBITA CERRADA** sobre la miniatura. | `atlas_chart.js` → `dossier`, `galaxy_ui.js`, `texts.js` |
| **Retirarse** | Con la fase ganada, la pantalla de resultado ofrece **Seguir a …** y **Retirarse**. Retirarse conserva la fase y devuelve la nave a la órbita de origen. Sólo aparece con `f.siege && f.result === 'won'`. | `contact_art.js`, `flight_scene.js` |
| **Persistencia** | Las fases cerradas viajan en la ficha del cuerpo (`progreso[cuerpo].cleared`), se arrastran al montar el terreno, al empezar un viaje y al capturar la partida, y revierten si el checkpoint falla. | `scene_game.js`, `flight_route.js` → `settleLeg` |

**Lo que no trae:** la estación por dentro (1.6.3) y la superficie con cinco veces los enemigos (1.6.4). Tampoco hay cooperativo ni PvP: siguen fuera de la serie por decisión del autor.

## Las cuatro respuestas del autor

| Duda | Respuesta | Cómo se cumple |
|---|---|---|
| ¿Qué tamaño tiene cada asalto? | **`escala`** | Sale del peligro y la extensión del planeta, con una tirada extra por semilla. Un mundo peligroso y ancho pide siempre más que uno tranquilo y pequeño. |
| ¿Aterrizar sin limpiar? | **`aviso`** | Mensaje en rojo, el descenso no empieza y no cuesta casco. |
| ¿Dónde se ve el progreso? | **`ficha`** | En la ficha del mundo, no en el HUD. |
| ¿Cómo se sale entre fases? | **`boton`** | **Retirarse**, sólo con la fase cerrada y con confirmación. |

## Lo que la prueba encontró

1. **El registro de fases se perdía al montar el mundo.** `progresoActual()` describe el terreno y no conoce el bloqueo, así que cualquier escritura de la ficha (montar el cuerpo, empezar un viaje, capturar la partida) borraba las fases ganadas. Ahora las fases se arrastran en los cuatro puntos y la prueba de navegador lo comprueba tras la primera retirada.
2. **El registro se leía por el cuerpo equivocado.** El sello consultaba `canLand(progresoActual(), plan)` con la ficha viva, que no lleva el id del cuerpo. La consulta se hace ahora con `{[cuerpo.id]: progresoActual()}`.
3. **El bloqueo dependía del azar del contacto.** Un viaje a la fortaleza podía terminar sin asedio y dejar el sello cerrado sin nada que librar. La fortaleza con fases pendientes presenta asalto **siempre**.
4. **`Retirarse` cerraba la fase como derrota.** El botón llamaba a `settleLeg('retired')`, que devuelve la nave al origen pero no marca la fase. Ahora liquida como victoria de fase conservada.
5. **El botón vive en el dibujo.** `contact_art.js` pinta los `rects` y la cabina los consume: la prueba de navegador pulsa sobre el lienzo, no sobre el modelo, y espera a que el botón desaparezca.
6. **La ficha y el aviso pedían el descenso en momentos distintos.** La prueba cierra la órbita limpia y comprueba que el mismo espacio que antes avisaba ahora frena (`braking`).

## Cómo se prueba

- **`test/bloqueo.js`** (dentro de `npm test`, 6 casos): 240 sistemas con fortaleza siempre con plan de tres fases y cuentas dentro de la tabla; la escala crece con peligro y anchura y la semilla no mueve más de una unidad; un cuerpo que no es fortaleza no tiene plan ni sella nada; lo derrotado no se repite y el registro aguanta el desorden y la basura; dos fortalezas del mismo sistema no comparten registro; la línea de la ficha nombra lo que falta en los dos idiomas.
- **`test/bloqueo_web.py`** (suite nueva, Chromium y WebKit, sin red, siete capturas): menú → partida → ficha del mundo con la órbita cerrada → viaje a la fortaleza → **tres asaltos jugados de verdad** con gatillo y flechas (naves 4, satélites 4, cañones 2 en la semilla 123456789) → entre fase y fase la nave vuelve a la órbita y regresa → primera fase cerrada: se pulsa **Retirarse**, se comprueba que la fase se conserva y que el descenso sigue sellado **sin coste de casco ni munición** → al cerrar la tercera, la ficha dice **«Órbita limpia»** y el mismo espacio frena.

```
semilla 123456789 · fortaleza ZYXIRA-903 (peligro 2, 384 col.): ships=4 · sats=4 · guns=2
asaltos librados: ships=4, sats=4, guns=2 · registro ships,sats,guns · órbita limpia y aterrizaje permitido
Sin HTTP(S) ni excepciones JavaScript.
```

- **`test/fortaleza_web.py`** (actualizada): la ruta que en 1.6.1 comprobaba «avisa y deja aterrizar» ahora comprueba que **el asalto sale al encuentro**, que se puede retirar y que **la órbita queda sellada** sin coste de casco.

## Regresión de navegador (esta pasada)

En verde: `bloqueo_web`, `fortaleza_web`, `ajuste_web`, `carta_web`, `colonias_web`, `carga_web`, `radio_web`, `avisos_web`, `animaciones_web`, `personal_web`, `pausa_iconos_web`, `franjas_web`, `normal_web`. Además `npm run check` (sintaxis de **222 módulos**) y `npm test` (**591 comprobaciones**, con los 6 casos del bloqueo).

Fuera de esta pasada, por depender de XDC que ya no están en el workspace: `partidas_web` y las mitades de `franjas_web`/`colonias_web` que reabren fichas de 1.0.0 y 1.1.0.

**Fallos previos, no de esta entrega** (se reproducen igual con el XDC publicado de 1.6.1): `orbita_web` («La misión no se despejó» con la reproducción de mandos de 0.52), `alcaudon_web` (exige manifiesto `0.52.x`/`0.53.x`), `interfaz_web` y `presentacion_web` (etiquetas del menú que ya no coinciden).

## Capturas

En `docs/capturas/bloqueo/`, serie 77–83: `77-bloqueo-ficha-cerrada` (placa y renglón rojo), `78-bloqueo-asalto-naves` (el bloqueo sale al encuentro), `79/80/81` (resultado de naves, satélites y cañones con **Seguir** y **Retirarse**), `82-bloqueo-descenso-denegado` (aviso en rojo, nave en órbita) y `83-bloqueo-ficha-limpia` (órbita limpia, verde).

## Estado de la serie 1.6

| Versión | Contenido | Estado |
|---|---|---|
| 1.6.0 · Cargador de la herramienta | Sexta rama del taller: 8 → 10 → 12 → 14 disparos | **Publicada.** |
| 1.6.1 · La fortaleza en el Atlas | Al menos una por sistema, nunca el inicio; corona, alerta y aterrizaje permitido | **Publicada.** |
| **1.6.2 · Bloqueo orbital** | Tres asaltos —naves, satélites, cañones—, escala por mundo, sello con aviso, cuenta en la ficha y Retirarse | **Publicada.** |
| 1.6.3 · Estación fortaleza por dentro | Abordaje, salas con enemigos, cofres y decoración propia | Pendiente. |
| 1.6.4 · Superficie fortaleza | Cinco veces los enemigos de un mundo peligroso y más mazmorras | Pendiente. |

**Decisiones cerradas para la serie:** tres asaltos separados, uno por fase, con salida y regreso entre ellos; al caer se conservan las fases ganadas y sólo se reinicia la que estabas librando, volviendo con el casco mínimo y el Alcaudón reparado. **Cooperativo y PvP quedan fuera**, por decisión del autor.

---

# Voyager 1.6.3 · Estación fortaleza por dentro

**Paquete:** `voyager-1.6.3.xdc`. Manifiesto `1.6.3`, nombre de adjunto **Voyager: 1.6**. Cuarta entrega de la serie. Con la órbita ya limpia, la fortaleza deja de ser una alerta en la ficha y se puede **abordar desde la órbita del planeta**: dentro hay un plano propio, vigías por sala y cofres con munición del Alcaudón.

**Por qué va después del bloqueo.** El bloqueo (1.6.2) cobra la entrada; esta entrega entrega lo que hay detrás. La fortaleza **no** es una segunda estación fija en el mapa: no se dibuja en el mapa estelar, no se viaja a ella, no comparte plano con la estación solar `S0`. Se aborda desde arriba, en la órbita del planeta fortaleza, y sólo con las defensas derribadas.

## Lo que trae

| Pieza | Qué hace | Dónde |
|---|---|---|
| **Abordaje desde la órbita** | Con la órbita limpia, el botón de contexto de la órbita del planeta ofrece abordar la fortaleza. Sin órbita limpia no aparece y `canFortBoard()` es falso; `fondeaFortaleza()` tampoco hace nada. | `scene_game.js` → `canFortBoard`, `fondeaFortaleza` |
| **Plano propio** | `makeFortress`: el mismo generador de planos de la estación solar, pero con **semilla del cuerpo** (`systemSeed ^ FORT_SALT ^ cuerpo.seed`), id `F0`, `parent` = cuerpo y paleta hostil. | `yard_plan.js` → `makeFortress`, `fort_inside.js` → `fortSeed` |
| **Guarnición por sala** | Un vigía por sala de servicio (`B-01`, `M-01`, `M-02`), con vida `24 × n` y `n` derivado del peligro y la anchura del cuerpo: `1 + (peligro = 2) + (ancho > 512 y peligro ≥ 1)`, tope 2. | `fort_inside.js` → `GUARD_HP`, `guardCount`, `fortGuards` |
| **Combate sin apuntar** | El vigía se planta en su sala y dispara al traje dentro de `RANGE` (85,8), `HIT` 16 por impacto y cadencia `WIND`/`REST`. Se responde con el **gatillo del traje** (modo FUEGO de siempre): mismo daño y mismo sobrecalentamiento del cargador 1.6.0, sin campo de tiro lateral. Un indicador sobre el vigía dice la vida que le queda. | `fort_watch.js` → `guardHere`, `stepFort`, `guardSlot` |
| **Salas limpias** | La vida gastada vive en la visita (`y.fortHp`), no en la ficha: sólo cerrar la sala se apunta, en `progreso[cuerpo].inside.cleared`. Lo limpio no vuelve. | `fort_inside.js` → `markInside`, `cleanedRooms` |
| **Cofres propios** | 2–4 cofres por fortaleza, **sin la tabla del bloqueo orbital**: munición del Alcaudón (`laser` 6–12, `missiles` 1–2) y una pieza rara (`crystal`, `alloy`, `gold`). Se abren con la tecla de contexto; lo que no cabe se queda dentro. | `fort_inside.js` → `fortChests`, `fort_watch.js` → `openFortBox`, `vestige_chest.js` → rama `q.ac` |
| **Guardado dentro** | La visita viaja como `fortVisit` (no como `yard`) y se reanuda por `fortVisitResume` al volver a entrar, con las salas limpias y los cofres abiertos tal como quedaron. | `scene_game.js` → `captureState`, `enter` |
| **HUD del patio** | El HUD tolera marcadores sin planeta o bioma (`s.planet?.name || s.placeName`) y el patio fortaleza se presenta con su nombre de cuerpo y la etiqueta `fortTag`. | `hud.js` → `station`, `scene_game.js` → `explored`, `captureState` |

**Lo que no trae:** la superficie de la fortaleza con cinco veces los enemigos y más mazmorras (1.6.4). Tampoco cooperativo ni PvP: siguen fuera de la serie por decisión del autor.

## Las tres respuestas del autor

| Duda | Respuesta | Cómo se cumple |
|---|---|---|
| ¿Dónde está la fortaleza? | **`nave`** | Se aborda desde la órbita del planeta fortaleza. No hay segunda estación fija en el mapa y la estación solar `S0` no se toca. |
| ¿Cómo se combate? | **`sala`** | Por salas y sin apuntar: un vigía por sala, con vida, gatillo del traje y el cargador de 1.6.0. Sin campo de tiro lateral 2D. |
| ¿Qué dan los cofres? | **`arma`** | Botín propio de la fortaleza: munición del Alcaudón y piezas raras, nunca la tabla del bloqueo orbital. |

## Lo que la prueba encontró

1. **El vigía no recibía daño con el gatillo mantenido.** `ScrewUnit.waitRelease` del cargador deja el primer pulso como flanco; `fort_watch.stepFort` no lo consumía y el disparo se perdía. Ahora lo consume también aquí (`shot = u.waitRelease ? true : u.step(dt,true)`).
2. **El panel del cofre reventaba con munición del Alcaudón.** `vestige_panel.name()` sólo conocía `cr` y `ITEMS[q.id].color` no existe para `laser`/`missiles`: `reading 'color'`. Se añadieron ambos nombres y un color de respaldo.
3. **`hud.station()` reventaba en el patio fortaleza.** El marcador del patio no lleva `planet` ni `biomeLabel` y `station()` leía `planet.name` a pelo. Ahora cae a `placeName`.
4. **`explored()` y `captureState` del patio reventaban** con `this.cuerpo.rooms` indefinido (`reading 'length'`): usan `yard.def.rooms.length`.
5. **El abordaje se colaba sin órbita limpia.** Quedaba un atajo de depuración (`fortSkipOrbit`) dentro de `canFortBoard`; se retiró del código, no sólo de la prueba.
6. **Reanudar dentro de la fortaleza caía en otro sistema.** La prueba recargaba un registro recortado a mano y el sistema regenerado colocaba la fortaleza en `P1` en vez de `P4`. Con el camino real —`g.saves.save(idx, captureState())` y luego `startGame(g.saves.get(idx))`— la visita se reanuda dentro de la fortaleza, en el mismo cuerpo y con el estado de las salas intacto. La prueba usa ahora la ranura de verdad.

## Cómo se prueba

- **`test/estacion_fortaleza.js`** (dentro de `npm test`, un caso largo): 240 cuerpos — el plano es fortaleza, sus salas y anclajes son propios (`F0/…`), la semilla no es la del astillero solar, la guarnición crece con el peligro y nunca pasa de dos vigías; los cofres caen en 2–4 con munición y pieza rara dentro de la tabla; abrir un cofre entrega la munición a la recámara y no se repite; limpiar una sala se apunta en la ficha del cuerpo y aguanta el desorden y la basura.
- **`test/estacion_fortaleza_web.py`** (suite nueva, Chromium, sin red, siete capturas): menú → partida en órbita → ficha y sello de la fortaleza → **sin órbita limpia no se aborda** → se cierran las tres fases del bloqueo → se aborda desde la órbita → pasarela de desembarco → la sala tiene vigía y se derriba **a gatillo** → sala limpia → cofre abierto con munición del Alcaudón en la recámara → salida al planeta → **re-entrada** en la fortaleza sin repetir lo ya hecho → guardado en ranura y **reanudación dentro de la fortaleza**.

```
semilla 123456789 · fortaleza ZYXIRA-903, cuerpo P4 (sistema G00, 6 planetas)
plano F0 · 4+ salas · vigías ≤ 2 por sala · cofres 2–4 · AC.laser 90 · AC.missiles 12
recorrido: órbita sellada → tres fases → abordaje → vigía derribado → cofre → salida → re-entrada → reanudar
Sin HTTP(S) ni excepciones JavaScript.
```

- **`test/smoke.js`** registra la suite de 1.6.3 tras la del bloqueo; **`npm run check`** valida la sintaxis de los **224 módulos**.

## Regresión de navegador (esta pasada)

En verde: `estacion_fortaleza_web`, `fortaleza_web`, `bloqueo_web` (Chromium 159 y WebKit 27.2), `pausa_iconos_web`, `radio_web`, `animaciones_web`, `cargador_web`, `franjas_web`. Además `make.py` → `npm run check` (**224 OK**) y `node test/smoke.js` (**598 comprobaciones**, «TODAS LAS PRUEBAS PASARON»).

**Fallos previos, no de esta entrega** (se reproducen igual con el XDC publicado de 1.6.2): `astillero_web`, `letrero_web` («No se alcanzó ()=>(s.ship?.free)»), `taller_web` («Trayecto a 7982,75 terminó en 7965,54») y `mostrador_web` («reading 'cx'»).

## Capturas

En `docs/capturas/estacion/`, serie 84–90: `84-fortaleza-orbita` (órbita limpia, abordaje disponible), `85-fortaleza-atraque` (pasarela de desembarco en el plano propio), `86-fortaleza-vigia` (vigía de sala con su indicador y la pista de gatillo), `87-fortaleza-sala-limpia` (sala despejada), `88-fortaleza-cofre` (panel del cofre fuerte con munición del Alcaudón), `89-fortaleza-vuelta` (salida al planeta) y `90-fortaleza-reentrada` (re-entrada sin repetir lo hecho).

## Estado de la serie 1.6

| Versión | Contenido | Estado |
|---|---|---|
| 1.6.0 · Cargador de la herramienta | Sexta rama del taller: 8 → 10 → 12 → 14 disparos | **Publicada.** |
| 1.6.1 · La fortaleza en el Atlas | Al menos una por sistema, nunca el inicio; corona, alerta y aterrizaje permitido | **Publicada.** |
| 1.6.2 · Bloqueo orbital | Tres asaltos —naves, satélites, cañones—, escala por mundo, sello con aviso, cuenta en la ficha y Retirarse | **Publicada.** |
| **1.6.3 · Estación fortaleza por dentro** | Abordaje desde la órbita, plano propio, vigías por sala, cofres con munición del Alcaudón y piezas raras, visita que se guarda | **Publicada.** |
| 1.6.4 · Superficie fortaleza | Cinco veces los enemigos de un mundo peligroso y más mazmorras | Pendiente. |

**Decisiones cerradas para la serie:** la fortaleza se aborda desde la órbita del planeta; el combate interior es por salas y sin apuntar, con el gatillo del traje y el cargador de 1.6.0; el botín de los cofres es propio —munición del Alcaudón y piezas raras— y no usa la tabla del bloqueo orbital. **Cooperativo y PvP quedan fuera**, por decisión del autor.

---

# Voyager 1.6.4 · Superficie fortaleza

**Paquete:** `voyager-1.6.4.xdc`. Manifiesto `1.6.4`, nombre de adjunto **Voyager: 1.6**. Quinta y última entrega de la serie. Con la órbita limpia y la estación tomada, el suelo de la fortaleza es lo que de verdad cuesta: **cinco veces los centinelas** de un mundo peligroso y **más mazmorras**, sin una sola regla nueva de combate.

**Por qué va al final.** Es la pieza más cara de probar y la única que necesita todo lo anterior: sin el bloqueo (1.6.2) no se aterriza y sin el cargador (1.6.0) no hay peine para tanta guarnición. Multiplicar enemigos sobre una superficie que ya estaba resuelta aísla el único cambio de esta entrega —**cuántos hay**— de cualquier otro.

## Lo que trae

| Pieza | Qué hace | Dónde |
|---|---|---|
| **Cupo ×5 por zona** | Cada zona poblada —galería y superficie— pide cinco veces su cupo normal: sondas y ruedas se multiplican por separado y cada sondeo se recorta a su **tope de diseño** (15 por zona). | `fort_ground.js` → `FORT_MULT`, `FORT_CAP`, `fortQuota`; `patrol.js` → `createRoster` |
| **La cuenta, al grano** | Mundo peligroso normal: **8** centinelas (3 sondas de superficie + 1 rueda, 3 sondas de galería + 1 rueda). La fortaleza del mismo sistema: **40**. Semilla del cuerpo, misma cuenta en cada visita. | `fort_ground.js` → `fortQuota` |
| **Más mazmorras** | El presupuesto de emplazamientos del cuerpo crece **+2**: la fortaleza esconde más laboratorios, cúpulas y ruinas que cualquier otro cuerpo del sistema, con los tipos de siempre. | `fort_ground.js` → `FORT_SITES`, `fortSiteBudget`; `vestige_sites.js` → `placeVestiges` |
| **Sin memoria en superficie** | La guarnición **no se apunta**: no viaja en la ficha del cuerpo y se ignora cualquier registro guardado por una partida anterior. Al volver, la fortaleza está entera otra vez. | `scene_game.js` → `captureState`, `cargarCuerpo` |
| **Aviso en la ficha** | Con la órbita limpia y las salas tomadas, el pie de la ficha del mundo dice **«Superficie en pie de guerra: cinco veces los centinelas»**, sin revelar el reparto ni el botín. | `atlas_chart.js`, `fort_ground.js` → `fortGroundLine` |
| **La baliza sigue existiendo** | En un suelo abarrotado el despeje de siempre no dejaba una sola columna para la baliza del yermo: el primer barrido es el histórico y, si no hay hueco, se repite con el despeje a la mitad y sin despeje. Donde hay muchedumbre, el radio de los puestos baja a un bloque y medio. | `ice_beacon.js` → `placeBeacon` |

**Lo que no trae:** tipos nuevos de mazmorra ni enemigos nuevos, cooperativo ni PvP. La guarnición de superficie no se recuerda por decisión del autor: la fortaleza vuelve a estar guarnecida en cada visita.

## Las tres respuestas del autor

| Duda | Respuesta | Cómo se cumple |
|---|---|---|
| ¿Cómo se reparten los «cinco veces»? | **`cupo`** | Se multiplica el cupo de cada zona por cinco, con tope de diseño. Nada de guarniciones fijas ni de saturación por focos. |
| ¿Qué son las «más mazmorras»? | **`mas`** | Más de las de siempre, con el presupuesto subido: laboratorios, cúpulas y ruinas, sin tipos nuevos. |
| ¿Se recuerdan los enemigos derribados? | **`regeneran`** | No: la superficie vuelve entera en cada aterrizaje y nada de lo abatido se guarda. |

## Lo que la prueba encontró

1. **El cupo de la fortaleza no llegaba al suelo.** `createRoster` sólo pedía una rueda por zona; sin ampliar también las ruedas, la fortaleza multiplicaba sondas y dejaba la misma guardia de a pie. Ahora cada sondeo pide su cupo y sus ruedas.
2. **La guarnición se guardaba y volvía abatida.** `captureState` apuntaba `patrol` en la ficha del cuerpo y `cargarCuerpo` la restauraba: la fortaleza recordaba. Ahora la fortaleza no escribe ni lee `patrol`, y un registro viejo se ignora al aterrizar.
3. **La baliza desaparecía de la fortaleza.** Con 40 centinelas y más mazmorras, el despeje histórico no encontraba columna en todo el yermo (comprobado con 383 columnas de hielo). El barrido conserva el primer intento tal cual y sólo después afloja, así que ningún mundo de siempre cambia de baliza.
4. **El agua y los claros de pradera no son mazmorras.** Ampliar su presupuesto cambiaba el censo de fauna y la prueba de pradera lo cazó (`rec.length<=2`). El presupuesto ampliado se queda donde corresponde: laboratorios, cúpulas y ruinas.
5. **`make.py` no publicaba el módulo nuevo donde tocaba.** `water_field` importa `fort_ground` antes que `patrol`, así que el orden de `SOURCES` se corrigió: el módulo va antes de `surface_extent`.
6. **Una prueba de patrullas daba por fijas las cuentas históricas.** Ahora comprueba el cupo ×5 con tope en fortaleza y deja el mundo normal al grano: 1 o 2 ruedas, 2 o 3 sondas por galería y 3 arriba sólo con peligro 2.

## Cómo se prueba

- **`test/superficie_fortaleza.js`** (dentro de `npm test`, seis casos): el cupo ×5 por zona con su tope en 60 fortalezas; fuera de la fortaleza todo queda intacto cuerpo a cuerpo, incluidos `null` y basura; el presupuesto de mazmorras crece +2 y sólo en la fortaleza; la guarnición de dos montajes del mismo cuerpo sale idéntica y vuelve entera tras derribarla; un mundo de siempre conserva sus 8 centinelas exactos; el renglón de ficha nombra los cinco veces en los dos idiomas.
- **`test/superficie_fortaleza_web.py`** (suite nueva, Chromium, sin red, dos capturas): órbita → aterrizaje en la fortaleza con la órbita limpia → la guarnición cuadra con el cupo → se derriba entera y se vuelve a aterrizar para verla **otra vez completa** → un mundo del mismo sistema conserva sus cuentas de siempre.

```
semilla 123456789 · fortaleza P4 (peligro 2, 384 col.)
galería 20 · superficie 20 (40 centinelas frente a los 8 de un mundo peligroso normal)
mazmorras 4 en la fortaleza frente a 3 en el control del mismo sistema
Sin HTTP(S) ni excepciones JavaScript.
```

- **`test/smoke.js`** registra la suite tras la de la estación; **`npm run check`** valida la sintaxis de los **225 módulos**.

## Regresión de navegador (esta pasada)

En verde: `superficie_fortaleza_web`, `estacion_fortaleza_web`, `fortaleza_web`, `bloqueo_web`, `cargador_web`, `pausa_iconos_web`, `radio_web`, `animaciones_web`, `franjas_web`, `colonias_web`. Además `make.py` → `node test/smoke.js` (**604 comprobaciones**, «TODAS LAS PRUEBAS PASARON») y `npm run check` (**225 OK**).

**Fallos previos, no de esta entrega** (se reproducen igual con el XDC publicado de 1.6.2): `astillero_web`, `letrero_web`, `taller_web` y `mostrador_web`.

## Capturas

En `docs/capturas/estacion/`, serie 91–92: `91-fortaleza-superficie` (la fortaleza con su guarnición de superficie a la vista, junto a una mazmorra) y `92-fortaleza-superficie-regreso` (la misma fortaleza con la guarnición entera tras derribarla y volver).

## Estado de la serie 1.6

| Versión | Contenido | Estado |
|---|---|---|
| 1.6.0 · Cargador de la herramienta | Sexta rama del taller: 8 → 10 → 12 → 14 disparos | **Publicada.** |
| 1.6.1 · La fortaleza en el Atlas | Al menos una por sistema, nunca el inicio; corona, alerta y aterrizaje permitido | **Publicada.** |
| 1.6.2 · Bloqueo orbital | Tres asaltos —naves, satélites, cañones—, escala por mundo, sello con aviso, cuenta en la ficha y Retirarse | **Publicada.** |
| 1.6.3 · Estación fortaleza por dentro | Abordaje desde la órbita, plano propio, vigías por sala, cofres con munición del Alcaudón y piezas raras, visita que se guarda | **Publicada.** |
| **1.6.4 · Superficie fortaleza** | Cinco veces los centinelas por zona, más mazmorras, guarnición que se regenera y aviso en la ficha | **Publicada.** |

**Serie 1.6 cerrada.** Las decisiones se mantuvieron de principio a fin: el cargador primero; la fortaleza en el Atlas antes de poder tocarla; el bloqueo como portero; la estación se aborda desde la órbita y se juega por salas sin apuntar; y el suelo multiplica la guarnición sin inventar enemigos nuevos, sin recordar lo derribado. **El cooperativo y el PvP siguen fuera**, por decisión del autor.
