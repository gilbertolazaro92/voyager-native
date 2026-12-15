# Grutas de goteo · Voyager 0.54.5

**Desde 0.54.6:** todas las cavernas naturales en cuerpos sin visitar reciben [relieves comunes](RELIEVES-DE-CAVERNA.md). Las condiciones de rareza y la visita de esta guía se refieren a las pozas y a los hallazgos especiales de 0.54.5; siguen siendo válidas.

Si oyes dos gotas a distinto tono detrás de la roca, no hace falta buscar un cofre. Hay una cámara al otro lado. Con el faro de EVA se distinguen las puntas húmedas, el destello al caer y las ondas justo donde está el agua. Cuando una poza se vacía, la gota pasa a sonar sobre piedra y deja de formar ondas.

## Una terraza que puedes vaciar ahora

**Atajo:** en **Jugar → Importar**, selecciona [ARCIRA-TERRAZAS.voyager.json](ruta/ARCIRA-TERRAZAS.voyager.json). En **Cargar partida → Importadas**, abre ARCIRA-441. Es una visita exportada por el propio juego y no sustituye tus ranuras locales. EVA está en el escalón de arriba mirando hacia el de abajo, con la broca y el faro encendido. La regla graduada queda atrás. Delante de las botas, unos dos bloques a la derecha, se ve el borde pálido entre las dos pozas. **Mantén el ratón o el dedo en ese bloque de piedra y suelta al romperse.**

![Antes de perforar: EVA junto a la poza alta; la regla queda a la izquierda y la poza baja a la derecha](capturas/grutas/02-terrazas-keys.png)

**Desde la rampa:** introduce `V1-WY-G00` en **Jugar → Cargar partida → Rumbo**. En ARCIRA-441 (P1), recorre **unos 10 bloques hacia el oeste** por la ladera del bosque templado; la mochila ayuda a subir el repecho. En la columna **76**, abre un pozo con espacio para el traje (75–77). Hay de cuatro a seis filas de techo. Detente antes de romper la última: desde dentro del pozo se oye el goteo, aunque todavía no se ve el agua. Al abrir la cámara frena la caída con la mochila. El faro se acciona con **T**, **R3** o su botón táctil. El labio de la terraza está en **(74, 167)**, a unos 12 bloques al oeste de la rampa. No hace falta taladrar el fondo de la poza inferior. [Vista desde la poza baja en pantalla táctil](capturas/grutas/02-terrazas-touch.png).

![El pozo antes de comunicar con la galería](capturas/grutas/01-escucha-keys.png)

En esta visita la poza alta entrega sus **22** unidades a la baja: **88 → 110**. La otra cubeta del planeta y el agua de superficie no intervienen. La **franja clara** queda a su altura original cuando se retira el agua. Puedes guardar mientras cae, cerrar la partida o marcharte a otra órbita: no se regala una segunda reserva ni se reconstruye el labio perforado.

![Tras abrir el borde: queda el antiguo nivel de la poza superior](capturas/grutas/03-cota-seca-keys.png)

## Cuatro rumbos de observación

Las distancias son desde **el pie de la pasarela**, no desde el centro de Alondra. El número de columna da la posición del hallazgo; abre el acceso a un lado para conservar el techo o el suelo que lo sostiene.

| Rumbo | Dónde mirar | Qué distingue el lugar |
|---|---|---|
| `V1-6R-G00` · VELOSS-128 | ≈3 bloques al oeste. Acceso 293; techo en 291. | [Raíces finas y escamas de liquen](capturas/grutas/roots.png). Sólo nacen bajo pradera o bosque templado, a 4–8 bloques de la superficie original. No iluminan el túnel. |
| `V1-37-G00` · UMBTOS-751 | ≈4 al oeste. Acceso 32; hielo en (30, 169). | [Burbujas quietas bajo el hielo](capturas/grutas/bubbles.png). Están dentro del hielo macizo, no son espuma ni una segunda placa sobre el agua. |
| `V1-31-G00` · NOXORN-813 | ≈4 al oeste, **cruzando la costura**. Acceso 411; arco en 413–414. | [Sección de un tubo de lava enfriado](capturas/grutas/tube.png): piel gris de basalto y hueco oscuro, sin brillo, calor ni daño. La lava activa de ese mundo sigue funcionando como antes. |
| `V1-4P-G00` · MIROSS-348 | ≈32 al oeste. Acceso 174; arenisca en (176, 168). | [Fósil en espiral](capturas/grutas/fossil.png), incrustado en la pared junto al suelo. No da material especial. |

En las cámaras húmedas hay estalactitas, estalagmitas y, si hay altura y una pendiente real, **cortinas de calcita en pliegues**. Algunas tienen una **columna continua** que permite reconocer la sala al volver. El fósil y la regla son observaciones poco habituales, no misiones de recogida. Las formaciones quedan detrás de EVA: no son plataformas ni puertas. La terraza de piedra, en cambio, es terreno real para la broca.

## Qué cambia y qué no

- No se crean cámaras para que quepa el adorno. El juego examina el aire natural **una sola vez**, al visitar un cuerpo nuevo. Si no hay anclaje adecuado, queda roca desnuda. Se excluyen entradas, rampa, ruinas, poblaciones, cable de la baliza y vetas. No se sustituye mineral alguno.
- Algunas cubetas ya tienen un borde perforable; en otras, un único bloque de calcita sobre un escalón ancho retiene la poza superior. No se levantan paredes en pasadizos. La broca sigue extrayendo piedra normal.
- Si rompes el techo, cesa su gota. Si quitas el hielo, la repisa o un apoyo de la columna, deja de verse el detalle correspondiente. **Lo excavado no genera más decoración.** El agua usa `WaterFlow`: misma masa, cola, fase, inmersión y presupuesto compartido de hasta 48 celdas por tic activo. El goteo es visual y acústico, no un manantial.
- Las visitas antiguas no se siembran, ni al importar, ni al volver de otro mundo. Los cuerpos aún no visitados de esa misma expedición sí pueden contener grutas. Sin cambios en el equipo de B-01, los rastros de L-07/D-12 ni la baliza B-03.

## Verificación reproducible

- `python3 make.py && npm run check && npm test`: suite acumulativa **400**. Se verifica también una cubeta que cruza la columna cero y una recarga en pleno trasvase con 240 pasos hidráulicos idénticos.
- `npm run grutas:censo`: en **897 cuerpos de 96 sistemas**, 119 con al menos una laguna subterránea, **312 pozas** y **77 pares** de terrazas comprobados perforando su salida (76 con un solo borde añadido, uno enteramente nativo). 36 reglas y 29 fósiles en la muestra. No son tasas universales. Se comparan todas las celdas de terreno, depósitos previos, hielo, emplazamientos y vetas antes/después; con el borde intacto, despertar el agua de la cueva no cambia su distribución.
- `python3 test/grutas_web.py --base XDC_0.54.4 --visit /tmp/ARCIRA.voyager.json`: ARCIRA desde el menú, 15 bloques de acceso retirados con la herramienta, sonido tras un techo aún cerrado, pausa, ranura a medio caudal y vuelta orbital. Chromium con teclado/ratón y WebKit táctil. El archivo opcional se prueba en un perfil vacío. La ranura real de la edición anterior conserva su mina sin repoblar y no se reescribe al consultarla.
- `npm run grutas:variantes`: cuatro recorridos físicos adicionales en Chromium desde los rumbos indicados. No se coloca a EVA ni se fabrica el relieve para las capturas. Los arneses web requieren Playwright con sus navegadores; el juego no requiere red.
