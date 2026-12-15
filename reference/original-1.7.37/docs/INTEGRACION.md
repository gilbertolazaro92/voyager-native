# VOYAGER 0.11.0 · Integración de EVA–01 y Alondra VT–02

**Guía de mantenimiento · 18 de noviembre de 2026 · En español**  
Base: proyecto completo **Voyager 0.10.7**. Donante: **Perilunio · Hangar lunar**. Destino: la escena jugable de Voyager, no una segunda escena ni un minijuego. El astronauta que inspecciona y excava el planeta es el mismo que recorre la pasarela y aparece bajo el cristal de Alondra.

> Referencia histórica de los actores en 0.11.0. En la línea 0.12–0.15 se añadieron el plano del radar, las marcas de botas, los cielos y Puesto Selene. Ver [el cuaderno de expedición](EXPEDICION.md) para el estado vigente.

## 1. Contrato en cuatro reglas

1. **Un motor, dos actores, una autoridad de embarque.** `GameEngine` actualiza la escena a 1/60 s. `Player` integra la marcha libre; `Ship.phase` determina quién controla a EVA y cuándo se puede volar. Ni el HUD ni los dibujos escriben posiciones.
2. **La geometría es la del planeta.** El mundo es cilíndrico en X, Y aumenta hacia abajo y un bloque son 16 px lógicos. No hay piso lunar plano, límites de pista ni cámara del Hangar.
3. **Vuelo continuo.** Después del despegue, ↑ modifica la consigna vertical hasta el espacio; al soltar se estabiliza. La órbita habilita el mapa, no otra física. El aterrizaje se hace donde está la nave, no en la zona de aparición.
4. **Dos depósitos reales.** La mochila vacía no empuja. La nave vacía deja de obedecer al piloto y desciende con motores apagados. No hay un modo de vuelo ilimitado, un teletransporte de emergencia ni repostaje al cambiar de planeta.

## 2. Mapa del código: qué se trasplantó y qué sigue siendo Voyager

| Archivo del proyecto | Propiedad y procedencia |
|---|---|
| `src/game/eva_model.js` | `SpriteEVA`, portado del `astronauta.js` del Hangar. Geometría pixel a pixel, brazos y piernas articulados, casco, mochila y postura. `joints(pose)` da la misma mano a `draw()` y `grip()`. Render de cuerpo completo y miniaturas sin imágenes externas. |
| `src/game/alondra_model.js` | `NaveAlondra`, del `alondra.js` del Hangar. Placas estáticas rasterizadas una vez; dos motores, toberas laterales, luces, cabina, esclusa, rampa y tren compuestos por pose. Usa `SpriteEVA` en la cabina y la puerta. Sin plataforma, esquema de catálogo ni instrumentos del Hangar. |
| `src/game/player.js` | `Player`: porta la cinemática `stepEVA` del `simulacion.js` donante. Conserva inventario, HP, escudo, daño por caída y recarga de Voyager. `stride` integra el movimiento; `service` sólo avanza el reloj del actor, el escudo y los efectos. |
| `src/game/ship.js` | `Ship`: portado del autómata `ControlAlondra` de `vuelo.js`; regula también ascenso orbital, alabeo, combustible, apoyos y emergencia. `pose()` es sólo lectura. |
| `src/game/actor_terrain.js`, `actor_fx.js` | Conversión de escala, barrido del traje contra tiles, altura de apoyo, partículas. Los efectos no alteran la física ni los guardados. |
| `src/game/scene_game.js` | Orquesta entrada, orden de actualización, dibujo, cámara, progreso, cambio de cuerpo y persistencia. No contiene un segundo controlador de nave ni un «entrar/salir» instantáneo. |
| `src/game/tool.js`, `mining.js` | La Screw-It-All sigue siendo la herramienta de Voyager. Cambió su anclaje, no el inventario ni el cálculo del alcance de extracción. |
| `src/game/controls.js`, `hud.js`, `texts.js`, `scene_title.js` | Teclado, mando y táctil ofrecen la misma maniobra. Ayuda y fases ES/EN, indicadores de combustible, bloqueo de la herramienta durante maniobras, icono de esclusa. La cruceta estándar arriba es el botón 12. |
| `src/game/starmap_ui.js`, `reentry.js`, `src/main.js` | Continúan mapa, viaje, clima y reentrada de Voyager. El tránsito dibuja **la propia Alondra** con su pose; el efecto térmico se ancla al fuselaje. El puente webxdc publica el hito de órbita. |
| `make.py`, `art.py`, `src/game/assets.js` | El constructor inyecta sólo recursos estáticos: terreno, paleta, fuente y logotipo. Las dependencias JS se empaquetan en orden; un import de símbolo no publicado interrumpe la compilación. |

