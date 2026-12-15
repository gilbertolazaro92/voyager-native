# Pruebas 1.7.33 · Arma fija en F0

## Cambio solicitado

- Al aparecer dentro de F0, EVA debe tener el arma de fuego en la mano y la partida iniciar en FUEGO.
- La broca no se usa dentro de la estación. No debe poder alternarse a BROCA al jugar o reanudar.

## Implementación

- `forceFortressWeapon()` fija el modo FUEGO y limpia la puntería de mando al abordar y al restaurar una visita guardada; sólo interrumpe al cambiar realmente de modo, no cada fotograma.
- El bucle de estación refuerza la regla por si una partida anterior guardó BROCA. El modo queda fijo hasta salir de F0; el resto de la expedición conserva su selector habitual.
- El HUD muestra `F0` como marca fija en vez de ofrecer V/LT/tacto para alternar.
- El sprite EVA adopta la pose de sujeción y dibuja el arma de fuego existente, escalada y anclada a la mano mediante `SpriteEVA.grip`; sigue visible durante el enfriamiento.
- Se añade regresión de la regla de modo y se adapta la prueba de navegador para comprobar que F0 entra en FUEGO y `V` no habilita la broca.

## Verificación

- `npm run build` — XDC VOYAGER 1.7.33 generado.
- `npm run check` — sintaxis correcta.
- `npm test` — pasó: TODAS LAS PRUEBAS PASARON y el modelo de estación está correcto.
- `python3 -m py_compile test/estacion_fortaleza_web.py test/afilada_web.py art.py` — correcto.
- La prueba visual Playwright requiere el módulo Python `playwright`, ausente en este entorno. La comprobación del sprite del arma en Delta Chat/WebView queda pendiente.
