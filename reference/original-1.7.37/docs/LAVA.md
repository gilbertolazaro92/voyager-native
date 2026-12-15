# Una canción de hielo y fuego · 0.53.1

> **Edición actual, 0.53.7:** el agua frena y permite nadar; la lava es más viscosa y causa quemaduras. Las cifras de caudal y las instrucciones siguientes corresponden a la edición histórica indicada. [Interacción actual, controles y rumbos →](INMERSION.md)


> Cuaderno de la edición 0.53.1. Para la congelación y la rotura por caída de las ediciones 0.53.2 y 0.53.3, véase [Hielo de superficie](HIELO.md).

**Segundo movimiento: lava.** Esta es la edición normal de Voyager. Incluye la misma corrección de minería que **Alcaudón 0.52.15**, publicada aparte sin líquidos. No hay equipo de regalo, partida de demostración obligatoria, daño por lava, natación ni hielo superficial nuevo.

## Un sitio donde probarlo sin alterar tus ranuras

1. En **Jugar → Cargar partida → Rumbo**, escribe **`V1-22-G00`**. Es la semilla 74. Apareces en **TARIRA-119**; el código inicia una expedición normal y no guarda sobre otra.
2. Camina a la **izquierda unos 13 bloques** desde la rampa. La primera cuenca roja está en la hondonada del yermo ardiente. La roca/arena sostiene la lava; la lava por sí sola no es picable.
3. De pie en la orilla derecha, apunta al **bloque de arena justo debajo del extremo derecho** del líquido. Mantén la broca hasta que termine la grieta y suelta. La lava baja al hueco, la superficie se desnivela y luego se reparte despacio. Si no sueltas, la broca busca otro bloque que comparta un lado.
4. Pausa y guarda en una **ranura libre** mientras se derrama. Al volver con **Continuar** se recuperan la brecha y el punto de la caída. Ir a otro cuerpo y regresar no rellena la cuenca.

![EVA en el borde de la cuenca de TARIRA-119, antes de perforar](capturas/lava/ribera.png)

![La lava baja al bloque excavado bajo la orilla; controles táctiles a la vista](capturas/lava/brecha.png)

Para comparar con agua, usa **`V1-3X-G00`**: la laguna de **ORBEDA-911** está a unos 11 bloques al oeste de la rampa. [Guía de agua](AGUA.md).

## La broca en las dos ramas

Tiempo **de juego activo** para completar cada bloque. La grieta crece desde el primer paso; ver una fisura no da todavía el recurso. A 60 pasos/s, un umbral que cae entre dos pasos se completa en el siguiente.

| Terreno | Primer bloque | Vecino encadenado |
|---|---:|---:|
| Tierra y arena | 0,44 s | 0,94 s |
| Piedra | 0,68 s | 1,18 s |
| Cristal mineral | 1,00 s | 1,50 s |
| Iolita | 1,34 s | 1,84 s |
| Termoxita | 1,46 s | 1,96 s |

Son exactamente el doble de los tiempos completos de 0.52.14/0.53.0, incluido el antiguo retardo del relevo. Con **E**, ratón, **RT** o dedo, soltar antes del final deja el bloque intacto. No se ralentizan el combate, la marcha, el vuelo, la tala ni la recogida de plantas. [Alcance, prioridades y ayudas](MENU-Y-ASISTENCIAS.md).

## Cómo se genera y se conserva

- Sólo se siembra lava al visitar por primera vez un **planeta ardiente de zona caliente** con cuencas cerradas en su relieve. No se perfora un depósito artificial si el terreno no lo permite. Se respetan rampa, aparición, estructuras, vetas y emplazamientos de patrulla. No se usa el generador aleatorio del terreno para elegir la cuenca.
- Una celda admite hasta **16 unidades** de un solo líquido. La lava prioriza caer y después se nivela lateralmente, como el agua, pero su tic ocurre **cada 12 pasos** en lugar de cada 4. En un conducto vertical libre da un avance por cada tres del agua. Los tiempos de vaciado de una cuenca grande dependen también de la boca y la cola pendiente.
- El tope es **48 visitas en total por paso**, no 48 por cada líquido. En un tic coincidente se reservan hasta 24 plazas para la cola de lava y se aprovecha el cupo que el agua no usa. En reposo no hay visitas. Sólo se dibuja lo que entra en cámara. No hay actualización de caudal en mundos ausentes ni durante una pausa.
- Los dos líquidos pueden tocarse sin borrarse, transformarse ni ocupar el mismo bloque. No se ha añadido solidificación química. En una partida normal de esta entrega, las cuencas de agua y las de lava nacen en tipos de planeta distintos.
- El formato del **agua v1 de 0.53.0** permanece compatible. La lava lleva una marca independiente: además de niveles y masa se recuperan la fase y el orden de la cola. Una ranura antigua no recibe depósitos por abrirse y un registro no válido no se usa como excusa para resembrar líquido.

