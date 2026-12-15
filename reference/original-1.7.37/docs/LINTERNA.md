# Linterna de casco · Voyager: Vestigios

**Desde pre-1.0.1:** el casco también funciona a pie en la superficie nocturna. Conserva la luz al salir de una cueva de noche; en exterior se apaga al amanecer. [Guía actual, faros de Alondra y visita importable](LUCES-DE-MANIOBRA.md). Lo que sigue documenta la edición histórica de estreno.

**Edición de estreno de la linterna: 0.51.2.** La [0.51.3](GUARDIANES.md) cambia la respuesta de los guardianes, no la de la luz. Desde la edición de estreno, en el chat el campo `name` del adjunto es `Voyager: Vestigios` sin el número de versión. El historial sigue dentro del juego y `icon.png` conserva los bytes de la 0.51.1. El nombre nuevo corresponde al XDC nuevo; no cambia los mensajes ya enviados.

## Cómo verla

Entra a pie en una cueva, abre un pozo lo bastante profundo con la broca o cruza el umbral de una estructura abandonada. Aparece un pequeño faro, **apagado**. Enciéndelo y gira con EVA: el haz nace de la óptica del casco. Un resplandor corto ayuda a ver dónde apoyas las botas. El metal del cable y de las placas devuelve la luz sólo si queda expuesto y dentro del haz; el terreno sólido lo corta. El faro **no** usa combustible, calor de la herramienta ni reserva del reactor. No descubre objetos a través de paredes ni cambia lo que detectan los guardianes.

| Entrada | Con qué se enciende y apaga | Qué se conserva |
|---|---|---|
| Táctil | El icono de faro. **B** también muestra un faro si no hay interacción al alcance. | Cerca de una puerta, cofre, consola o registrador, B hace lo de siempre; el icono independiente sigue funcionando. A no se reasigna. |
| Teclado y ratón | **T** o clic en el faro. | E sigue siendo interacción/recolección/broca. Arrastrar desde el faro no se convierte en un disparo. |
| Mando estándar | **R3**, pulsar el stick derecho. **X**, el equivalente al B táctil, sirve de atajo sólo si queda libre. | A mantiene su función, y el gatillo sigue manejando la herramienta. B físico sigue siendo Volver en los menús. |

El faro está disponible dentro de **L‑07, D‑12 y Nácar**, así como en galerías naturales y túneles excavados. No aparece de noche por el mero hecho de ser de noche, en la nave, en un N‑01, en el astillero habitado ni durante el acoplamiento. Al volver al exterior se apaga. Al ir directamente de la D‑12 a la galería, sigue como lo dejaste. Una ranura guardada con la luz encendida la recupera en esa zona; en los guardados anteriores empieza apagada. Esto no transfiere ranuras entre dos instancias de chat.

![EVA ilumina la identificación D-12. El botón B muestra el faro porque no hay objeto al alcance.](capturas/linterna/02-d12-encendida.png)

## Ruta corta de prueba

- **En la visita web:** abre `linterna.html?idioma=es`. Empiezas dentro de D-12. Enciende con B libre. Acércate al primer cofre a la derecha: B ahora lo abre. Ciérralo, vuelve al umbral y prueba el faro pequeño sin salir. En `pozo.html?idioma=es` puedes alumbrar el cable mirando hacia la izquierda. Las visitas usan almacenamiento en memoria; el XDC descargable no incluye ranuras de muestra.
- **En el juego completo:** **Cargar partida → Rumbo → `V1-2A-G00`**. En HELEDA-580, avanza a la derecha de la nave hasta L-07. Más allá verás el cable cortado; baja por la gruta o abre el paso con la broca. Para Nácar, sube a órbita, sintoniza la baliza y acopla.

![El tramo de cable devuelve la luz dentro de la gruta.](capturas/linterna/04-cable.png)

## Construcción y comprobación

Desde la raíz de `voyager/`:

```sh
python3 make.py
npm run check && npm test
python3 test/linterna_web.py --xdc voyager.xdc --base /ruta/a/voyager-0.51.1.xdc
python3 test/nacar_visitas.py --xdc voyager.xdc
python3 test/rotulo_web.py --xdc voyager.xdc --base /ruta/a/voyager-0.51.1.xdc
python3 test/portal_android_web.py --xdc voyager.xdc
python3 scripts/probar_nacar.py --xdc voyager.xdc --port 8116
```

`--base` es opcional. Si se omite, la ruta crea la ranura con la edición que se prueba. Con la base publicada se excavan doce bloques en 0.51.1, se guarda en D-12 y se abre con la 0.51.2 sin sobrescribir la ranura al cargar. La ruta guarda luego con luz, recarga, vuelve al mismo pozo y prueba A, B, T, R3, E y el puntero. Se comprueba también el N‑01 antiguo, el registrador de Nácar y la vuelta a superficie del laboratorio.

`test/linterna.js` comprueba el perfil geológico anterior a la minería, la envoltura del planeta, los vértices de roca y dos recorridos de guardián idénticos con y sin luz. `test/linterna_web.py` comprueba píxeles del haz y del destello, tanto con la máscara normal como cuando el visor la deniega: sin luz tras la pared, sin marca si el cable está enterrado o detrás de EVA. Chromium y WebKit se ejecutan sin red. No se ha comprobado en un teléfono físico con Delta Chat.
