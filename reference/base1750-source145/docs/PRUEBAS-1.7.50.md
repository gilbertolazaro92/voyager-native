# VOYAGER 1.7.50 · Silueta F0 tras volver a la órbita

## Cambio funcional

La silueta orbital de F0 se decide a partir del cuerpo planetario que está activo en el render de espacio, no sólo de un indicador capturado al crear el renderer. Así se muestra de nuevo al regresar a la órbita tras salir o ser expulsado de la estación. Los cuerpos que no son planetas fortaleza no dibujan la silueta.

## Regresión

La prueba orbital confirma que un cuerpo fortaleza activo reactiva la silueta aunque el indicador previo del renderer sea falso, y que un cuerpo normal la mantiene oculta.

Comandos: `npm run build`, `npm run check`, `npm test`.
