# Diagnóstico gráfico208 — contrato de métricas Host

> Contrato técnico de la implementación indicada, conservado por sus reglas e invariantes. Estado global y pendientes vigentes: [reporte216](../ESTADO-IMPLEMENTACION-Y-CONTINUIDAD-216.md). Las listas de QA y pendientes originales se consultan en Git `ronda-216:reference/GRAPHICS-DIAGNOSTICS-208.md`, no son instrucciones de ejecución sobre HEAD.

## Uso real en el Host
Activación optativa desde la terminalLinux que ejecuta el lanzador:

```sh
VOYAGER_DIAGNOSTICS=1 ./jugar.sh
```

Sólo el valor exacto1 activa el diagnóstico; por defecto permanece apagado. Se aplica al Host de expedición, tanto si entra desde el gestor como mediante opcionesJourney. No instrumenta la portada ni Appclásico. No añade consola, aviso, leyenda, atajo de teclado o HUD al juego, no guarda preferencia yno modifica configuración/partidas. Informa cada240 llamadasdraw completadas yuna última ventana parcial al destruir elHost. Los procesos sin render no reciben un informe de FPS ficticio.

API nativa de desarrollo: `host.diagnostics208().start()`, `.pause()`, `.disable()`, `.reset()`, `.snapshot()` y `.report(ostream)`. Pausar conserva muestras; reset limpia anillos/contadores sin modificar el estado enabled/paused. Snapshot es una copia independiente yno escribe disco. Guardas empezadas antes de reset/pause/restart no insertan muestras atrasadas; las llamadas que salen por excepción no se cuentan como completadas.

## Métricas y coste
Seis temporizadores independientes, cada uno con240 doubles recientes: actualización completaHost, envío de render, fondo, terreno, vegetación e iluminación. Percentiles p50/p95/p99 nearest-rank, media ymáximo sobre la ventana; total acumulado por temporizador. Incluye actualizaciónHost (entradas, escena yeventual IO), NO afirma aislar el paso mecánico fijo de simulación. Los tiempos de render son CPU de envío, sin introducir glFinish ni esperas GPU. No son GPU ni FPS físicos yno sustituyen el contadorFPS trasSwap ya existente.

Contadores reales expuestos por los consumidores: batches/quads, páginas/campos/construcciones/invalidaciones del caché nativo de terreno, aciertos/construcciones del contexto de biomas yfilas del cielo, candidatos/total deárboles/plantas ydimensiones/píxeles drawable. LógicoUI960×540 ymundo674×445 se distinguen del framebuffer real. Vegetación se marca actual sólo si se dibujó esa ruta; en otras fases no recicla candidatos deotroplaneta. Construcciones/invalidaciones pueden conservar acumulados de un caché anterior: sus nombres no implican coste exclusivo del frameactual. No se inventan contadores hit/miss deStrata: el nativo no los publica.

ObjetoCPU64:11816bytes porHost, memoria fija; no asignaciones deheap enrecord/Scope/snapshot. Scope apagado no consulta steady_clock, acumula ni imprime; sólo comprueba estado yfrontera de excepción. Ordenar240valores se hace alconsultar/informar, no alinsertar muestras. Informar en terminal tiene coste optativo yseñal explícita; fallos de salida no deben romper el juego. Sin calidadadaptativa oculta, cuantización, saltos de simulación ni cambios GL.

## Evidencia y alcance vigente

Evidencia histórica de esta implementación: `cierres/RONDA-208.md` y QA preservada cuando esté disponible. El contrato no sustituye los resultados ejecutados ni certifica hardware físico. No repetir cierres ni sus runners pre-cierre sobre el árbol actual. Estado acumulado hasta216 y exclusiones: reporte principal.
