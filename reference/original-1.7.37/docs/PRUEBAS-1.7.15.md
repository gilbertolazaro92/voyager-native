# Pruebas 1.7.15 · Asedio por oleadas

## Incidencia

En algunas partidas se repetía la nave genérica en las oleadas segunda y tercera y, al despejar el bloqueo, el jugador no terminaba en el acceso a la fortaleza con botín.

## Ajustes y criterios de aceptación

- El ticket de vuelo fija el cuerpo y clave de fase; al continuar y al restaurar, el enemigo se reconstruye desde esa clave y el plan del cuerpo.
- La segunda oleada conserva `satelite`; la tercera conserva `canon`. Satélites y torretas usan siluetas distintas de las naves normales.
- El HUD y la condición de reabastecimiento/abordaje respetan el objetivo real de la oleada, no el objetivo de entrenamiento.
- Al ganar los cañones, el viaje termina en la órbita del mismo planeta fortaleza. Con la órbita despejada, la acción contextual **Abordar la fortaleza** abre el plano fortaleza, no el astillero solar, y el plano genera sus cofres.

## Regresiones

- `test/bloqueo.js`: verifica que la continuación de naves abre satélites y que la continuación de satélites abre cañones, con cantidades del plan. También verifica que los cañones aparecen dentro de pantalla y disparan.
- `test/bloqueo_web.py`: recorre Chromium y WebKit; comprueba metadatos de cada oleada, la cadena completa, destino planetario, disponibilidad del abordaje y entrada al plano fortaleza.

## Verificación ejecutada

- `npm run check`
- `npm run build`
- `npm test`
- `python3 -m py_compile test/bloqueo_web.py`

La reproducción visual web requiere Playwright, Chromium y WebKit disponibles en el entorno; no se debe marcar como aprobada si no se ejecutó.