Se mantienen el generador y las semillas de planetas/lunas, tiles, biomas, minería, vegetación, siembra, día/noche, presets gráficos, panel del inventario, créditos, identidad visual de Voyager, tres espacios de guardado y zoom. **La única escena de juego es `GameScene`.** No hay DOM, estilos ni bucle de animación de la demo del Hangar dentro de ella.

## 3. Coordenadas, escalas y terreno

- En `Player`, `(x,y)` es el punto entre las **botas**; en `Ship`, la X es el origen del tren y la Y el **plano nominal de sus patines desplegados** (no el centro de una imagen). `vy<0` asciende. La altura de la nave es `max(0, groundBelow(x) - y)`. El HUD mantiene la escala de altura de Voyager; sus «M» son unidades del juego, no metros lunares simulados.
- `MODEL_SCALE = 0.8` convierte px del dibujo a px del mundo. En el dibujo de Alondra, morro +110, cola −111, techo −108, umbral (−38,−24), pie de rampa X=−96. En el mundo la nave mide unos 177 × 86 px y la caja del traje 16 × 49,6 px. No usar el tamaño del canvas como caja física.
- **X:** `wrap(x,width)` al escribir y `wrapDelta(a,b,width)` para distancias y cámara. Esto incluye pies, rampa, piloto, marcadores, partículas y rayos. Restar dos X sin envolver puede hacer que el actor dé la vuelta larga al planeta.
- **Traje:** `moveSuit` divide cada movimiento en pasos de hasta 4 px; resuelve X e Y por separado contra todos los tiles del volumen. Puede subir **un** escalón si hay hueco para el casco y apoyo al final. `surfaceAt` no es una colisión válida dentro de una cueva: allí mandan `tileAt` y las paredes/suelo/techo excavados.
- **Nave:** `groundBelow` toma el primer contacto de los dos intervalos de patín y el despeje del vientre a todo lo ancho. `drift` prueba el movimiento horizontal por tramos de hasta 4 px. Ante un escarpe impide seguir entrando lateralmente; se puede ganar altura. En tierra los apoyos se recalculan si cambia un tile.
- `berth` sólo elige la zona inicial o el punto de inserción al llegar a un cuerpo: compara terrenos ya generados, recorrido del tren, acceso y árboles próximos. **No aplana nada** ni interviene cuando el jugador pide aterrizar. En un talud, el tren compensa hasta 16 px del modelo por lado; fuera de carrera se muestra un anclaje secundario hasta la roca, en lugar de alargar indefinidamente la pata. Un apoyo alto o el vientre pueden recibir la carga.
- `deck()` devuelve 13 puntos, del umbral al pie sobre terreno real, en coordenadas locales. `rampWalk` y `NaveAlondra.draw` consultan la misma curva: las botas no siguen una rampa distinta de la que se ve. Tren delantero y pasarela se dibujan fuera del búfer del casco para no recortarlos en pendientes.

## 4. Paso fijo y propiedad del personaje

`GameScene.update(dt)` atiende primero viaje, mapa, inventario y pausa; cuando uno de esos paneles tiene el control no se simulan las maniobras. Con el juego activo:

1. Lee el flanco de contexto. **E / B táctil / X del mando** intenta embarcar, cancelar acercamiento o abrir en tierra. Si lo consumió la esclusa, el mismo flanco no excava, salta ni despega.
2. Sólo con `ship.free` se actualizan herramienta, puntero y movimiento libre. **Espacio / A** es un flanco, nunca el interruptor de la mochila. El eje vertical continuo controla el jet o la altura según quién pilote.
3. En exterior libre, `player.update()` llama a `service()` y `stride()`. Durante las otras fases la escena llama sólo a `service()`. `ship.update(dt, player, {x,y})` ejecuta la fase: en `approach` llama a `stride()` con objetivo de rampa; en `boarding/disembark` coloca a EVA sobre la cubierta; con la esclusa cerrada mantiene al pasajero en la nave. **Nunca dos integraciones de marcha en el mismo paso.**
4. Después: impactos/respawn, columna visitada, crecimiento, clima, reentrada, hito orbital y seguimiento de cámara. Se consumen los flancos al final de **cada paso fijo**, aunque el navegador procese varios en un fotograma.

