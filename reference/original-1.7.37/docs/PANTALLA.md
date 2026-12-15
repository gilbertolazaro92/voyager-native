# Pantalla apaisada · Voyager 0.29.1

**Para probar el parche en Delta Chat:** envía `voyager-0.29.1.xdc` como archivo y abre **ese adjunto** con el móvil en horizontal. También puedes abrirlo en vertical y girarlo. El pie del menú debe indicar **V0.29.1**. No hace falta ampliar con los dedos ni ocultar la barra superior del chat.

![Menú del XDC corregido en WebKit con la geometría del SE](capturas/pantalla/02-apaisado.png)

[Reproducción de la franja en 0.29.0](capturas/pantalla/01-anterior.png) · [EVA y los controles en 0.29.1](capturas/pantalla/03-eva.png). Son capturas del juego en un navegador de pruebas, sin simular ni copiar la cabecera privada del chat.

## Qué fallaba

El caso comunicado es un **iPhone SE de segunda generación con iOS 27.2.1**. La captura tiene 1334 × 750 píxeles físicos; el área bajo la cabecera mide 1334 × 594. La 0.29.0 reproduce exactamente la columna de **334 píxeles** cuando `screen` permanece en 375 × 667, aunque la ventana del juego ya mida 667 × 297 puntos CSS: multiplicaba el alto `297` por `375/667` y asignaba sólo **167** puntos de ancho al lienzo.

La 0.29.1 obtiene el ancho del **marco real del juego**, no de la orientación física. En la misma prueba el lienzo ocupa **667 × 297** puntos, con rejilla lógica **417 × 186**. No hay rotación por CSS ni un ajuste por modelo de iPhone: menú, mundo y toques comparten las mismas medidas. El parche no esconde la cabecera ni estira un dibujo de retrato.

- El escenario no puede agrandarse por las dimensiones de su propio canvas. Se mide al arrancar, al cambiar el marco, al girar y al recuperar la vista. Se vuelve a medir en los fotogramas siguientes a un giro.
- Una medida transpuesta y atrasada de `visualViewport` no recorta un marco horizontal ya confirmado. Un área realmente más pequeña (por ejemplo, una barra que crece) sí se respeta. Las coordenadas visibles se calculan en el mismo sistema que los toques.
- Una lectura nula durante una transición no borra el último tamaño válido. Se mantiene la protección anterior para un documento excepcionalmente más alto que la pantalla entera; nunca se usa la proporción de `screen` para calcular el ancho. El aviso de giro sigue apareciendo en vertical en dispositivos táctiles.

## Repetir las pruebas

Desde `voyager/`, con Python 3, Pillow y Playwright:

```sh
python3 -m playwright install --with-deps webkit chromium
npm run pantalla
python3 test/pantalla_web.py --base /ruta/voyager-0.29.0.xdc --shots build/pantalla
python3 test/interfaz_web.py --base /ruta/voyager-0.29.0.xdc --hud igual
python3 test/rotulo_web.py --base /ruta/voyager-0.29.0.xdc
```

Los dos XDC se probaron sin red en **WebKit 27.2 de Playwright (Linux)** y **Chromium 159**, con densidad 2×. Se probaron apertura directamente en apaisado, apertura en vertical y giros repetidos, cambio de tamaño durante la partida, cabecera variable en un iframe, retorno a la vista y toques reales del navegador sobre semilla, Nueva partida, pausa y mochila en la zona antes vacía. No es una prueba sobre un iPhone físico ni dentro de la aplicación nativa de Delta Chat.

El logo, el icono y los demás recursos artísticos coinciden con 0.29.0. Volvieron a pasar la comparación del visor y mundo en un encuadre sin el fallo, las 162 pruebas de Node y la lectura de ranuras 0.29.0 en un origen compartido. Un adjunto distinto del mensajero puede tener su propio almacenamiento.
