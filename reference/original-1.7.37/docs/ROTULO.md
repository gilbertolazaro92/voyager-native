# Órbita de cobre · Voyager 0.29.0

El rótulo flotante del menú adopta **la opción B del estudio**: letras marfil inclinadas, canto de acero y un anillo cobrizo que pasa por detrás y por delante de la **O**. El cielo se ve entre las letras; no hay una placa nueva ni un efecto animado. La Alondra, el foco «Nueva partida», los botones y el **icono del adjunto** son los de la 0.28.

![Menú de la versión jugable, 1440 × 810](capturas/rotulo/01-escritorio.png)

[Móvil apaisado, 844 × 390](capturas/rotulo/02-movil.png) · [Móvil apaisado mínimo, 480 × 255](capturas/rotulo/03-movil-minimo.png). Las tres imágenes son capturas del XDC, sin montaje ni retoques.

## Editar el dibujo

- [`assets/logo.png`](../assets/logo.png) es el PNG RGBA de **272 × 67** que consume el juego. Es el mismo archivo que el maestro B del estudio. SHA-256: `f3a605a09658791c3a30bbe662f724dbf8a84df3c531c27d88638504aa748555`.
- [`art/orbita_de_cobre.py`](../art/orbita_de_cobre.py) contiene los contornos de las siete letras, los colores y los dos arcos. Para ensayar una modificación desde `voyager/`, ejecuta `python3 art/orbita_de_cobre.py build/prueba-rotulo.png`. Esto no sobreescribe el maestro. `python3 make.py` usa el PNG de `assets/`: no necesita el estudio externo ni recalcula el rótulo.
- `assets/icon.png` es **otro recurso**. El `icon.png` empaquetado en los dos XDC es idéntico byte por byte.

## Comprobar la integración

Con Python, Pillow, Playwright y Chromium, desde el directorio `voyager/`:

```sh
npm run rotulo
python3 test/rotulo_web.py --base /ruta/voyager-0.28.0.xdc --shots build/rotulo
python3 test/interfaz_web.py --base /ruta/voyager-0.28.0.xdc --hud igual
python3 test/migracion.py /ruta/voyager-0.28.0.xdc voyager.xdc
```

La prueba utiliza las huellas de los tres fotogramas B del estudio previo. No sustituye la imagen del juego ni monta capturas. En **1440 × 810, 844 × 390 y 480 × 255**, el menú entero del XDC coincidió con la propuesta, salvo la celda del **8** en `V0.28.0` que ahora dice **9**. Al comparar con el XDC anterior sin modificar, sólo difieren esa celda y el rectángulo del rótulo. En `VOYAGER_ASSETS` lo único que cambió es `logo`.

El fotograma jugable de Arcorn-785 coincidió también **con el visor incluido**. Se comprobaron teclado, ratón, mando emulado, toques, la etiqueta de semilla ES/EN y 160 pruebas de Node. La prueba de migración y la de dos ranuras conservaron los estados guardados de la 0.28 en la misma URL de prueba. El cliente de mensajería decide si dos adjuntos comparten almacenamiento. No se probó en un teléfono físico.
