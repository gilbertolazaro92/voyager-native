# Voyager: Alcaudón · 0.52.0

**Primera entrega: conseguir y montar el AC-01.** Alondra conserva su nombre y su vuelo normal. El módulo no exige el reactor RI-01 ni lo sustituye. Todavía no hay combates, disparos, armería, reparaciones ni animación de transformación: todos los viajes siguen siendo seguros frente a intercepciones espaciales, tanto antes como después de instalarlo. Los guardianes de Vestigios y las patrullas de superficie se mantienen.

## Del taller a la nave

1. En una estación solar con astillero, atraca, baja de Alondra y entra en **D0 → Taller Alondra (M-01)**. Acércate al banco del reactor y actúa: **E** en teclado, **X** del mando o **B** táctil.
2. Cambia de **RI-01** a **Alcaudón** con ↑/↓ de teclado o cruceta, o toca directamente su pestaña. Las flechas horizontales eligen el botón. El panel muestra **lo que tienes / lo que cuesta**: **20 créditos de taller, 6 hierros y 4 cobres**, todo a la vez. Confirmar **Adquirir** entrega la pieza a la mochila; no equipa nada. Seleccionar la pestaña es gratis.
3. Regresa por la puerta al muelle D0, sube a Alondra y espera a terminar el embarque. En la mochila de EVA, selecciona **Módulo Alcaudón → Instalar**. Si lo marcaste como favorito, desmárcalo; si lo guardaste en otro contenedor, devuélvelo primero a la mochila. No se puede instalar a pie.
4. Abre **Mochila → Alondra → Sistemas → Alcaudón**. También puedes volver a la pestaña del RI-01. Con el AC-01 instalado y sin reactor, Sistemas abre directamente en Alcaudón.

| Instrumento de Alondra | Recién instalada | Regla |
|---|---:|---|
| Casco | 100/100 | Nunca se cura por cambiar de planeta, de sala o de sistema. El taller de reparación es una entrega posterior. |
| Escudo | 50/50 | Absorbe primero. La regla de combate espera 5 s desde el último impacto y luego restaura 10 puntos/s, hasta 50. No afecta al escudo de EVA. |
| Disparos láser | 18/90 | Depósito directo de la nave, no pilas de mochila o bodega. |
| Misiles buscadores | 3/12 | La instalación entrega esta carga una sola vez; guardar o cargar no la repone. |

El banco sólo consume pilas **no favoritas de la mochila de EVA**, nunca de la bodega o un cofre. Comprueba si cabrá el módulo **después** de consumir los metales. Sin fondos, materiales o espacio, no cobra. El taller registra la entrega por expedición: guardar la pieza en otro sitio no permite comprarla dos veces. La salud, el escudo y el combustible de EVA, el combustible de vuelo y la carga del reactor son independientes.

[Mostrador M-01](capturas/alcaudon/taller-es.png) · [Ficha de Sistemas](capturas/alcaudon/sistemas-es.png) · [Mostrador táctil en inglés](capturas/alcaudon/taller-en.png) · [Instrumentos en inglés](capturas/alcaudon/sistemas-en.png).

## Compatibilidad y prueba

Una ranura de 0.51.4 se interpreta con **casco y escudo íntegros, sin AC-01 y sin munición**. Cargarla no escribe sobre ella. El registro viaja con la expedición en guardados de superficie y de astillero y en el punto automático del salto RI-01. La ranura manual y el cruce conservan sus funciones anteriores.

La visita **M-01** parte de una posición de muelle real con **materiales de muestra**: 20 CR, 6 hierros y 4 cobres libres, además de un hierro y dos cobres favoritos y dos chatarras. La visita **Cabina** sale de esa misma partida tras la compra y el montaje. Ninguna de las dos lee ni modifica las ranuras del juego completo. Una partida nueva no recibe el precio ni el AC-01.

```sh
python3 make.py
npm run check && npm test
python3 test/alcaudon_web.py --xdc voyager.xdc --base /ruta/externa/voyager-0.51.4.xdc
python3 test/alcaudon_visitas.py --xdc voyager.xdc
python3 scripts/probar_alcaudon.py --xdc voyager.xdc --port 8119
```

- **Lógica:** prueba de compras atómicas, bolsos llenos, fondos insuficientes, favoritos y separación entre la compra y el montaje. El ensayo de defensa aplica impactos controlados al modelo, no introduce enemigos o daño oculto en el juego. Se prueba además el guardado de depósitos agotados o parciales y el coste independiente de un salto interestelar.
- **XDC sin red:** recorrido M-01 → rampa → mochila → Sistemas, sin puntero en teclado y mando; en WebKit se repite con controles táctiles. La ruta de teclado guarda, recarga y viaja a P0. Una ranura grabada por el XDC 0.51.4 en A-01 conservó mochila, bodega, saldo, reactor y progreso de D-12/Nácar al abrirse en 0.52.0, sin reescritura al cargar.
- **Regresión:** la compra y la instalación del RI-01 siguen accesibles. La comparación de portada con 0.51.4 mantiene logo e icono, y sólo deja cambiar los dígitos de versión y el rótulo de edición. Pruebas de navegador y de modelo; no se usó un teléfono físico.

[Siguientes hitos y decisiones pendientes](ALCAUDON-RUTA.md). La primera entrega no modifica ninguna tarifa de Vestigios. Las de la armería **planeada** son 3 disparos por 1 CR y 1 misil por 1 CR.
