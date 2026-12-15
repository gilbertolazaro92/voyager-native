# Pruebas · 1.6.7 · Banco de pruebas y manos llenas

Esta entrega junta nueve encargos: un taller escondido en el menú, la entrega en
mano arreglada **y con cantidad**, un botón que se lee apagado, lunas con
vestigios y mineral, la termoxita en el mostrador, el triple de chatarra al
acertar una contraseña, la excavación hacia arriba y el autoguardado.

## Qué cambia

| Antes (1.6.6) | Ahora (1.6.7) |
|---|---|
| Para mirar una mejora del EVA había que ganarla en una partida. | **Banco de pruebas** en el menú principal: mantener pulsado el logotipo **cinco segundos** abre un panel con cada mejora del EVA y del Alcaudón, munición, combustible y créditos. |
| Lo marcado en el banco no existía. | Lo marcado **sólo cuenta para la expedición siguiente**: se aplica al empezar o cargar, con un aviso en el HUD, y **nunca** toca una partida en marcha. |
| El botón de facción sin fundar llevaba la frase larga dentro. | Se ve **apagado**, con el nombre atenuado y una marca de costura; el motivo sigue en Pausa → Facciones y en la ficha del contacto. |
| La entrega en mano se quedaba sorda al clic del panel. | **Funciona**: un clic elige **una** tecla (la primera que lo recibe) y el clic se entrega aunque el panel se dibuje después. |
| Se entregaba la pila entera, sin preguntar. | El panel pregunta **cuántas unidades** salen antes de elegir destinatario; el dador conserva el resto y la tarjeta del receptor muestra la cantidad exacta. |
| Las lunas no tenían mineral ni vestigios. | Cada luna cría **iolita** (ricas si no son yermas), admite **vestigios** y reserva **uno fijo**: su mazmorra grande. |
| La termoxita sólo se compraba. | Se **canjea** en ORBE: cuatro unidades por crédito, la tarifa más alta. |
| Acertar la contraseña de un custodio no pagaba más que matarlo. | Acertarla suelta **el triple de chatarra**. |
| Se picaba delante y hacia abajo. | También **hacia arriba**: sobre la cabeza y la escalera de la esquina. |
| Guardar era cosa del jugador. | **Autoguardado** al volver al menú y al cerrar el juego, en un cuarto espacio propio, «AUTOGUARDADO». |

Lo que **no** cambia: la entrega sigue siendo entre amigos o misma facción y a
**≤ 5 bloques**, medida en el cliente que recibe; el botín por contraseña sigue
siendo **sólo chatarra**, sin minerales nuevos; el autoguardado **no** escribe en
los tres espacios manuales; el banco **no** aparece en el juego ni en la pausa.

## Cómo se ve

- **Banco**: en el menú principal, el dedo (o el botón izquierdo) sobre la
  cabecera de la consola. A los cinco segundos suena el panel y se abre con los
  tres grupos —traje, filtros, Alcaudón y munición—, la nota «Sólo para la
  próxima expedición que empieces o cargues» y dos teclas: **Listo** y **Quitar
  todo**. Marcar no aplica nada: sólo apunta.
- **Entrega**: mochila → hueco con pila → **Entregar en mano** → «¿Cuántas
  unidades?» (− 1 / + 1 / **Listo**) → lista de aliados al alcance → **Dar a …**.
  En el otro lado, la tarjeta del hilo dice «Te ofrece: 4 × CHATARRA».
- **Autoguardado**: menú principal → **Cargar partida**. Bajo los tres espacios
  hay un cuarto renglón, **AUTOGUARDADO**, con su fecha, su cuerpo y su avance.
  Se carga y se borra como los demás; no se escribe a mano.

## Pruebas ejecutadas

