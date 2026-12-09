# Referencia para port Linux · VOYAGER 1.7.x

**Estado:** referencia técnica del comportamiento web/Webxdc de la serie 1.7. No es todavía una adaptación nativa de Linux ni sustituye al código fuente. La edición de referencia es **1.7.38**.

## 1. Alcance de la serie

La serie 1.7 añadió y estabilizó efectos visuales y de audio, la mejora permanente de minería y el atraque en el astillero. Sus límites de diseño son importantes para un port:

- Los cambios de cielo, nubes, iluminación y animación son de presentación; no deben alterar temperatura, clima, energía, crecimiento, botín, economía o generación de terreno salvo donde se indique explícitamente.
- Se reutilizan sprites, paletas, modelos y siluetas existentes; los recursos incluidos en el XDC deben funcionar sin red.
- La generación sigue determinista a partir de semillas; los efectos temporales no se guardan como estado persistente.
- El astillero solar `S0` es una estación orbital construida, no un planeta. Allí `scene.planet === null` por diseño.

## 2. Cambios por versión

| Versión | Cambio funcional/visual | Notas de portabilidad |
|---|---|---|
| **1.7.0 · Cielos astronómicos** | El sol visual conserva la clase K/G/A real del sistema, cambia tamaño aparente con la órbita y ajusta la luz diurna gradualmente. Se dibujan sólo las lunas reales, en órbitas deterministas, usando el disco del Atlas. | Luz exclusivamente visual; no ligar a simulación térmica, vegetación ni recursos. Mantener la identidad estelar y las lunas reales al cambiar el backend de render. |
| **1.7.1 · Nubes a la deriva** | Sprite de nube detallado integrado en el paquete, tres capas de parallax, tamaños/reflejos/altura/velocidad variados y tintes por bioma. Ultra bajo mantiene las nubes apagadas. | Empaquetar la textura localmente; conservar pixel art nítido y el preset de calidad. No cargar de CDN ni usar smoothing accidental. |
| **1.7.2 · Quiebre de material** | Tala: copa y tronco caen visualmente desde el árbol existente. Bloques: fragmentos breves de su paleta geológica. | Efectos efímeros, no guardados; no bloquear herramienta ni tocar drops, persistencia o minería. Reutilizar los recortes y colores de las entidades originales. |
| **1.7.3 · Música de los biomas** | Música instrumental original generada con Web Audio, paletas A/B por bioma y fundido cruzado de 3 s. Suena al aire libre en superficie y respeta el control Música. | No hay audio externo. Mantener el bus de música separado de efectos, viento, fauna y clima; gestionar creación/reanudación del AudioContext tras gesto del usuario. |
| **1.7.4 · Música de las cuevas** | Tema subterráneo propio y goteos sintetizados ocasionales, sólo en cavidades naturales; transición de 3 s. Túneles minados no activan la música de cueva. | La detección usa la cueva natural generada, no simplemente estar bajo tierra. Mantener ambiente y efectos existentes como canales separados. |
| **1.7.5 · Luces en mundos tenues** | En `daylight ≤ 0,65`, linterna manual disponible también de día y focos actuales de Alondra automáticos durante visita, vuelo y órbita. | La condición lee iluminación visual ya calculada. No cambiar ciclo horario, clima ni alcance de las luces. |
| **1.7.6 · Nubes según el clima** | Mismo sprite, 25% menor y cerca de 35% menos cobertura en calma; los perfiles de lluvia/nieve/arena/polvo/ceniza cambian cobertura, altura y velocidad a partir del parte y viento. | La nube lee el estado meteorológico, pero no lo modifica. Respetar presets, paletas y parallax. |
| **1.7.7 · Lunas sin nubes** | Cielo lunar despejado en cualquier clima; los planetas conservan los perfiles de 1.7.6. | Distinguir cuerpos sin atmósfera de planetas; no desactivar perfiles planetarios. |
| **1.7.8 · Tala visible** | La caída de copa/tronco se ancla a la posición del árbol golpeado, no al origen del lienzo. | Prueba de regresión visual para coordenadas de mundo frente a coordenadas de cámara/lienzo. Los drops y marca persistente no cambian. |
| **1.7.9 · Picado rápido de prueba** | Interruptor oculto de desarrollo ×1,5 para el picado de bloques/minerales de la próxima expedición. | No es la mejora comprable. Excluye árboles, plantas, drops y economía; no altera partidas ya abiertas. |
| **1.7.10 · Clics del banco** | Filas del banco secreto usan índices de acción explícitos; el clic izquierdo, foco y navegación por teclado funcionan también en pantallas bajas. | Conservar el acceso secreto y la navegación. Los índices de acción no deben derivarse del texto de la fila ni de su posición visual recortada. |
| **1.7.11 · Perforación EVA** | Rama permanente del taller EVA-01 en B-01. Nivel 1 ×1,25 por 3 CR + 2 cobre; nivel 2 ×1,5 por 6 CR + 2 cobre + 1 hierro. | Sólo minerales no favoritos de mochila EVA; nunca bodega. Débito atómico. Sólo bloques/minerales; dos niveles y registro persistente. El arte reutiliza el cargador. |
| **1.7.12 · Atraque sin bloqueo** | Corrige bloqueo al completar viaje rápido a S0. El paisaje sonoro ya no consulta superficie de planeta en la cubierta orbital, que no tiene planeta. | Mantener guardas de contexto: superficie/cueva/bioma sólo cuando existe `planet`; la estación usa `yard` y su ambiente metálico. Se añadió regresión de viaje real a S0. |
| **1.7.13 · Asedio orbital continuo** | Al elegir seguir tras ganar una fase, encadena la siguiente fase del bloqueo en el mismo trayecto; al ganar la última, continúa hasta la órbita. Retirarse sigue saliendo a órbita con las fases ganadas conservadas. | La fase cerrada y el nuevo asalto se checkpointan en una sola escritura. El punto de ruta persiste `progreso` actual y la clave de la siguiente fase antes de restaurar un vuelo en curso. |
| **1.7.14 · Cañones a la vista** | Los cañones estacionarios aparecen dentro del campo de combate; el contador muestra el objetivo de la fase activa. | Al no derivar, los cañones deben generarse en una coordenada visible. Probar el encadenado hasta la tercera fase y confirmar que cañones y disparos enemigos se ven. |
| **1.7.15 · Asedio por oleadas** | La identidad de nave/satélite/cañón se conserva en el ticket y al reanudar; al quedar despejada la órbita se mantiene el planeta fortaleza como destino y se habilita el abordaje con botín. | Probar cadena desde checkpoints, siluetas de satélites y torretas, llegada al planeta correcto y abordaje del plano fortaleza; confirmar que no se abre el astillero solar. |
| **1.7.45 · Silueta de F0 en órbita** | La estación se ve como silueta fija junto al limbo, anclada al planeta fortaleza y oculta tras el disco; planetas normales no la muestran. | Confirmar presencia durante la órbita de F0, estabilidad al mover nave/tiempo y ausencia en otros planetas. |
| **1.7.44 · Oro y guarnición exterior** | ORBE canjea 1 oro por 1 CR. Toda fortaleza tiene centinelas en superficie incluso con peligro 0, sin cambiar el peligro del planeta ni mundos normales. | Canjear oro en ORBE y comprobar patrulla exterior en fortaleza de peligro 0; confirmar que los mundos normales de peligro 0 siguen vacíos. |
| **1.7.43 · Reentrada a F0** | Al salir se consolida la visita sin borrar las fases orbitales. Se puede aterrizar de nuevo y volver a abordar con salas, enemigos y cofres exactamente como quedaron. | Salir sin limpiar toda la estación, aterrizar de nuevo, reabordar y comprobar que se reanuda el mismo estado. |
| **1.7.42 · Cofre F0 persistente** | Cada extracción se guarda de inmediato; los objetos ya tomados no reaparecen y los que no caben (incluidos misiles) permanecen en el cofre. | Retirar parcialmente, reabrir, comprobar contenido exacto, probar capacidad llena y continuar recogiendo. |
| **1.7.41 · Enemigos visibles y botín F0** | Pulsos hostiles móviles y esquivables, explosión de baja y pila guardada de 1–3 metales/minerales aleatorios por vigía. | Confirmar pulso visible, baja animada, drop en suelo, recogida y persistencia al guardar. |
| **1.7.40 · Disparos planetarios en F0** | Las balas de EVA reutilizan el proyectil móvil planetario: origen en la boca, velocidad, vida, sprite, cadencia y daño compartidos; colisión en vuelo y límites de habitación. | Comprobar trayecto visible, impacto al contacto, daño a un único vigía y bloqueo por límites del cuarto. |
| **1.7.39 · Vigías independientes** | Separa los grupos de dos vigías; cada unidad tiene posición, vida, patrulla, persecución y ataque propios. El disparo de EVA daña sólo un objetivo y cada vida se muestra por separado. | Confirmar separación visual, daño unitario, caída individual y ataques independientes. |
| **1.7.38 · Banco de pruebas F0** | Retira minería ×1,5; botón Nueva F0 crea partida/galaxia frescas, entra en D0 y da mejoras completas de EVA/Alcaudón. | Comprobar entrada directa, mejoras máximas y banco normal sin cambios. |
| **1.7.37 · Vigías en movimiento** | EVA mira y dispara en la dirección del vigía; la guarnición patrulla y persigue al jugador cuando lo detecta. | Comprobar orientación, trazador, patrulla y persecución en salas/pasillos. |
| **1.7.36 · Impacto seguro del vigía** | Daño común compatible con el EVA de cubierta (objeto simple sin `takeHit()`); el pulso al tocar al enemigo ya no lanza una excepción. | Probar impacto al contacto y derrota en habitación hostil. |
| **1.7.35 · Combate integrado y caída segura** | Reutiliza el sprite de proyectil, daño y cargador EVA planetarios. El pulso letal en F0 ahora activa la salida de derrota en vez de dejar la visita colgada. | Probar los dos proyectiles y caída por disparo enemigo durante combate real. |
| **1.7.34 · Combate visible en F0** | Trazador visible para los disparos del traje; cargador se actualiza también al soltar. Los vigías atacan a cualquier distancia dentro del alcance, sin zona muerta de proximidad. | Comprobar tiros, recarga y pulsos enemigos en habitación hostil. |
| **1.7.33 · Arma fija en F0** | F0 inicia y persiste en FUEGO; broca bloqueada dentro de la estación, incluso tras reanudar. EVA dibuja el arma en la mano y el HUD marca modo fijo. | Comprobar modo y sprite de arma al entrar y reanudar F0; combate real. |
| **1.7.32 · HUD y selector de F0** | El plano queda debajo del HUD del traje, los avisos no se duplican y BROCA/FUEGO cambia con teclado, mando o toque. | Comprobar superposición del mapa y cambio de modo dentro de una habitación real. |
| **1.7.31 · Asedio a F0** | Casco exterior e interior pixel-art propios y ruinosos; D0/H0 seguros, patrullas en pasillos, escuadras en todas las habitaciones, sellado temporal, sin tiendas ni contraseñas; cofres y zonas limpias persistentes. S0 intacto. | Validar render exterior/interior y limpiar habitaciones/pasillos en un F0 real. |
| **1.7.30 · Acoplamiento a F0** | Elegir «Aterrizar en estación» persiste el destino fortaleza antes de la aproximación de 3,6 s; retirarse conserva la órbita. La llegada nunca se degrada silenciosamente a S0. | Probar el trayecto entero: victoria de cañones → selección de acoplamiento → cinemática → interior F0 del cuerpo correcto. |
| **1.7.29 · Composición continua del vuelo** | La transformación y el combate usan la misma ruta de dibujo directa; escala del relevo estabilizada. | Validar el relevo en desktop Linux con el Alcaudón habilitado por prueba rápida. |
| **1.7.28 · Ancla visual del AC-01** | Corrige solo el origen gráfico del sprite; los cálculos de movimiento, hitbox y disparos permanecen intactos. | Validación visual de movimiento pendiente. |
| **1.7.27 · Posición de vuelo unificada** | El arte directo se compone dentro del mismo pase lógico 400×210 que el resto de la simulación. | Confirmar alineación con el vuelo en WebView. |
| **1.7.26 · Alineación del Alcaudón** | Se añade el recorte 344×190 equivalente al buffer estándar en el render directo, para evitar extensiones de geometría y alinear la nave con el punto de control. | Confirmación visual del usuario pendiente. |
| **1.7.25 · Dibujo directo del Alcaudón** | Recompone los componentes de arte existentes directamente en el lienzo de vuelo en vez de componer el sprite completo en un buffer intermedio. | Confirmar en WebView; la captura 1.7.23 mostró bloques sustitutos y se retiraron. |
| **1.7.24 · Recomposición del sprite AC-01** | Elimina la silueta de bloques; recompone el sprite de combate tras la escena con la matriz del renderer explícita. | Confirmar la nave real, no el placeholder, en el WebView. |
| **1.7.23 · Dibujo directo en renderer** | GameScene dibuja el caza tras `flightView` con transformación del bitmap fijada y coordenadas del jugador saneadas. | Confirmar visualmente que la nave se ve y sigue controles. |
| **1.7.22 · Capa final del Alcaudón** | Recompone nave de jugador y marcas de identificación al final del dibujo del vuelo, después de paneles/HUD. | Verificar visualmente en WebView con pantalla completa y modo ventana. |
| **1.7.21 · Respaldo de renderizado del Alcaudón** | La pista de vuelo dibuja la silueta también directamente en el lienzo principal; los errores de guardado dejan visible el fondo y la nave. | Validar en WebView con canvas offscreen y también sin almacenamiento de checkpoint. |
| **1.7.20 · Escala de vuelo del Alcaudón** | La salida de cámara termina en el tamaño de juego, no en la escala 1 del rig; evita que la nave se reduzca y parezca desaparecer al retomar el control. | Comparar el último cuadro del rig con el primero del vuelo a escala 1,6 y validar que la posición coincide. |
| **1.7.19 · Alcaudón visible y armas seleccionables** | La entrega tras la transformación conserva la nave y una llamarada breve. Láser o misil buscador se selecciona por tecla 1/2 o clic; disparo principal respeta la selección y X conserva el misil directo. | Probar continuidad del sprite en el relevo y teclado/ratón, persistencia de selección y saldo de munición. |
| **1.7.18 · Interiores de estación fortaleza** | La llegada tras los cañones entra en F0, estación orbital del planeta asediado, y evita S0. Habitaciones propias, drones planetarios y contraseñas en salas seleccionadas por semilla. | Validar que progresos y respuestas son por cuerpo/sala y sobreviven a guardar/cargar. Sólo un intento por dron: acierto paga 3 chatarras y limpia; error activa combate. |
| **1.7.17 · Estación fortaleza orbital** | La fase de cañones dibuja una estación en ruinas que se desliza desde la derecha con tres armas montadas. Destruirlas habilita un acoplamiento animado de 3,6 s. | Sprites RGBA inline de estación, cañón y satélite; conservar sus dimensiones de píxel, puntos de montaje, desplazamiento suave y estado restaurable. El satélite antiguo rechazado no debe volver a usarse. |
| **1.7.16 · Satélite de defensa animado** | Sprite elegido con giro suave y pulso del núcleo; al destruirlo, un fallo eléctrico en cascada sobrecarga el núcleo y dispersa piezas en una explosión propia. | Recurso PNG con transparencia inline en el Webxdc. Respetar la rejilla de píxel, la rotación/pulso y la duración extendida de la explosión sin afectar a naves o cañones. |

