# Umbral de acero · VOYAGER 0.50.1

Pulsa **Nueva partida**. En el centro de la consola aparece un triángulo pequeño; dentro ya están el paisaje y la Alondra. El marco remachado empieza despacio y acelera hasta pasar por los bordes de la pantalla. No gira: las vetas de óxido y los reflejos de los cantos se acercan con la pieza. Dura **un segundo**. Al elegir **Pausa → Menú principal**, el mismo marco recorre el camino a la inversa: el mundo queda dentro y la consola reaparece fuera.

![Apertura del portal: EVA y la Alondra dentro del marco; consola de vuelo fuera](capturas/umbral/01-apertura.png)

**Continuar** y **Cargar partida** abren el umbral sobre el destino que se acaba de recuperar, no sobre una miniatura ni una ilustración genérica. Si eliges una ranura desde la pausa, el selector sigue siendo el exterior durante la transición. Una ranura vacía no abre nada. **Pausar y reanudar** siguen siendo instantáneos; ni la presentación inicial ni los saltos entre estrellas usan este efecto.

![Cargar desde la pausa: el selector de ranuras rodea la vista de la órbita lunar elegida](capturas/umbral/03-desde-pausa.png)

El pestillo da **un clic suave a mitad del cruce**, sin cola de motor ni pista continua. Para oírlo más bajo, usa **Ajustes → Audio → Interfaz y avisos**; también respeta General y Silencio. En modo **Automático**, si el sistema pide **reducir movimiento**, se sustituye la ampliación por un fundido de 0,15 s sin zoom.

## Qué ocurre con la partida

Se prepara el destino una sola vez. El juego compone dos vistas inmóviles y no simula actores, reloj, clima ni combustible durante el cruce. Los mandos no se entregan hasta el final. Girar un móvil a vertical u ocultar la ventana suspende el avance del efecto. El mundo sólo aparece con sus indicadores y botones cuando ya se puede jugar. No hay una nueva mecánica ni cambios de formato de guardado.

![Vuelta desde órbita: la nave permanece dentro y la portada reaparece alrededor](capturas/umbral/02-cierre.png)

## Repetir la prueba

Desde `voyager/`, con Python, Pillow, Playwright y sus navegadores instalados:

```sh
python3 make.py
npm run check && npm test
npm run portal
# Opcional: grabación real de Nueva partida y Menú principal, con la salida de audio del juego
npm run portal -- --video /tmp/umbral.webm --shots /tmp/umbral-capturas
# Visita rápida desde el navegador: / arranca en la portada, /juego.html respeta la primera apertura
python3 scripts/probar_umbral.py --port 8113   # opcional: --video /tmp/umbral.webm
```

Comprobado en el HTML extraído del XDC, sin red, en **Chromium y WebKit**. Se compararon píxeles del interior y del exterior, incluido el selector real al cargar desde la pausa. Durante los 60 pasos del cruce normal no cambiaron el tiempo, la posición ni los depósitos. Se comprobaron las entradas retenidas, el giro de pantalla, el modo de movimiento reducido y el silencio del clic con Interfaz o General a cero. Se restauró una ranura de 0.49.1 en órbita lunar con su tripulación, inventario, combustible y excavación. No es una prueba en un teléfono físico con Delta Chat.

## 0.50.1 · Cuando el visor no puede copiar la escena

En un Android físico con Delta Chat, el autor confirmó **0.50.0**, juego y demás sonidos normales, pero ningún triángulo ni clic. No tenemos registros de ese dispositivo. Sí pudimos reproducir el mismo síntoma sobre el paquete publicado: si no se conseguía una de las dos fotos de escena, la cubierta se retiraba antes de su primer fotograma y nunca se llegaba al pestillo. Esto no era un problema de las ranuras.

**Cómo probar el parche en tu teléfono:** abre el nuevo adjunto, comprueba **V0.50.1**, entra en **Ajustes → Gráficos → Portal** y elige **Animado (1 s)**. Vuelve a la portada e inicia una partida. Luego usa **Pausa → Menú principal** para ver el cierre. Pausar y reanudar no muestran el portal. No borres la edición anterior ni sus datos para hacer la prueba.

- **Automático** (de fábrica): triángulo de un segundo, o un fundido de 0,15 s si el sistema pide reducir movimiento. **Animado (1 s)** elige el marco explícitamente. **Sin zoom** elige el fundido. La elección se recuerda con los gráficos, fuera de las ranuras.
- Si falla la captura, el juego compone en la pantalla principal el mundo y el menú, conservando los controles bloqueados. El selector de pausa no se reemplaza por la portada. Incluso si tampoco hay superficie para la textura se dibujan los cantos, remaches y vetas de óxido. El marco no gira.
- El sonido sigue saliendo por **Interfaz y avisos** y **General**. Si el contexto de audio despierta algo tarde, el juego aún puede emitir el clic durante el cruce, **una sola vez**; nunca lo aplaza hasta después de entregar el mando.
- **Último cruce**, en esa misma pantalla de Gráficos, indica triángulo/fundido, capturas/dibujo directo, número de fotogramas dibujados y estado del clic. **Clic enviado** significa que Web Audio aceptó la muestra, no que se haya podido medir el altavoz del móvil. Es una lectura en memoria; no viaja por la red ni en el guardado.

![Animado seleccionado en la consola de gráficos y lectura del último cruce](capturas/umbral/04-ajuste-android.png)

En la prueba de capturas denegadas, **0.50.0** devolvió el mando sin dibujar el portal y sin iniciar su fuente de audio. En **0.50.1** el mismo ensayo completó los 60 pasos, con píxeles de óxido comprobados sobre el lienzo visible y un clic enviado; se repitió también sin permiso de lectura de píxeles en Chromium y WebKit. La prueba de audio tardío suspendió el contexto hasta el paso 37 y lo reanudó antes del fin de la animación, sin duplicar el clic.

`npm run portal:android -- --base /ruta/externa/voyager-0.50.0.xdc` compara ambas ediciones con capturas denegadas. La prueba observa los píxeles del marco y las fuentes de audio reales. También comprueba la ranura lunar, protección de las entradas, movimiento reducido y reanudación tardía de audio. Se debe confirmar el resultado final en el teléfono que presentó el problema.
