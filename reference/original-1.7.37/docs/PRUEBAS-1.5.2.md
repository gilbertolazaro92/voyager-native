# Voyager 1.5.2 · Entrega en mano entre aliados

**Paquete:** `voyager-1.5.2.xdc` (689 302 B, SHA-256 `0e01fb25ce1760e76bc0c67cf3505f042bb303be21e711a7ed9acbd6baba193d`). Manifiesto `1.5.2`, nombre de adjunto **Voyager: 1.5** (la serie no cambia de nombre). Sin cambios en el esquema de guardados: 1.5.1, 1.5.0 y 1.1.0 las siguen leyendo; el libro nuevo (`voyager.trades.v1/<identidad>`) es aditivo y no toca nada anterior.

## Lo que trae

| Pieza | Qué hace | Dónde |
|---|---|---|
| **Entregar en mano** | Mochila del EVA → «Entregar»: la lista sólo tiene a los **amigos** que estén a **cinco bloques o menos**, de más cerca a más lejos, con la distancia dicha en bloques. Sin nadie al alcance, el botón explica por qué no puede. | `pack_ops.js` → `giveReason`, `openGive`; `supply_ui.js` → `givePanel` |
| **Créditos** | «Dar créditos» abre un importe (de uno en uno, hasta lo que tengas) y se entrega con el mismo control de cercanía. Viaja como número. | `pack_ops.js` → `giveCreditsReason`, `openGiveCredits` |
| **Quien recibe comprueba** | La distancia la mide **el receptor** con su propia pose y la última pose de radio del dador: misma estrella, mismo cuerpo, ≤ 5 bloques. Si el dador pudiera afirmarla, se podría «entregar» desde otra estrella. | `hand_trade.js` → `reachOf`, `handReason`; `hand_port.js` → `why` |
| **Fila en el hilo** | La oferta aparece **lo primero** en el hilo del contacto, con «Aceptar» y «Dejar pasar»; desde el lado del dador dice «Entregas … Esperando respuesta». No es un mensaje cifrado: es una oferta del mundo. | `channels_desk.js` → `tradeRow` |
| **Una sola vez** | Cada oferta lleva su marca (`nonce`); un evento repetido no aplica ni descuenta dos veces. | `hand_trade.js` → `handState`; `hand_port.js` → `take`, `settle` |
| **Todo o nada** | Si al receptor no le cabe la pila, no entra nada y se le dice; el objeto sigue en el dador. | `applyHand` + `inventory.room` |
| **Se retira al alejarse** | Si el dador deja de estar a cinco bloques, **él mismo** retira la oferta y lo comunica con un «dejar pasar»; el receptor se queda sin oferta fantasma y el evento reemitido no la revive. Quien recibe, además, vuelve a medir al aceptar. | `hand_port.js` → `expire` |
| **Sin pérdidas** | El dador **sólo descuenta** cuando le consta la respuesta `take`. Si ese «sí» se pierde, no se inventa nada: nada se destruye y nada se duplica. | `hand_port.js` → `settle`, `drop` |

**Lo que no trae:** entrega a **neutrales** (sigue haciendo falta amistad, como en 1.5.1), selector de cantidad para objetos (la pila va entera, por decisión del autor), y nada de esto escribe en el chat ni en el grupo.

## Las cuatro decisiones de diseño

Se preguntaron antes de cerrar, y así quedaron:

| Duda | Decisión |
|---|---|
| Cuánto se entrega | **La pila entera** del hueco. En créditos sí hay importe, porque es un número y no un hueco. |
| Créditos | **Entran en 1.5.2**, con botón propio en la mochila. |
| Si el dador se aleja | **La oferta se retira** en los dos lados y no revive. La retira el dador con su propia pose: la del receptor es una copia por radio y puede ir con retraso. |
| Si el «sí» se pierde | **Nada se descuenta.** Puede quedar un hueco sin cerrar, pero nunca se destruye ni se duplica un objeto. |

