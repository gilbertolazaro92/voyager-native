# Inmersión con EVA · reglas de 0.53.7

La edición 0.53.8 conserva estas reglas y añade [juntas incandescentes, llamas y carbonización en el traje](QUEMADURA.md). Las mediciones y fotos de esta página se tomaron en 0.53.7.

## Agua · ORBUMA-835

**Prueba en una partida nueva:** Jugar → Cargar partida → Rumbo → **`V1-FV-G00`**. En ORBUMA-835 camina a la derecha de la rampa. En unos 25 bloques llegarás a la parte más profunda de la laguna. No hace falta minar ni llevar equipo.

1. Entra despacio. Primero se ven azules las botas, sin que cambie el color del casco. El borde del tinte sigue el nivel de cada columna, incluso si no está llena.
2. Continúa hasta que **48 píxeles del cuerpo** estén sumergidos, contados desde las botas. EVA cambia la zancada por brazadas alternas. Una laguna honda no basta si EVA está flotando por encima de ese nivel. Menos de tres bloques es vadeo.
3. Usa **arriba** para subir y **abajo** para sumergirte. Sirven las flechas, el stick o la cruceta, y el control táctil. El ascenso puede acabar en la superficie; no gasta combustible ni enciende el jet al cruzarla. Al salir, suelta arriba y vuelve a pulsarlo para usar el jet normalmente.
4. Guarda en mitad de una brazada y pulsa **Continuar**. La posición, el movimiento, el combustible y la fase de la animación se recuperan. El agua no hace daño por contacto. Una placa de hielo intacta no cuenta como agua líquida.

**Mediciones de referencia** (EVA de serie, banco plano): 36,04 px/s en seco; 27,30 con un bloque del traje en agua; 22,88 con dos; 18,02 en inmersión completa. El movimiento del traje no altera el caudal del agua. La simulación del agua sigue actualizándose cada cuatro pasos fijos.

![Botas y pantorrillas cambian de color al vadear; el casco queda fuera](capturas/inmersion/vadeo.png)

![EVA bracea en la laguna. Captura de la prueba con controles táctiles](capturas/inmersion/brazada.png)

## Lava · ZYXOSS-843

En **Jugar → Cargar partida → Rumbo** introduce **`V1-12L-G00`**. Guarda antes de entrar. Desde la rampa, ve a la **derecha unos 22 bloques** hasta el borde naranja; unos cuatro bloques más adelante ya puedes nadar. Si sólo quieres ver el resplandor, quédate en tierra al anochecer. No hace falta tocar la lava para iluminarla.

- **Basta una bota.** En el primer contacto aparece *Quemadura: sal de la lava*. Pierdes 1 punto de salud de entrada y entre 1,5 y 4 puntos/s mientras dure el contacto. Es daño térmico directo, no un disparo contra el escudo. Al salir, la pérdida se detiene. No se reinicia el golpe de entrada al continuar una partida sumergida. **El agua no quema.**
- **Nado sin jet.** La misma regla de tres bloques activa las brazadas en lava. A inmersión completa, EVA de serie hace **5,77 px/s** en horizontal frente a **18,02 px/s** en agua; en vertical sube a 8,37 y baja a 9,61 px/s frente a 27 y 31 en agua. El visor distingue *Vadeo*, *Natación* y *A flote*. Para salir, mantén arriba y apunta hacia la orilla baja más próxima; no intentes atravesar un muro.
- **Color local.** Sólo el traje y la herramienta que cruzan la superficie líquida toman el color del medio. El agua deja la parte sumergida azul y la lava ámbar. El halo nocturno, en cambio, es una luz tenue que también alcanza la orilla: se extingue a unos **dos bloques** de las bocas expuestas, no afecta a la interfaz y desaparece de día.
- **Caudal.** Cada celda sigue teniendo 16 unidades. El agua mantiene su tic cada **4 pasos** y las mismas transferencias. La lava pasa de un tic cada 12 pasos a **uno cada 24**, con un máximo de **4 unidades en caída directa** y **2 en transferencias laterales** por operación. El resto permanece en origen. No hay pérdida de masa ni repoblación al cargar un derrame antiguo.

![EVA junto al borde; la vida empieza a bajar en cuanto toca la lava](capturas/inmersion/botas.png)

![Luz tenue sobre la orilla de noche; el cielo distante y los paneles no reciben el halo](capturas/inmersion/noche.png)

![Brazada en la cuenca caliente y órdenes de natación en el visor](capturas/inmersion/lava-nado.png)

**Para abrir una brecha sin quemarte:** `V1-22-G00`, en TARIRA-119. Desde la rampa ve 13 bloques hacia la izquierda. Quédate en la orilla derecha y perfora la arena justo debajo del extremo de la lava. Si guardas en mitad del derrame, vuelve con **Continuar** y verás cómo sigue desde ese punto.

### Reproducir las comprobaciones

Desde la raíz del proyecto, `python3 make.py && npm test` prueba la frontera de 48 px, fuerza de las brazadas, coste de combustible, salida a la orilla y quemadura. Las pruebas web requieren Playwright con Chromium y WebKit:

```sh
python3 test/inmersion_web.py
python3 test/viscosidad_web.py --base /ruta/voyager-0.53.6.xdc
python3 test/inmersion_coste_web.py --base /ruta/voyager-0.53.6.xdc
```

Las fotos proceden del XDC jugable. La prueba visual usa el mismo encuadre a mediodía y a las 23:00 para aislar la luz nocturna. Las rutas para jugar no fuerzan la hora ni modifican el terreno.

### Resultados en la 0.53.7

| Qué se comparó | Resultado |
|---|---|
| Cruce por la orilla en Chromium y WebKit | 115 píxeles opacos bajo la superficie recibieron el color correspondiente; los 1.045 que quedaron por encima no cambiaron. No se modificó la transparencia ni se desplazó la punta de la herramienta. |
| Mismo fotograma con y sin halo | A mediodía no cambió ningún píxel. A las 23:00, el mayor cambio de un canal fue 44/255 en Chromium y 47/255 en WebKit; no hubo cambios más allá de las bocas y su radio de dos bloques (tolerancia de rasterizado: 2 px). |
| Cargar sumergida | En el agua se reprodujeron 95 pasos de brazada; en lava, 90 pasos de posición, salud, combustible y animación. La pausa no aplicó quemaduras. |
| Migrar un derrame desde 0.53.6 | El agua reprodujo 150 pasos, incluida la cola de celdas activas, sin diferencias. La lava conservó sus 1.168 unidades y su fase pero siguió con el nuevo ritmo. |
| Dos depósitos grandes en el banco de modelo | 7.680 unidades de cada líquido, sin mezcla ni pérdida. Hasta 48 visitas combinadas por paso. |

**Coste en Chromium**, con contexto táctil y lienzo 834 × 372: 288 pasos por edición y perfil de CPU, cada paso incluye dibujo y una lectura de vuelta del lienzo. La mediana .6 → .7 pasó de 5,15 a 5,90 ms sin ralentización; con CPU emulada a 4×, de 28,70 a 33,65 ms. No es una medición de FPS de pantalla ni una prueba en un teléfono físico.
