# Consola de la Alondra · Voyager 0.28.0

El menú usa el mismo esmalte que la nave y el equipo de EVA: teclas de metal oscuro, pictogramas de píxel entero y una tecla marfil con pestaña naranja para el foco. No hace falta distinguir los colores para reconocer la selección. La Alondra de la portada se dibuja con el modelo de vuelo; la ilustración orbital de fondo no genera una partida.

![Consola del XDC con la tecla de semilla seleccionada](capturas/interfaz/01-consola.png)

**Generar semilla aleatoria** prepara otra semilla para **Nueva partida**. El botón no muestra el número ni cambia ninguna ranura. Un breve cambio del dado a una marca confirma la pulsación. En inglés se lee **Generate random seed**. **Continuar partida**, si aparece, sigue cargando la ranura más reciente con su semilla original.

Puedes elegir con flechas y Enter, cruceta y A, ratón o toque. En el título también hay botones accesibles por **Tab** con los mismos nombres y acciones que las teclas del lienzo. El foco del teclado no vuelve a saltar al ratón si este permanece quieto.

## Lectura del visor

![EVA y Alondra con la nueva instrumentación táctil](capturas/interfaz/02-eva.png)

- **Arriba a la izquierda:** planeta, bioma, hora local, vida y escudo. A pie, la placa bajo el escudo alterna **Broca / Fuego** con clic, toque, **V** o **LT/L2**. Su silueta cambia junto con la herramienta de la mano. Los ocho segmentos leen el calor real; cuando aparece **ENFRIANDO** van bajando hasta que se puede volver a disparar.
- **Arriba a la derecha:** a pie, reserva de jetpack y estado de EVA; a bordo, altitud, fase de vuelo y combustible de Alondra. La mochila muestra las mismas siluetas de los materiales que el inventario. Si no caben todos los tipos, **+N** indica cuántos más hay: abre el saco para verlos todos. No se ocultan ni se trasladan pilas dentro del inventario.
- **Abajo:** la franja mide la exploración; el marcador superior señala a EVA y el inferior a la nave, incluso cuando coinciden. Se mantienen las señales del puesto y de Selene. Las indicaciones de vuelo se ajustan al hueco entre el stick y los botones táctiles. El radar opcional usa el plano de Alondra y su lectura de la toma, no el espacio del selector EVA.

[Vuelo con radar](capturas/interfaz/03-radar.png) · [Menú con las nueve teclas en 480 × 255](capturas/interfaz/04-menu-minimo.png) · [Octavo disparo y enfriamiento](capturas/interfaz/05-enfriando.png).

## Cómo se comprobó

1. Se abrieron **ambos XDC publicados** como HTML local en Chromium, sin red. Para [el menú anterior](capturas/interfaz/01-consola-anterior.png) y el nuevo se eligió la misma acción con las flechas. En la versión nueva se cotejaron los píxeles de los glifos de la tecla con su texto ES y EN completo, también con nueve teclas en el menor lienzo apaisado (320 × 170 lógicos).
2. [Visor anterior](capturas/interfaz/02-eva-anterior.png) y actual: mismo fotograma de Arcorn-785, mismo reloj, cámara, pose, herramienta y carga. El render del mundo **sin interfaz** dio exactamente los mismos píxeles RGB. El centro de la captura **con interfaz** también coincide; sí cambian las placas y los controles en los bordes.
3. Se probaron ratón, teclado y botones nativos por Tab; mando estándar emulado; y eventos táctiles de Chromium a **844 × 390** y **480 × 255**. Incluye un toque entero entre dos pasos del juego, cancelación de toque, cambio de tamaño a mitad de partida, saco lleno, pausa, embarque, radar y mapa orbital. No se utilizó un teléfono físico.
4. **160 comprobaciones de Node** y regresiones de vuelo, mochila, calor, puestos, Selene y paisaje. Se cotejaron 8 sistemas y 69 cuerpos. Dos ranuras grabadas por 0.27 se cargaron por separado en 0.28, conservando equipo, enfriamiento, sonda, favoritos y bodega. La prueba usó el mismo almacenamiento: dos adjuntos independientes de un mensajero no necesariamente lo comparten.

Desde el directorio `voyager/`, con Pillow, Playwright y Chromium:

```sh
npm run interfaz
python3 test/interfaz_web.py --base /ruta/voyager-0.27.0.xdc --shots build/interfaz
python3 scripts/visor_interfaz.py ../Comparar-interfaz.html
```

Las imágenes de `docs/capturas/interfaz/` son capturas del paquete, sin retocar. La lámina HTML se reconstruye con ellas y funciona sin red; el **jugable** es el archivo `.xdc`.
