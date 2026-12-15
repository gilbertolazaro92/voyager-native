# Pruebas 1.7.11 · Perforación EVA

## Alcance acordado

- Compra permanente desde el taller EVA-01 de B-01.
- Nivel 1: ×1,25, coste 3 CR + 2 cobre.
- Nivel 2: ×1,5, coste 6 CR + 2 cobre + 1 hierro.
- Sólo cuentan minerales libres/no favoritos de la mochila EVA; la bodega queda excluida.
- Acelera sólo el picado de bloques y minerales. No altera árboles, plantas, drops ni economía.
- Reutiliza el arte existente del cargador.

## Verificación automatizada

- `npm run check` — sintaxis correcta.
- `npm run build` — XDC generado correctamente.
- `npm test` — `TODAS LAS PRUEBAS PASARON`.
- Pruebas específicas: multiplicadores 1 / 1,25 / 1,5; compatibilidad con el interruptor temporal de desarrollo sin apilar; costes y materiales por rango; rechazo por materiales faltantes o favoritos; compra sin débito parcial; persistencia de niveles; ramas de equipo y pruebas de regresión previas.
