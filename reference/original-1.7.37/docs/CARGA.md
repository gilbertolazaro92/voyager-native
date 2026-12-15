# Inventario y bodega · Voyager

## 0.24 · Manejo de pilas

La mochila personal conserva 16 huecos de 64. Abre con **I**, con el icono de mochila o con **Vista / Select**. Seleccionar semillas no planta: hay una acción **Plantar** aparte que consume una unidad del hueco elegido, sólo si arraiga.

- Ratón o dedo: elige **Pila**, **Mitad** (redondea hacia arriba) o **Una**. Arrastra entre casillas, o selecciona el origen, pulsa **Mover** y elige el destino. Unir materiales iguales respeta el tope; sólo dos pilas completas de tipos distintos se intercambian. Si no cabe todo, el resto queda en origen.
- Teclado: flechas para el foco, **Enter** para tomar/colocar, **H** para cambiar cantidad o **1/2/3** para elegir directamente. **F** alterna entre rejilla y acciones. **Esc** cancela primero una colocación pendiente, vuelve desde acciones o cierra.
- Mando estándar: cruceta/stick para elegir, **A / cruz** para tomar/colocar; **Y / triángulo** cambia cantidad y **X / cuadrado** alterna acciones y rejilla. **B / círculo** vuelve. Salir del saco no tira la pila al suelo. No hay barra de consumo automático ni se han cambiado las recompensas de minería.

## 0.25 · Orden y favoritos

**Favorito** pone una cinta dorada en esa pila concreta, no en todo el material. **Ordenar** reúne las pilas no marcadas hasta 64; las coloca por categoría (orgánicos, minerales, técnicos) y por nombre en el idioma activo. No mueve, rellena ni vacía los favoritos. Pulsa **Desmarcar** para quitar la protección. Puedes mover sus huecos a mano: la cinta acompaña a la pila y se conserva también en una división o unión manual. Se guardan tanto la cinta como el orden exacto de las casillas.

## 0.26 · Bodega de Alondra

| Dónde está EVA | Consultar la bodega | Depositar | Retirar / reorganizar la bodega |
|---|---|---|---|
| Fuera, a **10 cuadros o menos** del pie de la rampa | Sí | Sí, sólo al pulsar una orden | No |
| Fuera, a más de 10 cuadros | No | No | No |
| En la pasarela o con la esclusa abriendo/cerrando | No | No | No |
| Dentro de la cabina, en tierra o en vuelo | Sí | Sí | Sí |

La distancia es en línea recta entre las botas de EVA y el extremo terrestre de la pasarela. Cuenta el desnivel y cruza la costura horizontal por el camino corto. Un cuadro mide 16 píxeles de mundo; el zoom no cambia el límite. **9 sí, 10 sí, 11 no.**

- **Abrir con ratón:** pulsa la mochila **[I]** situada bajo los indicadores, incluso sin llevar materiales.
- **EVA → A bodega:** elige un material, la cantidad y pulsa el botón. Pila, Mitad y Una son atajos; con **− / +** ajustas una cantidad exacta. En teclado sirven **, / .** y en mando **LT / RT**. Si ofreces 40 y sólo caben 12, se mueven 12: las otras 28 siguen en el mismo hueco.
- **Apilar coincidencias** es otra orden explícita. Envía desde la mochila sólo tipos que ya tenían alguna unidad en la bodega al pulsar. En una bodega vacía no hace nada: usa primero **A bodega**. Ignora los favoritos y no rellena un hueco protegido. No es «enviar todo» ni se aplica por recoger material.
- **Alondra → Retirar:** sólo dentro de la cabina. La bodega tiene **32 huecos de 64** en dos páginas; siguen siendo un solo contenedor. Toca **1/2** para cambiar de página, o usa **Q/R** o **LB/RB** para recorrer mochila y páginas. Para colocar algo en la otra página de la bodega, usa **Mover**, cambia de página y elige destino. Cambiar de contenedor cancela la colocación sin gastar nada.
- La cinta dorada protege de las órdenes colectivas **y** del envío o retirada individual. Quita la marca si quieres trasladar la pila entre contenedores. La reorganización manual dentro del contenedor sigue permitida.
- La bodega viaja entre planetas y lunas con Alondra. Cada ranura guarda los dos contenedores por separado, con posiciones y favoritos. Una expedición nueva comienza con ambos vacíos. En la primera carga de una ranura antigua no aparece carga por arte de magia. No hay desvío automático a la nave al completar la mochila.

## 0.31 · Comercio y maletín de puesto

A-01 sólo acepta iolita no favorita de la mochila. El maletín se recibe en la mochila y se monta en tierra, nunca directamente desde la bodega. Dentro del camarote del puesto no hay enlace de carga. [Ruta, precio, controles y excepciones](PUESTOS.md).