```
python3 make.py
node test/smoke.js
npm run check
python3 test/entrega_banco.py        --xdc voyager.xdc   # entrega en mano
python3 test/entrega_banco.py --banco --xdc voyager.xdc  # banco de pruebas
python3 test/intercambio_web.py      --xdc voyager.xdc
python3 test/ajustes_web.py          --xdc voyager.xdc
python3 test/termoxita_web.py        --xdc voyager.xdc
python3 test/mineria_continua_web.py --xdc voyager.xdc
python3 test/pausa_iconos_web.py     --xdc voyager.xdc
```

Resultados:

- **`test/entrega_banco.py`** — dos pilotos con el mensajero real: Mar abre la
  mochila, elige la chatarra y **pulsa** el destinatario; el panel pregunta la
  cantidad, se dejan **4 de 10**, Iria ve la oferta con **4** y al aceptar
  quedan **4** en Iria y **6** en Mar. Imprime `LA ENTREGA FUNCIONA`.
- **`test/entrega_banco.py --banco`** — el logotipo se mantiene pulsado 304
  fotogramas, el panel se abre, se marcan salud del EVA, filtro de frío,
  Alcaudón y munición, **Listo** cierra; la expedición siguiente entra con
  salud 3, filtro puesto, Alcaudón instalado, misiles llenos, cargador de
  fábrica (el cargador es su propio interruptor) y el aviso «Banco: …» en el
  HUD. Imprime `EL BANCO DE PRUEBAS FUNCIONA`.
- **`node test/smoke.js`** — 106 grupos en verde, con dos nuevos:
  - *Screw-It-All … también hacia arriba*: un bloque macizo sobre la cabeza se
    pica; otro en la escalera de la esquina, también.
  - *autoguardado: espacio propio…*: escribir no toca los tres manuales, la
    llave `voyager.atlas.saves.v3.auto` existe, «Continuar» ve esa partida y el
    borrado la quita.
  - *Lunas: cada luna admite vestigios y mineral*: en 96 sistemas toda luna
    tiene cupo de iolita, grado de veta y presupuesto de vestigios ≥ 1; una
    estación sigue a cero.
- **`npm run check`** — sintaxis correcta en todos los módulos.
- **`test/intercambio_web.py`** — entrega con la cantidad explícita en cada
  oferta; sigue sin haber débitos parciales ni duplicados.
- **`test/ajustes_web.py`** — pantalla de ajustes intacta, sin partidas escritas.
- **`test/mineria_continua_web.py`** — la sonda sigue perforando en los dos
  motores mientras se pica alrededor; la excavación hacia arriba no rompe la
  mina continua.
- **`test/termoxita_web.py`** — broca, pilas y luna caliente: el canje nuevo no
  altera la extracción.
- **`test/pausa_iconos_web.py`** — los ocho botones de la pausa de tripulación,
  incluido el de facción, siguen cabiendo y midiendo lo mismo.

Lo que **no** se ha vuelto a correr: `test/canje_web.py`, `test/orbe_materiales_web.py`
y `test/guardias_web.py` fallan igual con el XDC **1.6.6 publicado** (se
comprobó con `--xdc /home/user/entregas/1.6/voyager-1.6.6.xdc`), así que no son
regresiones de esta entrega: están en la lista de pruebas preexistentes en rojo.

## Capturas

`docs/capturas/banco/80-banco.png`: el panel abierto desde el menú principal, con
la salud del EVA, el filtro de frío, el Alcaudón y la munición marcados.

## Límites

- El banco **no** se abre en el juego ni en la pausa: sólo en el menú principal,
  y sólo con el gesto largo sobre el logotipo. En táctil el dedo tiene que
  quedarse quieto sobre la cabecera.
- Marcar en el banco **no** cambia la partida en curso: hay que empezar o cargar
  una expedición para verlo.
- La cantidad de la entrega se mueve **de uno en uno**; no hay teclado numérico.
  Es una pila, no una cuenta bancaria.
- El autoguardado **no** sustituye a guardar: los tres espacios manuales siguen
  siendo la única forma de fijar un momento concreto.
