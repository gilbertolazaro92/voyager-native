# Pruebas 1.7.9 · Picado rápido de prueba

## Alcance

El banco secreto del menú de portada añade el interruptor `minefast` en el grupo **PRUEBAS DE MINERÍA**. Al abrir una escena nueva o cargar una expedición posterior, `applyBanco` establece un multiplicador de desarrollo de 1,5 sólo para la sesión de juego. La opción no se serializa en el guardado. Al desactivarla en el banco, el multiplicador vuelve a 1.

`tiempoPicado` aplica el factor sólo al tiempo de bloques/minerales, incluidos los saltos encadenados. `tiempoRecoleccion` se mantiene separado, por lo que árboles y plantas no aceleran. Drops, recursos, economía y ritmo de golpe de las herramientas no cambian.

## Pruebas automatizadas

- Con factor por defecto 1, todas las duraciones anteriores son idénticas.
- Con factor 1,5, el ciclo normal y encadenado se divide exactamente por 1,5 para tierra, piedra y minerales.
- La recogida de madera/fibra mantiene sus duraciones originales.
- El interruptor del banco produce `devMiningMultiplier = 1.5`; al apagarlo vuelve a 1.
- El flujo del banco conserva los botones «Listo» y «Quitar todo» y el acceso permanece oculto tras cinco toques rápidos a la nave en la portada.

## Resultado

`npm run check`, `npm run build` y `npm test` completados. Suite completa: `TODAS LAS PRUEBAS PASARON`.
