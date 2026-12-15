# Señal de retorno · Voyager 0.54.7

**Serie 0.54: Mundos indómitos / Untamed Worlds.** Al perder toda la vida, el visor dice **«EVA se ha desconectado»**. Alondra recupera el traje, no la carga. Si llevabas algo en la mochila, te espera en una caja blindada de luz ámbar. No necesitas empezar otra partida.

## Probarlo en Nácar

[Descarga la visita a la esclusa de Nácar](ruta/NACAR-LR01.voyager.json). En **Jugar → Importar partidas**, elige el archivo y confirma en un espacio importado libre. Luego abre **Jugar → Cargar partida → Importadas**. No tienes que sobrescribir ninguna ranura local.

1. Estás en la **esclusa 01**, en órbita de **HELEDA-580** (Sol, G00/P4). Alondra sigue atracada. Abre la mochila y elige **LR-01** en la pestaña **EVA**. La ficha muestra la caída en **Nácar / Sala de registro**, en X 204. Hay seis unidades de chatarra en la caja. Cierra la ficha y la mochila.
2. Camina hacia la derecha y usa la puerta a la **Galería de antenas 02**. Crúzala y entra por la puerta derecha a la **Sala de registro 03**. No hace falta disparar. Cuando te acerques a X 204, la lectura del visor cambia de distancia y aparece la acción **Cofre de retorno**.
3. Usa **E** en teclado, **X / □** en mando o **B** en pantalla táctil. Los pestillos cierran y la caja se deshace en bandas. Comprueba las seis chatarras en la mochila: como era la última llave, **LR-01 ya no aparece**. El cofre normal del fondo sigue allí, con sus propias existencias.

[La ficha en la esclusa](capturas/retorno/llave.png) · [La caja de luz ámbar en la sala 03](capturas/retorno/sala-03.png).

## Qué hace cada control

| Acción | Teclado / ratón | Mando estándar | Táctil |
|---|---|---|---|
| Abrir mochila → ficha LR-01 | **I**, después **K**, o clic en LR-01 | **Vista/Select**, después **L3** | Mochila → EVA → **LR-01** |
| Ver otra señal | **← / →** o clic en las flechas | Cruceta izquierda / derecha | **< / >** |
| Elegir **Guiar**, **Apagar guía** o **Volver** | **↑ / ↓** y **Enter**, o clic | Cruceta arriba / abajo y **A** | Toca la orden |
| Recuperar en el lugar | **E** | **X / □** | **B** |

El llavero no ocupa ninguno de los **16 huecos**. La señal más reciente empieza seleccionada. Puedes cambiarla o apagar el indicador; hojear una ficha no cambia la ruta ni permite viajar. En el mundo correspondiente, el visor da rumbo, distancia en bloques y profundidad del cofre. Para una ruina indica su entrada antes de entrar; dentro, identifica la sala. En otra estrella o mundo, consulta la ficha. **No hay viaje automático.**

## Qué cae y qué se conserva

- **Dentro del cofre:** todas las pilas de la mochila, también las favoritas y los módulos comprados sin instalar. Las marcas de favorita se conservan. Cuando una pieza de nave está en una caja, la ficha de equipo remite a su señal.
- **Con EVA y Alondra:** créditos, broca, traje, mejoras instaladas y bodega. Otros cofres y anteriores llaves no se tocan. Con la mochila vacía sólo hay desconexión y regreso.
- **Punto de caída ≠ apoyo de la caja.** En el exterior se busca suelo seguro en el espacio comunicado, respetando la costura del mundo, la altura del traje, las orillas y los accesos. Si se perfora un apoyo o se rompe una placa de hielo, la caja puede moverse a la repisa próxima sin alterar el terreno ni borrar el punto de caída. La broca no rompe la caja; no caduca.
- **En interiores**, L-07, D-12 y Nácar conservan el cofre en la sala donde cayó EVA, fuera de los umbrales. En tierra vuelve al pie de la pasarela; en Nácar, al lado seguro de la esclusa de atraque. La vida restante de los guardianes y el contenido de los cofres normales no cambian por el rescate.
- **Reconexión automática:** unos 1,3 s de pérdida de señal y 0,8 s de reconstrucción de botas a casco. Mundo y daño esperan. La vida, el escudo y la reserva de propulsor vuelven a sus máximos instalados. Los **3 s de protección empiezan al recuperar el control**. No se reposta Alondra por rescatar a EVA. El movimiento reducido usa fundidos, sin barrido ni destellos.

## Recuperación y guardado

La llave abre **una sola caja y a su lado**. Puedes abrir cualquier caja pendiente, no sólo la que sigues. Si coinciden dos al alcance, se te pide elegir. Si falta espacio se indica el número exacto de huecos: **no se mueve ni una unidad y no se gasta la llave**. Haz sitio, por ejemplo enviando materiales a bodega en el radio de la pasarela, y vuelve. Con sitio, toda la carga pasa en una sola operación.

Cada guardado reúne estrella, cuerpo, sala, coordenadas originales, apoyo actual y pilas por señal. El registro viaja también en exportaciones, cambios de cuerpo y saltos entre estrellas. Ni morir ni recuperar sobrescriben una ranura. Cargar un guardado anterior restaura aquel momento, no mezcla sus tumbas con las de la sesión que dejas. Una partida antigua no recibe tumbas retroactivas. **Perder a Alondra en un encuentro orbital sigue siendo un remolque**; no deposita la mochila de EVA.

[Reconstrucción exterior](capturas/retorno/pasarela.png) · [Dos huecos que faltan, sin transferencia](capturas/retorno/sin-espacio.png).

## Verificación reproducible

- `python3 make.py && npm run check && npm test`: contratos de juego, incluidos secuencia y protección; dos muertes con carga y una sin carga; 250 pares de mochilas; costura, lava, hielo y minería del apoyo; ruinas, persistencia, viaje y remolque.
- `python3 test/retorno_web.py --visit VISITA.voyager.json --shots CAPTURAS`: ruta desde la pasarela, vuelo a Nácar, carga del cofre normal, muerte por un custodio, regreso a la misma sala y cobro. Chromium con teclado y mando estándar simulado; WebKit con entrada táctil y movimiento reducido. El archivo guardado se importa en un perfil vacío y se vuelve a jugar.
- `python3 test/retorno_heredado_web.py --base XDC_0.54.6`: caída por gravedad sobre una ranura de la edición anterior. Mochila saturada, falta de dos huecos, envío de dos pilas a bodega y recuperación del oro favorito y del núcleo RI-01. Se vuelve a cargar la ranura original y se coteja con sus bytes anteriores.