`ship.visibleEVA` es verdadero sólo en `outside`, `approach`, `boarding`, `disembark`. `ship.aboard` es su complemento; `player.aboard` consulta a `player.carrier`, no guarda un segundo booleano. Durante el sellado y la apertura, la representación del astronauta pertenece al dibujo de la esclusa/cabina. No dibujar otro jugador sobre el parabrisas.

## 5. Autómata de Alondra

| Fase | Qué sucede / condición de salida |
|---|---|
| `outside` | EVA libre, tren y pasarela desplegados. `board` exige botas apoyadas, cercanía y acceso de superficie. No se embarca a través de roca desde un túnel. |
| `approach` | EVA recorre la distancia corta hasta la rampa usando colisión real; intenta superar un peldaño bloqueante. E cancela. Si no encuentra acceso, libera el control por atasco o a los 9 s. |
| `boarding` | Recorre la cubierta en 1,62 s; pasos, orientación, agachado y escala interpolan hacia el umbral. No se puede lanzar. |
| `closing` | Recoge rampa, sella compuerta y aparece el piloto detrás del cristal, 1,37 s. |
| `ready` | Cabina lista. Espacio intenta lanzar; E puede volver a abrir sin despegar. |
| `ignition` | 1,62 s; encendido desfasado izquierdo/derecho y compresión. Requiere piloto, rampa y puerta cerradas, apoyo y ≥8 % de combustible. |
| `lift` | 2,64 s; alcanza 83 unidades del dibujo (66,4 px mundo) y retrae el tren. Esta es **la altura inicial**, no un techo. |
| `flight` | Control libre lateral y vertical, frenado de deriva, toberas diferenciales, consigna de altura. Espacio pide toma en este lugar; bajar hasta la aproximación final también la inicia. E nunca abre en el aire. |
| `braking` | 0,89 s; amortigua deriva, velocidad vertical e inclinación, prepara tren. El punto de toma termina de fijarse con ese frenado. |
| `descent` | De la altura real a la de nivelación, curva suave. Duración `1,65 + alturaInicial / velocidadEscalada`; desde órbita se escala la velocidad para permitir reentrada, sin un corte de escena. |
| `flare` | Últimos ≤7,2 px mundo, 0,86 s. Tren extendido antes del contacto. |
| `touchdown` | Contacto, polvo y oscilación amortiguada; apagado escalonado en 1,08 s. Todavía no se abre la compuerta. |
| `landed` | Motores parados. E abre; Espacio permite otro vuelo sin desembarcar si hay reserva. |
| `opening` | Desaparece el piloto de cabina, abre la puerta, se tiende la rampa, 1,31 s. |
| `disembark` | EVA recorre la misma cubierta en sentido inverso durante 1,61 s. Vuelve a `outside` en el terreno **de aquí** con velocidad propia cero. |

`phase` decide las transiciones; `elapsed` mide los segundos desde `enter()`. `state` es una **vista** (`landed`, `flying`, `space`) para el resto de Voyager. `state==='landed'` también puede significar ignición o contacto: **no es permiso para desembarcar**. Usar `exit()`, `launch()`, `land()` y `canNavigate` en lugar de escribir a mano `state` o `aboard`.

## 6. Movimiento, combustible y órbita

**EVA.** Se conserva la respuesta lunar del donante con escala espacial `S=0,8` y cadencia `RATE=1,6` para recorridos planetarios. El paso objetivo es `35,2·S·RATE` px/s; la gravedad `1,62·32·S·RATE²`, el acelerador de mochila `144·S·RATE²` y el impulso de salto `76·S·RATE`. Hay anticipación de 0,166 s, inercia en el aire, compresión de aterrizaje y mezcla de marcha/vuelo. La fase de la zancada se calcula por **distancia recorrida** (`2π / (26,45·S)`), no por tiempo de tecla pulsada.

La mochila gasta hasta **17 puntos/s** de un depósito 0–100 al empujar; en el suelo y sin empuje recupera **55/s**. La última fracción se limita al combustible restante. Si se agota al mantener ↑, se corta; hay que soltar para rearmar. Sigue existiendo caída por gravedad. Daño directo a HP desde aproximadamente 8 tiles (5 base + 2 por tile adicional); el escudo no absorbe caídas. El escudo conserva su espera de 4 s y recarga de 25/s.

