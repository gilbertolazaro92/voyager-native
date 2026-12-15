# Verificación de VOYAGER 0.11.0

**Fecha:** 18-11-2026. **Entorno de esta entrega:** Python 3.13.18, Pillow 13.0.0, Node 20.20.2, Playwright 1.65.2 y Chromium 159.0.8154.6 (headless).

## Baseline y producto comprobado

Se descargaron de `VOYAGER - Respaldos` el proyecto 0.10.7 y su XDC. El `voyager.xdc` del ZIP de origen era idéntico al adjunto suelto. Antes de modificarlo pasaron sus 125 comprobaciones de humo. MD5 del ZIP de origen: `ed8afe04c0990559be77c3b7bc0c1fa4`; del XDC de origen: `4b583b507de19918848504b4abe0c83f`.

La prueba de integración no arranca una demo del donante. El arnés de Node lee el `index.html` generado y arranca `VOYAGER`; la prueba de Chromium abre el `index.html` extraído del **XDC** en un directorio temporal limpio. El puente de mensajería se simula sólo en la prueba; el mock no se envía con el juego.

## Resultados

| Prueba | Resultado observado |
|---|---|
| Compilación | `make.py` valida tiles, archivos de marca, exports/imports y sintaxis del bundle. `npm run check` verificó los módulos JS. |
| Regresión de Voyager | **128 comprobaciones correctas** en la suite integrada (`npm test`): escena real con DOM/Canvas simulados y bucle fijo, menús, minería, mochila, crecimiento, guardados, cámara, biomas, clima, mapa, zoom y controles, entre otras. No se conservaron expectativas sobre fotogramas retirados. |
| Locomoción y terreno | Caminar, salto con anticipación, vuelo a mochila, corte/caída al vaciarse y recarga sólo en tierra. En una cueva de prueba el casco se detuvo contra el techo y las botas volvieron al suelo de la cueva. Se comprobó la costura de X a pie, en rampa y volando. |
| Nave | Aproximación cancelable, interbloqueos, motores desfasados, tren que se pliega y se extiende, dos apoyos/rampa contra 12 relieves, colisión horizontal con una ladera, estabilización vertical y aterrizaje lejos del punto inicial. Un flanco táctil largo no duplica una orden. |
| Órbita y emergencia | Ascenso continuo más allá de **2050 unidades de altura**. Con una cantidad pequeña de combustible inyectada como condición inicial, el consumo real lo agotó; se cerró el acceso al mapa y el motor permaneció apagado hasta el contacto, incluso tras guardar/cargar. Calor máximo observado en esa prueba: **0,74** (escala 0–1). También se probó el agotamiento en ignición y en elevación inicial. |
| Reanudación | Guardar/cargar las **15 fases** y contrastar el paso físico siguiente con el de la ejecución original. Casos de registros 0.10.x a pie, en cabina y en órbita lunar; identidad del cuerpo, estado de ambos depósitos, inventario y semilla raíz. |
| Teclado y Canvas reales | Chromium 1120×630, red deshabilitada: título → salto/jet → cancelación y embarque → despegue → estabilización → órbita → mapa → salto de cuerpo → recarga completa del navegador desde un espacio → emergencia/reentrada → pausa/reanudación → toma y salida. El host simulado recibió el hito inicial y el del destino. |
| Táctil | Chromium móvil emulado **844×390**. Eventos táctiles vía CDP en el canvas: se entró por el menú, se pilotó en diagonal con el stick y se verificó la liberación de ejes; B embarcó, A despegó/aterrizó y B desembarcó en terreno firme. |
| Mando | `getGamepads()` simulado: cruceta arriba, salto A sin activar mochila, embarque X por flanco, despegue A, mapa Y, selección sin repetición y viaje con A. |
| Aislamiento | Chromium, `<iframe sandbox="allow-scripts">` sin acceso al almacenamiento y sin puente: se pudo llegar a cabina. En las pruebas de navegador: **0 solicitudes HTTP(S) y 0 excepciones JavaScript no controladas**. |

Las capturas de ejemplo en `docs/capturas/` muestran fotogramas del juego resultante. Los FPS del arnés con reloj virtual **no son una medición de rendimiento del teléfono**.

## Repetir desde el ZIP del proyecto

```sh
cd voyager
python3 -m pip install Pillow
python3 make.py
npm run check
npm test
unzip -t voyager.xdc
python3 -m pip install playwright
python3 -m playwright install chromium
python3 test/webview.py --xdc voyager.xdc --shots build/qa
```

No se necesita un servidor. Si faltan librerías de sistema de Chromium en Linux, usar `python3 -m playwright install --with-deps chromium`. Para comparar binarios, `python3 scripts/release.py ../entrega` produce el XDC y el ZIP con rutas/fechas estables e imprime sus SHA-256; usar las mismas versiones de Python, Pillow, Node y biblioteca de compresión. Cambiar sólo un README modifica el ZIP, no el ejecutable.

## Lo que no certifican estas pruebas

No se ejecutó un cliente físico de Delta Chat ni se transmitió un hito a un chat real. No se midió autonomía de batería ni rendimiento en un teléfono de gama baja. Para la aceptación final en dispositivo: enviar el `.xdc`, comprobar título/controles apaisados, subir y viajar a una luna, guardar a media maniobra y reabrir **la misma instancia**. Un nuevo mensaje webxdc puede tener otro almacenamiento; el lector de guardados no migra datos entre mensajes.
