# Entrada PC — ronda035

## Contrato y autoridad

**Sólo mouse, teclado y mando para PC. El usuario excluyó expresamente los controles táctiles: no son deuda ni una limitación pendiente del port.** Política permanente en `USER-REQUIREMENTS.md` y `PLAN-1x1-1.6.7.md`. No se ejecuta JavaScript en el juego.

Autoridades sin modificar: `standard_pad.js`, caminos no táctiles de `controls.js`, `GameScene.padToolPoint/updateTool/updatePause`, `pack_ops.js`. `tools/export_pc_controls.cjs` ejecuta los dos primeros y aísla el método real de cursor; no reescribe sus ecuaciones como supuesto oráculo. Sustituye solamente el import de pintura táctil, que estos caminos no usan. Hashes y huella del corpus: `pc-controls-1.6.7/report.json`.

## Integración

- `src/pc_controls.hpp`: modelo puro,17posiciones W3C y4ejes; actividad y no mera conexión selecciona fuente. Clamp/NaN, bordes, neutralización individual al transicionar, dispositivo estable, repetición de menú inmediata/.38/.15s.
- `src/sdl_pad.hpp`: único propietario de handles SDL_GameController, enumeración inicial, eventos de alta/baja sin duplicación, cierre real. Traduce explícitamente los ordinales SDL a posiciones W3C; gatillos por ejes con umbral estricto>.55. No adivina mapas para joysticks sin mappingSDL. El usuario puede usar `SDL_GAMECONTROLLERCONFIG` para mappings adicionales.
- `src/main.cpp`: un muestreo de acciones por paso fijo; las barreras sólo leen estado para exigir suelta y los eventos raw no duplican acciones. Foco/modal/carga/nueva partida piden soltar sólo botones/ejes que estaban sostenidos. Tras recuperar foco se vuelve a neutralizar en el primer muestreo visible: SDL puede ocultar el estado físico mientras la ventana está en segundo plano. No se convierte un botón pad en actividad de teclado real. Pérdida del mando activo pausa el mundo o cancela movimiento pendiente de mochila; no borra stock. Se conservan controles de teclado/ratón. Se ignoran eventos de dedo/ratón sintético de SDL, sin implementar otra plataforma de entrada.
- Stick izquierdo/cruceta: caminar; cruceta arriba jet inmediato, arriba+abajo cancelan. Stick arriba exige.5s con umbrales de armado>.28 y suelta<=.18; se aplica sólo la fracción del paso posterior al umbral, al mismo Player y combustible existentes.
- Stick derecho: mira relativa a EVA, velocidad76 y zona muerta.22 originales, límites[-62,62]×[-65,57], inicio facing×17/5; zoom sólo proyecta. RT usa la herramienta existente: tiempos, capacidad, rendimiento, bloqueo de gesto y prioridades existentes, incluida asistencia `snap` desde aire y dentro del alcance. No se añade disparo.

| Contexto | Mando estándar |
|---|---|
| EVA | A salto, X acceso/cancelación Alondra, RT herramienta, R3 luz contextual, LB/RB zoom, View mochila, Start pausa |
| Cabina terrestre estable | L3 cuaderno, View mochila/bodega; mismas restricciones de acceso del teclado |
| Mochila/bodega | stick/cruceta selección, LB/RB EVA/bodega0/bodega1, LT/RT cantidad−/+, Y modo cantidad, X acciones, A ejecutar, B volver, View cerrar |
| Cuaderno | stick/cruceta, A ficha conocida, B ficha→índice→cerrar |
| Pausa | stick/cruceta, A elegir, B/Start continuar |
| Frontend/ajustes | stick/cruceta, A aceptar, B volver; confirmación sostenida de película conserva suelta/cancelación por foco |

**Adaptaciones explícitas, no paridad total:** L3 es un acceso PC nativo al cuaderno ya disponible conK; no se atribuye ese atajo al original. Pausa ofrece continuar/guardar/cargar/ajustes/**ayuda**/título: ayuda reemplaza el radar todavía inexistente. No se traslada la guía gráfica completa `pad_guide.js`, ni se afirma UI original exacta de pausa o glifos por fabricante. LT modo arma, Y mapa orbital y despegue no se atan a acciones ficticias. Los botones actúan sólo en los sistemas que ya existen.

## QA reproducible y límites

`node --experimental-vm-modules tools/export_pc_controls.cjs` regenera el corpus sin dependenciasNode externas. `tools/check-pc-controls.sh` compila y ejecuta el bloque03532/64 y la batería focal034 (necesita restaurar los corpus históricos indicados en WORKSPACE.md).

- CPU:12000pasos originales con desconexiones/cambio de dispositivo, teclado/ratón, sostenidos, deadzones, jet fraccionado, repetición, bordes y cursor. Además invariantes NaN, neutralización individual y `snap` opt-in/capacidad. Tolerancia doble2e−9;130974checks por arquitectura, PASS32/64.
- App/SDL: dispositivo virtualSDL real, no sólo invocaciones de callbacks; alta/deduplicación, movimiento, RT mina de verdad, pausa/slots/ajustes/ayuda, filtro de botones raw, foco, bloqueo sostenido, accesoX y animación completa, mochila/bancos, cuadernoA/B, pérdida y reconexiónA sostenido, hold de película.127checks/6frames por arquitectura, PASS32/64; resultado final en `qa/targeted35.log`.
- Estos ensayos usan Xvfb/Mesa y audio dummy. No prueban compatibilidad con todos los mandos físicos, rendimiento de la EM250, precisión gráfica integral ni todos los históricos de `tools/validate.sh`. No se promete migración de partidas; formato sigue15. Sin cambios en generación/recursos, física base o sonido.

Estado final, sanitizadores, regresiones y respaldo: `qa/internal-notes35.json`, `qa/closure35.json` al cierre. No interpretar la mera existencia de este contrato como QA completada: los logs y el acta son la evidencia.
