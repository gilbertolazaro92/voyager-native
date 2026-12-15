# Pruebas · VOYAGER 1.7.4

## Diseño aprobado

- Un tema subterráneo exclusivo, común a las cuevas: tenebroso, escaso, con colchón sintético/cristalino grave y goteos sintetizados ocasionales.
- Se activa sólo en cavidades naturales, verificadas reproduciendo el campo de ruido cavernario con la semilla del planeta y comprobando que el espacio sigue abierto.
- Los túneles minados no lo disparan. Al salir de la cueva natural vuelve la música normal del bioma. Se conserva el fundido cruzado de 3 segundos.
- Los goteos ambientales existentes, sus efectos, los ambientes y el control de volumen Música siguen intactos.

## Verificación

- `npm run check`: sintaxis correcta.
- `npm run build`: XDC 1.7.4 autocontenido construido.
- `npm test`: todas las pruebas pasan, incluidas nuevas pruebas del patrón oscuro y goteo, el cambio de tema, la detección de cavidades naturales, el rechazo de túneles minados y la coincidencia del generador con el ruido original.
- La reproducción conserva semilla propia y no consume aleatoriedad del mundo.

Playwright/Chromium/WebKit no está instalado, así que no fue posible una escucha manual en el webxdc. La lógica musical se probó con AudioContext simulado; el balance final y la audición de los goteos deben validarse en dispositivo.
