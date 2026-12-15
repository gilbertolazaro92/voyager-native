# Pruebas · VOYAGER 1.7.3

## Alcance y decisiones

- Partitura procedural sintetizada con Web Audio, sin archivos musicales ni red.
- Estilo A orgánico (cuerdas, flauta, percusión/marimba): Pradera, Yermo ardiente, Regolito, Bosque templado y Volcánico.
- Estilo B sintético/atmosférico/cristalino: Yermo glacial, Desierto, Tundra, Cristalino y Yermo.
- Cambio de bioma: fundido cruzado de 3 segundos. Reproduce sólo al aire libre en superficie; se desvanece al entrar en cuevas/interiores, naves, vuelo, órbita o pausa.
- Usa el fader «Música» existente; viento, clima, fauna, ambientes y efectos siguen en sus buses y patrones actuales.

## Verificación automatizada

- `npm run check`: sintaxis correcta.
- `npm run build`: XDC autocontenido 1.7.3 construido.
- `npm test`: todas las pruebas pasan. Nuevas pruebas verifican las diez asignaciones A/B, el umbral determinista de frontera, el fundido cruzado de tres segundos, la generación de notas y que las pistas conectan al canal `music` dedicado.
- El ritmo no compensa fotogramas perdidos ni consume aleatoriedad del mundo.

La prueba se realizó con un AudioContext simulado. No hay una escucha manual disponible en este entorno (Playwright/Chromium/WebKit no está instalado); conviene validar el balance y timbre en el webxdc real con altavoces y auriculares.
