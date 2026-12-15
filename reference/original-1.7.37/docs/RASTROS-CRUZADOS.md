# Rastros cruzados · 0.54.3

**Dos testigos, un destino.** Un laboratorio da el rumbo desde su esclusa; una placa de sondeo orienta desde la antena de su propia cúpula y describe un rasgo del destino. No se enciende un objetivo al recoger ambos: puedes llegar con una pista, con las dos en cualquier orden o sin leer ninguna. Los cofres no son interruptores de misión.

## Excursión: RADEON-314

Guarda tu partida si la necesitas. En **Jugar → Cargar partida → Rumbo** introduce **`V1-B4-G00`**. En el planeta inicial RADEON-314 encontrarás tres referencias. Distancias aproximadas desde el pie de la rampa (este = derecha):

| Lugar | Cómo reconocerlo | Qué te aporta |
|---|---|---|
| **L-07**, 48 bloques al oeste | Módulo sobre patas. Parte entre los cofres. | Dirección a la B-03 desde la esclusa. |
| **D-12**, pozo a 36 bloques al este | Antena partida. Sigue el cable corto al extremo del pozo; baja con la broca hasta la galería. | La placa sitúa la veleta al oeste de la antena y el racor al oeste del mástil. |
| **B-03**, 26 bloques al este | Veleta escarchada y cable azul. | El sensor está cinco bloques al oeste del mástil. Puedes recuperarlo incluso si no entras en ninguna ruina. |

**E**, **B táctil** o **X del mando** junto a la hoja o la placa abre su texto. **Volver** lo cierra. Guardar y cargar, o regresar desde otra luna, conserva cuáles has leído. Una baliza reparada con otro punto reconocible puede retransmitir un rumbo al consultarla.

[Parte del laboratorio](capturas/rastros/parte-keys.png) · [Placa de la cúpula](capturas/rastros/placa-keys.png)

## Qué pasa en otros mundos

Las notas se enlazan después de colocar las ruinas y la baliza, sobre **el mismo cuerpo y la misma estrella**, por el trayecto corto aunque cruce el borde del mapa. Sin B-03, pueden describir una entrada real (esclusa, antena o cable del pozo). Un sitio aislado no inventa un segundo lugar. No se generan ruinas, botines ni ensanches para justificar los textos. Un planeta ya recorrido en .54.2 mantiene sus partes originales; no hay que abandonar una partida para encontrar pistas en cuerpos nuevos.

**Repetir la ruta:** `python3 make.py && npm run check && npm test`. En Chromium y WebKit con Playwright: `python3 test/rastros_web.py --base /ruta/a/voyager-0.54.2.xdc`. El recorrido visita y excava mediante controles del XDC; la prueba de integración invierte el orden y comprueba también la lectura parcial y un regreso desde una luna.

**Otros dos rumbos de contraste:** `V1-C3-G00` (ARCORN-678): hay una placa de D-12 hacia B-03 pero no un L-07. `V1-7-G00` (ORBOSS-774): el racor está al este aunque cruce de la columna 383 a la 6. La [entrega de equipo](EQUIPO-DE-EXPEDICION.md) mantiene ambos recorridos.

**Muestra A/B de la 0.54.4 frente a la 0.54.2.** En 897 superficies de 96 sistemas, 208 mundos tenían 608 enlaces entre emplazamientos existentes. Entre las balizas, 37 tenían tanto un laboratorio como una cúpula que apuntaban a ellas y 11 sólo uno de esos dos tipos. Coincidieron las huellas de terreno, rampas, contenidos de cofres, población, agua, lava, hielo y balizas. Son cifras de la muestra, no probabilidades para cada partida.
