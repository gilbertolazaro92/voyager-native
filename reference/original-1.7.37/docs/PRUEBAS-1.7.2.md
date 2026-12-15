# Pruebas · VOYAGER 1.7.2

## Diseño aprobado

- Árbol: dividir el dibujo actual en copa y tronco; la parte superior cae hacia el lado del golpe. No se crean sprites sustitutos.
- Bloque: astillas pequeñas vuelan hacia fuera usando tonos de la paleta geológica y un acento del material.
- Minería, drops, materiales y el registro persistente de árboles talados conservan la lógica previa. Los efectos son breves, visuales y no bloquean controles.

## Verificación automatizada

- `npm run check`: sintaxis de módulos correcta.
- `npm run build`: XDC 1.7.2 autocontenido construido correctamente.
- `npm test`: todas las pruebas pasan. Casos añadidos: marca y vida del quiebre de árbol, limpieza del efecto, paletas distintas por tile, lifetime de astillas, render de fragmentos y comprobación de drops sin cambios.
- El efecto de bloque se limita a 24 ráfagas; se elimina al cambiar de cuerpo.
- Sin activos de red nuevos ni sprites de reemplazo.

Playwright/Chromium/WebKit no está instalado en el entorno, por lo que la revisión visual real en navegador sigue pendiente. El arnés sí ejercita el dibujo mediante el canvas simulado.