## Qué se midió

**En el juego normal:** Chromium con teclado/ratón y WebKit con controles táctiles alcanzaron a pie la cuenca de TARIRA-119. Una extracción bajo el extremo este `(381,158)` dejó **1.168 unidades** repartidas entre las cuencas del planeta y una sola unidad de material en la mochila. Guardar durante el derrame, cerrar y continuar reprodujo **360 pasos**. En el caso de agua importada de 0.53.0, **160 pasos** coincidieron con el cliente antiguo. Se verificaron también excavación, inventario y ranuras de un planeta caliente ya visitado. En el banco de coexistencia, una sola partida guardó y recuperó a la vez dos colas en marcha: **128 de agua + 1.168 de lava**, con otros **270 pasos** idénticos tras recarga.

**Ensayo de volumen grande:** se abrieron dos depósitos de **32 × 15 bloques**, con **7.680 unidades de cada líquido**, y se intercambió cuál atravesaba la costura del planeta. En ambas disposiciones todo el volumen llegó al recipiente inferior correspondiente, con una diferencia de altura de como máximo una unidad entre columnas. Sin solapes ni colas pendientes. Agua/lava en la primera disposición: **12.224 / 40.776 pasos** hasta reposo; al invertirla: **11.504 / 32.124**. También se abrió un par de depósitos de ese tamaño con la broca real en Chromium y WebKit: la piedra aguantó los primeros 40 pasos y se rompió en el 41; hubo dos huecos, dos piedras en la mochila y ningún material anticipado. Esta cantera de estrés no sustituye la generación de mundos.

**Coste incremental, no FPS de pantalla.** Mismo relieve, orientación, resolución interna 417 × 186 y dos bocas abiertas. Se compara **0.53.0 con agua activa** frente a **0.53.1 con agua y lava activas al mismo tiempo**. Chromium 159.0.8154.6, 480 pasos medidos por versión y perfil, en orden A–B–B–A. Tiempo de un paso + dibujo + lectura de retorno, en milisegundos:

| CPU del navegador | Mediana .53.0 → .53.1 | P95 completo | P95 del simulador activo |
|---|---:|---:|---:|
| Normal | 3,6 → 4,8 | 5,6 → 7,7 | 0,3 → 0,3 |
| Ralentizada ×4 | 19,3 → 22,4 | 31,3 → 33,2 | 1,6 → 2,0 |

En cada perfil hubo 40 pasos de la candidata en los que trabajaron las dos colas a la vez. Ambas versiones respetaron el máximo de 48 visitas. **No es una medición en un teléfono con Delta Chat** ni una garantía de 60 FPS. Se mantiene el flujo dinámico: en los ensayos completos no se perdió volumen, se reprodujeron las partidas y el coste estuvo dentro del umbral comparativo del banco. Si un dispositivo real muestra tirones sostenidos, el plan alternativo sigue siendo agua estática protegida con sedimento y lava con obsidiana.

```sh
python3 make.py && npm run check && npm test
python3 test/mineria_continua_web.py
python3 test/agua_web.py --base /ruta/voyager-0.52.15.xdc
python3 test/lava_web.py --base /ruta/voyager-0.53.0.xdc
python3 test/canteras_web.py  # ratón y táctil sobre las dos cubetas grandes
python3 test/caudal_coste_web.py --base /ruta/voyager-0.53.0.xdc
python3 scripts/probar_agua.py --port 8133   # / juego normal · /guia.html cuaderno
```

Las pruebas web requieren Playwright, Chromium y WebKit. El servidor del juego y el empaquetado no requieren Playwright. La siguiente fase, la placa de hielo en la fila superficial del agua fría, no forma parte de estos dos parches.
