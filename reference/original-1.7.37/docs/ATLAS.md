# Atlas orbital · Guía de vuelo y notas de diseño

**1.6.1 · Fortaleza en el Atlas:** **cada sistema tiene al menos un planeta fortaleza** y, en sistemas de cuatro planetas o más, puede haber dos. El reparto sale de la semilla del sistema y **el mundo inicial nunca lo es**. En el mapa estelar la fortaleza lleva un **anillo de cuatro puntos** por fuera del disco; la **ficha de rumbo** de la vista de galaxia dice cuántas hay en la estrella, y la **carta del cuerpo** abre con la placa roja **FORTALEZA** y la nota «defensas en órbita». La marca no revela cuántas naves ni cuántos cañones. En esta entrega la fortaleza **avisa y deja aterrizar**: el bloqueo orbital llega en la siguiente. [Pruebas de la entrega](PRUEBAS-1.6.md) · [Diseño de la serie](DISENO-1.6-FORTALEZA.md).

**0.54.1 · Horizontes:** **EXTENSO** señala un ancho efectivamente ampliado en esta expedición. La ficha no registra una visita. Una posible ronda en un claro aún sin confirmar se indica como pregunta. [Anchos y recorridos](HORIZONTES.md).

**0.54.0 · Mundos indómitos:** las fichas naturales distinguen **Hostiles** y **Pronóstico**; ninguna de estas lecturas genera el destino. El astillero conserva su carta de infraestructura. [Interpretar el pronóstico y comprobar el visor de refugio](MUNDOS-INDOMITOS.md).

**Desde 0.37.0:** la ficha de Astillero y el vestíbulo señalan las dos rutas: A-01 para comerciar, B-01 para instalar mejoras. [Mapa de los servicios](ALA-B.md).

**Desde 0.33:** la cabecera de cada ficha natural indica el riesgo antes de viajar. [Cómo interpretar los tres niveles](ROBOTS.md).

**Desde la 0.31.0:** en la ficha del cuerpo natural se lee la firma de iolita y, si ya fundaste un puesto, su nombre. Los datos geológicos orientan la búsqueda, sin revelar coordenadas. [Prospección y puestos](PUESTOS.md).

**Desde la 0.30.0:** la ruta cobre y la tecla **Astillero** seleccionan la infraestructura solar `S0`. La tecla **ECO** sigue apuntando a la luna de Selene. La ficha de una estación muestra casco y salas, no biomas ni gravedad. [Ruta al muelle y uso de las dos alas](ASTILLERO.md).

## 0.16.0 — Franja habitable

Abre el mapa desde la órbita: el anillo verde muestra la **zona habitable**. El planeta de partida lo elige la semilla entre todos los planetas (no entre las lunas). Puede tocarte un yermo desde el que tengas que volar para encontrar vegetación. Alondra no necesita madera ni mineral para despegar o repostar.

La franja ocupa el tercio central de la **distancia de las órbitas** entre el primer y último planeta. Si quedara vacía se extiende sólo hasta la órbita más cercana al centro. La posición aparente de un icono en la elipse no decide el clima. Dentro hay regiones de bosque templado, tundra, desierto y, según el planeta, pradera. Sus lluvias, nevadas y tormentas de arena siguen el terreno. Las regiones se unen también al dar la vuelta al mundo. Los extremos tienen roca y dunas calientes o nieve y hielo. Las lunas reciben la temperatura de la órbita de su planeta con un ajuste propio y nunca generan vegetación, al igual que los yermos. En suelo estéril la semilla no arraiga ni se gasta.

La temperatura media es un modelo de juego, no una simulación astronómica; no hace daño al traje. No se ha aumentado el rendimiento de las vetas ni cambiado los materiales que dan. `src/game/orbital_climate.js` concentra la política orbital y los perfiles. La nueva familia de ranuras no reinterpreta ni borra las de 0.15. Entre las versiones 0.16–0.19 las ranuras del Atlas usan el mismo formato, siempre que el cliente comparta almacenamiento.

## 0.17.0 — Gravedad local

La referencia es un cuerpo de 320 bloques de circunferencia. A 128 bloques, la marcha de EVA es un 20 % más lenta y la aceleración de caída un 30 % menor; a 704 bloques son un 20 % mayor y un 30 % mayor, respectivamente. Se interpola por tamaño real, no por el radio del icono ni por ser luna o planeta. La lectura **GR** del mapa es un multiplicador relativo al mundo de referencia.

El impulso inicial del salto y la potencia/consumo del jet son los mismos: en baja gravedad el salto alcanza más altura, dura más y la mochila levanta con más facilidad. Se mantienen el combustible finito y el daño histórico por altura de caída. Ni Alondra ni sus reservas ni su ascenso continuo se escalan. Guardar a mitad de un salto no restablece la gravedad: ésta se deriva del mundo donde cargas.

