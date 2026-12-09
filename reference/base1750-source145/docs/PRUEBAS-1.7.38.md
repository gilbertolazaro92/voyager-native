# Pruebas 1.7.38 · Banco de pruebas F0

## Solicitud

- Eliminar del menú desarrollador la opción de picado ×1,5.
- Añadir una acción que cree una partida nueva y entre directamente en F0, comenzando en D0 (muelle seguro), según la elección del autor.
- La partida de prueba recibe todas las ramas EVA al máximo, los tres filtros, Alcaudón instalado con dotación completa, munición, combustible y créditos.

## Implementación

- Se quitó `minefast` de los interruptores del banco y de `applyBanco`; la progresión normal de minería del taller no cambia.
- El botón de pie **Nueva F0** inicia desde título una partida con semilla nueva, aplica `fortressTestFlags()` sólo en esa expedición y aborda F0 por la ruta interna de pruebas, sin pasar por la órbita o el bloqueo.
- La visita comienza en `D0` en etapa `walk`, lista para salir del muelle a los pasillos. La partida se mantiene como partida nueva; el modo no se guarda como preferencia.
- Los interruptores corrientes de mejoras siguen aplicándose sólo a la siguiente partida/carga normal; el escenario F0 no escribe esos interruptores al almacenamiento.

## Verificación

- `npm run build`: OK; generó `voyager.xdc` de 817,4 KB.
- `npm run check`: OK; sintaxis de todos los módulos correcta.
- `npm test`: OK; incluye regresión del modo Nueva F0, comprobando entrada a pie en D0, mejoras completas de EVA, equipo Alcaudón, filtros y cargador.
- `python3 -m py_compile test/estacion_fortaleza_web.py`: OK.
- La prueba visual automatizada no se ejecutó porque Playwright no está disponible. La versión web se dejó abierta en la vista previa para revisión manual.
