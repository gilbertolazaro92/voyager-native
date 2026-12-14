# VOYAGER 1.7.51 · Controles gráficos y rendimiento

## Comportamiento

- Se conservan los seis presets de calidad; los controles personalizados permiten ajustar por separado resolución interna (0,5×–4×, pasos de 0,25×), nubes, capas del horizonte, estrellas, partículas ambientales, variantes del terreno, realce de color, halo solar, mezcla de biomas y movimiento decorativo.
- Los ajustes se guardan en preferencias locales, separadas de las partidas. Elegir un preset restaura su perfil; «Personalizado» no modifica la partida ni la física.
- El límite de 30/45/60 FPS o sin límite regula sólo la frecuencia de dibujo. El motor mantiene pasos fijos de simulación y el procesamiento de entrada.
- La calidad adaptativa está apagada por defecto. Al activarse, mide la frecuencia dibujada y gradualmente baja o recupera escala y detalles según el objetivo elegido, sin superar el perfil base seleccionado.
- La reducción de nubes, partículas y movimiento afecta presentación; no cambia clima, combate, colisiones, generación, inventario ni progresión.

## Regresión cubierta

- Personalización de resolución sub-1× y de opciones visuales individuales.
- Persistencia de perfil personalizado, límite de FPS y objetivo adaptativo al volver a abrir el juego.
- El límite permite saltar dibujo sin desactivar los pasos de simulación; el perfil estándar restaura sus valores.

## Verificación

`npm run build`, `npm run check`, `npm test` y prueba de interfaz de Ajustes.
