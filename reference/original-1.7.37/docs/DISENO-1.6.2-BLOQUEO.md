# Voyager 1.6.2 · Bloqueo orbital

**Estado: entregada (1.6.2).** Diseño cerrado con el autor, lógica probada (`src/game/blockade.js`, `test/bloqueo.js`), enganche con el vuelo, la ficha y el sello de aterrizaje completo, y prueba de navegador en Chromium y WebKit (`test/bloqueo_web.py`).

## Qué se juega

Llegar a la órbita de una fortaleza (1.6.1) ya no basta para bajar. La órbita está custodiada en **tres asaltos separados**, siempre en este orden:

1. **Naves** — cazas que salen a tu encuentro.
2. **Satélites** — plataformas fijas que disparan sin moverse.
3. **Cañones** — las piezas de la estación orbital, las últimas en callar.

Cada asalto es un **vuelo del Alcaudón completo**: brífing, mando entregado, resultado y liquidación, con la maquinaria del AC-01 que ya existe desde 1.2. Al cerrar una fase se **puede salir de la órbita** —a explorar o a reponer— y al volver se **continúa por la fase pendiente**: lo derrotado no se repite.

## Las cuatro respuestas del autor

| Duda | Respuesta | Qué implica |
|---|---|---|
| ¿Qué tamaño tiene cada asalto? | **`escala`** | Las defensas crecen con el planeta: más peligro y más circunferencia, más naves, satélites y cañones. No hay un número fijo que memorizar. |
| ¿Qué pasa al intentar aterrizar sin limpiar? | **`aviso`** | Mensaje en rojo y **el descenso no empieza**: te quedas en órbita, con el asalto a la vista. Nunca se pierde casco por intentarlo. |
| ¿Dónde se ve el progreso? | **`ficha`** | En la **ficha del mundo**, no en el HUD: «Defensas: naves caídas · satélites pendientes · cañones pendientes». Fuera de la vista mientras vuelas. |
| ¿Cómo se sale entre fases? | **`boton`** | Un botón **«Retirarse»** aparece sólo con la fase cerrada; salir exige pulsarlo y confirmar. No se sale por accidente en mitad de un asalto. |

**Lo que ya estaba decidido para la serie y sigue en pie:** al caer en una fase se conservan las fases ganadas y sólo se reinicia la que estabas librando; vuelves con el casco mínimo y el Alcaudón reparado.

## Cómo escala (1.6.2)

El plan sale del **peligro** y de la **extensión** del planeta, que el Atlas ya conoce antes de bajar, con una variación pequeña por semilla del cuerpo para que dos fortalezas del mismo peligro no sean gemelas:

| Fase | Cuenta | Fórmula |
|---|---|---|
| Naves | 2 – 5 | 2 + peligro (0–2), +1 si el planeta pasa de 512 columnas |
| Satélites | 2 – 4 | 2 + 1 si el planeta es peligroso (peligro 2) |
| Cañones | 2 – 4 | 2 + 1 si el planeta pasa de 512 columnas (la estación crece con él) |

La variación por semilla mueve **como mucho una unidad** en el total y nunca por debajo del mínimo de la tabla: un mundo peligroso y ancho siempre pide más que uno tranquilo y pequeño.

## Piezas

| Pieza | Qué hace | Dónde |
|---|---|---|
| **Plan del bloqueo** | `blockadePlan(sistema, cuerpo)` devuelve las tres fases con su cuenta y su clase de enemigo, o `null` si el cuerpo no es fortaleza. Puro y determinista. | `blockade.js` → `PHASES`, `BLOCK_SALT`, `blockadePlan` |
| **Registro por cuerpo** | Las fases cerradas se guardan por id de cuerpo dentro del progreso de la partida; la forma es una lista corta y ordenada, no un booleano suelto. | `blockade.js` → `clearedPhases`, `nextPhase`, `markPhase` |
| **Sello de aterrizaje** | `canLand` responde sí sólo con las tres fases cerradas. La ficha y la orden de aterrizaje leen lo mismo, así que no pueden contradecirse. | `blockade.js` → `canLand`, `blockadeLine` |
| **Asaltos** | Reutiliza `newSortie`, `changePhase` y `settleLeg` con la cuenta de la fase en vez del tope fijo de tres. | `flight_model.js`, `flight_route.js` |
| **Ficha** | La ficha del mundo gana un renglón de defensas con las tres fases y su estado. | `atlas_chart.js` → `dossier` |
| **Salida** | Botón «Retirarse» en el resultado del asalto, sólo con la fase cerrada. | `contact_art.js`, `flight_scene.js` |
| **Persistencia** | El registro viaja con la partida y con la ficha exportada; una fortaleza a medias sigue a medias al reabrir. La clave `cleared` se arrastra en `progresoActual()`, `todoElProgreso()`, al empezar un viaje y al montar el mundo: montar el terreno reescribe la ficha y sin ese arrastre se perdían las fases. | `scene_game.js`, `flight_route.js` |

## Orden de implementación

1. Modelo del bloqueo y su prueba (hecho en esta entrega).
2. Asaltos: cuenta por fase y enemigo propio de satélite y cañón.
3. Sello: orden de aterrizaje bloqueada con aviso en rojo; la ficha dice qué falta.
4. Botón «Retirarse» y reanudación por la fase pendiente.
5. Versión 1.6.2, capturas, manual y regresión; después, Drive. **(hecho)**

## Lo que no entra aquí

- La **estación por dentro** (salas, cofres, decoración) es 1.6.3.
- La **superficie** con cinco veces los enemigos y más mazmorras es 1.6.4.
- El **cooperativo** y el **PvP** siguen fuera de la serie.
