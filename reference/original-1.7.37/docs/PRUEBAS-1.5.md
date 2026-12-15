# Voyager 1.5.0 · Coordenadas en el hilo privado

**Paquete:** `voyager-1.5.0.xdc` (672 772 B, SHA-256 `5b4ab1046a4aca682e5c0fbb440ee658dcf0c1384725c6a88b2bf57aa3dbb9dd`). Manifiesto `1.5.0`. El jugable sigue conteniendo sólo `manifest.toml`, `icon.png` e `index.html`. **Sin cambios en el esquema de guardados ni en el formato de partidas:** 1.4.0 y 1.1.0 las siguen leyendo.

## Lo que trae

| Pieza | Qué hace | Dónde |
|---|---|---|
| **Menú del contacto** | Las acciones del hilo privado se mudan a un desplegable `☰ Opciones del contacto`. El estado del hilo (verificado / pendiente / bloqueado) sigue a la vista fuera del menú. | `channels_desk.js`, CSS `.pm-menu`/`.pm-place` en `template.html` |
| **Enviar coordenadas** | Manda estrella, cuerpo, punto (`x`/`y`, un decimal) y hora, **sellado en el sobre cifrado de la pareja**. Texto opcional ≤ 60 caracteres. | `place_card.js`, `private_journal.js`, `private_port.js` |
| **Tarjeta recibida** | Fila con «⌖ G00 · P1 · hace menos de 1 min» y el botón **Ir con la Alondra**. Caducada, el botón pasa a «Caducada». | `channels_desk.js` |
| **Viaje con coste real** | Mismo sistema → `empezarViaje(body)` con las bandas de siempre. Otra estrella → atlas con esa estrella ya elegida y el salto cobrado por `jumpQuote`, sin descuento. | `scene_game.js` (`useCard`), `jump_drive.js`, `galaxy.js` |
| **En tierra no hay rumbo** | `planCard` → `why:'orbit'`; sólo un aviso: «Sube a la órbita para trazar el rumbo.» No se abre mapa ni se gasta. | `place_card.js` |
| **Límites** | Caducidad a los 30 min, una tarjeta cada 20 s por pareja, un bloqueado no envía ni recibe. | `CARD = {gap: 20000, fresh: 1800000, text: 60}` |

**No es un radar.** La tarjeta dice un sitio y una hora, nunca dónde está alguien ahora. La presencia viva sigue siendo el radar de 1.3.

## Un error de diseño que la prueba descubrió

El diseño decía «en órbita» = `!s.ship.free`. Es falso: despegado y en vuelo, `free` vale `false`, así que el botón se habría apagado **justo cuando el jugador está en órbita**. La condición correcta es `s.ship.canNavigate` (altura ≥ `SPACE_ALT`), y `free` no interviene. Corregido en `place_card.js` y anotado en `DISENO-1.5-FACCIONES.md`.

## Cómo se prueba

- **`test/coordenadas.js`** (dentro de `npm test`, 10 casos): qué es una tarjeta válida, cuándo no hay tarjeta (estación, dentro de un puesto, en salto, en el aire, sin cuerpo), recorte del texto, caducidad exacta a los 30 min, `why:'orbit'` en tierra, coste del salto de otra estrella, resolución del destino local y etiqueta con edad.
- **`test/coordenadas_web.py`** (tres pilotos, un mensajero de prueba, capturas): menú abierto y estado a la vista, tarjeta recibida y viaje, «sube a órbita» en tierra sin gastar, caducidad, límite de 20 s y bloqueo.

```
1.5.0 · coordenadas: tarjeta cifrada sólo para la pareja, menú con el estado a la vista,
en tierra avisa y no gasta, en órbita paga el viaje de siempre, caducada no mueve nada,
una cada 20 s y un bloqueado no la recibe.
```

## Regresión completa

`python3 scripts/verificar_1_5.py` repite, uno cada vez y comprobando que el XDC no cambia entre suites: **15 suites de navegador** (activos, radar, relevo, coordenadas, iconos de Pausa, radio, Personal, avisos, colonias, partidas, franjas, muelle y acuerdo de origen, travesía, animaciones y cifrado), **sintaxis** (209 módulos) y **513 comprobaciones de lógica**. Todo verde.

- **Personal y activos:** al mudarse los botones al menú, `test/personal_web.py` abre `details.pm-menu` antes de pulsar, como haría el jugador. Las suites de 1.2–1.4 siguen pasando sin cambiar sus aserciones.
- **Travesía (1.0):** salto, atraque, muelle, colonia y luna intactos; `land()` sigue aterrizando a la primera.
- **Partidas, franjas y colonias:** reapertura desde instalaciones 1.0.0 y 1.1.0 reales, con el dibujo clásico idéntico.
- **Individual:** sin cambios en el dibujo del jugador, la nave ni el piso.

## Lo que queda de la serie

`1.5.1` relaciones · `1.5.2` intercambio ≤ 5 bloques · `1.5.3` facciones · `1.5.4` cofres enemigos. El PvP y la derrota quedan fuera de esta tanda, por decisión del autor. El diseño cerrado de cada una está en `docs/DISENO-1.5-FACCIONES.md`.

## Publicación

| Archivo | Carpeta de Drive | SHA-256 |
|---|---|---|
| `voyager-1.5.0.xdc` (672 772 B) | `1.5` = `1SPrG26nzcImSdJCaLl_z0doUu9qskbCk`, dentro de la carpeta de entregas `1YTrVYX-Hnahw___c6K15bVrlUXMriDYR` | `5b4ab1046a4aca682e5c0fbb440ee658dcf0c1384725c6a88b2bf57aa3dbb9dd` |
| `voyager-1.5.0-proyecto.zip` (16 410 763 B) | la misma | `23529a1f893c3254b5e26fdf3aae4455c625e001728d24e42bbc3f48c99a3206` |

El XDC descargado de Drive se cotejó byte a byte con el sellado: mismo SHA-256. Ida de 1.5.0 cerrada; **nada borrado** (la limpieza de Drive con lista verificada sigue pendiente).
