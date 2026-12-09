# VOYAGER 1.7.46 · Cofres seguros y guarnición triple

## Cambios

- Los cofres F0 generan dos pilas de materiales; ya no generan munición láser ni misiles del Alcaudón.
- Las pilas de munición que aún existían en el estado guardado se convierten en el material del cofre al abrirlo. La conversión se guarda inmediatamente, por lo que no reaparece al cerrar y volver a abrir.
- La superficie de las fortalezas mantiene una guarnición robusta que supera tres veces la población máxima de patrulla superficial de un planeta normal. La selección de patrullas de los planetas normales no cambia.
- Se conserva el comportamiento orbital de F0 y el progreso persistente al salir y reentrar a la fortaleza.

## Verificación

- `npm run build` genera `voyager.xdc` y el bundle versión 1.7.46.
- `npm run check` termina con `sintaxis correcta`.
- `npm test` termina con `TODAS LAS PRUEBAS PASARON`, incluyendo cofres nuevos, migración de botín antiguo, persistencia de lo no retirado, patrullas de superficie, silueta orbital y reentrada a F0.

No se modifican los planetas normales ni la tasa de canje de oro, que permanece en 1 oro por 1 CR.
