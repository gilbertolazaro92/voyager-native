# Atlas orbital · control de entregas

Cuatro compilaciones acumulativas partiendo del XDC 0.15.0 aceptado. Cada fila corresponde al ejecutable de esa versión, no a cuatro copias del último. La carpeta de distribución contiene un `.xdc` y un `-proyecto.zip` por fila y una guía rápida en PDF.

| XDC | Comprobaciones Node | Cambio que se ensayó |
|---|---:|---|
| 0.16.0 | 137 | 2.048 semillas: extremos estériles, centro por distancia, luna vinculada al padre, inicios en las tres zonas. Terreno, plantas, siembra y clima. |
| 0.17.0 | 138 | Pista horizontal idéntica de 128, 320 y 704 columnas: desplazamiento, duración y altura del salto, ascenso con mochila y combustible gastado. Pruebas anteriores de vuelo y llegada siguen pasando. |
| 0.18.0 | 139 | Comparación de la ficha con las columnas reales de cada mundo; selección sin viaje y consulta antes de aterrizar. Ratón, teclado y pantalla táctil emulada; pruebas de mantener, soltar, arrastrar y cancelar. |
| 0.19.0 | 141 | Mando estándar emulado, selector de entrada, desconexión, reconexión con botón apretado, API denegada, ayuda, inventario, plantar y protección de ranuras. |

## Qué se hizo en el navegador

- **Cada entrega:** extracción y apertura de su XDC en Chromium sin conexión, escritorio 1120 × 630 y móvil horizontal emulado 844 × 390; origen opaco sin acceso a almacenamiento ni puente. La regresión incluye el vuelo continuo, estabilización vertical, reserva limitada, emergencia, reentrada, huellas sobre nieve y el planeta padre en el cielo lunar. Sin peticiones HTTP(S) ni excepciones JS sin controlar en esos recorridos.
- **En la última:** una partida con la semilla `123456789`, utilizando exclusivamente los ejes y botones de la Gamepad API emulada: título → controles → historial y créditos → partida → vuelo a la luna del eco → toma → consola apagada → caminar al afloramiento → apuntar con el stick derecho y mantener RT → instalar el cristal → guardar, sobrescribir con confirmación y cargar desde el título. El cristal no se inyecta y los actores no se teletransportan en esta prueba. Al desconectar durante la marcha se entra en pausa; A ya pisado al reconectar no confirma una opción. El recorrido independiente con teclado/ratón también probó abandonar la luna y regresar a la estación ya encendida. La prueba táctil de la terminal sí usa posiciones preparadas.
- **Ranuras del Atlas:** con el mismo almacenamiento de prueba, se creó una ranura desde el XDC 0.16.0 y se abrió y volvió a guardar en 0.17 → 0.18 → 0.19. Se conservaron la órbita lunar, el catálogo, las coordenadas de nave y traje, sus reservas (43 y 31), vida 76, escudo 54, inventario de dos cristales y el bloque excavado. La baliza no se reparó por cambiar de versión. Las ranuras de 0.15 usan otra clave y esta serie se inicia con una partida nueva.

## Reproducibilidad y límites

- Entorno de entrega: Python 3.13.18, Pillow 13.0.0, Node.js 20.20.2, Playwright 1.65.2 y Chromium 159.0.8154.6. El reloj en los ensayos es de paso fijo; los FPS del HUD no son un benchmark móvil.
- `python3 make.py && npm run check && npm test`; `python3 test/webview.py --xdc voyager.xdc`. Para ver sólo la misión de mando: `python3 test/webview.py --pad-only --shots build/qa`. El [manual técnico](ATLAS.md) incluye la invocación para comparar cuatro XDC reales.
- El XDC sólo contiene `index.html`, `icon.png` y `manifest.toml`. El ZIP incluye ese mismo binario, el HTML autónomo, generadores, arte, código, pruebas y capturas. Las ayudas *de juego* están en español e inglés.
- No se ha probado un mando físico, ni un teléfono físico, ni Delta Chat real. El acceso al mando y la posibilidad de compartir almacenamiento entre adjuntos dependen del cliente. La nueva minería y los efectos de daño por temperatura no forman parte de estas versiones.

### SHA-256 de los ejecutables

```text
7badb66488c56d2af8669479e99b03649b27385cc32af73d8d57da5145371702  voyager-0.16.0.xdc
d073c0bc6a15c081d1e2db7859a78e1773a4133572604381d5d8c1ec15de646f  voyager-0.17.0.xdc
07bccb0feec37af83e45e0ed48e63232e5b5d6e2b68f5534d2a509250ac3cca9  voyager-0.18.0.xdc
7520a5c9db23554f0a857566dd192830df9b721c134220b0309c89436097a438  voyager-0.19.0.xdc
```
