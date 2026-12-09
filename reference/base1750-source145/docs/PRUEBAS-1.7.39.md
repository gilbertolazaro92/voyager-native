# Pruebas 1.7.39 · Vigías independientes en F0

## Solicitud

Corregir los sprites duplicados/superpuestos en las habitaciones de la estación fortaleza: cuando hay dos enemigos, deben aparecer como dos entidades separadas y atacar de forma independiente.

## Implementación

- Cada enemigo conserva su propia posición, patrulla, persecución, estado de ataque, pulso y vida.
- El grupo aparece con separación visible; cada unidad muestra una barra de vida propia.
- Cada disparo de EVA se asigna a un solo objetivo vivo. Una unidad derrotada desaparece mientras la otra continúa el combate; la habitación se marca despejada al derrotar a ambas.
- Se mantiene el número de vigías que ya determina el escalado por peligro y tamaño del planeta.

## Verificación

- `npm run build`: OK; generado el bundle y `voyager.xdc`.
- `npm run check`: OK; sintaxis correcta.
- `npm test`: OK; incluye prueba de dos enemigos separados, daño individual y daño recibido por ataques de ambas unidades.
- Pendiente revisión visual manual en el juego.
