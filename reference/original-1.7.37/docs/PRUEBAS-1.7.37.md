# Pruebas 1.7.37 · Vigías en movimiento

## Cambios

- Corregida la orientación de EVA: el signo usado antes era el del vigía mirando hacia EVA y se aplicaba al revés al traje. Ahora EVA encara hacia la posición del vigía y el trazador se orienta hacia el objetivo, incluso a distancia cero.
- Los vigías ya no permanecen fijos en el puesto de su anclaje. En cada sala y corredor patrullan un sector con límites propios; cuando EVA entra en su radio de detección, se acercan hasta una distancia de combate y atacan; al perderla, retoman patrulla.
- El HUD de combate mantiene el aspecto de alerta cuando el enemigo ha detectado a EVA.

## Regresiones

`test/estacion_fortaleza.js` comprueba: EVA mira al guardia que tiene delante y el trazador apunta hacia él; la posición del guardia cambia durante patrulla; la distancia disminuye durante la persecución.

## Verificación

- `npm run build` — generado VOYAGER 1.7.37.
- `npm run check` — sintaxis correcta.
- `npm test` — TODAS LAS PRUEBAS PASARON, incluidas orientación, patrulla y persecución.
- `python3 -m py_compile test/estacion_fortaleza_web.py` — correcto.
- No pude hacer prueba visual en navegador: Playwright no está disponible. Conviene confirmar la lectura visual en juego.