**Alondra.** En vuelo, el eje vertical mueve `targetY`, una **cota absoluta**. El controlador proporcional/amortiguado corrige el error de posición y la velocidad; al soltar queda esa consigna (con una oscilación visual/física subpíxel), no caída libre. La protección de proximidad puede elevarla sobre un obstáculo. Velocidad de consigna 54→190 px/s según altitud; lateral 104→172 px/s, con aceleración/frenado y chorros laterales. No existe el tope de 8 m de la demostración.

- A **1150 px** sobre el apoyo se adquiere órbita. La transición visual ocupa **260 px**; se abandona el estado orbital al bajar de **890 px**. La cámara ya no tiene un límite superior fijo que deje atrás la nave. `canNavigate` exige `flight`, órbita, combustible y ausencia de emergencia.
- Alondra quema `6,5·engine + 0,7·|rcs|` puntos/s con motores activos. Reposta **20/s** en reposo de superficie. Conserva la recuperación de Voyager en altura (**2,4/s por encima de 700 px**), sólo en vuelo neutral, con combustible y fuera de emergencia. El consumo del estacionario se sigue descontando. No se da combustible de regalo al viajar.
- **Reserva cero:** `forceLanding()` bloquea órdenes de piloto y mapa, apaga ambos motores y la corrección lateral; si todavía hay apoyo aborta a contacto, en el aire encadena frenado, descenso, nivelación y tren. El descenso de seguridad es una maniobra pasiva de juego, no empuje gratuito. La bandera queda enclavada hasta terminar el contacto. El HUD indica la emergencia, incluso tras cargar la partida.
- `Reentry` exige haber estado en el espacio, velocidad descendente >95 y altura 30–1100. El calor se suaviza con la velocidad, con estela, chispas y aviso en los bordes; se borra al tocar tierra. Un salto local no activa reentrada.

## 7. Interacciones y cambio de cuerpo

La broca se dibuja en el agarre que devuelve el rig de EVA, con el mismo giro discreto que usa `puntaHerramienta` para el origen del rayo. Al picar sin caminar, EVA puede orientarse hacia el objetivo. Se conserva el alcance de tres bloques de Voyager, la entrega al inventario y la interfaz por puntero. No hay una manga o un brazo adicional dibujado por la herramienta. Durante la rampa se guardan la broca y el rayo.

`empezarViaje()` sólo admite un destino válido y una nave navegable. La transición dura 1,7 s y congela la simulación de actores. `cargarCuerpo(destino,true)` regenera mundo/clima, restaura terreno y vegetación de ese cuerpo, conserva el mismo inventario y pasa **HP, escudo, demora de recarga y los dos depósitos**. `arrive()` coloca a Alondra en vuelo sellado a 1290 px con consigna igual a la cota inicial. El mapa y el progreso siguen siendo de Voyager. Los dibujos de tránsito y miniatura son vistas de los modelos, no actores adicionales.

## 8. Guardado, migración y límites

- Se mantiene la clave `voyager.saves.v1` y sus tres espacios. `actorSchema: 2` discrimina el formato nuevo. `captureState()` guarda la **semilla raíz del sistema**, el tipo inicial y el identificador del cuerpo por separado. Los datos `progreso`, `visited`, inventario, talas, plantas y excavaciones conservan sus contratos.
- `Player.snapshot()` y `Ship.snapshot()` serializan listas explícitas de escalares: posiciones/velocidades, poses, relojes, anticipación/impacto, combustible y bloqueo del jet, fase, `elapsed`, consigna, alturas de descenso, `inOrbit`, emergencia y actuadores. También se guarda la procedencia de reentrada. **No** se serializan canvases, cabina duplicada, cachés, partículas, teclas pulsadas ni la imagen del planeta. Las miniaturas son imágenes de presentación.
- Al cargar, se reconstruye primero el cuerpo y lo excavado; luego se restauran actores y referencias, y se centra la cámara. No se salta de una rampa a una cabina lista ni se reinicia una emergencia. `test/actores.js` compara también el **paso siguiente** a la carga en las 15 fases.
- **0.10.x sin `actorSchema`:** si estaba a pie, exterior abierto; si estaba a bordo apoyado, cabina lista; si volaba, cabina sellada y consigna en su altura. Para vuelo antiguo se traduce el antiguo centro a la referencia inferior `y+20`; en tierra se calcula el apoyo real. El depósito antiguo de nave se conserva; si no se grabó combustible de mochila, se inicia al 100 %. Se conservan salud/escudo presentes. Si el traje algo más alto invade un techo antiguo, se busca espacio libre en un radio axial de dos tiles antes de recurrir a la superficie.
- Los guardados anteriores en otro cuerpo escribían por error la semilla local. A partir de `P<i>`/`P<i>L<m>` se resta el desplazamiento determinista del planeta (`i·104729+17` para `i>0`) y de la luna (`(m+1)·31337`) para recuperar la raíz. El tipo inicial no era recuperable universalmente en un archivo antiguo de otro cuerpo: se usa el del estado local y, si falta, `normal`. Los guardados nuevos sí contienen ese dato.
- La migración opera **si el almacenamiento del cliente pone el espacio antiguo a disposición de esta instancia**. No transfiere partidas entre dos mensajes webxdc distintos ni entre dispositivos. Si el cliente deniega el almacenamiento, se puede jugar en memoria, pero no se promete persistencia tras cerrar.

