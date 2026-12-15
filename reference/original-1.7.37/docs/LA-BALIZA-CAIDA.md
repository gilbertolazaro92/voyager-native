# La baliza caída · Voyager 0.54.2

En el hielo puede quedar una veleta de campaña con el alojamiento del sensor vacío. No hay que comprar nada: la pieza sigue unida al mástil por un cable azul. La recompensa no son créditos, sino una señal que Alondra podrá leer antes de que nieve en ese planeta.

## Una excursión desde la rampa

Guarda primero la expedición que tengas abierta. En **Jugar → Cargar partida → Rumbo** escribe **`V1-4-G00`**. Abres una expedición aparte, sin sustituir ranuras. Empiezas en **MIROSS-831 (P3)**, un yermo glacial de 640 columnas.

1. **Busca la veleta.** Desde el pie de la rampa está a unos **20 bloques al este** (derecha). Si prefieres empezar por una pista, sigue hasta la esclusa del **L-07**, a 33 bloques al este. Dentro, entre los dos cofres, hay una hoja sujeta a la pared. Acércate y elige **Leer parte de campo**. En este mundo, su autor dejó la veleta al oeste de la esclusa.
2. **Sigue el cable azul.** En MIROSS avanza cinco bloques hacia la derecha desde el mástil. Termina en un conector con una cinta azul. Colócate a su lado, cambia la Screw-It-All a **Broca** y apunta justo debajo. Retira los dos bloques que cubren el sensor. Si el saco está lleno, haz espacio para el material excavado; la pieza no necesita una casilla propia. Los disparos no la desentierran.
3. **Recoge el sensor y vuelve.** Cuando aparezca **Recoger sensor**, pulsa **E** (teclado), **B** (táctil) o **X** (mando estándar). EVA lo engancha al traje. Vuelve al mástil y usa el mismo botón para **Reinstalar sensor**. No necesitas regresar a Alondra. Seleccionar de nuevo el mástil sólo consulta la señal; no entrega otra pieza.
4. **Sigue explorando.** En la superficie de este mundo, Alondra muestra **«Se acerca una nevada»** durante unos segundos. Normalmente llega unos **20 segundos antes** del comienzo del frente. Si enciendes la baliza muy tarde en una calma, puede quedar menos margen. No anuncia como futura una nevada que ya haya empezado. No hay cuenta atrás, flecha, daño climático ni cambio en la duración de la tormenta.

![El sensor al descubierto; a la izquierda, el alojamiento vacío de la veleta.](capturas/baliza/sensor.png)

[La hoja de campo en L-07](capturas/baliza/parte.png) · [Aviso de Alondra en el visor táctil](capturas/baliza/aviso.png) · [Llegada del frente sin contador en pantalla](capturas/baliza/nevada.png).

## Qué se conserva

- Puedes irte con el sensor enterrado, al descubierto, sujeto al traje o reinstalado. Tanto los cortes en el suelo como la pieza pertenecen a **esa estrella y ese cuerpo**. No se vende en ORBE ni sirve para reparar otro mástil.
- Si guardas **después del aviso**, Continuar no lo repite ni empieza una calma nueva. Se conserva la fase en curso del tiempo de ese mundo; no hay un segundo reloj para la misión ni transcurre tiempo real con el juego cerrado.
- Sólo se intenta colocar una B-03 en la **primera visita a un yermo glacial EXTENSO**. Una tirada independiente por planeta da un 60 % de candidatos; hace falta además un tramo natural apto para todo el cable. No se tallan cuevas, no se drenan lagunas ni se mueven ruinas para hacerle sitio. Los mundos no elegidos siguen teniendo sus recorridos previos.
- Si hay un L-07 en ese planeta, el más cercano al mástil conserva el parte. El rumbo se calcula desde **su esclusa**, por el trayecto corto alrededor del planeta, no desde Alondra ni desde la cámara. Sin laboratorio no hay una pista ficticia: la veleta y el cable bastan.
- Los mundos visitados hasta 0.54.1 no reciben balizas retroactivamente. No hace falta empezar de cero para descubrir una en **otro destino que no hayas visitado**. Ver una ficha del Atlas no cuenta como visita. En esta entrega no se amplía ningún mapa.

## Pruebas y reproducción

Las mismas 96 cartas de [Horizontes](HORIZONTES.md) dan **897 superficies**. Los dos XDC coinciden en anchuras, huellas de terreno, rampas, ruinas, patrullas, población y líquidos, incluidas las placas de hielo. De **74 yermos glaciales extensos**, **48** tienen una baliza y **42** de éstos tienen también un parte en L-07. Son recuentos de la muestra, no cuotas impuestas al generador. Distancia mediana desde el pie de rampa al mástil: **74,5 bloques**.

```sh
python3 make.py && npm run check && npm test
python3 test/comparar_balizas.py --base /ruta/a/voyager-0.54.1.xdc
python3 test/baliza_web.py --base /ruta/a/voyager-0.54.1.xdc
```

El recorrido de navegador abre el XDC sin red con Chromium/teclado-ratón y WebKit/táctil. Sale del menú, lee el parte, extrae los bloques, guarda con la pieza suelta y transportada, exporta, importa en un perfil vacío, vuela a una luna, regresa, repara y espera dos nevadas. La comprobación de preaviso observa la notificación dibujada y el cambio de fase de `Weather`, sin forzar el clima. Las pruebas de integración también recorren una baliza que cruza la costura 383→0 y un salto estelar con sensores independientes. Un guardado auténtico de la edición anterior y una primera visita nueva a MIROSS sirven como controles.

**Alcance de esta versión:** una sola pista local, la del L-07 a B-03. Los rastros entre más destinos, las nuevas variantes de laboratorio y la marca personal quedan para entregas posteriores; no están ocultos en esta edición.
