# Vestigios · terreno y cofres (0.51.0)

**Desde 0.51.1:** el Agrimensor y la Lapa custodian estos dos interiores. Los cofres, el umbral excavado y el almacén personal conservan las reglas de esta guía. Para la baliza orbital y los encuentros actuales, consulta [Estación Nácar](NACAR.md). Desde 0.51.4 se puede [recoger la chatarra de los guardianes y canjear los materiales](CANJE.md) sin cambiar el sorteo de los cofres. Las capturas y el cuaderno de cuatro rutas que se documentan a continuación corresponden al XDC 0.51.0.

Dos ruinas que se exploran **a pie**, no dos menús en el Atlas. La estación científica abandonada es rectangular, de esmalte verdoso, con el mástil roto y sus patas a la vista. La cúpula tiene nervios de cobre, trozos de vidrio y una fractura abierta sobre una cornisa natural. En la portada, **Vestigios** (en inglés, **Vestiges**) sustituye a Bitácora de vuelo. El logo, el icono y los controles no cambian.

## Una ruta corta para ver ambas

En **Cargar partida → Rumbo** escribe `V1-2A-G00` e inicia la expedición. Es una partida de prueba nueva, no una importación ni una sobrescritura de ranura. Para conservar una expedición en curso, guárdala antes y utiliza otra ranura si quieres guardar la prueba.

1. En el yermo helado de **HELEDA-580**, sal a la derecha desde la rampa de Alondra. La **L-07** tiene una antena dañada y un pequeño símbolo de matraz. Sube por su acceso izquierdo con **E** (teclado), **X / □** (mando) o **B** (táctil). Recorre el archivo; los dos cofres pagan en **créditos de taller**, aunque la mochila esté llena. En esta semilla dan **4 CR** entre ambos.
2. Sal por **EXT**, sigue caminando a la derecha y busca una pieza de antena con un **cable cortado**. El extremo libre, no el pie del mástil, indica dónde trabajar con la broca. Haz paso para todo el ancho del traje. Esta cúpula está diez bloques por debajo; no son diez bloques de hielo macizo: la mayor parte del descenso discurre por aire natural. Puedes frenar con la mochila. En la galería, acércate a la compuerta del arco roto **D-12** y actúa para entrar. Los dos cofres tienen chatarra y mineral; sólo sale lo que cabe. **EXT devuelve a esa misma galería**, no a la nave ni a la superficie.
3. **En tu N-01**, cruza la esclusa hasta el camarote. El cofre está bajo la portilla, entre la litera y la placa del nombre. En un puesto ya fundado aparece vacío; no hace falta desmontar ni volver a comprar el kit.

[Portada](capturas/vestigios/00-portada.png) · [Laboratorio y patas](capturas/vestigios/01-laboratorio.png) · [Archivo](capturas/vestigios/02-archivo.png) · [Créditos](capturas/vestigios/03-creditos.png) · [Cable](capturas/vestigios/04-cable.png) · [Fractura](capturas/vestigios/05-fractura.png) · [Cámara](capturas/vestigios/06-camara.png) · [Recuperación](capturas/vestigios/07-recuperacion.png) · [Camarote](capturas/vestigios/08-camarote.png) · [Cofre del puesto](capturas/vestigios/09-cofre-N01.png).

## Cofres, sin compras ni depósitos a distancia

| Contenedor | Se puede retirar | Se puede depositar | Destino |
|---|---|---|---|
| Dos cofres de la L-07 | 1–3 CR por cofre, una sola vez | No | Saldo de taller de la expedición |
| Dos cofres de la D-12 | Chatarra y una muestra mineral por cofre; una unidad o la pila | No | Mochila de EVA |
| Cofre del camarote N-01 | Una unidad o la pila | Sí, desde la mochila | Ocho huecos de 64 por puesto |

Abrir el cofre sólo muestra el contenido. En **Cofre** retiras; en **Mochila** depositas. En táctil, toca la pestaña, la pila y la orden inferior. Con teclado usa las flechas, **Tab** para cambiar de lado, **1** para una unidad y **Enter** para la pila. Con mando, cruceta o stick, **LB/RB**, **X / □** y **A / ×**, respectivamente. Las pilas favoritas no se vacían ni se rellenan en la transferencia. La bodega no participa. El contenido es local a la estructura: no hay banco común, reaparición al viajar ni recompensa automática al entrar.

Usa **Pausa → Guardar** para conservar los cambios al cerrar. Una ranura recuerda el mundo, la sala, la posición interior y las cantidades restantes; una ranura antigua no hereda el contenido de otra. La migración del formato no puede juntar almacenes que el cliente de chat mantenga separados entre adjuntos.