## 9. Qué se retiró y cómo comprobarlo

Se sustituyeron íntegramente el movimiento y el render de los dos actores en `player.js` y `ship.js`. Del árbol distribuido se quitaron el controlador de movimiento visual y el de animación de la nave, generadores/limpiadores de hojas, imágenes y char­maps de los dos actores y del piloto, bocetos y capturas que los mostraban, utilidades de montaje, cargadores y validadores de esas hojas, y las pruebas que exigían sus filas/fotogramas. Se retiraron además el intercambio instantáneo de piloto, las banderas de gracia de esa interacción, el brillo de cabina superpuesto y los offsets fijos de brazo/broca.

El paquete **no distribuye** el ZIP viejo, el ejecutable viejo, el Hangar ni una carpeta de código heredado. Las referencias históricas en esta guía y el traductor de **datos** no son rutas de ejecución alternativas. La marca, el arte de bloques y la hoja independiente de la *herramienta* no son modelos de astronauta/nave y se conservan. La 0.10.7 de Drive se deja como respaldo histórico **separado**, nunca como dependencia.

**Auditoría rápida:** reconstruye con `python3 make.py`, ejecuta `npm run check`, `npm test` y `npm run webview`. En `build/assets.json` las únicas claves permitidas son `font`, `logo`, `logoSize`, `tilePal`, `tiles`. En el XDC sólo hay `index.html`, `icon.png`, `manifest.toml`. `scripts/release.py` empaqueta el proyecto por lista positiva y comprueba que el ejecutable interior coincide con el entregado por separado. Detalles de las pruebas y sus límites: `docs/PRUEBAS.md`.

## 10. Antes de modificar

- ¿Quieres cambiar **apariencia**? Edita el modelo correspondiente y revisa `pose()` y sus consumidores. Si mueves la mano, el umbral o un patín, cambia también el anclaje compartido; no corrijas «a ojo» en la escena.
- ¿Quieres cambiar **una maniobra**? Edita las guardas o el paso de `Ship`. Si introduces una fase u otra variable necesaria para reanudar, amplía la lista de guardado, las etiquetas ES/EN y la prueba de ida/vuelta de fases.
- ¿Cambias la **escala o aceleración**? Comprueba escalones/cuevas, la costura, distancia de frenado, autonomía hasta órbita, emergencia sobre un desnivel y seguimiento de cámara. No normalices X de pantalla con un simple `x-camX`.
- ¿Algo desaparece en un **viaje o carga**? Revisa en este orden: semilla raíz → cuerpo/progreso → `restore/arrive` → `phase` → `visibleEVA`/`canNavigate` → cámara. No añadas otro booleano `aboard` ni un segundo piloto para ocultar el síntoma.

### Render orbital · 0.52.9

El cliente normal y el simulador llaman a `flightView`. La cinemática y el primer paso pilotable usan `fighterArt`; el dibujo sobre `NaveAlondra.draw` es el perfil A, no un fotograma precalculado. `orbital_ink`, `interceptor_art` y `orbital_fx` comparten las primitivas de SpriteEVA. `observeFlight` mantiene cachés por identidad de salida/proyectil; no escribir estelas, piezas, contadores ni tiempos de efectos en los registros de ruta. La confirmación del salvamento pertenece exclusivamente a `settleLeg`. [Guía, archivos y pruebas](COMBATE-ORBITAL.md).
