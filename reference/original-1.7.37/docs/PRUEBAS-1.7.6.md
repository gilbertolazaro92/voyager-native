# Pruebas · VOYAGER 1.7.6

## Diseño aprobado

- Mantener el sprite, las paletas de bioma y las tres capas de parallax aprobadas.
- Reducir el tamaño en 25% y la cobertura base en calma en aproximadamente 35%.
- Variar la nubosidad según el parte: lluvia y nieve ganan más cobertura; arena, polvo y ceniza forman capas más bajas y veladas. La intensidad aumenta gradualmente la cobertura; el viento existente determina velocidad y dirección.
- Sin clima activo permanecen algunas nubes ligeras. Al aumentar o caer la intensidad, cada nube entra o se desvanece suavemente y de forma determinista por semilla.

## Verificación

- `npm run check`: sintaxis correcta.
- `npm run build`: XDC autocontenido 1.7.6 construido.
- `npm test`: todas las pruebas pasan. Nuevas pruebas verifican tamaño, densidad base, perfiles de lluvia/nieve/arena/ceniza/polvo, respuesta progresiva, movimiento por viento y preservación del sprite, el bioma y el parallax.
- El clima existente no se modifica; el render de nubes solo lee `tipo`, `intensidad` y `viento`.

Playwright/Chromium no está instalado, así que no se realizó revisión visual manual. En ultrabaja sigue sin haber nubes, igual que antes.
