# Alcaudón · Cuaderno de vuelo

Cada etapa acumula la anterior. Las partidas y depósitos del AC-01 se conservan.

## 0.52.1 · Servicios de muelle

M-02 abre en cada estación solar: 3 láseres o 1 misil por crédito. En M-01, Alcaudón instalado permite presupuestar una reparación: 1 CR por hasta 10 puntos de casco.

Desde D0, toma la puerta M-02 a la izquierda de la rampa, usa el mostrador, selecciona el depósito y confirma **un lote** o el total mostrado. Sólo se venden lotes completos. En M-01, abre Alcaudón → Presupuesto: puedes reparar un tramo o todo el casco. Salir sin confirmar no cobra. Por ejemplo, pasar de 76 a 100 cuesta 3 CR. En esta entrega no hay combates.

[Armería](capturas/alcaudon/armeria-es.png) · [Presupuesto](capturas/alcaudon/presupuesto-es.png). Prueba sin ranuras: `python3 scripts/probar_alcaudon.py --port 8120`.

## 0.52.2 · Simulador

Practica en el simulador del muelle M-02: mueve Alondra, mantén A para el láser y pulsa B para un buscador. No se gastan reservas reales ni se entregan premios.

En M-02 → **Simulador de vuelo**, confirma Volar. Puedes probar el equipo antes de comprarlo. La pista presta 36 láseres, 4 buscadores, casco 100 y escudo 50. Despeja tres ecos de la derecha o sal con Pausa → Salir. Flechas/WASD y Espacio/X; en mando, stick izquierdo y botones A/B. En pantalla táctil, stick izquierdo y A/B simultáneos. En la práctica no cambia ni la munición, ni el daño de Alondra, ni lo que llevas.

## 0.52.3 · Transformación

Sigue la transformación de Alondra a pantalla completa: alas, tambor láser dorsal y carril de misiles ventral. La primera secuencia es completa; las repeticiones se pueden abreviar.

El primer cambio de perfil dura 3,6 s y no puede saltarse. En repeticiones usa **Omitir / A**, Entrar o toca el botón. Se recuerda en la partida, también al cruzar con RI-01. Al terminar la cámara se abre sobre el mismo caza, sin corte a otro sprite. Suelta las armas y vuelve a pulsar: la secuencia nunca consume un disparo. El láser rota sobre la cabina; el siguiente misil se desliza desde atrás y abajo; sin reservas quedan visibles sólo las dos mordazas. Todavía no hay contactos durante viajes.

## 0.52.4 · Encuentros en ruta

**Sólo al confirmar un viaje local** entre dos cuerpos naturales distintos, y sólo si el AC-01 está **instalado**, se decide una vez si hay contacto (25 %). Valen tanto planetas como lunas. Mirar el mapa, repetir fotogramas, entrar en M-02, comprar la pieza sin montarla, visitar un puerto o saltar con el reactor RI-01 no hace esa tirada.

En el aviso puedes **Desplegar AC-01** o **Retirarte**. El primer despliegue es completo; si ya lo viste en esa partida puedes omitirlo. El arma superior se usa manteniendo Espacio/J, A del mando o A táctil; el buscador inferior se lanza con un toque de X/K, B del mando o B táctil. Mueve Alondra en el sector izquierdo con flechas/WASD o el stick. La marca de cuatro ángulos indica a qué interceptor buscará el misil. Al terminar vuelven los controles normales. **Pausa:** Esc/P, Start o el botón de pausa táctil.

| Desenlace | Adónde vas | Qué conservas o recibes |
|---|---|---|
| Tres interceptores derribados | Al destino original | **3 chatarras** al confirmar «Recoger y seguir». Primero van a la mochila, luego a la bodega. Si ambas están llenas, el resto queda reservado hasta que haya hueco. No se mezclan con pilas favoritas. En ORBE, cada chatarra libre vale 1 CR. |
| Retirada, desde el aviso o la pausa | A la órbita exacta de salida | Sigues con las reservas y el desgaste reales. No hay peaje adicional ni premio. Si no quedan municiones, el juego espera a los últimos proyectiles y ofrece la retirada. |
| Casco a cero | Al muelle D0 del último astillero visitado, aunque esté en otro sistema | Sin perder materiales, créditos, combustible ni carga del reactor; sin reparar el casco. Desembarca y ve a M-01 para pedir presupuesto. |

**Si cierras el juego:** «Continuar» recupera el último punto de ruta; si estabas pilotando, espera en pausa antes de volver a darte el control. La decisión de contacto, los proyectiles, los gastos y el desenlace viajan juntos. La recompensa y la marca de ruta resuelta se guardan en la misma escritura. No se sobrescribe ninguna de las tres ranuras manuales. Abrir expresamente una ranura más antigua sigue siendo volver a ese momento de la expedición. Si el almacenamiento rechaza la salida, el viaje no comienza. Si falla durante el contacto, el vuelo se detiene y permite reintentar.

**Compatibilidad:** las versiones anteriores no anotaban el orden de los astilleros. Para una ranura antigua se toma un puerto conocido del progreso guardado, o Sol si no consta ninguno. Desde 0.52.4 queda registrado el puerto visitado más reciente. Leer una ranura no añade munición ni recompensa.

### Visita reproducible

```sh
python3 make.py
python3 scripts/probar_alcaudon.py --port 8123
```

Abre `/contacto.html?idioma=es` (o `en`). Es un aviso capturado **en el juego**, no una tirada forzada: semilla 123456789, de M-02 a P0 sin sorteo, de P0 a P3 sin contacto, y de P3 (Helira-307) a P5L0 (Radeda-701 b) con contacto en la segunda ruta elegible. La visita tiene almacenamiento efímero; `/juego.html` es exactamente el HTML del XDC, sin perfil ni recursos añadidos. También siguen disponibles `/armeria.html`, `/taller.html` y `/cabina.html`.

[El aviso](capturas/alcaudon/contacto-es.png) · [En vuelo](capturas/alcaudon/intercepcion-es.png) · [Salvamento](capturas/alcaudon/salvamento-es.png) · [Remolque](capturas/alcaudon/remolque-en.png)

**Pruebas:** `test/flight_route.js` cubre la elegibilidad, la persistencia, los tres desenlaces, el remolque entre sistemas, el canje del premio sin gastar favoritos y el fallo de almacenamiento. `test/flight_contact_web.py` recorre el muelle y el mapa con controles del juego, cierra durante el vuelo de un misil, continúa desde el título y comprueba los resultados. Usa Chromium con teclado y mando simulado, y WebKit con eventos táctiles; no sustituye una prueba en un teléfono físico con Delta Chat.

**Desde 0.52.5:** [metales garantizados al derrotar enemigos](ALCAUDON-METALES.md). Las reglas de obtención de cada edición se describen por separado.

**Desde 0.52.6:** M-01 cobra también **1 hierro y 1 cobre** por cada tramo de hasta 10 de casco. [Presupuestos y ejemplos](ALCAUDON-METALES.md#0526--el-casco-también-necesita-repuestos).

**Desde 0.52.7:** si faltan metales para reparar, también pueden comprarse en **A-01 → ORBE → Comprar materiales**. [Tarifas y recorrido hasta el taller](ORBE-MATERIALES.md).

**Desde la 0.52.9 (ensayo local 0.52.8):** [Alondra afilada: despliegue del AC-01, giro del tambor y carril](ALONDRA-AFILADA.md).

[Combate orbital completo: escolta, disparos, impactos y salvamento](COMBATE-ORBITAL.md).
