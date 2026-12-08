#091 — Autoguardado del mismo Journey

## Frontera de autoridad

JourneyHost usa JourneyAutosave, un planificador sin mundos, inventarios, rutas,
tokens ni IO. Cuando corresponde solicita `JourneyScene::automaticCheckpoint`.
Esta operación usa exactamente `JourneyController::checkpoint`: mismo dueño,
revisión exacta y único `journey.vyjourney`. No hay segundo fichero de recursos,
thread de guardado, clon de estado en el planificador ni modificación de codecs.
Journey1/Journey2 y Native1–29 permanecen intactos.

## Disparadores

- Transición real a pausa (Escape, Start o botón de ratón).
- Pérdida de foco/minimización, diferida al siguiente frame del host: el manejador
  de eventos SDL no escribe. Varias notificaciones se agrupan.
- Al alcanzar30segundos de frames con cambios pendientes, esperar al menos0,5s
  continuos sin controles activos. Mientras se mantiene un eje/botón se difiere
  el guardado, sin cortar una orden de vuelo sostenida. No hay límite máximo de
  antigüedad si nunca se sueltan los controles; F5 sigue disponible.

Sólo se escriben cambios pendientes. Pausa/foco perdidos no provocan escrituras
repetidas. Se usa dt válido del host (0<dt<=1), no reloj de pared ni recuperación
de tiempo tras una suspensión. Dibujar/redimensionar no inicia IO.

El guardado revoca tickets/entrada antes de escribir y requiere soltar controles
antes de continuar. No altera la física ni el tiempo guardado. Modales efímeros
siguen sujetos al comportamiento preexistente de sus codecs al reanudar.

## Fallos y decisiones explícitas

El planificador se inhibe ANTES de solicitar IO. Un guardado confirmado lo rearma,
incluido F5 o una frontera de fase ya persistida. Error, publicación incierta o
recuperación por lectura no lo rearman: hay que confirmar guardado manualmente.
No hay reintentos automáticos, recarga implícita ni sobrescritura con token viejo.

La escena rechaza autoguardado si no hay cambios, está bloqueada o se está
confirmando descarte. El host también lo impide durante el diálogo de cierre.
Guardar al pausar no vuelve invisible el error de disco: se muestra el motivo y
se conserva dirty/blocked. Una publicación postsync incierta conserva el nuevo
estado completo y pide confirmación; leerlo no equivale a fsync confirmado.

F5 mantiene el camino manual de reintento. El cierre con cambios sigue ofreciendo
guardar/cancelar/descartar; el autoguardado no reemplaza esa decisión.

## Validación por riesgo, no matriz histórica global

-563checks CPU en64 e i686 normales: planificador y snapshots reales Flight y
 Return/Journey2; cinco fallos prepublicación, incertidumbre postsync, revisión
 obsoleta, corrupción, descarte y revocación de tickets. No recorrer otra vez
 toda la física ni todos los formatos históricos.
-449checks CPU sanitizado64, subconjunto con snapshot Return y dos fallos
 prepublicación más los controles de publicación/conflicto/corrupción/descarte.
 LSan activo en CPU.
-123checks SDL/OpenGL1.4 en64 normal y sanitizado: teclado/ratón/mando virtual,
 pausa/foco/minimización, intervalo diferido, redraw sin IO, reintento F5 y cierre
 con descarte real. LSan desactivado sólo para dependencias gráficas externas.
-817checks del planificador aislado en32 sanitizado, LSan activo. No son pruebas
 sanitizadas del codec ni de IO completo.
-El subconjunto IO sanitizado32 compiló pero superó240s: INCOMPLETO, sin PASS ni
 LSan final limpio. No se repitió ampliando el tiempo. Su fixture/traceback se
 conservan, independientemente del timeout900s de090, que sigue sin resolver.

El runner registra duración y resultado de cada proceso antes de comprobarlo.
La extracción del ZIP verifica el subconjunto CPU focalizado. No se compila la
App/juego, no se corre la batería histórica completa y no hay jugable nuevo.
No se cambia la economía, renderizador, audio ni recorrido físico; las pruebas
nuevas incluyen la regresión de F5, descarte/cierre, tickets y pause/resume
precisamente porque son consumidores afectados.

## Límites

Guardado síncrono: puede producir una pausa de IO; no se ha medido en Atom/GMA950
ni certificado su latencia. Un cierre forzado antes del siguiente autoguardado
puede perder cambios no guardados. No añade historial/backup rotativo ni garantiza
resistencia a todos los fallos físicos/agotamiento de memoria. Sigue el contrato
preexistente de fichero único; no modifica partidas normales ni importa recursos
a ellas. El último jugable086 no incorpora087–091.
