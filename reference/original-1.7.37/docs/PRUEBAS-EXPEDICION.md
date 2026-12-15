# Expedición Selene · verificación de las cuatro entregas

Fecha de entrega: 18 de noviembre de 2026. Base aceptada: **Voyager 0.11.0**. Se conservan sus archivos originales. Cada etapa tiene su XDC y un proyecto completo e independiente; las pruebas de una etapa se ejecutaron sobre su propio código y ejecutable.

| Versión | Comprobaciones Node | Prueba específica de la etapa |
|---|---:|---|
| 0.12.0 | 129 | Radar pasivo sobre terreno llano y hueco junto a la rampa, deriva de frenado, costura, ocultación a gran altura y conmutador en pausa. Se comprobó que leer el radar no altera el estado de la nave. |
| 0.13.0 | 131 | Pisadas de EVA sobre nieve natural en Chromium; arena que caduca antes que la nieve, roca, cueva, vuelta al mundo, retirada al excavar, límite de memoria y restauración por cuerpo. |
| 0.14.0 | 132 | Identidad real del padre de cada luna y continuidad al cargar. En Canvas real se comparó la hoja rasterizada usada en el cielo con la usada en el mapa y se contaron píxeles del anillo fuera del disco. |
| 0.15.0 | 135 | Un destino Selene en 1.500 sistemas, incluida la excepción de semillas antiguas sin lunas; bloqueo desde cabina o cueva; falta de cristal, pago único, excavación persistente, recarga y regreso. |

## Comprobado sobre los XDC, no sobre una maqueta

- En las cuatro etapas: análisis sintáctico de módulos y bundle, prueba Node acumulativa y XDC extraído en Chromium sin conexión. Escritorio 1120×630 con teclado; móvil emulado 844×390 con eventos táctiles; iframe de origen opaco sin acceso a almacenamiento ni puente. **Cero solicitudes HTTP(S) y cero excepciones JavaScript no controladas** en los recorridos de navegador.
- El recorrido base conserva embarque y cancelación, ascenso continuo, estabilización al soltar, viaje, reentrada, agotamiento de combustible, toma y salida. La emergencia base usa una reserva baja como condición de prueba. El mando se comprueba por simulación de `getGamepads()`, no con hardware físico.
- La misión completa se jugó con la semilla `123456789`, sin regalar cristal, mover a EVA por código ni saltar el vuelo. Se despegó, se seleccionó el eco, se pilotó hasta la plataforma y se comprobó la negativa de la terminal sin cristal. Se extrajo el afloramiento con ratón, se instaló el cristal y se guardó. Tras recargar el navegador, salir de la luna y volver por el mapa, la baliza seguía activa y la veta seguía agotada. Se fijó la hora nocturna sólo para la captura. En móvil también se extrajo el cristal por toque sostenido sobre la faceta visible y se usó **B** en la consola, con posicionamiento inicial de prueba.
- **Migración entre binarios reales:** una ranura creada por el XDC 0.11.0, en órbita lunar, se volvió a abrir y a guardar con 0.12.0 → 0.13.0 → 0.14.0 → 0.15.0. Se compararon raíz, cuerpo, catálogo y órbitas, posición de ambos actores, recursos, salud, escudo e inventario. El hueco excavado en la ubicación de la futura veta no se rellenó al actualizar. Se usó deliberadamente el mismo origen de almacenamiento en todo el ensayo.

## Repetir

```sh
python3 make.py
npm run check
npm test
python3 test/webview.py --xdc voyager.xdc --shots build/qa
python3 test/webview.py --mission-only             # sólo la misión de escritorio
# Desde la carpeta del proyecto, con los XDC históricos previamente descargados:
python3 test/migracion.py /ruta/voyager-0.11.0.xdc /ruta/voyager-0.12.0.xdc /ruta/voyager-0.13.0.xdc /ruta/voyager-0.14.0.xdc voyager.xdc
```

Entorno: Python 3.13.18, Pillow 13.0.0, Node.js 20.20.2, Playwright 1.65.2, Chromium 159.0.8154.6. Los PNG de `docs/capturas/15-` a `21-` son imágenes reales del juego, no ilustraciones; el contador FPS con reloj virtual no mide el rendimiento de un teléfono. No se certifica una prueba en un teléfono físico o en Delta Chat real. El aislamiento en webxdc depende del cliente: **compatibilidad del formato de guardado no significa transferencia automática entre adjuntos distintos**.

## Huellas digitales de los XDC validados

```text
e87a93cae8350552f0552914a288f358ad724ca3c2649fa768bf4a595a321026  voyager-0.12.0.xdc
b50b5326376e7b56e5efa7db8a8bfdcedbc798abc16680b0cfc5cda9a87306f4  voyager-0.13.0.xdc
40aa3e13997df0db732007bf609d61e7983b7b22975e7e0bb115ae10f1250017  voyager-0.14.0.xdc
6c4f88fc7917ac617ee3f54e73deb401205447b147dc54adf32f39c748bb6921  voyager-0.15.0.xdc
```
