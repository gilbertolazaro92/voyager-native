# Pruebas 1.7.7 · Lunas sin nubes

## Alcance

La escena envía el tipo del cuerpo al renderizador. `drawClouds` se detiene para cualquier cuerpo con `kind: "luna"`, incluso si el estado del clima contiene por error un indicador atmosférico verdadero. También se detiene para cualquier cuerpo con `atmosphere: false`. La decisión no depende del perfil de lluvia, intensidad ni viento.

## Prueba automatizada

La prueba de nubes 1.7.7 llama al renderizador con `kind: "luna"`, `atmosphere: true` y un parte lluvioso de intensidad máxima, y confirma que no dibuja ninguna nube. Luego comprueba que `atmosphere: false` también suprime el dibujo. Las pruebas existentes mantienen la cobertura de nubes y los perfiles por clima en planetas.

## Resultado

`npm run check`, `npm run build` y `npm test` completados. Suite completa: `TODAS LAS PRUEBAS PASARON`.
