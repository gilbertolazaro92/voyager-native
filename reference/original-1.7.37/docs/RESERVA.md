# Reserva de la Alondra · 0.45.0

El RI-01 es el reactor para un **futuro** enlace por agujero de gusano. En esta edición se instala, se carga y se consulta. **No hay destinos nuevos, apertura de agujeros ni orden de salto.** Viajar entre un planeta, sus lunas y la estación del mismo sistema sigue usando la navegación normal: no gasta la reserva.

## Del mineral a la nave

1. Extrae **termoxita** con la broca en un planeta caliente: [cómo reconocer las vetas](TERMOXITA.md). La iolita, el cristal de Selene, la chatarra y el combustible de las turbinas no sirven para cargar el reactor.
2. Si aún no tienes el RI-01, ve a **D0 → Taller Alondra (M-01)**. Se pagan **30 esquirlas de iolita y 20 créditos** juntos. Si te faltan créditos, [ORBE en A-01](ALA-B.md) canjea una pieza de chatarra no favorita por un crédito. El banco de EVA en B-01 no vende este núcleo. Sube a Alondra, elige la pieza en la mochila de EVA y pulsa **Instalar**. [Compra, límites y montaje](REACTOR.md).
3. A bordo, abre **Inventario → Alondra → Sistemas / RI-01**. El botón **Recargar +N** anticipa la cantidad exacta que cabrá. Una pulsación pasa `min(termoxita libre de la mochila, 100 − carga)` cristales. **Un cristal = una unidad.** No toma favoritos ni material de bodega. Si lo guardaste en la nave, retíralo a la mochila primero.

La instalación comienza vacía; cargar una ranura de la 0.44 con el módulo instalado conserva la pieza, sin regalar energía. El saldo de carga pertenece a esa ranura. No cuesta créditos recargar y no se modifica el combustible convencional. Una partida nueva no recibe el reactor ni cristales de prueba.

| Reserva | Lectura del RI-01 | Entrada Sistemas y ficha |
|---|---|---|
| 0–19 | 0 saltos disponibles | **Carga insuficiente** |
| 20–39 | 1 salto disponible | **Última carga**, en ámbar |
| 40–99 | 2, 3 o 4 según la carga | Sin aviso de última carga |
| 100 | 5 saltos disponibles | Reactor lleno; no se retiran cristales |

Cada uno de los **cinco segmentos** vale 20 unidades. Con 37, el primero está lleno y el segundo contiene 17: **sólo hay un salto en reserva**. No se redondea al más próximo. Los avisos se leen sin depender del color y no interrumpen el juego.

## La visita de COBRE-29

Las 24 vetas de ZYXYSS-269 se extrajeron con la broca en la prueba. La visita arranca atracada en D0, con **37 en el reactor y 83 en la mochila**. Abre la [entrada de Sistemas](capturas/ruta/45-entrada.png) y consulta [la ficha a 37/100](capturas/ruta/45-reserva.png). Al pulsar **Recargar +63**, quedan **100/100 y 20 cristales en la mochila**: [resultado](capturas/ruta/45-lleno.png). Las ranuras de la visita son temporales; el menú del juego completo no lo es.

| Controles | Abrir y recargar |
|---|---|
| Ratón o pantalla táctil | Mochila → Alondra → Sistemas → Recargar. Volver regresa a la bodega. |
| Teclado | **I** abre la mochila; **R** pasa a Alondra. **F** enfoca acciones y **←** desde la primera selecciona Sistemas. **Enter** abre la ficha. Usa ←/→ para elegir y Enter para confirmar. |
| Mando estándar | **Select/View** abre el inventario; **RB/R1** cambia a Alondra. Botón oeste **X/□**, cruceta ←, botón sur **A/×**. La cruceta cambia el botón de la ficha; **B/○** vuelve. |

## Reproducir y comprobar

- `python3 make.py && npm run check && npm test`: límites en las 101 lecturas, contabilidad de cristales, protección de favoritos, ausencia de recarga desde el taller, a pie o sin instalación y normalización de guardados.
- `npm run recarga -- --base /ruta/a/voyager-0.44.0.xdc`: compra e instalación en la edición anterior, migración, broca en las 24 vetas, transferencia y carga por los controles del juego; persistencia en muelle y planeta, mando ES y WebKit táctil EN. El arnés acorta los desplazamientos a pie entre columnas de ensayo; no fabrica termoxita ni modifica la carga en este recorrido. El precio inicial del taller sí está preparado, como en la visita de la 0.44.
- `npm run recarga -- --solo-umbrales`: a 480×255, lee los píxeles de las cinco celdas a **0, 19, 20, 39, 40 y 100**; comprueba las palabras de la entrada y de la ficha en cada frontera, sin restar unidades para simular un viaje.
- `python3 scripts/probar_etapa.py --xdc voyager.xdc --port 8109` sirve el cuaderno ES/EN, la visita, el juego completo y el XDC sin modificar. `python3 scripts/release.py /ruta/de/salida` reconstruye los dos paquetes numerados.