## 3. Mapa de módulos para orientar el port

Los puntos de entrada de abajo son referencias del proyecto, no una lista exhaustiva de archivos modificados:

- **Render del mundo y cielo:** `src/game/render.js` (sol, lunas, nubes y luz); `src/game/scene_game.js` (composición de escena y paso de cuerpos reales); `src/game/starsystem.js` / `src/game/celestial.js` (estrellas, órbitas y cuerpos).
- **Clima/nubes:** `src/game/weather.js`, `src/game/render.js`, recursos de `src/game/assets.js`. El sprite está integrado, no se solicita por red.
- **Animaciones de tala y bloques:** `src/game/scene_game.js`, `src/game/actor_fx.js` y los modelos/renderizadores de terreno; revisar conversión mundo-cámara-canvas.
- **Audio procedural y zonas acústicas:** `src/game/biome_music.js`, `src/game/soundscape.js`, `src/game/grotto_drip.js`, `src/game/sound_events.js` y buses en `src/core/audio.js`.
- **Linterna/iluminación:** `src/game/headlamp.js`, `src/game/scene_game.js`, `src/game/render.js`.
- **Banco de desarrollo y taller EVA:** `src/game/banco.js`, `src/game/scene_title.js`, `src/game/eva_upgrades.js`, `src/game/supply_logic.js`, `src/game/workshop_panel.js`, `src/game/mining.js`.
- **Astillero y atraque:** `src/game/yard_visit.js` (fases), `src/game/yard_scene.js` (escena exterior/cubierta), `src/game/yard_decks.js` (láminas de cubierta), `src/game/yard_hull.js` (silueta), `src/game/scene_game.js` (llegada de viaje) y `src/game/soundscape.js` (ambiente).

