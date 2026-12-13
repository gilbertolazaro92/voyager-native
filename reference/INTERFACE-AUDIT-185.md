# Auditoría transversal de interfaz — 185

Base de referencia: original1.7.50 verificado contra el inventario145. Fuentes nativas0.185.0. Esto es un inventario de consumidores y límites, **no una certificación de paridad global**, ni un porcentaje de avance. El juego normal arranca desde App/Frontend y publica una solicitud a un Host completo; el laboratorio antiguo sigue accesible, no se elimina para aparentar que su interfaz ya no existe.

## Entrada y alcance de esta ronda

| Familia | Consumidor real / estado comprobado |
|---|---|
| Portada y Jugar | `Frontend::title/rect`: consola dinámica `consoleLayout` original, siete acciones nativas de raíz y seis de Jugar. Reemplaza el menú de seis filas rasterizado con una séptima dibujada aparte. Geometría compartida por dibujo/ratón. Orden y activación anteriores intactos. |
| Arte editorial | `titleSky`, `logo`, tarjetas Alondra/señal existentes del paquete. Conservados, sin regenerar assets. **No** se ha portado de nuevo `horizon/drawBody`1750, ni se afirma igualdad de toda la portada. |
| Ranuras normales | `FullSlots/FullConfirm`: esmalte y teclas originales, seis ranuras reales, detalle/diagnóstico acotado por palabras y glifos, textos de formulario ES/EN. Metadatos y errores del backend conservan su idioma de origen; no se reinterpretan. Cancelar predeterminado, no reemplazo de ocupadas/corruptas y publicación única idénticos119. |
| Diagnósticos | `Pending`: máximo diez filas, incluso para palabras muy largas, sin invadir Volver. El texto en disco/modelo no se recorta ni modifica. |
| Ajustes | Tres páginas nativas existentes; botones y estados largos acotados por glifos, identidad vigente, sin el rótulo genérico obsoleto «otros efectos pendientes». Conserva nueve canales, prueba de viento, calidad, zoom, resolución interna y FPS. **AdaptaciónPC**, no CSS idéntico. |
| Entrada/salida | App real SDL: teclado, ratón, mando virtual, foco, redimensionado, acciones experimentales, creación/cancelación y solicitud secuencial. La regresión119 recorre creación → Host → órbita física → F5 → Continuar → Cargar → Native antiguo y rechazo por cambio de fuente. |

Los colores, piezas `actionKey` sin valor/off/pressed y símbolos se comparan con ejecución original. No se añaden opcionesWeb sin consumidor: tripulación multijugador, controles táctiles y preferenciasPortal no aparecen como falsas funciones disponibles. La señal editorial ya existente **no habilita** fortalezas/oleadas/F0.

## Expediciones: consumidores ya compuestos, no repetir como pendientes

Inventario172; comercio173; ingeniería174; gestor175; pausa176; cuadernos177; carta/LR178; navegación179; interiores180; replanteo181; consola/rutas182; nombres/bioma/muestras/herramienta183; exposición/ayudas/avisos184. Sus pruebas históricas siguen en el proyecto. Esta ronda ejecuta la regresiónSDL184 con sólo identidad adaptada; **no** atribuye a185 una reejecución de todas las suites172–183.

## Pendientes reales antes de declarar terminada la interfaz

1. **App clásico en modo Game:** `App::render` conserva bandas técnicas, su propio HUD, pausa, mochila, cuaderno, recuperación y carta/consulta heredados. No usa automáticamente `JourneyHUD/Panel`. El hecho de que el modo normal vaya al Host no acredita estas vistas. Revisar/portar sin retirar el acceso experimental y sin crear un segundo dueño de inventario.
2. **Ayuda y páginas secundarias de entrada:** `Page::Controls`, créditos, apertura/intro y transferencia/ranurasNative conservan recursos/composición previos.185 verifica su acceso y capturas, no igualdad de contenido con1750 ni vigencia de todas las instrucciones. `PCGuide` del App jugable es otro consumidor distinto. La selección experimental de origen sigue con su formulario anterior.
3. **Funciones de presentación aún no integradas:** ajustesPortal/reducción de movimiento y alternativa semánticaDOM no se portan como botones inertes. Requieren decidir el equivalentePC y probar un consumidor real; no son ajustes existentes simplemente ocultos.
4. **Exploración del HUD:** no inventar porcentajes, descubrimientos o persistencia por una tarea visual. Verificar qué datos reales existen antes de trasladar el indicador original; diferenciar ausencia de modelo de ausencia de dibujo.
5. **Comprobación integrada final:** recorrido de menús y paneles presentes con inventario real y partidas antiguas, dos tamaños de ventana y conflictos de foco/modal. Las capturas y pruebas por módulo no sustituyen esta revisión.

## Evidencia y límites

Oráculo nuevo ejecuta `consoleLayout`, `actionKey`, `words` y `shorten` originales:1599 casos (150 disposiciones,63 textos y1386 teclas). La adaptación nativa conserva sus IDs/acciones y sólo usa el subconjunto sin valores/estados off/pressed. No se comparan capturas globalesWeb conOpenGL.

El test histórico de ajustes se ejecuta sin editar sus aserciones, con vectores originales1750 frescos en scratch: los golden1.6.7 antiguos no están locales y **no** se atribuye a esta ejecución su restauración o comparación. Incluye muestra original de viento41895floats, mixer y zoom. Los fuentes originales consumidos se cotejan por SHA con145. Se protege el cuerpo completo de acciones, eventos y almacenamiento de Frontend y los controles/valores de SettingsUI contra184, además de todos los dueños y assets. Sólo cambian composición y rectángulos de la portada; no se altera `main.cpp`.

Después de completar la interfaz corresponde diagnosticar el informe del juego principal169 enEM250 (<10FPS). Aún no hay causa identificada ni mejora medida; Mesa/Xvfb no certifica ese hardware. No se ejecutan i686/sanitizadores por un cambio sólo de presentación, ni se distribuye un jugable nuevo por compilar un arnésApp.
