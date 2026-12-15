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