## 4. Contratos críticos para Linux

### Modelo de escena: planeta no siempre existe

`scene.planet` está ausente en el astillero orbital y otros entornos construidos/interiores. Antes de usar `surfaceAt`, `biomeBlendAt`, grutas, clima o fauna, comprobar el contexto (`yard`, `inside`, `planet`). No inferir que hay planeta porque haya EVA y nave. La incidencia de 1.7.12 fue exactamente una lectura de `s.planet.surfaceAt(...)` durante el paso de audio en `S0`: la excepción detuvo el ciclo de `requestAnimationFrame` y dejó el fotograma final del viaje congelado.

### Renderizador

- El juego está pensado para Canvas 2D; conservar el escalado lógico y el escalado entero/pixelado, `imageSmoothingEnabled = false` donde se dibujan sprites.
- Los canvases offscreen y `ImageData` se usan para texturas/placas; en un port nativo hay que respetar límites de textura, liberar cachés y evitar recrear superficies grandes en cada fotograma.
- Las animaciones de movimiento se calculan en actualización temporal; el render no debe cambiar estado del mundo ni sortear contenido.
- La barra del viaje es presentación del estado `viaje`; una llegada debe limpiar ese estado y construir la escena `yard` antes de dibujar el fotograma siguiente.

### Tiempo e input

