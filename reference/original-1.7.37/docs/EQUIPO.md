# Screw-It-All de expedición · Voyager 0.27.0

> Guía histórica. A partir de 0.32.0 rigen los [cinco impactos y la migración de casco](ROBOTS.md).

Una sola herramienta en la mano de EVA. Empieza en **Broca**: apunta a un material o a la vegetación y mantén para extraer, igual que en 0.26. La banda naranja y la carcasa clara pertenecen al mismo modelo en la mano y en el icono. En **Fuego** se retrae la punta. El destello breve sale del cabezal y el proyectil ámbar recorre el espacio: no es el rayo cian de minería. Una pared detiene el tiro y produce una chispa; no rompe bloques, no tala ni recoge materiales.

| A pie | Teclado y ratón | Mando estándar | Pantalla táctil |
|---|---|---|---|
| Cambiar **Broca / Fuego** | **V** o clic en la placa bajo el escudo | **LT / L2** | Tocar la placa del modo bajo el escudo |
| Apuntar y disparar en Fuego | Apuntar con el ratón y mantener el clic; **X** también dispara. Sin puntero, hacia donde mira EVA. | Stick derecho: dirección; mantener **RT / R2** | Mantener el dedo sobre el objetivo. Se puede caminar con otro dedo en el stick. |
| Embarcar, usar la consola o reactivar un puesto apagado | **E** | Botón oeste **X / □** | **B** |

El selector y el medidor sólo aparecen con EVA libre. No disparas desde Alondra. LT/RT siguen sirviendo para las cantidades dentro del inventario. Dos dedos de mira hacen zoom; el botón de embarque nunca dispara.

## Calor

- Cada tiro añade una unidad. **El octavo tiro consecutivo desde frío sí sale** y activa **2 segundos** de bloqueo de fuego. Las tres aletas se levantan, se lee **ENFRIANDO** y los segmentos indican el tiempo restante. Si mantienes el gatillo se reanuda al terminar el bloqueo.
- Antes del límite, suelta para disipar calor. La broca permanece utilizable incluso con el fuego bloqueado. Cambiar de modo no reinicia el calor. Los disparos no gastan objetos, combustible de EVA ni combustible de Alondra.
- La pausa, la mochila y el mapa no adelantan el combate. Al cerrar un menú, embarcar, cargar o cambiar de modo, suelta un gatillo que ya estuviera apretado antes de volver a disparar.

## Dónde probar las sondas

Viaja a **un planeta yermo caliente o helado**, aterriza y sal a pie. La pequeña marca violeta de la brújula inferior indica el puesto; el punto de llegada original queda a **44 cuadros o más** de él. Hay un único puesto en cada yermo. No hay sondas en praderas, en lunas ni en la cabina.

La sonda patrulla variando de altura. Cuando EVA entra en su zona, se aproxima, despliega la aleta corta, muestra un signo de aviso y emite un tono antes de lanzar un pulso. Puedes esquivarlo: el pulso se dirige al punto anunciado, no te sigue. Impactar a EVA afecta primero al escudo. Alejarte de la zona o embarcar corta el ataque. **Tres impactos** de la Screw-It-All desactivan la sonda. Queda en su puesto, sin botín: para que patrulle otra vez, acércate a pie al soporte e interactúa cuando aparezca **Reactivar sonda**.

![Sonda anunciando un pulso en el yermo](capturas/equipo/03-sonda-aviso.png)

## Guardado y verificación

Se guardan el modo, calor y bloqueo restante del equipo. El estado de cada sonda pertenece a su cuerpo y a la ranura de la partida. No se guardan proyectiles en tránsito. Al abrir una partida de 0.26 en el mismo almacenamiento, el equipo empieza en Broca, frío; las pilas, el orden, los favoritos, la bodega, los cuerpos y la exploración ya guardada se mantienen. Dos adjuntos distintos de un mensajero no tienen por qué compartir el mismo almacenamiento.

La captura de la herramienta se compara con el fotograma de pradera del estudio; las imágenes de `capturas/equipo/` son capturas del **XDC en ejecución**, no superposiciones. Desde `voyager/`:

```sh
python3 make.py && npm run check && npm test
python3 test/equipo_web.py --xdc voyager.xdc
# Con los dos archivos de referencia disponibles, añade:
# --base /ruta/voyager-0.26.0.xdc --referencia /ruta/02-Propuesta-modular.png
python3 test/webview.py
python3 test/carga_web.py
```

El ensayo del equipo usa Chromium sin conexión: reproduce el bloqueo, impactos, puntería, tacto simultáneo, mando emulado, viaje, reactivación, recarga y separación entre ranuras. No constituye una prueba en un teléfono físico o en una instalación concreta de Delta Chat.

**Resultado de esta entrega.** 160 pruebas Node correctas. En Chromium 159.0.8154.6 el XDC pasó los recorridos de equipo, vuelo/Selene e inventario sin peticiones HTTP(S) ni excepciones JavaScript. La broca en mano coincidió con los 480 × 270 píxeles del fotograma de estudio y no hubo cambios de la escena 0.26 fuera de la unión de las herramientas. La comparación de ocho sistemas (69 cuerpos, 27 lunas) mantuvo idénticos terreno, minerales, flora e IDs. Se ensayó la recarga del estado y la migración de dos ranuras con favoritos y bodega. SHA‑256 del XDC ensayado: `77814295d24fd627cc52fe824b7b546ee4c36ba411a904460c05c696d7b35dd0`.
