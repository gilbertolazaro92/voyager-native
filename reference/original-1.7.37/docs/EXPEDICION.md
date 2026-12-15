# Voyager · Cuaderno de expedición

Documento histórico 0.12–0.15. En 0.18 y posteriores, ECO selecciona y el botón **Viajar** confirma; ver [Atlas orbital](ATLAS.md).

Versiones acumulativas sobre 0.11.0. El ejecutable de cada etapa funciona por separado, sin red ni dependencias del proyecto Perilunio.

## 0.12.0 · Radar de toma

En vuelo a menos de 235 unidades de altura, el radar estima dónde acabaría el frenado **si se ordenara la toma ahora**. Dos corchetes señalan los patines y un rombo señala el pie de rampa. La lectura inferior avisa de un hueco, pendiente, roca bajo el vientre o apoyo desigual. VERT usa la escala de altitud del HUD por segundo: negativo = subida, positivo = bajada. Apaga o enciende **Pausa → Radar de toma** con teclado, mando o dedo. La opción se recuerda si el cliente permite almacenamiento local. No corrige la nave, no gasta combustible y no bloquea ningún aterrizaje.

Código: `landing_radar.js`, plano de `alondra_model.js` y enlace en `scene_game.js`. Calcula a 10 Hz sobre la geometría de vuelo y la superficie excavada; dibuja sin escribir en el actor. No hay cálculos de toma en órbita.

## 0.13.0 · Rastro de botas

Cada pisada alterna talón y puntera al avanzar sobre suelo real. Siguen el sentido de marcha, incluso en cuevas y alrededor de la costura del mundo. En nieve y hielo duran hasta 4 minutos; en arena 35 segundos; en roca 1 minuto, con menos contraste. Quedan como máximo 160 marcas por cuerpo. No se imprimen al volar, estar quieto o atravesar la pasarela. Excavar el bloque de apoyo borra la huella.

`boot_trail.js` guarda posición, material, orientación y vida restante en `progreso[id].huellas`. La vida corre sólo mientras se simula ese cuerpo: pausa, cierre o viaje no gastan la duración restante. Un guardado antiguo empieza sin huellas. No se modifica el terreno ni la física.

## 0.14.0 · Cielos lunares

El disco que ves desde una luna es el del planeta que figura bajo **Órbita** en el mapa. Su color, bandas, inclinación y posibles anillos son los mismos en las dos vistas. En los planetas se mantiene el ciclo del sol y la luna. No se sustituyen los relieves, biomas ni el clima.

`celestial.js` calcula la apariencia con un generador separado después de crear el sistema: no consume números del generador de órbitas o geología. `PlanetRenderer.parent` apunta a `sistema.porId[cuerpo.parent]`. La esfera y ambas mitades del anillo se rasterizan una sola vez por identidad y se escalan con vecino más cercano (caché acotada).

## 0.15.0 · Puesto Selene

En órbita abre el **mapa estelar** y busca el rombo ámbar y la etiqueta **ECO**. Con teclado, **R** selecciona esa luna y **Enter** confirma; con mando, elige la luna marcada y pulsa **A**; con el dedo, toca la etiqueta para seleccionar el destino y de nuevo para viajar. En la luna, la pequeña escala **ECO/SELENE** indica el sentido y la distancia a la consola en bloques; la marca inferior está sobre la brújula del planeta. Puedes aterrizar donde quieras.

**Misión opcional.** Explora el hábitat y la antena. En tierra, junto a la consola, pulsa **E / B táctil / X de mando**. Si te falta energía, busca el afloramiento violeta al oeste y extráelo con la Screw-It-All (ratón/dedo mantenido, o E/X sobre el bloque). También sirve un cristal que ya tengas. Si un guardado antiguo había excavado ese afloramiento, la consola pide traer cristal de otra veta. Regresa e instala **una unidad**: se iluminan la antena, la plataforma y las ventanas. La señal del mapa pasa de ECO a BALIZA. No hace falta repostar aquí y no se puede debitar dos veces el cristal.

**Persistencia.** Hay una estación por sistema, elegida por semilla. El generador histórico se ejecuta intacto; si aquel sistema no tenía ninguna luna, se añade un solo satélite visitable sin mover los cuerpos anteriores. El emplazamiento se decide en el relieve original y no aplana el terreno. Un afloramiento superficial se prepara antes de restaurar los bloques excavados: no vuelve a aparecer por viajar o cargar. En progreso por cuerpo se añaden `selene.seen` y `selene.online`; los guardados antiguos parten de una estación apagada. La plataforma sigue las columnas, la antena y el hábitat tienen apoyos; son instalaciones exteriores, no un interior ni una sala de teletransporte.

**Archivos.** `starsystem.js` define la luna; `selene.js` emplazamiento, navegación e interacción; `selene_art.js` adapta hábitat, bandera y plataforma de Perilunio; `scene_game.js` los enlaza con mundo, inventario, mapa, controles y guardado. `test/expedicion.js` y `test/webview.py` completan las regresiones de actores y de Voyager. El juego no necesita el archivo de Perilunio.

![Cielo de una luna con su planeta anillado](capturas/17-cielo.png)

![Puesto Selene después de reparar la baliza](capturas/20-selene.png)

Las ranuras de juego son locales al cliente. Es posible cargar guardados anteriores cuando se comparte el almacenamiento; abrir distintos adjuntos de un chat no necesariamente lo comparte. Resultados y pasos reproducibles: [verificación de la expedición](PRUEBAS-EXPEDICION.md).
