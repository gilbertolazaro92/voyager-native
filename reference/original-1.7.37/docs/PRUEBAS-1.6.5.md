# Pruebas · 1.6.5 · Mensaje privado sin claves

Esta entrega cambia **una sola cosa** y la cambia hasta el final: el mensaje
privado deja de tener criptografía y de tener bandeja propia. Se escribe desde
la lista de pilotos de la pausa, con el cuadro de texto listo, y el hilo avisa de
que va en claro.

## Qué se retira

| Se va | Por qué |
|---|---|
| `src/game/private_crypto.js`, `src/third_party/hpke_suite.js` y `scripts/hpke/` (fuente y dependencia) | Sin cifrado no hay sobre ni claves que derivar: se borran del proyecto, no quedan como residuo inerte. El XDC baja de 754 271 a 743 227 bytes con la limpieza final. |
| `PRIVATE_WIRE` (`voyager.private-box.v1`), la tarjeta con `pk` y el sufijo «clave xxxxxxx» | La identidad del interlocutor es su dirección de instalación, la misma que usan la amistad y las facciones. |
| Código de seis cifras, «Lo comparé: coincide», `verify{proof}` | No hay nada que cotejar: lo que hay es un hilo, no un canal secreto. |
| Solicitud bilateral (`ask`/`yes`), «su clave es de otro dispositivo» y el candado por dispositivo | Escribir ya no pide permiso. Dos pilotos que se escriben a la vez comparten hilo sin ceremonia. |
| La bandeja de Personal del menú de canales | El canal queda con **Grupo** y nada más; los hilos se abren desde la lista de pilotos. |

## Qué queda

- Un mensaje en claro `voyager.private-line.v1` con allowlist estricta:
  `{type, v, room, seed, id, by, to, body}`; `body` es `say{text}`, `place{…}` o
  `end{}`, validado por `privateEvent` sin campos de más. `to` no es secreto —el
  texto tampoco lo es—: es la dirección del buzón, y sin ella no se entrega.
- El buzón local (`voyager-personal-mail-v1`) con lo ya escrito, sus marcas de
  leído y el bloqueo. Se guarda el evento tal cual: ya no hay sobre que abrir.
- El carril de envío de siempre (`pump`), con su presupuesto compartido y sus
  reintentos; el mensaje pendiente se conserva byte a byte tras recargar.
- **Cerrar el hilo** y **Bloquear** en «Opciones del contacto», y **Desbloquear**
  desde la ficha del piloto en la lista, para que un bloqueo no sea un callejón.

## Cómo se ve

- `Pausa → Jugadores activos`: cada fila con señal lleva **«Escribir»** (o
  **«Leer»** si hay mensajes sin leer). Abre el hilo de esa pareja con el cursor
  en el cuadro; si no existía, se estrena con ese primer mensaje.
- La cabecera del hilo dice **«Mensajes privados · Sin cifrar»**, la ficha lo
  explica con palabras llanas y el pie repite **«Este hilo no va cifrado. No hay
  recibo de lectura.»**
- El canal de Comunicaciones sólo ofrece **Grupo**; el selector ya no lleva a
  ninguna bandeja.

## Pruebas ejecutadas

```
python3 make.py                 # XDC e index.html
node test/smoke.js              # 605 comprobaciones, todas en verde
npm run check                   # sintaxis de 223 módulos
python3 test/personal_web.py    --xdc voyager.xdc
python3 test/activos_web.py     --xdc voyager.xdc
python3 test/coordenadas_web.py --xdc voyager.xdc
python3 test/radio_web.py       --xdc voyager.xdc
python3 test/franjas_web.py     --xdc voyager.xdc
python3 test/relaciones_web.py  --xdc voyager.xdc
python3 test/enemistad_web.py   --xdc voyager.xdc
python3 test/facciones_web.py   --xdc voyager.xdc
python3 test/intercambio_web.py --xdc voyager.xdc
python3 test/mocion_web.py      --xdc voyager.xdc
python3 test/bloqueo_web.py     --xdc voyager.xdc
python3 test/fortaleza_web.py   --xdc voyager.xdc
python3 test/avisos_web.py      --xdc voyager.xdc
python3 test/colonias_web.py    --xdc voyager.xdc
python3 test/muelle_compartido_web.py --xdc voyager.xdc
python3 test/pausa_iconos_web.py --xdc voyager.xdc
```

`test/personal_web.py` (reescrito, 11 bloques): tres perfiles aislados con bus
compartido. Comprueba que «Escribir» abre el hilo sin permiso ni código, que el
primer mensaje llega, que el aviso de que no va cifrado está a la vista, que el
historial sobrevive al cierre, que bloquear corta la entrada sin borrar nada y
que ninguna pareja ve lo de la otra. Cuota y transporte caídos dejan el borrador
intacto; el eco doble no duplica; sin IndexedDB el buzón se declara cerrado y
Grupo sigue usable.

`test/activos_web.py` (actualizado): la lista sigue saliendo de la radio de
presencia y no del historial; la fila lleva **«Escribir»** y abre el hilo de esa
pareja con el cuadro listo, con el aviso de que no va cifrado; el primer mensaje
llega a Iria y la fila pasa a **«Hilo abierto»**; al apagarse la señal, la fila
se apaga y luego se olvida.

Las suites de las relaciones (coordenadas, amistad, enemistad, facciones, entrega
en mano, moción) se han adaptado a la puerta única: abren el hilo por
`openThread` y ya no piden ni verifican nada. La entrega de coordenadas sigue
siendo de la pareja gracias al destinatario explícito del mensaje.

**Destinatario obligatorio.** Sin sobre que sólo abra su pareja, el mensaje en
claro lleva `to` y cada piloto descarta lo que no va dirigido a él. Lo detectó
`coordenadas_web.py`: sin ese campo, un tercero aceptaba tarjetas ajenas.

`test/avisos_web.py` (migrado): el rail pierde la categoría «Solicitud personal»
—sólo quedan marcas de **p** y **g**— y la suite recorre el camino nuevo: «Escribir»
desde la lista, primer mensaje que ya avisa, resumen de vuelta sin solicitudes y
reapertura sin repetición. `test/colonias_web.py` y `test/muelle_compartido_web.py`
seguían afirmando la tarjeta antigua (`private-key.v1` con `pk`) y ya comprueban
`voyager.private-pilot.v1` con su allowlist exacta.

Capturas nuevas en `build/qa-165/`: `01-escribir-desde-la-lista`,
`02-hilo-en-claro`, `03-conversacion-en-claro`, `13-lista-con-piloto`,
`15-ficha-a-personal`, `16-lista-hilo`, `17-lista-sin-senal`. Las cuatro que
acompañan al manual se archivan en `docs/capturas/privado/` como **93–96**, que
son los números que usa la serie de capturas.

## Lo que no se toca

Grupo, la radio de presencia, la amistad, la enemistad, las facciones, la
entrega en mano, las coordenadas y todo lo de la 1.6.4 (superficie fortaleza,
bloqueo orbital, estación) siguen exactamente como estaban: sus pruebas están en
verde y sus censos no cambian.
