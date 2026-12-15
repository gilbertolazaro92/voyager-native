# Pruebas · VOYAGER 1.7.5

## Diseño aprobado

- Umbral de baja luminosidad: `daylight ≤ 0,65`, usando el valor visual existente del sistema solar (1 es referencia normal).
- EVA puede activar manualmente la linterna también de día en esos cuerpos. El aspecto, alcance y control manual no cambian.
- Los focos ámbar actuales de Alondra se encienden automáticamente todo el tiempo durante la visita a un planeta tenue, incluido el vuelo y la órbita. El haz de superficie conserva el alcance físico existente y no ilumina el suelo cuando la nave está lejos.
- Se conserva el encendido nocturno de Alondra en mundos normales. No cambia clima, temperatura, ciclo horario, recursos ni mecánicas.

## Verificación

- `npm run check`: sintaxis correcta.
- `npm run build`: XDC 1.7.5 autocontenido construido.
- `npm test`: todas las pruebas pasan. Nuevos casos cubren el límite 0,65, disponibilidad diurna de la linterna, faros en vuelo/orbita y continuidad del comportamiento normal en mundos con luz de referencia.
- Se ajustaron las pruebas antiguas para fijar `daylight=1` en sus fixtures de «mundo normal», separando la regresión anterior de los casos nuevos de baja luminosidad.

La revisión visual en navegador sigue pendiente: Playwright/Chromium no está instalado. Los faros reutilizan exactamente las texturas, colores y forma de haz existentes.
