# Pruebas · 1.6.6 · La amistad, en el hilo

Esta entrega cambia **un solo camino** y lo deja dentro de lo que ya había: la
solicitud de amistad deja de ser un aviso aparte y pasa a ser **un mensaje** en
el hilo privado de esa persona, con **«Aceptar» y «Rechazar»** dentro.

## Qué cambia

| Antes (1.5.1 – 1.6.5) | Ahora (1.6.6) |
|---|---|
| La propuesta se anunciaba en el grupo y se respondía en **Opciones del contacto**. | La propuesta se escribe en el **hilo privado** de la pareja: llega como mensaje sin leer, con nombre y sin texto libre. |
| El aviso del HUD sólo contaba mensajes de texto; la propuesta era otra cosa. | La solicitud es **un mensaje más**: enciende el aviso del HUD como cualquier otro, sin nombre ni contenido en la banda. |
| «Aceptar la amistad» y «Rechazar» vivían en el desplegable del menú. | Los dos botones están **en el propio mensaje**. Al responder, el mensaje cambia de texto y los botones desaparecen. |
| El hecho quedaba en el libro de amistades y en el grupo. | Además queda **escrito en el hilo de los dos**: la propuesta, la respuesta y, si nadie contesta, la caducidad a los siete días de juego. |

Lo que **no** cambia: el evento sigue siendo el de la 1.5.1 (`voyager.friend.v1`,
con su reloj lógico y su caducidad), la amistad sigue siendo bilateral, el
anuncio del grupo sigue llevando los dos nombres, y la enemistad, la paz, las
facciones y la entrega en mano no se tocan.

## Cómo se ve

`Pausa → Jugadores activos → Escribir` abre el hilo; en **Opciones del
contacto → Proponer amistad** la propuesta se escribe sola en la conversación.
En el otro lado aparece como un mensaje con el rótulo **«Solicitud de amistad»**
y dos botones: **Aceptar** (principal) y **Rechazar**. Un mensaje ya respondido,
caducado o de una amistad rota se lee pero **no ofrece botones**: no se pulsa lo
que no puede cambiar nada.

## Pruebas ejecutadas

```
python3 make.py                 # XDC e index.html
node test/smoke.js              # 605 comprobaciones, todas en verde
npm run check                   # sintaxis de 223 módulos
python3 test/personal_web.py    --xdc voyager.xdc   # incluye el bloque 4 bis
python3 test/relaciones_web.py  --xdc voyager.xdc
python3 test/enemistad_web.py   --xdc voyager.xdc
python3 test/facciones_web.py   --xdc voyager.xdc
python3 test/intercambio_web.py --xdc voyager.xdc
python3 test/mocion_web.py      --xdc voyager.xdc
python3 test/bloqueo_web.py     --xdc voyager.xdc
python3 test/activos_web.py     --xdc voyager.xdc
python3 test/coordenadas_web.py --xdc voyager.xdc
python3 test/avisos_web.py      --xdc voyager.xdc
python3 test/colonias_web.py    --xdc voyager.xdc
python3 test/muelle_compartido_web.py --xdc voyager.xdc
python3 test/radio_web.py       --xdc voyager.xdc
python3 test/franjas_web.py     --xdc voyager.xdc
python3 test/pausa_iconos_web.py --xdc voyager.xdc
```

`test/personal_web.py` gana el bloque **4 bis**: una pareja nueva (Mar–Noa)
recorre el camino entero. Mar propone desde el hilo; en Noa consta **un mensaje
sin leer** (`count()===1`, `hudHints()` de tipo `p`) y no hay ninguna marca de
«solicitud» en la banda; al abrir el hilo hay **una** tarjeta de solicitud con
los **dos** botones y **ninguno** repetido en el menú; aceptar deja
`friend===true` en los dos lados, borra los botones y deja escritos los dos
hechos en el historial de la pareja.

`test/relaciones_web.py` comprueba lo mismo en su propia pareja y añade que el
menú ya **no** duplica los dos botones; `enemistad`, `facciones` e
`intercambio` aceptan la amistad **pulsando el botón del mensaje**, que es el
camino real del jugador.

## Capturas

`docs/capturas/amistad/97-solicitud-en-el-hilo.png`: el hilo de Noa con el
mensaje de Mar, su rótulo y los dos botones.

## Límites

- El mensaje de la solicitud **no lleva texto libre**: las palabras las pone el
  juego, en el idioma de quien lee. No se puede usar para hablar antes de que el
  otro acepte.
- La propuesta caduca a los siete días de juego; la amistad hecha no caduca.
- Bloquear a un piloto sigue cortando lo que llega de él; el mensaje de amistad
  no es una excepción.
