# Pruebas 1.7.12 · Atraque del astillero

## Incidencia reproducida

En VOYAGER 1.7.11, al terminar el viaje rápido hacia la estación solar S0, la actualización de audio entraba en `Soundscape.step()` y consultaba `s.planet.surfaceAt(...)`. La escena del astillero no tiene planeta (`s.planet === null`), así que se producía una excepción JavaScript y el ciclo de animación se detenía sobre el último fotograma del viaje, con la barra completa.

## Corrección

El paisaje sonoro calcula profundidad, cuevas y bioma sólo cuando la escena está en un cuerpo natural. Las cubiertas del astillero y las salas interiores quedan explícitamente fuera de esas consultas; se conservan sus ambientes propios.

## Regresiones

- Prueba lógica: inicia un viaje a `S0`, termina la transición, confirma la escena `hold` y llama al paisaje sonoro con `planet === null` sin excepción.
- Reproducción real en Chromium/Playwright: viaja a `S0`, alcanza el atraque y no genera excepciones JavaScript.
- `npm run check` — sintaxis correcta.
- `npm run build` — XDC generado.
- `npm test` — `TODAS LAS PRUEBAS PASARON`.
