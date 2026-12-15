# Astillero solar · Voyager 0.30.0

> Esta guía y sus capturas corresponden a 0.30.0. En **0.31.0**, A-01 aloja la [expendedora ORBE 01](PUESTOS.md). Desde **0.37.0**, B-01 alberga el [taller de EVA](ALA-B.md). Ninguno de esos servicios mueve una puerta ni cambia el plano.

Hay un astillero por sistema. Gira en torno al **sol**, por dentro del primer planeta. No es un planeta pequeño ni una ampliación de la misión lunar Selene. La primera visita empieza en el espacio: se ve el pórtico, el muelle lateral y la pista de luces antes de pedir atraque.

![Alondra ante el astillero](capturas/astillero/02-exterior.png)

## Cómo visitarlo y volver

1. En el planeta de partida, acércate al pie de la rampa, **embarca** y despega. Asciende hasta que se habilite el Atlas.
2. Abre el **Atlas**. Elige **Astillero** en el margen superior derecho, toca el icono industrial sobre la órbita de cobre o recorre los destinos con las flechas. **Ficha** enseña la silueta y el reparto de salas. Consultar o seleccionar no inicia el viaje. El sol no es un destino.
3. Elige **Viajar**. Al llegar puedes volver al Atlas sin atracar. Si confirmas **Atracar**, Alondra sigue las balizas y apoya el tren en el muelle. Espera en cabina hasta que elijas **Desembarcar**; también puedes soltar amarras sin bajar.
4. Desde el muelle, camina a la **derecha**, hacia **H0**. Junto a la puerta, pulsa la acción para cruzar. En el vestíbulo, el ala **A** queda a la izquierda, el ala **B** a la derecha y la puerta central vuelve al muelle. Una placa muestra el destino de cada paso. El esquema de bolsillo ilumina tu posición.
5. Puedes guardar en cualquiera de las tres ranuras desde pausa. Al continuar dentro de una sala, EVA sigue en ella, en la misma posición. **Para marcharte**, vuelve por el vestíbulo al muelle, camina al pie de la pasarela, embarca y elige **Soltar amarras**. El Atlas vuelve a estar disponible al acabar la maniobra.

| Acción | Teclado | Mando estándar | Pantalla táctil |
|---|---|---|---|
| Abrir Atlas (en órbita) | M | Y / △ | Mapa |
| Consultar ficha / viajar desde Atlas | F / Enter | X / A | Ficha / Viajar |
| Atracar o soltar amarras (en cabina) | Espacio | A / × | A o placa de acción |
| Bajar, cruzar puerta, embarcar | E | X / □ | B o placa de acción |
| Caminar | ← → o A/D | Stick izquierdo o cruceta | Stick horizontal |
| Mochila / pausa | I / Esc | Select / Start | Mochila / pausa |

La estación no reposta ni entrega objetos. La mochila y la bodega viajan con la tripulación: las transferencias mantienen las reglas de Alondra. A pie sólo se puede depositar desde el propio muelle y a un máximo de diez cuadros del pie de rampa; una sala con coordenadas parecidas no da acceso remoto. No se puede plantar en cubierta.

![Pasarela y muelle](capturas/astillero/04-muelle.png)

## Qué cambia con la semilla

Se generan el indicativo, la órbita, la silueta del casco, la longitud de los pasillos, el ancho y el acabado de los módulos, y entre **cuatro y seis salas vacías** repartidas entre las dos alas. Cada ala tiene al menos una. Los cristales dejan pasar luz ámbar rasante; los montantes cortan los haces y proyectan bandas de sombra sobre las planchas del suelo. Las luces de cubierta, las esclusas móviles y la grúa forman parte del escenario. No hay figurantes, mobiliario provisional, encargos, tiendas ni botín. En cubierta EVA camina: el salto, los propulsores y la herramienta no se activan.

![Sala vacía y luz de los ventanales](capturas/astillero/06-sala.png)

## Continuar el desarrollo sin invalidar visitas

- `src/game/yard_plan.js`: esquema 1. El ID orbital es `S0`; el muelle es `D0`, el vestíbulo `H0`, las galerías `A` y `B`, y las salas `A-01`, `B-01`… Las puertas enlazan en ambos sentidos y registran la coordenada de llegada en el otro módulo. Los pasillos no son circulares.
- Cada sala reserva **dos áreas de suelo libres**, `npc-01` y `fixture-01`. `nodes[id].anchors` contiene ID estable, estancia, centro horizontal, cota de suelo, anchura y altura. No son actores ni marcas en pantalla. Para guardar ocupación en el futuro, usar la semilla raíz de la partida y el ID de anclaje, por ejemplo `S0/B-01/fixture-01`. No introducir tiradas nuevas en mitad del generador de esquema 1: para nuevos contenidos, derivar otro flujo o versionar el plano.
- `starsystem.js` mantiene `bodies` para cuerpos **naturales**; `visitables()` añade el astillero y `porId.S0` lo resuelve. Su generador no toma números del flujo planetario ni participa en la selección de inicio, temperatura o Selene.
- `yard_visit.js`: espera exterior, aproximación, cabina atracada, salida por rampa, paseo, embarque y desacople. El guardado distingue el estado de la visita del registro de salas exploradas que persiste al viajar. `scene_game.js` conmuta de escena física sin construir un `Planet`, una patrulla o una misión para la estación.
- `yard_hull.js`, `yard_decks.js`, `yard_scene.js` y `yard_card.js`: silueta compartida entre ficha y aproximación, arte de cubierta, sombras y puertas. Las láminas de cada estancia se construyen al necesitarlas; las animaciones, las botas y el tren de Alondra se componen encima. Los personajes y el rótulo siguen siendo los modelos originales.

## Repetir la comprobación

```sh
python3 make.py
npm run check && npm test
python3 test/astillero_web.py --shots build/astillero
python3 test/territorio.py /ruta/voyager-0.29.1.xdc voyager.xdc
python3 test/migracion.py /ruta/voyager-0.29.1.xdc voyager.xdc
```

Las pruebas del generador recorren 1.024 semillas y comprueban distribución, espacio para anclajes y puertas de vuelta. El recorrido principal de navegador empieza en el menú, despega del suelo y visita las dos alas **sin colocar los actores**. Guarda en una sala, recarga la página, pulsa Continuar, regresa a Alondra, vuela a un planeta y vuelve. Los recorridos enfocados de táctil y mando sólo preparan la órbita inicial. El ensayo táctil usa Chromium y WebKit con el marco apaisado de 667 × 297; el mando estándar es emulado. No es una prueba en un teléfono físico. La migración de ranuras se comprueba sobre una misma URL: dos adjuntos distintos de un mensajero podrían tener almacenes separados.

**Referencia de esta entrega.** La semilla `123456789` genera **COBRE-29**, con una sala en A y tres en B. [Ficha de esa estación](capturas/astillero/01-ficha.png) · [Vestíbulo desde EVA](capturas/astillero/05-vestibulo.png) · [Otra semilla en pantalla táctil apaisada](capturas/astillero/07-movil-es.png). Son capturas del juego durante el recorrido, no ilustraciones del diseño. Frente a la 0.29.1, el cotejo de ocho sistemas conserva los 69 cuerpos naturales, incluidas 27 lunas, con el mismo suelo, lugar de llegada y flora. La prueba con guardados reutiliza las ranuras existentes; no hay una base de guardado distinta para el astillero.
