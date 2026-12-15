# Voyager 1.6 · Fortaleza planetaria — diseño y orden

**Serie 1.6, modo individual.** Cinco entregas, una por vez, avanzando el último dígito. Ninguna versión activa funciones de la siguiente. **El cooperativo y el PvP quedan fuera de esta tanda**, por decisión del autor: la invasión de una fortaleza por una facción o una alianza de dos se diseñará en una serie posterior.

## 1. Lo que pidió el autor

- Hay **planetas clasificados como fortaleza**, **mínimo uno por sistema solar**, y su ficha lo dice con una **alerta al abrirla**.
- Tienen **defensas en órbita**: naves y satélites que **sólo el Alcaudón** puede destruir, más una **estación orbital con cañones** que hay que destruir para poder aterrizar.
- La estación tiene **interior como la estación solar** —habitaciones, pasillos, anclajes— pero **lleno de enemigos, cofres y decoración propia**.
- Las defensas van **por fases: naves → satélites → cañones**. Cada enemigo suelta botín y **al final de cada fase se puede salir de la órbita** a seguir explorando o a reponer munición; al volver se continúa por la defensa pendiente y **lo derrotado no se repite**.
- Derrotada la estación, se puede **aterrizar directamente** o **abordar**.
- El planeta tiene **cinco veces los enemigos** de un mundo peligroso y **más mazmorras**.
- Una **mejora de la pistola** que suba el límite de ocho disparos antes del sobrecalentamiento.

## 2. Decisiones cerradas con el autor

| Duda | Decisión |
|---|---|
| Orden de las cinco piezas | **Cargador primero**, después la fortaleza en cuatro pasos: Atlas → bloqueo orbital → estación por dentro → superficie. |
| Cómo se juega el bloqueo orbital | **Tres asaltos separados**, uno por fase, con salida y regreso entre ellos. No es una salida continua con las tres fases encadenadas. |
| Qué pasa si te derriban | **Se conservan las fases ganadas** y sólo se reinicia la que estabas librando. Vuelves con el casco mínimo y el Alcaudón reparado: perder cuesta tiempo y munición, no progreso. |
| Dónde se compra la mejora de la pistola | **Sexta rama del taller EVA (B-01)**, con sus tres niveles, no en la armería ni escondida en un cofre. |
| Cooperativo / PvP | **Fuera de la serie.** |

## 3. Orden de implementación y por qué

| Versión | Contenido | Motivo del sitio |
|---|---|---|
| **1.6.0 · Cargador de la herramienta** | Sexta rama del taller: 8 → 10 → 12 → 14 disparos antes del bloqueo. | La fortaleza multiplica enemigos por cinco: sin más peine, limpiar una sala es imposible. Es pequeña, aislada y se prueba sola. |
| 1.6.1 · La fortaleza en el Atlas | Clasificación de planetas fortaleza, mínimo uno por sistema, alerta en la ficha. Sin combate nuevo. | Primero la verdad del mapa: qué mundos son fortaleza y cómo se ven. No toca vuelo ni superficie. |
| 1.6.2 · Bloqueo orbital | Tres asaltos del Alcaudón —naves, satélites y cañones—, botín por fase, salida y regreso, progreso que no se repite. | Es la pieza que abre el planeta: sin ella no se aterriza. Reutiliza la pista del Alcaudón ya existente. |
| 1.6.3 · Estación fortaleza por dentro | Abordaje desde la órbita, salas con vigías, cofres propios y decoración hostil. | **Publicada.** Necesita 1.6.2 para poder abordar. Reutiliza el generador de planos de la estación solar con otra semilla, otra paleta y población hostil; la fortaleza no es una segunda estación fija en el mapa. |
| 1.6.4 · Superficie fortaleza | Cinco veces los enemigos de un mundo peligroso y más mazmorras. | **Publicada.** Lo último porque es lo más caro de probar y ya necesita el aterrizaje abierto. |

La alternativa —la fortaleza entera en una sola entrega— se descartó: si algo se rompe, no se sabría si fue el vuelo, la estación o la superficie.