## 0.18.0 — Cartas planetarias

En el mapa, un toque corto selecciona; mantener el dedo o ratón **medio segundo** abre la carta del planeta o la luna que estaba bajo el puntero al empezar. Arrastrar o cancelar el gesto lo descarta. Puedes recorrer cuerpos superpuestos con **‹ / ›** y pulsar **Ficha**. ECO selecciona la luna de Selene: ya no viaja al segundo toque. **Viajar** es un botón separado. En teclado: flechas, **F** para consultar, **Esc** para volver y **Enter** para viajar sólo desde el mapa. En mando: direcciones, oeste **X / cuadrado** para consultar, este **B / círculo** para volver e inferior **A / cruz** para confirmar. Cerrar la carta nunca inicia un viaje ni gasta combustible.

La ficha ya se puede leer antes de aterrizar: nombre, temperatura media (°C), gravedad relativa, circunferencia y distribución porcentual de biomas. Se cuentan exactamente las mismas columnas que usa el terreno, sin generar todo el subsuelo ni visitar el destino. La media no es el tiempo meteorológico en ese instante. El disco es el mismo del mapa y del cielo lunar.

## 0.19.0 — Cabina de mando

Conecta un mando estándar USB o Bluetooth que el cliente exponga mediante **Gamepad API** y pulsa un botón o mueve un stick. El juego no identifica el mando por marca: usa la posición de los botones. No necesita perfiles descargados ni reasignación. El teclado y el táctil siguen disponibles aunque el cliente no autorice la API.

| Operación | Posición / Xbox | Equivalente en PlayStation |
|---|---|---|
| Mover EVA o pilotar Alondra; arriba para jet/ascenso | Stick izquierdo o cruceta | Igual |
| Saltar, despegar, aterrizar; aceptar | Inferior / A | Cruz |
| Esclusa, cancelar acercamiento o usar consola; consultar ficha en mapa | Oeste / X | Cuadrado |
| Volver o cancelar sin borrar | Este / B | Círculo |
| Abrir/cerrar mapa; enfocar el eco en el mapa | Norte / Y; LB | Triángulo; L1 |
| Apuntar y extraer un bloque, árbol o cristal | Stick derecho; mantener RT | Stick derecho; R2 |
| Acercar/alejar la vista jugando | RB / LB | R1 / L1 |
| Abrir el saco; recorrer sus 16 huecos y plantar semillas | Vista / Select; cruceta; A | Create/Share; cruceta; cruz |
| Pausar o reanudar; elegir una ranura para guardar/cargar | Menú / Start; direcciones; A | Options; direcciones; cruz |

La mira permanece donde la dejas al soltar el stick y sigue a EVA cuando camina. El gatillo nunca acciona la esclusa. Se extrae un objetivo por pulsación; suelta antes del siguiente. En el selector de partidas, el botón norte solicita borrar: aparece **Cancelar** seleccionado y no se toca la ranura hasta que confirmes explícitamente **Borrar**. Si desconectas el mando durante el control directo, la partida pasa a pausa y admite teclado o pantalla. Si un WebView no expone Gamepad API, el XDC no puede activar el mando por su cuenta.

## Verificar el Atlas

`npm run check` y `npm test` comprueban el código acumulativo. `python3 test/webview.py --xdc voyager.xdc --shots build/qa` extrae el XDC y lo ejecuta sin red en Chromium. La prueba cubre escritorio, teléfono apaisado emulado, iframe sin puente, vuelo, emergencia, ruta a Selene y ranuras. `--pad-only` repite la partida con Gamepad API emulada: el arnés sólo lee el juego y acciona botones y ejes; no coloca actores en la estación ni añade minerales. `--mission-only` es la variante con teclado y ratón. No es una certificación de hardware ni de un cliente de mensajería concreto.

La franja se contrasta en 2.048 sistemas y el generador de estaciones en otros 1.500 casos de prueba. Para comparar la gravedad se usa la misma pista plana en cuerpos de 128, 320 y 704 bloques, y se miden velocidad, tiempo en el aire, altura, respuesta y combustible de mochila. Para comprobar el mapa se genera el terreno y se contrasta columna por columna con el resumen de la ficha. Los gestos reales de ratón y de la pantalla táctil virtual se ensayan tanto al completar la espera como al arrastrar o cancelar.

Para comprobar ranuras **entre entregas del Atlas**, con los cuatro binarios descargados y el mismo origen de prueba:

```sh
python3 test/migracion.py ../Atlas-orbital/voyager-{0.16.0,0.17.0,0.18.0,0.19.0}.xdc
```

![Ficha planetaria sobre el mapa](capturas/atlas/atlas-ficha.png)

![Ayuda del mando dentro del juego](capturas/atlas/atlas-mando.png)
