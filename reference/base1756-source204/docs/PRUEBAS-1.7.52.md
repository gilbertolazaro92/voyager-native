# VOYAGER 1.7.52 · Render estable y preset Original

## Comportamiento

- Los perfiles gráficos se devuelven como una misma referencia mientras no cambien las preferencias o el nivel adaptativo; al cambiar una opción, se genera un perfil nuevo.
- El render orbital reutiliza las filas del arco planetario cuando mantienen las mismas dimensiones, radio y posición. Los límites y la profundidad de cada fila conservan las fórmulas del render anterior.
- Los lienzos auxiliares del horizonte reutilizan sus contextos 2D después de redimensionarse.
- «Supremo» se muestra ahora como «Original», sin cambiar escala, cantidad de estrellas, partículas, capas o efectos visuales.

## Regresiones

Las pruebas comparan las filas del arco cacheado con el cálculo geométrico anterior, verifican la reutilización del perfil y del preset y conservan la regresión orbital de la estación F0.

No se reduce ni se omite ningún efecto con estos cambios; no se modifica la simulación o el contenido de la partida.
