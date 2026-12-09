# Pruebas 1.7.41 · Disparos y bajas enemigas en F0

## Cambios

- Los ataques de los vigías son proyectiles móviles: se ve el núcleo celeste del combate planetario y una estela corta; el disparo tiene velocidad y vida propias y EVA puede esquivarlo.
- La derrota de cada vigía reutiliza la animación `burstInk` del combate planetario, sin ocultar prematuramente el efecto cuando la habitación queda despejada.
- Cada baja deja una pila física de 1–3 unidades de un material al azar: hierro, cobre, oro, aleación, cristal, iolita, termoxita, vesperita o piedra.
- EVA la recoge al tocarla si hay hueco en el inventario. Los drops pendientes se guardan por habitación y cuerpo, así que no reaparecen tras recogerlos y no se pierden al guardar.

## Verificación

- `npm run build`: OK.
- `npm run check`: OK.
- `npm test`: OK; incluye disparo enemigo visible/móvil, explosión individual, pool determinista de materiales, cantidad 1–3, persistencia y recogida.
- `python3 -m py_compile test/estacion_fortaleza_web.py`: OK.
- Pendiente una revisión visual manual en juego.
