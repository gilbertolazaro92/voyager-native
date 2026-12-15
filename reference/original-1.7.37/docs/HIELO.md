# Hielo de superficie · Voyager 0.53.3

> **Edición actual, 0.53.7:** el agua frena y permite nadar; la lava es más viscosa y causa quemaduras. Las cifras de caudal y las instrucciones siguientes corresponden a la edición histórica indicada. [Interacción actual, controles y rumbos →](INMERSION.md)


En la tundra y en el yermo glacial, EVA puede atravesar a pie una laguna congelada. Sólo es sólida la **primera fila de agua en reposo y a cielo abierto**; las filas inferiores siguen líquidas. Si un bloque está parcialmente lleno, la placa empieza en la superficie real del agua, no en el borde de la cuadrícula.

| Edición normal | Al pisar la placa | Al caer sobre ella |
|---|---|---|
| 0.53.2 | Sostiene a EVA. | También la sostiene. Todavía no hay rotura por altura. |
| 0.53.3 | Sostiene a EVA. | Hasta **5 bloques inclusive**, resiste; por encima de 5, se abren sólo las columnas bajo las botas. |

## Una excursión en NOXAXI-939

1. En **Jugar → Cargar partida → Rumbo**, escribe **`V1-2X-G00`**. Este rumbo inicia una expedición normal, sin equipo regalado. Para conservarla, guárdala en una ranura libre. Si el planeta ya estaba visitado en una partida anterior, actualizar no le añadirá esta laguna.
2. Camina unos **13 bloques a la izquierda** de la rampa y entra en la vaguada. Verás una franja de cuatro bloques azul claro sobre el agua más oscura. Camina hasta el centro: EVA queda de pie sin tocar el fondo.

![EVA de pie sobre cuatro placas de tundra](capturas/hielo/placa.png)

3. **Sin usar la broca**, sube en vertical con el jet hasta que haya unos **seis bloques** entre las botas y la placa. Suelta el empuje y cae recto. La abertura tiene el ancho que tocan las botas: en el centro de esta laguna se abren dos columnas, mientras las dos de los extremos siguen congeladas. No recibes mineral por romper el hielo. La caída continúa hasta el siguiente apoyo real.

![EVA atraviesa el centro de la placa](capturas/hielo/impacto.png)

4. Quédate un momento en el agua. Aunque se calme, la placa **no se cierra por encima del casco**. Para ver la recongelación, usa el jet, sal del hueco y espera en la orilla. Verás reaparecer la misma franja clara, con agua líquida debajo.

![La abertura permanece libre mientras EVA está en ella](capturas/hielo/abertura.png)

![EVA fuera de la cubeta; la superficie vuelve a estar helada](capturas/hielo/rehielo.png)

**Otro experimento:** desde la placa intacta, apunta a la tierra del fondo bajo el extremo derecho y mantenlo hasta completar una sola extracción. El agua ocupa el hueco y la placa que pierde apoyo se libera: nada queda flotando sobre aire. Puedes guardar durante el desagüe.

## Qué se conserva

- La altura se mide desde el último apoyo o el punto más alto de la caída hasta la superficie de contacto. **Cinco bloques = 80 píxeles del mundo**; no se redondea hacia arriba ni se usa la velocidad como umbral. Subir contra la placa desde abajo no cuenta como caer sobre ella.
- El **hielo geológico del terreno** no se agrieta por caída. Si una bota toca roca firme y la otra hielo lacustre, sólo cede la segunda superficie; la roca sigue sosteniendo al traje. La rotura no modifica el umbral histórico del daño por caída (unos ocho bloques). Si EVA atraviesa el hielo, el juego evalúa el daño al aterrizar realmente, no dos veces.
- La espera térmica es de **120 pasos de superficie con agua en reposo** (dos segundos a 60 Hz); se examinan como máximo cuatro columnas pendientes por paso. Si la columna está ocupada, espera otro turno. En pausa, interiores y órbita no corre la simulación de la superficie. No se congela una cascada, la lava ni agua bajo techo.
- La placa y su tiempo de espera se guardan por cuerpo. No se duplica el agua: las mismas unidades quedan inmóviles o vuelven a fluir. Se conserva también la altura de una caída en curso, de modo que guardar justo antes del impacto no cambia si se rompe la placa. No se añaden cubetas retrospectivamente a cuerpos visitados; no se alteran el suelo de la nave, la minería ni las vetas.

## Cómo se verificó

**XDC normal, Chromium con teclado/ratón y WebKit con táctil.** En el mismo rumbo, una caída jugada de **6,857 bloques** terminó sobre el hielo en 0.53.2 y en el fondo de la laguna en 0.53.3. En la segunda edición, las columnas 135 y 136 se abrieron; 134 y 137 no. Se conservaron las **224 unidades de agua del planeta** y la mochila quedó vacía. Después de la salida volvieron a estar las cuatro placas. Guardar en el aire reprodujo 300 pasos, incluida la rotura; guardar dentro de la brecha no la cerró al cargar.

| Caída de ensayo en la misma placa | Resultado en 0.53.3 |
|---|---|
| 4,99 bloques | Cuatro placas; EVA queda de pie sobre la superficie. |
| 5 exactos | Cuatro placas; EVA queda de pie sobre la superficie. |
| 5 + 1/1024 de bloque (80,015625 px) | Cede la columna bajo las botas; las otras tres se conservan. |

Los ensayos de modelo cubren además la salida a pie de una cornisa (cinco frente a seis bloques), una placa parcial, la costura del planeta, un apoyo mixto de roca y agua, un golpe desde abajo y la vida de EVA al tocar fondo. Otro ensayo desagua **7.680 unidades** desde un depósito de **32 × 15 bloques** con 32 placas iniciales. Se conserva la masa sin hielo suspendido ni tapas en la cámara subterránea. Las cifras de tiempo del banco de rendimiento no son FPS de un teléfono.


**Coste A/B de .53.3 frente a la base sin hielo (.53.1).** Chromium 159; dos depósitos de 480 bloques, resolución interna 417 × 186, 480 pasos dibujados por edición y perfil. El percentil 95 del paso completo pasó de 4,8 a 5,2 ms con CPU normal, y de 31,6 a 30,3 ms con ralentización ×4. En .53.3, el P95 de los pasos activos del simulador de líquidos fue 0,6 / 2 ms, con un máximo de 48 visitas de líquidos por paso. Es una medición de banco con variabilidad, no una promesa de velocidad ni una prueba de Delta Chat en un teléfono.

```sh
python3 make.py && npm run check && npm test
python3 test/hielo_web.py --base /ruta/voyager-0.53.2.xdc
python3 test/impacto_web.py --base /ruta/voyager-0.53.2.xdc
python3 test/hielo_coste_web.py --base /ruta/voyager-0.53.1.xdc
python3 scripts/probar_agua.py --port 8133  # / juego · /guia.html cuaderno con fotografías
```

Las pruebas web requieren Playwright, Chromium y WebKit; no sustituyen una prueba en un teléfono físico con Delta Chat. [Agua](AGUA.md) · [Lava y tiempos de la broca](LAVA.md).