## 4. Piezas del juego que ya existen y se reutilizan

| Necesidad | Lo que ya hay |
|---|---|
| Peligrosidad por cuerpo | `patrol.js` → `assignRisk` deja `danger` en 0, 1 o 2 por cuerpo; la fortaleza necesita un escalón nuevo, no un sistema nuevo. |
| Roperos de enemigos | `patrol.js` → `createRoster` y `surveySpots`, con cupo por zona; «cinco veces» es multiplicar ese cupo con un tope. |
| Combate orbital | `flight_model.js` (fases, munición, resultado), `flight_route.js` (liquidación del botín por trayecto), `alcaudon_model.js` (casco y escudo). |
| Estación interior | `yard_plan.js` genera el plano (vestíbulo, alas, salas, anclajes) y `yard_visit.js` lo recorre a pie. La estación fortaleza es el **mismo** generador con otra semilla, otra paleta y enemigos dentro. |
| Mazmorras por cuerpo | `vestige_sites.js` con `fieldBudget` y `prairie_sites.js`; «más mazmorras» es subir el presupuesto del cuerpo fortaleza. |
| Sobrecalentamiento | `field_combat.js` → `ScrewUnit` con `LOCK_TIME`; ya convertido a dato configurable por el cargador (1.6.0). |

## 5. Reglas que la serie no negocia

- **Lo derrotado no se repite.** El progreso del bloqueo se guarda por fortaleza y por fase, y viaja con la ficha.
- **Sin árbitro central.** Todo lo que la fortaleza necesita saber de sí misma —qué es, qué defensas le quedan— se deriva de la semilla del sistema, como el resto del juego.
- **Salir a reponer es legal y no penaliza**: la munición del Alcaudón se compra en M-02 y el casco se repara en M-01 cobrando, como siempre.
- **Nada de la fortaleza cambia un mundo que no es fortaleza.** Los planetas, lunas y estaciones de siempre conservan su semilla, su relieve y sus patrullas.
- **El aviso de la ficha se lee antes de viajar**: la ficha del Atlas dice que es fortaleza y qué defensa le queda, sin revelar el botín.

## 6. Estado

| Versión | Estado |
|---|---|
| 1.6.0 · Cargador de la herramienta | **Publicada.** 21 suites de navegador, 220 módulos de sintaxis y 581 comprobaciones de lógica, todo verde. |
| 1.6.1 · La fortaleza en el Atlas | **Publicada.** Sal `0x5be1f0a7`, inicio excluido, segunda al 45 % con 4+ planetas; corona en el mapa, recuento en la ficha de rumbo y alerta en la carta; aterrizaje permitido. |
| 1.6.2 · Bloqueo orbital | **Publicada.** Tres fases, escala por mundo, sello con aviso y Retirarse; 591 comprobaciones de lógica y 222 módulos de sintaxis. |
| 1.6.3 · Estación fortaleza por dentro | **Publicada.** Abordaje desde la órbita, plano `F0` con la semilla del cuerpo, vigías ≤ 2 por sala (24 hp cada uno), cofres 2–4 con munición del Alcaudón y pieza rara, visita que se guarda y se reanuda; 598 comprobaciones de lógica y 224 módulos de sintaxis. |
| 1.6.4 · Superficie fortaleza | **Publicada.** Cupo ×5 por zona con tope (40 centinelas frente a 8), dos mazmorras más por cuerpo, guarnición que se regenera al volver; 604 comprobaciones de lógica y 225 módulos de sintaxis. |

## 7. Cooperativo (aplazado, no descartado)

La idea del autor es que **una facción o una alianza de dos** pueda invadir una fortaleza planetaria. Cuando se aborde, las preguntas que habrá que cerrar son las mismas que ya se cerraron para el PvP: quién lleva el casco compartido, qué pasa con las fases si uno cae y el otro no, cómo se reparte el botín de cada fase y qué impide que un miembro se quede con el progreso del bloqueo. **Nada de esto se implementa en 1.6.**
