# VOYAGER 1.7.56 · Haz exterior de linterna

La luz del traje se encendía en superficies tenues de día, pero el haz no se dibujaba: la ruta de render aceptaba cuevas y noche y omitía la tercera zona válida, `lowLightSurface`. La ruta ahora incluye ese caso.

La linterna conserva la geometría, el alcance, el recorte por terreno y el comportamiento que ya tenía en cuevas y durante la noche. No cambia simulación, entrada ni equilibrio.

## Validación

- `npm run build`: correcto; paquete Webxdc generado.
- `npm run check`: correcto; sintaxis de módulos validada.
- `npm test`: correcto; incluye una regresión que comprueba que el haz se dibuja en una visita diurna con baja luminosidad y que la escena se clasifica como `lowLightSurface`.

La prueba de regresión verifica que el render envía la máscara del haz al lienzo; no sustituye una comparación visual en un dispositivo móvil real.
