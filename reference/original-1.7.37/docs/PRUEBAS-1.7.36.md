# Pruebas 1.7.36 · Impacto seguro del vigía

## Causa

El EVA de cubierta de `YardVisit` es un objeto de estado simple, no una instancia de `Player`; por eso no implementa `takeHit()`. Al primer pulso de un vigía, `strikeSuit()` compartido intentaba llamar ese método y lanzaba una excepción de JavaScript, deteniendo el bucle de juego. Al tocar al enemigo, la distancia cero hacía que el pulso fuera inmediato y exponía el fallo.

## Corrección

`strikeSuit()` mantiene su ruta `Player.takeHit()` para combate normal y añade una rama compatible con EVA de cubierta: respeta `aboard`/`returnGrace`, consume escudo antes de salud y establece el retardo de recarga. Se añadió una regresión que crea un `YardVisit` real, coloca al EVA exactamente sobre el vigía y avanza 70 pasos de simulación: el pulso debe dañar al EVA sin lanzar ni bloquear.

## Verificación

- `npm run build` — generado VOYAGER 1.7.36.
- `npm run check` — sintaxis correcta.
- `npm test` — TODAS LAS PRUEBAS PASARON; incluye un YardVisit real con EVA colocado sobre el vigía.
- `python3 -m py_compile test/estacion_fortaleza_web.py` — correcto.
- No pude hacer la prueba visual en navegador: Playwright no está disponible. Falta confirmar en el juego la experiencia completa de entrada, contacto y salida por derrota.
