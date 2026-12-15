# Luces de maniobra · pre-1.0.1

**Voyager: El ajuste final.** En la superficie, la luna del reloj indica cuándo está disponible la linterna. Alondra no espera a que EVA pulse nada: abre un foco de proa y otro de popa cuando oscurece. El casco, en cambio, sigue en manos del jugador.

## Una noche sin esperar al anochecer

1. Descarga [NOCHE-ALONDRA.voyager.json](ruta/NOCHE-ALONDRA.voyager.json). En el XDC elige **Jugar → Importar partidas**, selecciona el archivo y confirma la importación. Usa **Jugar → Cargar partida → Importadas** para abrirlo. No sustituye ninguna ranura local.
2. Son las **22:32** en **HELEDA-580** (`V1-2A-G00`, P4). Estás al pie de la pasarela; la linterna está apagada. Fíjate en las dos zonas claras sobre el hielo, ya iluminadas por la nave.
3. Aléjate de la rampa y gira con EVA: la luz de la nave se queda allí. Enciende la del casco. De vuelta en la pasarela, el botón de acción embarca; no apaga la luz como atajo. El casco se guarda al subir. De noche, al desembarcar, vuelve a ofrecerse **apagado**.

![Alondra en tierra con los dos focos abiertos. El botón de la linterna de EVA aún está apagado.](capturas/luces/pasarela.png)

| Para encender el casco | Acción que sigue teniendo prioridad |
|---|---|
| Teclado: **T**. Ratón: clic en el icono. | **E** interactúa o usa la broca. Arrastrar desde el interruptor no dispara. |
| Mando estándar: **R3** (pulsar el stick derecho). | **X / □** puede alternar sólo si está libre; junto a un cofre, puerta o nave conserva su acción. |
| Tacto: el **icono de faro**. | **B** muestra un faro cuando queda libre. Frente a un cofre o a la pasarela, usa el icono independiente si sólo quieres luz. |

![EVA ya lejos de la nave, con la linterna orientada hacia el terreno de delante.](capturas/luces/casco.png)

## Al subir, bajar y cruzar un umbral

- **EVA:** al anochecer aparece el control, no se enciende solo. Si sales de un pozo o de L-07 con la linterna encendida, **sigue encendida si afuera es de noche**. Al amanecer en el exterior se apaga; bajo tierra no. En D-12, L-07 y Nácar no dependes de la hora. No se añade linterna de casco al puesto habitado N-01, al astillero ni a la cabina. La roca corta el haz al cavar o girar, también al cruzar la costura del mapa.
- **Alondra:** los soportes se abren de noche en los últimos cinco bloques de la toma y se mantienen abiertos en tierra, aunque EVA se marche. Tras despegar vuelven a plegarse al salir de esa franja. Iniciar un vuelo horizontal manual tampoco deja los focos encendidos durante el crucero. Si vuelas bajo después, no se reabren por la mera altura: vuelve a ordenar un aterrizaje. No operan en órbita.
- **Alcance:** hasta **cinco bloques (80 píxeles de mundo) desde cada lente**, no desde el centro de la nave. Un desnivel puede dejar el suelo fuera de ese alcance y una pared proyecta sombra. Los dos haces no cambian el alcance de la linterna de EVA. Ninguna de estas luces gasta combustible, carga o calor ni cambia los avisos de los enemigos. El relé de Alondra pertenece al volumen de nave, no se repite cada fotograma.

![Descenso nocturno, ya en el tramo de aproximación. Los focos siguen a la nave, no a la pantalla.](capturas/luces/toma.png)

**Guardados:** abre tu expedición pre-1.0 en la nueva edición. Al leer o cancelar no se reescribe la ranura. Se conserva la luz encendida al cargar en un lugar válido, incluso en el exterior nocturno. Para volver a jugar el estado anterior, guarda la prueba en **otra ranura**; pre-1.0 reconoce los guardados escritos por .1 como posteriores y no los abre. Si los adjuntos no comparten almacenamiento, usa el [archivo de intercambio](PARTIDAS.md), no el código de rumbo.

### English quick start

Import the night visit above via **Play → Import saves**, then open it from the imported slots. At 22:32 on HELEDA-580 the ship's two work lights are deployed, but EVA's headlamp is off. Use **T**, **R3**, or the **lamp icon**. **X / touch B** still opens a nearby crate or boards the ship. Leave a cave at night to keep the beam; dawn switches it off outdoors only. Each ship light reaches up to five tiles from its own lens during a night landing, on the ground and during initial lift. They do not follow EVA or stay on throughout low-altitude flight.

## Cómo se comprobó

```sh
python3 make.py && npm run check && npm test
python3 test/luces_web.py --base /ruta/voyager-pre-1.0.xdc
python3 test/luces_par_web.py --base /ruta/voyager-pre-1.0.xdc
python3 scripts/release.py /ruta/fuera-del-proyecto
```

Chromium (teclado, ratón y mando estándar simulado) y WebKit (tacto emulado), sin red. Se cruzaron ambos umbrales del reloj y las fases de embarque, despegue, descenso y salida. Se leyeron píxeles de ambos focos, del suelo y tras dos paredes a ambos lados de la costura, también con la copia de la textura deshabilitada. La prueba de cofre y pasarela los sitúa al alcance **a la vez**: primero se cobra, después se embarca. En D-12 la misma tecla abre el cofre, no conmuta la luz por debajo del panel.

En **MIROSS-831** se abrió con la broca el pozo de la columna 17 (**15 bloques**) en pre-1.0. La .1 lo cargó con la luz encendida: no se apagó al amanecer bajo tierra ni al salir con el jet de noche. El estado exterior se exportó e importó en un perfil limpio; la ranura original seguía siendo jugable en el XDC anterior. En un ensayo A/B con la base, en cada motor coincidieron **96 lecturas de patrulla y recursos** y **385 lecturas de la maniobra**, incluido el combustible. Los 82 sonidos anteriores conservaron sus muestras; sólo se añadieron los dos relés. No se probó en un teléfono físico con mensajero.
