# Ecos de la Alondra · Sonido de expedición en Voyager 0.40.0

**Edición actual 0.50.1:** [Clic del umbral](UMBRAL.md) · [Gotas y granos: prueba con mal tiempo](#0491--gotas-y-granos) · [Ajustes de audio y gráficos](AJUSTES.md). La primera parte del cuaderno documenta la 0.40.0; al final se conservan las pruebas por versión.

**Grabación:** `Primer-vuelo.mp3` (22 s, estéreo), disponible en la [carpeta 0.40 de Drive](https://drive.google.com/drive/folders/1dhoFbwScNb9LpjXewzGo8oX5gAiYQtzi).

La muestra se grabó a la salida del mezclador mientras una partida avanzaba en tiempo real. Se oyen las botas sobre arena, el salto, el jet de EVA, el metal de la rampa, el cierre de la esclusa, los dos arranques, el tren y los patines. Es una toma continua, sin micrófono, narración ni efectos añadidos. El juego **no** reproduce ese MP3: cada sonido responde a lo que ocurre en tu partida.

## Probarlo en un minuto

1. Entra en la partida, camina junto a la rampa, salta con **Espacio** y pulsa brevemente **↑** para probar el propulsor del traje. Al soltarlo se oye el corte; la siguiente pisada espera al contacto con el suelo.
2. Junto al pie de la rampa, pulsa **E**. Oye las botas metálicas y espera a que selle la escotilla. **Espacio** arranca las turbinas, primero a un lado y luego al otro. Ya en vuelo, **↑** cambia su empuje. En vuelo bajo, **Espacio** inicia la toma; cuando terminen de asentarse los patines, **E** permite salir.
3. Abre **Pausa → Sonido** con **Esc/P**, **Start** o el botón de pausa del HUD. Puedes usar flechas y Enter, cruceta y A, clic o toque. **SÍ/NO** (*ON/OFF*) vale tanto para la partida como para la [presentación](PRESENTACION.md); no hay que iniciar otra ranura. En la película se puede usar su propio botón o **M**. Durante el juego **M** sigue siendo el mapa.

Si no se oye nada, comprueba el volumen del dispositivo y el ajuste de Pausa. Algunos navegadores necesitan una pulsación o un toque para habilitar la salida. La cabina inicial de idiomas permanece en silencio hasta elegir. Con almacenamiento disponible, el ajuste se recuerda al reabrir **el mismo cliente o adjunto**; si está bloqueado, funciona en memoria durante la sesión. Ni el audio ni su ausencia cambian las indicaciones visuales.

## Qué se oye y por qué

| Dónde | Qué escuchar |
|---|---|
| **EVA** | Tierra y hierba amortiguan el apoyo; la arena roza, la piedra tiene un ataque seco y la nieve o el hielo crujen. En pasarelas y suelos interiores resuena la chapa. Hay impulso de salto, toma normal graduada por impacto, encendido, chorro sostenido y corte del jet. Al agotar el jet, el corte tose. Una caída que causa daño conserva su propio aviso. |
| **Alondra** | Servo de rampa, aire de la esclusa y cerrojo. Los rotores izquierdo y derecho arrancan al alcanzar potencia: no son un único efecto repetido en estéreo. El tono y el nivel de cada motor siguen su empuje. El tren suena al recogerse y desplegarse; al apoyar, suenan los patines. La reentrada y los avisos de viaje existentes se conservan. |
| **Radar y traje** | Una pareja de notas desciende al confirmarse un riesgo y asciende al recuperar suelo estable. No hay pitido de barrido. Pausar no vuelve a anunciar la misma lectura. El combustible de la nave tiene avisos separados de reserva y emergencia. Un golpe absorbido por el escudo resuena; su rotura cae de tono y un golpe directo a la salud es seco. |
| **Combate y broca** | Un disparo que alcanza el terreno levanta un chasquido en el punto de contacto. Del R-1 se oye el rayo aunque EVA lo esquive, pero **no** un impacto en el traje si no lo tocó. Un breve intervalo ascendente indica que terminó el bloqueo térmico. La broca distingue tierra, piedra, hielo, metal, cristal e iolita al romper la pieza, no sólo por el objeto que llega al saco. |
| **Tiempo y fauna** | El aire aumenta antes del frente. La lluvia, arena, nieve, polvo, ceniza o precipitación cristalina crecen con el clima local; bajo tierra o en cabina se atenúan. En una luna sin aire no hay viento exterior. Cerca de un claro se oyen las pezuñas de los trípodes y el aleteo de las velarias al posarse o levantar el vuelo. La distancia cuenta, incluso en la costura del mapa. Los animales siguen siendo sólo de observación. |
| **Puestos, astillero y carga** | En A-01, el motor de ORBE mueve el tambor, cae el maletín y encaja el cierre. Al desplegar el N-01 se oyen apoyos, estructura, presurización y fin de montaje; dentro queda el aire de la sala. La mochila diferencia mover una pila, marcarla, enviar, recibir, aceptar sólo una parte, rechazar la operación y cerrar. Un rechazo no suena como una venta o traslado correcto. |

## Mezcla y persistencia

- `src/core/foley_bank.js` describe **54 efectos breves y 10 sonidos continuos**. Se sintetizan a 22 050 Hz al primer uso y se reutilizan. Los materiales combinan resonancia y ruido con envolventes distintas; no se envía ningún sonido por la red ni se pide permiso de micrófono.
- `src/core/audio.js` coloca las fuentes en estéreo cuando el dispositivo lo admite. Limita la mezcla a 14 voces breves simultáneas, aparte de los bucles; las alarmas tienen prioridad sobre las pisadas. Los arranques se espacian con el reloj de audio, no con el de dibujo.
- `src/game/soundscape.js` lee la simulación después del paso de juego. No deja el viento de un planeta en una sala, los motores detrás de la mochila ni la lluvia durante un viaje por el Atlas. Las confirmaciones de la interfaz y el inicio de viaje siguen pudiendo sonar. Silenciar, ocultar la página o girar el teléfono a vertical corta el campo; no se acumulan eventos para reproducirlos al volver.
- El interruptor escribe **sólo** `voyager.sound.v1` (`off`/`on`); no añade campos a las ranuras ni consume azar de la generación. La partitura, sus instrumentos, duración y escenas de apertura son los mismos archivos de la 0.39.0. No se necesita convertir una partida.

## Cómo se comprobó

Desde la raíz del proyecto, con Python 3, Node y los navegadores de Playwright para las pruebas web:

```sh
python3 make.py && npm run check && npm test
npm run sonido -- --wav /tmp/primer-vuelo.wav
npm run presentacion
python3 test/continuidad_sistemas.py /ruta/voyager-0.39.0.xdc voyager.xdc
python3 test/migracion.py /ruta/voyager-0.39.0.xdc voyager.xdc
python3 test/interfaz_web.py --base /ruta/voyager-0.39.0.xdc --hud igual
```

- **206 contratos** en Node. Entre los de audio: PCM finito y reproducible, clasificación por material, umbral del radar, distancia a través del borde del planeta, resultado del daño y preferencia sin almacenamiento.
- **Toma final:** 22,24 s a 44 100 Hz, dos canales; amplitud máxima **0,615** sobre 1, RMS global **0,064 / 0,062**. En otra pasada de la misma ruta, con el empuje sonando, la señal al pausar bajó de **0,00002 RMS**. Se observaron los dos arranques en lados opuestos y los dos motores activos en vuelo.
- **Acciones:** rayo del R-1 que acierta y otro que se esquiva; terreno, roturas con la broca, salida del bloqueo, reserva y agotamiento. Radar sobre terreno seguro y peligroso, sin repetir tras la pausa. En NOXLER se siguieron los estados de los animales y los niveles de aire y lluvia; en Selene se comprobó la ausencia de viento. Ruta del astillero con cinco extracciones, compra, dispensación, construcción, guardado y reentrada. Se distinguieron traslado completo, parcial y denegado.
- **Controles:** Chromium 159 y WebKit 27.2, sin peticiones HTTP(S) del juego en las pruebas offline ni excepciones JavaScript. Teclado y ratón, mando estándar emulado y tacto apaisado a 480 × 255. Pausa en inglés → recargar en silencio → repetir la película → reactivar desde ella → Pausa en español. Se probó también sin Web Audio y sin acceso a almacenamiento. Son pruebas de navegador, no una certificación en un dispositivo físico.
- **Compatibilidad:** 24 sistemas y 230 cuerpos coincidieron con el XDC 0.39.0. Se conservaron posiciones, combustible, carga y excavaciones de una partida real; la comparación visual conservó el HUD. La música de la apertura mantuvo sus ocho compases, el pico de 0,214 y la cola en silencio.

`test/sonido_web.py --suite vuelo` usa reloj y entradas reales. `campo`, `radar`, `bordes`, `puestos` y `tacto` aíslan las demás rutas; varias aceleran el reloj de la simulación. En ellas se distingue entre **pedir un sonido**, **arrancar una fuente** y **medir la salida**: por ejemplo, los estados de alas y pezuñas se comprueban en simulación, no se presentan como parte de la grabación de vuelo.

## Corrección de la mochila cohete · 0.48.1

Se reprodujo un chorro que seguía sonando después de que el dedo del stick pasase a una pinza de zoom. En 0.48.0, mover ese dedo aún podía escribir el eje vertical y levantarlo no siempre lo ponía a cero. Con una tecla retenida al perder el foco, o si la WebView dejaba de entregar fotogramas, la fuente también podía quedarse activa.

En 0.48.1 sólo el dedo dueño del stick manda el eje. El chorro está centrado en EVA y sólo se mantiene si el paso de física actual confirma empuje. Al soltarlo se hace un corte breve sin clic; si el juego deja de avanzar, la fuente tiene un fin ya programado como máximo a 200 ms en el reloj de Web Audio. No se silencian el ambiente del planeta ni las turbinas de la nave para resolverlo.

Prueba comparativa: `npm run sonido:mochila -- --base /ruta/voyager-0.48.0.xdc`. Se mide la señal del chorro por separado, no el volumen de toda la escena: inicio sostenido, liberación, marcha de ida y vuelta sin reactivarlo, pérdida de foco y de captura, pinza, pausa, depósito agotado y nuevos impulsos. Web Audio real en Chromium y WebKit; mando y gestos de pérdida de captura emulados. No hay cambios de formato en las partidas.

## Mochila con encendido deliberado · 0.48.2

**En EVA:** mantén el stick táctil o el eje izquierdo del mando hacia arriba **medio segundo continuo**. Caminar y saltar con A siguen disponibles durante la espera. Centrar el stick, levantar el dedo o pasar a una pinza cancela el encendido; dos toques breves no suman tiempo. Cuando ya está encendida, la suelta corta el empuje al siguiente paso y el gesto táctil corta directamente el audio. Ni la tecla de subir ni la cruceta tienen esta espera. A bordo, el mismo stick sigue cambiando la altura de la nave desde el primer paso. No se guarda un encendido pendiente.

**Otro caso reproducido en la 0.48.1:** al caminar con el stick casi horizontal, un desvío vertical de tan sólo 0,9 píxeles lógicos equivalía a 0,0265 de potencia. La llama del traje no se dibuja por debajo de 0,035; en cambio, cada cruce de cero pedía un encendido o apagado audible casi a volumen completo. Esto puede oírse como un motor sin llama, sin que exista un emisor del jet anclado al mapa. No identifica por sí solo todos los ruidos que pueda producir un teléfono.

**Audio nuevo:** el encendido, el movimiento de EVA y el gasto de combustible dependen del mismo empuje confirmado. El chorro ya no usa un bucle de duración indefinida: son trozos del mismo timbre de 115 ms con 15 ms de solape, centrados en el traje. El trozo que viene a continuación sólo se programa si el motor sigue empujando. La suelta cancela también el arranque y los trozos programados; el clic de la válvula dura menos de 40 ms. Si se pierden los fotogramas, el audio ya enviado al dispositivo se extingue solo (horizonte máximo: 190 ms de reloj Web Audio). El viento, los animales y los dos motores de la Alondra conservan sus mezclas propias.

**Cómo comprobarlo:**

```sh
npm run sonido:stick -- --base /ruta/externa/voyager-0.48.1.xdc
npm run sonido:mochila
npm test
```

El primer test usa el XDC extraído sin red, eventos táctiles de Chromium (perfil móvil) y Web Audio real. Se vuelve a pie al punto de despegue y se mide la suma de las voces de encendido, chorro, corte y depósito vacío **sin confundirlas con el ambiente**. En la ruta con roces: **12 encendidos en 0.48.1 y 0 en 0.48.2**. Se comprueba también que el empuje sostenido sí se oye, que dos toques cortos no cuestan combustible y que cada fuente del jet termina aunque se congelen los fotogramas. Los contratos de paso fijo prueban el límite de 500 ms; la regresión complementaria recorre pinch, cancelación, mando, teclado, foco, pausa y agotamiento. Emulación de navegador, no prueba en un móvil físico con Delta Chat.

## El soplido junto a la rampa · 0.48.3

El ruido identificado mediante la toma de la **0.48.2**, al aparecer por primera vez a pie, era la **brisa ambiental**. En tres partidas nuevas el motor izquierdo, el derecho y el empuje de EVA marcaban cero. En la prueba de primera apertura se oyó la presentación y se salió de ella con el control de omitir. Después, quieto junto a la rampa, retirar sólo la conexión de la brisa dejó el mezclador en silencio; al reconectarla volvió el soplido. También se comprobó la misma pista al alejarse a pie y al regresar. No era una tobera activa de la nave ni un emisor del jet en la rampa.

En **0.48.3** sólo se baja la amplitud del timbre `breeze`: **1/8 de la anterior (−18,06 dB)**. Se hace en la muestra, antes de la ganancia dinámica: no se redondean a cero las brisas suaves ni se cambia el volumen general para conseguirlo. No hay una zona artificial de silencio en torno a la nave. Se conserva la variación con el clima y la cobertura del terreno. Las pistas de precipitación, las botas, las turbinas y la mochila no cambian; tampoco cambia el encendido a medio segundo.

Para repetir la prueba histórica desde las fuentes actuales: `python3 test/brisa_483_web.py --xdc /ruta/externa/voyager-0.48.3.xdc --base /ruta/externa/voyager-0.48.2.xdc`. La prueba abre ambos XDC sin red en Chromium con tacto emulado; recorre la primera apertura, mide la salida del mezclador junto a la rampa y compara el PCM de todo el banco. Multiplicar por ocho la nueva muestra de brisa reproduce la anterior muestra a muestra. No se requiere acceso al micrófono ni una partida guardada.

Medición A/B junto a la rampa (misma semilla 123456789, mismos mandos): RMS 0,003733 → 0,000469, **−18,0 dB** en la salida del juego. Sin brisa, ambas lecturas fueron 0. Los otros 63 timbres del banco coincidieron sin diferencias.


## 0.49.0 · Sustitución del viento y mezclador

En el teléfono del jugador, la atenuación de 0.48.3 no resolvió la molestia. En esta edición **se retiró la muestra `breeze` y la pista continua `air`**. `windPass` sólo usa ruido filtrado, sin oscilador de motor, armónicos de turbina ni modulación rápida. Dura 1,9 s a velocidad nominal, entra y sale poco a poco y no usa `loop`. En calma transcurren 6,3–10,9 s entre comienzos. La primera ráfaga no arranca al aparecer. Exposición, cabina y frente meteorológico modulan el viento, no los mandos ni el azar del mundo. En una luna sin atmósfera no se dispara. Cada ráfaga ya iniciada termina por sí misma aunque no haya más fotogramas.

**Misma rampa, dos XDC.** Primera apertura en español, omitir la presentación, Nueva partida táctil, semilla `123456789`, quieto a 18 px de la puerta, combustible de EVA al 100 %, sin precipitación y con ambos motores y el jet a cero. Se tomaron **16 s de la mezcla estéreo** tras el aterrizaje inicial del personaje, sin amplificar, normalizar ni usar un micrófono. En Chromium con un perfil móvil, no en Delta Chat sobre un teléfono físico:

| Medida de la señal digital | 0.48.3 | 0.49.0 por defecto |
|---|---:|---:|
| RMS de los 16 segundos | 0,000593 | 0,000083 |
| Pico RMS de una ventana de 1024 muestras | 0,000926 | 0,000332 |
| Tiempo en silencio (ventanas RMS < 10⁻⁸) | 0 % | 76 % |
| Fuentes de ambiente | 1 bucle continuo | 2 ráfagas, ningún bucle |

Resultado de esa toma: **−17,1 dB RMS** frente a 0.48.3; no es una predicción del nivel en dB SPL de un teléfono. Al volver a la misma rampa con **Viento = 0 %** se midió pico RMS cero durante 6,5 s, con el contexto en marcha. Los otros 63 timbres del banco tienen el mismo PCM que en 0.48.3. [Familias, niveles y prueba manual](AJUSTES.md).

```sh
npm run sonido:brisa -- --base /ruta/externa/voyager-0.48.3.xdc --xdc /ruta/externa/voyager-0.49.0.xdc
npm run ajustes
npm run sonido
```

## 0.49.1 · Gotas y granos

La pista que el jugador pudo reducir con **Lluvia y tormentas** no entraba en la comparación anterior: aquella toma terminó antes del primer frente. Repetimos el recorrido de la rampa **esperando al mal tiempo** en el XDC 0.49.0. Con EVA inmóvil, el jet y las dos turbinas a cero, el único bucle durante esos frentes era el de `arena` o el de `lluvia`, según el planeta. La pista de viento siguió separada.

**Sustitución.** Ninguno de los seis antiguos fondos de dos segundos está en el nuevo banco. Hay tres gestos distintos por material, de menos de 230 ms a velocidad nominal: salpicaduras redondas de agua, repiqueteos secos de arena, toques más blandos de nieve, motas de ceniza, pequeños tintineos de cristal y roces de polvo. Cada gesto acaba por sí mismo; el siguiente se elige sin repetir el último, con posición, afinación y separación variables. Al intensificarse el frente aumentan la frecuencia y el nivel de los impactos. Se atenúan en cabina y con la cobertura del terreno; no se programan en el vacío ni en una cueva profunda. No consumen el azar del clima, la fauna ni los objetos, ni desplazan los avisos. Sin cambios en el mando de EVA, el viento, los gráficos o el esquema de guardado.

**Comparación en partida, no una maqueta de los sonidos.** Dos archivos XDC, misma semilla en cada pareja, 18 px de la puerta, sin caminar, mochila llena. Se dejó avanzar el reloj hasta que el juego marcó un frente activo de intensidad ≥ 0,92. Se tomaron 5,5 s de estéreo a la salida de General y, por separado y al mismo tiempo, del canal de precipitación. Sin normalizar ni amplificar. Ajustes de fábrica: General y Lluvia y tormentas al 100 %, Viento al 25 %.

| Frente natural | RMS de la mezcla 0.49.0 → 0.49.1 | Diferencia | Ventanas en silencio en el canal de precipitación, antes → después |
|---|---:|---:|---:|
| Arena · ZYXYSS-269 · semilla `123456789` | 0,06542 → 0,00324 | −26,1 dB | 0 % → 78 % |
| Lluvia · NOXTOS-460 · semilla `1` | 0,12981 → 0,00479 | −28,7 dB | 0 % → 49 % |

Silencio: RMS < 10⁻⁸ en ventanas de 1024 muestras. En 0.49.1 se registraron impactos finitos de las tres variantes de cada material y **ningún bucle** junto a la rampa. En ambos frentes, al mover la barra de lluvia al 0 % desde la pausa y reanudar, el canal tuvo pico cero; al devolverla al 100 %, volvió a sonar. Los 58 timbres ajenos a la precipitación dan la misma huella PCM que en 0.49.0. La prueba se ejecutó sin red en Chromium con pantalla y entrada táctil emuladas, **no en un móvil físico con Delta Chat**. Son niveles de la señal digital, no del altavoz.

```sh
python3 make.py && npm run check && npm test
npm run sonido:precipitacion -- --base /ruta/externa/voyager-0.49.0.xdc
# Opcional: --wav-dir /tmp/tomas guarda el estéreo de salida tal cual.
npm run sonido:brisa -- --base /ruta/externa/voyager-0.49.0.xdc
```

**Grutas de goteo (0.54.5):** el impacto sobre agua tiene un pequeño resonador ascendente; sobre roca seca cambia a un toque corto. Ambos son efectos locales de campo, no precipitación. Usan la posición del impacto, envoltura horizontal y la fase de las gotas; respetan la mezcla, el silencio y la pausa. No se oye una mina desde la superficie o la cabina. [Ruta de escucha](GRUTAS-DE-GOTEO.md).
