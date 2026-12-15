# Pruebas · VOYAGER 1.7.1

## Alcance

Nubes pixel-art individuales, más grandes y con más detalle; no cambia los cielos astronómicos de 1.7.0.

## Verificación

- El sprite seleccionado se recorta y reduce a 160×68, con transparencia real y paleta compacta; se integra como data URI al HTML autocontenido. No hace peticiones de red.
- Tres capas procedurales por semilla con variación de ancho, alto, reflejo, opacidad, velocidad y parallax. Las capas usan distintos tamaños; el movimiento se detiene si el preset desactiva viento.
- Tinte muy leve por paleta de bioma usando caché limitada; la textura y el sombreado original se conservan.
- El preset ultra bajo no dibuja nubes y el resto conserva sus tres capas.
- `python3 art.py`: validación de arte correcta.
- `npm run check`: sintaxis de módulos correcta.
- `npm test`: todas las pruebas pasan, incluidas las pruebas nuevas 1.7.1 de recurso incrustado, dimensiones, variación de capas, caché de bioma y ruta de calidad sin nubes.
- `npm run build`: XDC 1.7.1 construido correctamente.

## Revisión de imagen

Playwright/Chromium/WebKit no está instalado en el entorno de trabajo, así que aquí se verificó el ciclo de dibujo con el lienzo simulado del smoke test. Falta la pasada visual en el webxdc real para ajustar, si hiciera falta, el tamaño aparente o la densidad de nubes en pantalla pequeña.
