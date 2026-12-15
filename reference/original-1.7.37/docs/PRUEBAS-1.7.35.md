# Pruebas 1.7.35 · Combate integrado y caída segura

## Qué se corrigió

- El primer trazador de 1.7.34 tenía arte aproximado propio. Ahora F0 llama a `drawSuitBolt()`, el mismo sprite pixelado usado por `FieldCombat.draw()` en combate planetario.
- El daño de EVA usa la constante compartida `SHOT_DAMAGE`; el cargador y el enfriamiento ya usan `ScrewUnit.step()` y los golpes recibidos pasan por `strikeSuit()` compartido. F0 conserva la colisión local de cubierta: no usa el mapa de tiles del planeta porque no existe en la estación.
- Causa del bloqueo: `scene_game.js` comprobaba `prevHp` después de que `stepFort()` aplicara el disparo enemigo. Por eso la supuesta salud anterior ya era cero y el camino de derrota nunca corría. Ahora toda salud `<= 0` tras el paso de combate llama a `yardDefeat()` y vuelve a la órbita sin perder salas ya despejadas.

## Verificación

- `npm run build` — generado VOYAGER 1.7.35.
- `npm run check` — sintaxis correcta.
- `npm test` — TODAS LAS PRUEBAS PASARON, incluida la regresión de combate F0.
- `python3 -m py_compile test/estacion_fortaleza_web.py` — correcto.
- No pude hacer prueba visual en navegador: Playwright no está disponible en este entorno. La verificación final del comportamiento en juego queda pendiente.
