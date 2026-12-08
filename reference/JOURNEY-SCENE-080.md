# Contrato 080 — adaptador PC y panel de expedición (sin activar)

**PREPARED / UNCOMPILED / NOT_APP.** Estas son decisiones y contratos de las fuentes, no resultados C++. Sigue vigente «No compiles». El módulo es el consumidor inmediato de JourneyController079 y la frontera prevista para un futuro host SDL/OpenGL1.4; App no lo instancia.

## Autoridad y flujo

- `JourneyScene::create` y `resume` delegan en079. Scene posee un único `unique_ptr<JourneyController>`; no almacena otro Journey, token, inventario ni fichero de partida.
- El getter controller es sólo const. Las vistas y comandos de pintura son copias de presentación, nunca autoridad ni snapshots restaurables.
- `Session::departureReady()` observa exactamente las condiciones de salida completa sin consumir. No serializa Session cada frame, no altera `takeDeparture`, persistencia ni recursos. El consumidor real sigue revalidando en la transacción existente.
- `JourneyController::releaseInput()` expone únicamente la barrera ya existente. No cambia foco/pausa ni estado económico. Generaciones efímeras, no autenticación/antirollback.

## Obligaciones del futuro host (NO implementadas en App)

1. Un hilo. Crear/reanudar explícitamente, sin fallback destructivo a Native. Tratar errores de esas fábricas y validación.
2. Capturar niveles de teclas y puntero y un `pc::Snapshot` normalizado W3C (17 botones, 4 ejes), no ordinales SDL. Dispositivo ausente = -1 y botones/ejes a cero. No importar snapshots serializados de sesiones anteriores.
3. En cada frame, obtener `panel()`, conservar su Stamp, enviar UNA muestra actual con ese Stamp, y volver a proyectar antes de pintar. Las activaciones externas también necesitan el Stamp recién mostrado. Nunca retaguear trabajo antiguo con un Stamp nuevo para evitar su rechazo.
4. `focus`, `pause`, `resize` son eventos de host. Nunca acumular el tiempo de pausa/UI/falta de foco para simularlo al volver. dt válido: finito, mayor que0 y menor o igual a1 segundo; el host debe limitar sus pasos reales. No hay scheduler ni garantía de FPS.
5. Dibujar mundo sólo en área lógica x<674. Aplicar `layout.scale/offset` de forma idéntica al mundo/panel/hit-test. La lista `paint()` contiene rellenos RGBA y texto, no operaciones GL; recortar cada texto a su Rect y usar una fuente disponible. No asumir que esto valida legibilidad a320x180.
6. Consumir y mostrar `Outcome.result`: mensajes, rechazos, importes y resultado de prensa. No convertir `Kind::Interface` en «compra aplicada»: comprobar Code/result.published y avisos de durabilidad. Errores de validación/revisión agotada pueden propagarse; detener/recrear el host de forma explícita, nunca reconstruir economía automáticamente.

## Entrada preparada

| Mundo | Teclado semántico | Ratón en mundo | Mando W3C |
|---|---|---|---|
| EjeX/Y | left/right/up/down | sin apuntado nuevo | ejes0/1 + D-pad |
| Primaria | primary | izquierdo | A/0 |
| Contexto | context | derecho | X/2 |
| Panel | tab | seleccionar fila | Back/8 |
| Pausa | pause | fila | Start/9 |
| Guardar | save | fila | Y/3 |
| Elegir en panel | enter o primary | izquierdo | A/0 |

Estos son campos semánticos, NO scancodes ni eventos SDL conectados. El host elegirá las teclas físicas y documentará su ayuda. No añade minería, apuntado de herramientas, cursor de combate ni equivalencia total con los controles históricos de App. No modifica pc_controls.hpp ni usa `Controls::thrust` para sustituir la física de vuelo073; la normalización llega al controlador079 ya existente.

## Tickets y exclusión UI/mundo

- Cada tick o activación con ticket vigente consume la revisión antes de actuar, incluso si una fila está deshabilitada. Ticket obsoleto se rechaza sin consumir el nuevo. Muestra malformada se rechaza antes de mutación; no es test C++ de ausencia de UB.
- Generación079 + revisión080 acotan el ticket a ese dueño/contexto/proyección. No hay wrap deliberado ni ledger persistente; no equivalen a autorización remota.
- Inicio, foco, pausa, hotplug/reemplazo/desconexión, resize, cambio panel/mundo, acción UI, guardado/recuperación y fronteras exigen liberación. Todos los botones y los cuatro ejes participan, incluso controles no usados. Un neutral de rearme no debe avanzar el mundo.
- Orden: validación/ticket → dispositivo/liberación → confirmación exclusiva → pausa → cambio de contexto → guardar → captura de ratónUI → navegación de panel → gameplay. Sólo un camino de acción por muestra.
- Clics en filas deshabilitadas, relleno o espacio vacío del panel consumen la muestra, revocan entrada y exigen soltar antes de arrastrar al mundo. No hay click-through ni tecla primaria simultánea de gameplay en ese camino.
- Panel con foco y diálogo detienen simulación; mero hover no roba teclado. No hay recuperación de dt omitido. Hit-test medio abierto y misma paginación de10 filas que pintura.

## Persistencia, acciones y descarte

Panel muestra dirty/blocked/Confirmed/Uncertain/Unknown sin inventar confirmación de disco. Los valores no disponibles de salud/escudo/créditos se presentan como desconocidos, no como recursos gastables.

Guardar y reintentar usan checkpoint079 sobre el resultado local vigente: no repiten economía. Recargar sin descarte se ofrece sólo limpio/no bloqueado. Descartar requiere abrir diálogo distinto, una nueva liberación y confirmación explícita; **cancelar es la selección inicial**. Mientras hay diálogo, los atajos de guardar/pausa no sustituyen silenciosamente su decisión. Si la recuperación falla conserva al dueño previo y su bloqueo; cancelar no lee ni cambia archivos.

Ofertas de viaje se derivan sólo de presencia orbital real; Native24 no recibe destino ficticio. Fronteras deshabilitadas mientras dirty; sin auto-checkpoint ni aceptación automática de llegada/salida. Los servicios se ofrecen desde el modal real y se despachan por acciones tipadas. Son ofertas consultivas: cercanía, página, precio, stock, cooldown y permiso se revalidan en el modelo. Una fila habilitada NO promete éxito comercial. No se amplían formatos ni se cargan recursos desde la historia retenida para pagar servicios.

## Pruebas y límites

`tests/journey80_tests.cpp` y target Makefile preparados, NO ejecutados: geometría/tickets, neutral/foco/pausa/mando, capturaUI, save/retry/fallos, confirmación/cancelación/corrupción, versiones24–29, vuelo/tránsito/llegada/servicios/salida/visita repetida/reinicio. Las aserciones y su cadena CPU_PASS son intenciones, no evidencia de comportamiento.

Validación disponible en esta ronda: hashes/allowlist/fragmentos/includes/balance léxico/AST Python y cierre común Python sobre árboles falsos. Nada de compilación/link/syntax-only, ejecución nativa, sanitizadores, IO de juego, SDL/GL real o mando físico. QA acumulada075–080 y regresiones afectadas070–074 siguen siendo puerta previa a activar App. No se afirma rollback global de frame, rendimiento Atom/GMA950, render/audio, nuevas rutas, regreso estación→planeta, autosave ni juego completo.