## Por qué no se aplana el terreno

- **Superficie:** cuatro zapatas a la altura real de sus columnas; como máximo dos bloques de desnivel. Se comprueban el suelo bajo las patas y el umbral. Si no caben, se elige otro lugar. No se generan plataformas de tierra ni se talan árboles.
- **Subsuelo:** se busca una cavidad existente con dos apoyos y umbral estable. Se prefiere el hueco sin recortes; si hace falta despejar, se admiten como máximo seis celdas de material común en una envolvente de 5 × 4. No se sustituye mineral, roca madre ni superficie, no se regalan recursos por ese corte y no se perfora un pozo completo. La pista se dibuja sólo en la superficie y en el aire real de la galería.
- **Compatibilidad:** primero se localizan el desembarco, Selene, la sonda, las vetas, la flora, los territorios y las patrullas. Una partida previa reserva las columnas de sus minas, árboles plantados y el espacio de su N-01. El juego no tapa un túnel para poner una cúpula. Tras elegir los anclajes, se guardan incluso las ausencias; las extracciones posteriores no cambian de sitio las ruinas. En la aproximación, Alondra deja libre la estructura y el acceso.
- **Frecuencia:** cada familia tiene su propio sorteo y su propia semilla. Sol reserva un representante viable de cada tipo en una expedición nueva; si la primera geología no lo admite, se prueba otro cuerpo. En los demás cuerpos el sorteo puede dar una, ambas o ninguna. No hay estructuras de este tipo en los astilleros ni marcas del tesoro en el Atlas.

## Para crear otro estilo

`vestige_sites.js` define las dos plantillas (`VESTIGES`): modo **surface** o **cavity**, semilla, probabilidad, código, textos, anchura y puntos de interacción del interior. `field_layout.js` conserva el orden histórico de generación y comprueba las reservas iniciales. `vestige_art.js` compone las siluetas y estancias; el nombre de la estancia no gobierna la física del cuerpo. `habitat.js` comparte el paseo y la interacción con el N-01. `vestige_chest.js` identifica el objeto que realmente tiene EVA delante y transfiere cantidades admitidas mediante el inventario existente. `vestige_panel.js` sólo presenta esas operaciones. Un nuevo estilo puede reutilizar ambos tipos de anclaje, la visita, el guardado y la transacción sin inventar un tercer almacén. Mantener estables las claves de una estructura y sus cofres ya publicados.

## Reproducir

```sh
python3 make.py
npm run check && VESTIGIOS_SEEDS=512 npm test
python3 test/vestigios_web.py --xdc voyager.xdc --base /ruta/externa/voyager-0.50.1.xdc --shots build/vestigios --visitas build/visitas
python3 test/rotulo_web.py --xdc voyager.xdc --base /ruta/externa/voyager-0.50.1.xdc
python3 scripts/probar_vestigios.py --xdc voyager.xdc --port 8114
```

Las cuatro visitas del navegador usan extractos de un recorrido en el XDC: laboratorio, cable sin excavar, boca de la cúpula tras el descenso y FARO, un N-01 fundado en 0.50.1. Las tres primeras usan la misma expedición. FARO corresponde a una migración aparte. Cada visita usa almacenamiento volátil propio; **Juego completo** sirve el `index.html` del paquete sin alterar. El XDC distribuido no incluye ranuras de demostración.

**Prueba de navegador:** en Chromium y WebKit, sin red, se entró por el código público, se caminó desde Alondra, se excavaron 12 bloques con el puntero, se recogió una parte del botín y se recargó una ranura escrita dentro de la cúpula. EVA salió en la galería; las dos cajas ya cobradas del laboratorio siguieron vacías. En la migración, FARO conservó sus patas, nombre y mina; el laboratorio cedió su ubicación al puesto preexistente. Se probaron tacto, teclado y mando estándar emulado. No se presupone una prueba física en Delta Chat.

**Muestreo de generación:** 515 semillas distintas, 4.815 cuerpos naturales. Hubo 1.597 laboratorios y 1.905 cúpulas; 595 cuerpos admitieron ambos tipos y 1.908 no tuvieron ninguno. Los 515 sistemas iniciales tuvieron ejemplos de los dos tipos. En un sistema hubo que elegir un cuerpo suplente. Entre todas las cúpulas sólo se recortaron 214 celdas comunes de la roca; no se alteró ninguna altura superficial ni se sustituyeron vetas. Suite general: 245 comprobaciones aprobadas.
