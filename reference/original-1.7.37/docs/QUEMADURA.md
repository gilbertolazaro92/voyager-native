# La primera bota · Voyager 0.53.8

**Rumbo `V1-12L-G00` · ZYXOSS-843.** En **Jugar → Cargar partida → Rumbo**, introduce el código. Sal de la rampa hacia la derecha: a unos **22 bloques** está la orilla naranja. Guarda antes de entrar. No hace falta importar una partida, esperar a la noche ni conseguir equipo.

| Situación | Qué mirar en EVA |
|---|---|
| Primer paso | En cuanto la punta de una bota roza la lava, su junta se enciende. Dos llamas cortas nacen allí donde el traje corta la superficie, incluso si el centro de EVA todavía está en seco. |
| Vadeo | Al avanzar se oscurecen las placas alcanzadas; las uniones se ven al rojo sobre el tinte ámbar. No se chamuscan las partes que siguen limpias ni la broca. |
| Natación | Unos cuatro bloques más allá empieza la brazada. Arriba y abajo mueven a EVA sin gastar jet. Si el casco asoma, puede haber fuego al aire; al quedar toda EVA bajo la superficie sólo se ven el traje y sus juntas, sin llamas submarinas. |
| Regreso | Nada hacia arriba y a la izquierda, por la orilla baja. En cuanto dejas de tocar la lava, cesan **a la vez** las llamas y el daño. El brillo de cada junta se enfría en hasta **1,15 s**; el último tizne se borra en **2,4 s** de juego desde que su placa dejó de tocar la lava. No hay vapor ni daño residual. |

![EVA roza la lava con una bota; el casco y la herramienta siguen limpios](capturas/quemadura/bota.png)

![Detalle del vadeo: dos lenguas por encima de la superficie y placas oscuras debajo](capturas/quemadura/vadeo.png)

![Al salir, las llamas se han apagado y las marcas siguen en las piezas del traje](capturas/quemadura/salida.png)

![EVA bracea bajo la superficie sin llamas submarinas](capturas/quemadura/nado.png)

**Lo que no cambia.** Se pierde 1 punto de salud al entrar, más `1,5 + 2,5 × fracción del cuerpo en lava` por segundo de contacto. El escudo no absorbe ese daño. La pausa no consume salud ni tiempo de enfriamiento. El agua conserva su tinte azul y no inicia quemaduras: puedes comprobarlo con `V1-FV-G00`. La [guía de inmersión](INMERSION.md) describe nadar, el halo nocturno, las placas de hielo y el caudal de cada líquido.

![En tierra, las juntas ya no emiten luz y las últimas manchas de las botas aún se distinguen](capturas/quemadura/residuo.png)

**Partidas.** Una ranura de 0.53.7 guardada dentro de la lava recupera el aspecto de EVA sin repetir el punto de daño de entrada. Una ranura de 0.53.8 conserva por separado el tiempo de cada marca, también en tierra. No es necesario empezar de nuevo.

## Verificación reproducible

Desde la raíz del proyecto, con Node y Python 3. Para las pruebas web hacen falta Playwright, Chromium y WebKit. Las imágenes son recortes o capturas completas del lienzo del juego, no sprites de la muestra.

```sh
python3 make.py
npm run check && npm test
python3 test/quemadura_web.py --base /ruta/voyager-0.53.7.xdc --shots /ruta/capturas
python3 test/viscosidad_web.py --base /ruta/voyager-0.53.7.xdc
python3 test/inmersion_web.py
```

El banco de píxeles compara a EVA en la misma pose con y sin la capa de quemadura, conserva el tinte anterior y verifica por separado la opacidad de la herramienta y el aire encima de las bocas de lava. Las capturas se obtienen en una expedición normal. No hay ayudas de prueba dentro del juego distribuido.