- Simulación con paso fijo y acumulador; no convertir el movimiento o el tiempo de juego a “unidades por fotograma de dibujo”.
- Mantener eventos de teclado/mando por flanco para que un input no se consuma dos veces cuando un frame tiene varios pasos.
- Traducir teclado, gamepad, puntero y toque a la capa común de controles; el banco secreto y sus filas son también regresiones de foco/navegación.

### Audio

- El diseño original usa Web Audio procedural, sin cargar música ni muestras desde Internet. Un port debe conservar separación entre música/ambiente/efectos y degradar silenciosamente si el backend de audio no está disponible.
- Iniciar o reanudar audio sólo bajo las políticas del host; mutear o cambiar de contexto no debe detener la simulación.
- Elegir el ambiente por región (superficie, cueva natural, interior, nave, órbita, astillero). Las categorías que no tienen terreno planetario no deben llamar APIs de terreno.

### Persistencia y determinismo

- Las nuevas mejoras permanentes forman parte del registro de taller y de los guardados existentes; sanar/cargar capacidad máxima no debe rellenar salud, escudo o combustible actuales.
- Los minerales de Perforación se descuentan de una copia de prueba antes de aplicar la transacción. Favoritos y bodega quedan excluidos.
- Las nubes, luz solar, lunas y layouts dependen de datos/semillas existentes. No añadir llamadas aleatorias al PRNG de terreno, clima o botín para efectos visuales.

