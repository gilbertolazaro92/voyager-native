# Acta · Voyager 1.0.0-alpha.4

**Juego ensayado:** `voyager-1.0.0-alpha.4.xdc`, **618 191 bytes**, SHA-256 `2f3620e0a6c1ec0957764b76616a190feddb0ab77d2ec17abe111855f97f405d`. El arnés usa el `index.html` del XDC, no una página de demostración. Chromium **159.0.8154.6**, WebKit **27.2**, perfiles aislados con `localStorage` del motor. Se ejercitaron teclado, tacto y mando. El puente webxdc es simulado; **no son dos instalaciones reales de Delta Chat**.

## Qué se verificó

| Caso | Evidencia |
|---|---|
| Primera entrada sin esperar | Con un origen ya acordado y el mensajero rechazando envíos nuevos, se mostraron el modelo de EVA, el VT-02 y la marca en la ficha. Las cuentas entraron en D0 sin enviar ni intentar enviar una reserva. Noa lo hizo sin API de directo, usando mando. |
| Mismo color exacto | Mar y Noa obtuvieron **`#8788e6`** de identidades distintas, sin forzar el color: **damero** y **gemelas**. Iria obtuvo **`#e184af`**, escalera. Un perfil nuevo de Noa, después con directo y con otro apodo, obtuvo sus mismas gemelas. Las dos vistas reconstruyeron los distintivos sin consumir mensajes de historial. |
| Lo que ve un compañero | En D0 se comprobaron órdenes reales de dibujo en el búfer del traje y en el de Alondra para los dos pilotos, junto con sus nombres. Entrar en H0 ocultó la réplica de EVA en D0 pero no la nave atracada. Ambos volaron y aterrizaron en P0: vuelta a comprobar las dos libreas y los nombres en superficie. Se separan etiquetas sobre la misma huella sin separar las entidades. |
| Color inmutable | Después de caminar y salir, se reabrió el mismo perfil con el apodo «Mar Sol», sin radio y sin lectura de historial. El origen en caché permitió retomar **P0** con salud **100**, combustible **100**, en la posición anterior y con el mismo damero. En el salto real de la suite de radio se conservaron los distintivos de traje y nave de D0 hasta G01. |
| Aislamiento y mensajes viejos | Un paquete con un supuesto color y un motivo inválido no alteró la marca derivada por el receptor. Los duplicados, paquetes antiguos y de otro origen no añadieron actores ni repintaron a nadie. Un segundo adjunto con **la misma semilla** dio a la misma identidad `#4fc2b9` sin alterar `#8788e6` en el primero. |
| Individual y fichas anteriores | Volver al menú y empezar Individual eliminó las libreas de ambos modelos. No se modificaron las claves de ranuras individuales durante el multijugador. Dos fichas personales de alpha.3 abiertas con el código alpha.4 en el mismo almacenamiento de prueba conservaron **H0**, posición, combustible y salud. Esto no supone compartir guardados entre dos mensajes de Delta Chat. |

### Medición de los dibujos

Se dibujó la misma pose con la pintura clásica y con las dos marcas índigo. Las comparaciones se hicieron sobre **RGBA**, no sobre nombres de color ni sobre un selector de interfaz.

- EVA en reposo: **96** píxeles modificados de una silueta de **1 631**. Damero y gemelas difirieron en **32** píxeles aun con el mismo RGB.
- Alondra en tierra, con esclusa y rampa abiertas: **474** modificados de **14 649**. Los dos motivos difirieron en **225** píxeles.
- También se midieron EVA en movimiento con linterna y dirección invertida, VT-02 en vuelo con piloto, plano dorsal y perfil AC-01 desplegado. Ninguna de las seis vistas añadió píxeles fuera de la silueta en los dos motores ensayados.
- Volver al dibujo sin librea después de alternar pilotos dio en cada motor **las mismas seis imágenes**, píxel por píxel, que el XDC oficial alpha.3. No se recolorea una lámina global ni se confunden los estados del radar y de la cabina.

### Lógica y regresiones

**467 comprobaciones de lógica**, incluidas siete de Alfa 4: vectores v1 con identidad opaca, Unicode y ambos idiomas; entradas inválidas; choque de RGB; separación de expediciones; seis motivos distintos sin depender del color; 1 024 registros en orden inverso con asignación idéntica; límites de pantalla y nombres sin solaparse en el caso de dos naves y dos EVA. No se añadieron permisos de embarque, efectos físicos, costes ni esquemas de red.

Se repitió la radio con chat pendiente, pausa personal en salto, 60 mensajes consultables y pérdida/recuperación de señal. En Travesía, ambas autorías de la expedición completaron el viaje; siguieron siendo personales la compra, el RI-01, la rampa y la caída de EVA. Se comprobaron también 20 excavaciones pendientes, la galería periódica, las colonias y sus devoluciones. [Reglas heredadas de Travesía](TRAVESIA-COMPARTIDA.md) · [Reglas de radio](RADIO-ALFA-3.md).

Pasó asimismo el ensayo de muelle con orígenes concurrentes y regreso a B-01 sin la creadora. En Individual se exportaron e importaron tres partidas de **alpha.3 → alpha.4** tanto por teclado como por tacto, con cancelación, huecos, banco previo intacto y vuelta comprobada al cliente anterior.

Pasaron **216 comprobaciones de iconos y fichas por motor**, tres tamaños en ES/EN, y las visitas `RC08-LOTE-MIXTO`, `D12-UMBRAL` y `AC01-ULTIMA-SALVA` sin sustituir la ranura local.

### Repetición desde el proyecto editable

```sh
python3 make.py
npm run check && npm test
python3 test/franjas_web.py --xdc voyager.xdc --base /ruta/voyager-1.0.0-alpha.3.xdc
python3 test/radio_web.py --xdc voyager.xdc
python3 test/travesia_web.py --xdc voyager.xdc
python3 test/muelle_compartido_web.py --xdc voyager.xdc
python3 test/partidas_web.py --base /ruta/voyager-1.0.0-alpha.3.xdc
python3 test/ajuste_web.py
python3 test/visitas_ajuste_web.py
python3 scripts/release.py /ruta/de/salida/fuera/del/proyecto
```

`--base` en el ensayo de franjas es opcional: habilita la comparación contra el arte clásico y las fichas de la edición anterior. `--shots /ruta` guarda las cuatro capturas jugables. Para la aceptación en el mensajero, usar la [lista para dos dispositivos reales](FRANJAS-ALFA-4.md#comprobación-en-dos-dispositivos-reales).
