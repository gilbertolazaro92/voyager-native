# VOYAGER 1.7.54 · Perfilador optativo

## Activación en desarrollo

En la consola del WebView, activa `VOYAGER_DIAGNOSTICS.enable()`. Consulta con `VOYAGER_DIAGNOSTICS.snapshot()`, borra la ventana de muestreo con `VOYAGER_DIAGNOSTICS.reset()` y termina con `VOYAGER_DIAGNOSTICS.disable()`. El modo comienza apagado y no escribe en almacenamiento ni en la partida.

## Mediciones disponibles

- Duración por llamada, media y máximos, con percentiles p95/p99 de las últimas 240 muestras para `simulation.update`, `engine.render`, `scene.renderScene`, cielo/nubes/horizonte, terreno, cuevas/agua/relieves, vegetación/fauna/efectos, meteorología, órbita, creación del buffer y composición del mundo.
- Contadores de pasos de simulación y renders efectivamente presentados.
- Aciertos/fallos de caché, construcciones e invalidaciones de páginas de terreno; cantidad actual en caché.
- Total y candidatos consultados en el índice de árboles y plantas.
- Resolución lógica, escala, píxeles del canvas principal y del buffer de mundo.

Los contadores son acumulados desde `reset()` y los percentiles usan una ventana acotada. La instrumentación se limita a comprobar una bandera por evento cuando está apagada. Los timings incluyen la sobrecarga normal de muestreo al activarla; no usarla para comparar un resultado final con máxima precisión.

## Regresión

La prueba confirma el opt-in, el reset, la lectura de una muestra y el silencio al desactivar. `npm run check`, `npm run build` y `npm test` se ejecutan antes de distribuir.

El perfilador aporta datos pero no constituye una medición en un móvil objetivo. Aún no se usó para afirmar mejoras de FPS.