## 5. Verificación recomendada en el port

1. Construir paquete offline y verificar que no haya peticiones HTTP(S) para texturas, música o fuentes.
2. Probar 16:9 y ventanas estrechas/bajas, escala HiDPI y redimensionado; revisar que Canvas no cambie el tamaño lógico de simulación.
3. Probar con y sin audio, teclado, gamepad y ratón; liberar input al perder foco y al volver de suspensión.
4. Recorrer cielo diurno/nocturno de estrellas K/G/A, planeta con y sin lunas, luna, los diez biomas, climas, cueva natural y túnel minado.
5. Viajar desde un cuerpo a S0 y confirmar la transición hasta `yard.stage === "hold"`; desembarcar, caminar por cubierta y volver a Alondra. Repetir la llegada sin audio y con la ventana restaurada después de perder foco.
6. Comprar Perforación en B-01 con materiales libres, favoritos, faltantes y materiales sólo en bodega; guardar/cargar y confirmar nivel/multiplicador.
7. Ejecutar `npm run check`, `npm run build`, `npm test` y las suites visuales de astillero/equipo en el runtime del port.

## 6. Comandos de referencia del repositorio

- `npm run check` — sintaxis y estructura de módulos.
- `npm run build` — genera `index.html` y `voyager.xdc` autocontenidos.
- `npm test` — suite headless de lógica/regresión.
- `python3 test/astillero_web.py` — recorrido visual Chromium/WebKit (requiere Playwright y sus navegadores instalados).
- `python3 test/astillero_web.py --shots build/qa-astillero` — mismo recorrido con capturas, si se activa `--shots` según el arnés disponible.

La versión 1.7.12 pasó `check`, `build`, `npm test` y una reproducción de la ruta de llegada a S0 con Chromium/Playwright, sin excepciones JavaScript. En 1.7.14–1.7.15 se añadieron regresiones lógicas para la aparición del cañón, el encadenado de fases y la identidad del enemigo. La prueba visual Chromium/WebKit queda pendiente cuando Playwright esté disponible; en 1.7.18 debe verificarse además el acoplamiento directo en F0, los drones de estación y el reto de contraseña aleatorio.
