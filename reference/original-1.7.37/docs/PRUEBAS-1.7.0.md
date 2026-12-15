# Pruebas · VOYAGER 1.7.0

## Alcance

Primera entrega de la serie 1.7: cielo con estrella propia del sistema, luminosidad visual por distancia orbital y tránsito de las lunas reales. No incluye aún nubes, animaciones de rotura ni música; están separadas en 1.7.1, 1.7.2 y 1.7.3.

## Decisiones preservadas

- La estrella K/G/A de la carta pasa al sistema local sin cambiar el cálculo térmico histórico.
- La zona habitable conserva el nivel de luz de referencia; el tramo interior se ilumina más y el exterior cae gradualmente hasta una luz casi nocturna.
- La luz sólo cambia la presentación: no altera temperaturas, superficies, vegetación, energía, clima ni dificultad.
- El planeta enseña sus lunas reales y sólo ellas. Se reutiliza el dibujo procedural del mismo cuerpo que usa el Atlas; no se genera un sprite lunar de reemplazo.
- Las lunas recorren un arco local asociado a la hora; su fase deriva según el sistema. Pueden verse de día y de noche, pero el resplandor diurno las atenúa. Un planeta sin lunas no recibe una luna genérica.
- Los guardados no incorporan campos nuevos; el sistema celeste se regenera de forma determinista desde la semilla.

## Verificación automatizada

- `npm run check`: sintaxis de los módulos JavaScript, correcto.
- `npm test`: todas las pruebas de humo pasan, incluidas las nuevas pruebas 1.7.0:
  - concordancia de tipo y color para K/G/A en todos los sistemas de una carta;
  - nivel normal en zona habitable, aumento interior y luz casi nocturna exterior;
  - tamaño aparente decreciente con distancia y mayor para la clase A que G;
  - luna sobre el horizonte en su arco, fuera de él bajo el horizonte;
  - planetas conectados sólo a sus propios cuerpos lunares y planeta sin luna sin sprite genérico;
  - render superficial y orbital sin excepciones en el lienzo de prueba.
- `npm run build`: XDC 1.7.0 construido correctamente.

## Prueba visual pendiente de motor real

En este entorno no está instalado Playwright/Chromium/WebKit; la validación disponible aquí es la compilación, la sintaxis y el lienzo simulado del conjunto de humo. Conviene hacer una pasada en el motor webxdc real para juzgar especialmente el contraste del mundo exterior lejano y el tamaño del disco estelar en la pantalla objetivo.