## Lo que la prueba encontró

Cuatro cosas que no eran como parecían:

1. **`applyHand` decidía, pero no metía.** Calculaba cuánto cabía y el puerto no lo añadía al contenedor: el receptor «aceptaba» y su mochila seguía vacía. Ahora el puerto llama a `inventario.add` con lo que la regla autorizó.
2. **`deck_radio.peers` no trae `y`** (la radio del muelle publica andenes, no una superficie). La entrega usa la pose de la radio de vuelo, que sí publica `x`/`y` en píxeles y `star`/`body`; el mensaje de radio no se tocó, y con la del muelle el motivo es «mismo cuerpo y a pie».
3. **La oferta se pintaba al final del hilo** y quedaba debajo de la ficha del contacto y fuera del marco visible. Ahora va lo primero, antes de la ficha: se acepta sin buscar.
4. **Un `expire` en el receptor borraba la oferta en silencio** y el dador no se enteraba. Ahora sólo retira el dador y avisa con un `pass`; el `applied` del receptor no filtraba lo ya aplicado en `state()`, así que un evento repetido parecía «por aplicar» otra vez: corregido con el filtro por marca.

## Cómo se prueba

- **`test/intercambio.js`** (dentro de `npm test`, 10 casos): cinco bloques exactos y en diagonal, mismo cuerpo obligatorio, validación de la oferta (cantidad, objeto, nonce, reloj, créditos), vista desde cada lado y caducidad a los 2 minutos, aceptar/dejar pasar, un evento repetido que no duplica, todo o nada con mochila llena y con un hueco a medias, y la lista de destinatarios.
- **`test/intercambio_web.py`** (tres pilotos, radio viva, capturas): sin amistad no hay oferta aunque estén pegados; con amistad pero lejos tampoco; a ≤ 5 bloques el menú lista al aliado; la oferta llega al receptor y **no** al tercero; aceptar mete la pila una sola vez y el dador la pierde una sola vez; si no cabe, `trade-full` y el objeto se queda; si el dador se aleja, la oferta se retira en los dos lados y no revive; los créditos viajan como número con importe elegido; y nada de esto deja texto en el hilo ni en el grupo.

```
1.5.2 · entrega en mano: sin amistad no hay oferta, a más de 5 bloques tampoco, el
receptor comprueba la distancia y acepta, el objeto entra una sola vez y sale una sola
vez, si no cabe no hay entrega, si el dador se aleja la oferta se retira y no revive, y
los créditos viajan como número con importe elegido; 0 errores.
```

## Regresión completa

`python3 scripts/verificar_1_5.py`: **17 suites de navegador**, **sintaxis** (214 módulos) y **537 comprobaciones de lógica**, con el XDC comprobado entre suites. Todo verde.

- **Franjas** pedía la versión exacta: ahora pide `1.5.2`, y `ajuste_web` la conoce.
- **Relaciones** (1.5.1) sigue verde con la fila nueva en el hilo: la oferta no tapa el estado ni el menú.
- **Personal y coordenadas** comparten cabecera con la fila nueva sin desplazarse.

## Publicación

| Archivo | Drive |
|---|---|
| `voyager-1.5.2.xdc` (689 302 B) | `190HeRNuu3m_Bb9M0IHEWkN6rnBhDfRke`, carpeta `1.5` = `1SPrG26nzcImSdJCaLl_z0doUu9qskbCk` |
| `voyager-1.5.2-proyecto.zip` (16 488 099 B) | `1hVMXxio1f4S2UD25QaLsEbZRhoe3jhxY` |
| `voyager-1.5.2-SHA256.txt` (177 B) | `18xHIGCfnZ-sdFCvQyKnDxzivgXjrdR7V` |

Los tres se descargaron de Drive y se cotejaron byte a byte con el sello (`cmp`): XDC idéntico, ZIP idéntico, y el `.txt` declara los dos SHA-256 correctos. Nada borrado.
