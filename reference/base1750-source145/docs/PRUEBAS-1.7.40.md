# Pruebas 1.7.40 · Disparos planetarios en F0

## Revisión del combate planetario

En superficie, `ScrewUnit` gestiona cadencia, calor y bloqueo del arma. `aimFire` obtiene la punta del arma; `FieldCombat.shoot` crea una bala con velocidad de 308 unidades/s y vida de 1,16 s. `FieldCombat.step` avanza el proyectil, barre el terreno y los blancos para resolver la colisión, aplica 3 puntos de daño y dibuja `drawSuitBolt`.

## Adaptación a la estación fortaleza

- F0 conserva su navegación y las colisiones específicas de los cuartos, pero comparte con los planetas el arma (`ScrewUnit`), el punto de salida en la punta del arma, la velocidad, la vida, el daño, el audio y el mismo sprite de proyectil.
- Las balas avanzan en tiempo de simulación; ya no se aplica daño inmediato ni se dibuja una línea breve hasta la posición del enemigo.
- La colisión barrida asigna cada impacto a un solo vigía y reduce su vida individual. Los límites de la habitación detienen las balas.
- Se conserva el comportamiento de los pulsos enemigos de F0 y de sus dos vigías independientes.

## Verificación

- `npm run build`: OK.
- `npm run check`: OK.
- `npm test`: incluye regresión de proyectil móvil, velocidad coincidente con planetas, daño al contacto y exclusión del segundo enemigo.
- `python3 -m py_compile test/estacion_fortaleza_web.py`: OK.
- Pendiente la revisión visual manual en juego.
