# Relieves de caverna · Voyager 0.54.6

**Cada caverna natural tiene decoración la primera vez que visitas un planeta o una luna en esta edición.** Antes los hallazgos se repartían por mundo: varias galerías podían quedar enteramente desnudas. Ahora cada hueco tiene al menos un grupo propio. Una pared fina separa dos cuevas de verdad: una formación detrás de esa pared no cuenta para la cámara donde estás.

## Una cueva para probarlo

En **Jugar → Importar**, elige [MIROSS-ESCARCHA.voyager.json](ruta/MIROSS-ESCARCHA.voyager.json). Ábrela en **Cargar partida → Importadas**. El juego te deja con las botas en el suelo del yermo glacial de **MIROSS-831**. Mira el borde de la cornisa y luego el techo: son dos zonas de escarcha distintas. Puedes apagar el faro con **T**, **R3** o su botón táctil para verlas sólo con la luz ambiente. Importar no sustituye las ranuras locales.

![EVA en la cueva glacial de MIROSS-831, con escarcha en las repisas y bajo el techo](capturas/relieves/miross.png)

**Para llegar por tus propios medios:** abre el rumbo **`V1-4-G00`**. Desde el pie de la pasarela avanza unos **11 bloques al oeste**. En la columna **17**, abre un pozo con sitio para el traje (columnas 16–18). Hay unas cinco filas de costra. Debajo está la cámara; no necesitas drenar agua ni comprar equipo. Es un acceso que no tenía formaciones especiales en 0.54.5. [La misma cueva en pantalla táctil](capturas/relieves/miross-tactil.png).

**Segunda excursión:** en **`V1-C-G00`**, ORBORN-796, camina unos **15 bloques al este** de la pasarela, cruzando la columna cero. Desde la columna **7**, perfora unas cuatro filas. Encontrarás una repisa con pequeños prismas de basalto y ondulaciones en el fondo de la galería. Lo gris es roca enfriada; no son depósitos de termoxita ni focos de calor.

![Una hilera de prismas sobre el escalón seco de ORBORN-796](capturas/relieves/orborn.png)

## Qué buscar

| Lugar | Relieve común |
|---|---|
| Bosque templado y pradera | Abanicos de lajas en los apoyos y grupos de dientes de piedra bajo el techo. |
| Tundra y yermo glacial | Agujas ramificadas de escarcha y lenguas de hielo con bandas de presión. |
| Yermo ardiente | Arcos pequeños de coladas frías y prismas de basalto, sin luz ni daño. |
| Desierto | Lechos de arenisca con pliegues suaves y cantos ocres. |
| Luna de regolito | Placas grises de esquisto, capas plegadas y fracturas escalonadas. No hace falta atmósfera ni agua. |

En una bóveda grande también hay bandas de roca en la pared del fondo. El decorado queda detrás de EVA y sólo se ve con línea de visión; **no tapa menas, no añade bloques, colisión, botín ni sonido**. Las [terrazas de goteo, raíces, tubos grandes y fósiles](GRUTAS-DE-GOTEO.md) siguen sus reglas anteriores. No se han convertido todas las cuevas en lagunas.

## Tu partida y la broca

- Si ya habías visitado un mundo en **0.54.5 o antes**, queda igual en su totalidad, **aunque entres hoy en una galería que nunca habías visto**. Esto también vale al importar una partida. Puedes viajar a un cuerpo sin visitar de la misma expedición para encontrar los relieves.
- Una vez descubiertos, los grupos **no cambian de sitio** al guardar o volver. Si perforas el apoyo de una formación, esa parte desaparece. Un túnel hecho con la broca no recibe adornos. La cúpula D-12 y su talla no cuentan como galería natural; una caverna *bajo* la instalación sí.
- Desde cualquier casilla de aire natural hay un grupo a **siete pasos de bloque o menos**, medidos por el hueco, sin contar diagonales ni atravesar roca. En un recodo puede que tengas que doblar la esquina para verlo. No se repuebla una galería que hayas desmontado.

## Comprobación

`npm run relieves:censo` recorre **96 sistemas / 897 planetas y lunas**. Un segundo recorrido, independiente del generador, cuenta **9.864 cavidades, todas decoradas**: 7.857 con una zona de al menos 2 × 4 bloques libres, 7.316 con varios grupos, 908 que cruzan la costura. Incluye **320 cavidades en 54 lunas de regolito**. La mayor distancia comprobada fue de siete pasos. Al añadir los relieves no cambia una sola celda de terreno, de agua o de lava. El censo de grutas conserva las mismas 312 pozas y 77 pares de terrazas que 0.54.5.

Desde el directorio del proyecto: `python3 make.py && npm run check && npm test`. Con Playwright, `python3 test/relieves_web.py --base RUTA_0.54.5.xdc --visit /tmp/MIROSS.voyager.json`. La prueba baja a MIROSS con teclado/ratón en Chromium y controles táctiles en WebKit, recarga la mina, visita una luna nueva y regresa. Compara el mismo pozo abierto en una ranura de 0.54.5: no se mueve terreno, inventario geológico ni líquido; tampoco se le añade decoración. El interruptor del faro no es un requisito para ver el relieve básico.
