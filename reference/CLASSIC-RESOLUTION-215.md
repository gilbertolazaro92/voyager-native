# Escala y adaptación del mundo clásico215

> Contrato técnico de la implementación indicada, conservado por sus reglas e invariantes. Estado global y pendientes vigentes: [reporte216](../ESTADO-IMPLEMENTACION-Y-CONTINUIDAD-216.md). Las listas de QA y pendientes originales se consultan en Git `ronda-216:reference/CLASSIC-RESOLUTION-215.md`, no son instrucciones de ejecución sobre HEAD.

## Consumidor real / frontera

Completa otro bloque51 en App clásico, reutilizando **sin modificar** `JourneyWorldTargetGL`, `JourneyRenderSettings`, `JourneyRenderPlan` y `JourneyAdaptive`212. Nuevo `ClassicPresentation` sólo reúne preferencias, información visible y coste transitorio. Frontend carga el mismo perfil global `render-presentation.txt` de Host212, fuera de Config/Native/Journey. No recarga externa en caliente ni esquema nuevo de partidas. No selectorSDL, backend distinto ni nuevo renderizador: continúa SDL2/OpenGL1.4.

`App::render` abre el target únicamente alrededor del `drawWorld` original; termina/composita antes de HUD, texto, interfaz y modales. Vacía batches y restablece viewport/cache de Painter tras el compositor, evitando que glBindTexture externo invalide el caché de textura. Escala real de raster50..400%, pasos25, sin cambiar cámara, layout, zoom, hitboxes ni ventana. El HUD conserva **la resolución interna elegida** (480×272,800×450,960×540), sin la escala adicional del mundo. El presentador final/backbuffer-copy214 sigue escalando el frame completo a la ventana exactamente como antes: «HUD nativo» no promete HUD a resolución física cuando se eligió una interna menor.

100% por defecto pasa por el bypass212: cero consultasEXT, cero FBO/texturas opcionales, ningún reloj adaptativo si está OFF. La ruta App de producción aplica siempre la resolución interna; un Painter de arnés sin frame interno permanece directo. Portada/intro nunca pasan por este target. Snapshot, drawWorld/background/worldDraw, stepGame/STEP, installPlanet y codecs siguen literales214; la captura de guardado conserva su dibujo nativo anterior, no hereda la escala.

## Recursos y fallback

Se hereda el contrato212: FBO EXT opcional, funciones resueltas con SDL, MAX_TEXTURE_SIZE, texturas POT y tope16Mtexels RGBA/64MiB, hasta128MiB transitorios al reemplazar. No shaders, depth ni requisito FBO core. FaltaEXT, límiteGPU o fallo de asignación/completitud producen fallback nativo y estado visible; se memoiza POT fallido y se permite reintento explícito. No replay de dibujo/modelo. El target se retira en `Painter::destroyFrame` antes de destruir el contextoGL; RAII restaura binding incluso por excepción. Preset/efectos y escala son preferencias independientes.

Cambiar raster puede dejar píxeles idénticos cuando el pixel art y nearest coinciden en una cuadrícula entera. No se exige que todo porcentaje cambie la imagen: se comprueban dimensiones reales, FBO/composición efectivos y diferencias visibles en la matriz, además de máscara positiva del HUD. En el fixture observado,960×540→480×270 puede ser exacto por esa alineación; no es un escalado ficticio.

## Adaptación / feedback

OFF de fábrica; ON usa techo manual y piso50%, política212 literal:60 muestras de calentamiento, ventanas30, dos ventanas sobre1.2×presupuesto para bajar25 puntos, seis bajo0.72× para subir, cooldown60. Historial fijo sin heap, efectivo transitorio no persistido. Objetivo del límite de presentación30/45/60; ilimitado usa presupuesto60 sin limitar FPS.

El bucle principal mide CPU desde antes de render hasta después de `ink.present` (incluye copia final), suma espera de Swap y envía feedback explícito. No mide GPUtime ni garantiza mejoraFPS. `App::presented215` excluye foco perdido, cierre, portada/intro, pausa, ayuda, ajustes, mochila, libro, retorno/rescate, catálogo y diagnóstico environmentOnly. El llamador excluye además framebudget/probe/congelaciónQA; política212 descarta stalls>500ms. Ni adaptación ni renders extra avanzan modelo, RNG o reloj del juego.

## Ajustes / persistencia

F2 → Gráficos → Render mundo, también en portada para configurar el juego. Graphics12 se añade al final del orden, en la zona libre326,209,132,12; conserva los controles/hitboxes214 y Tab zoom→resolución→FPS→portada→efectos. Rendering:1escala,2adaptativa,5reset,6retry,0volver; dimensiones/estado no son controles. Volver retorna a Graphics con foco12. Teclado/ratón/mando, foco y modal siguen el enrutamiento existente. ES/EN; muestra dimensiones efectivas y fallback. Sin mundo renderizado aún indica que el raster estará disponible al entrar.

Archivo global212 `VOYAGER_RENDER_PRESENTATION 1`, limitado4KiB y escritura atómica. Fallo de escritura mantiene sesión y disco anterior, muestra estado y terminal `RENDER_PREFS_ERROR`. Diagnóstico puede cambiar memoria pero no escribe. Reset100/OFF retira recursos en el siguiente render; retry reintenta recursos sin modificar preferencias ni partidas. La adaptación efectiva no se guarda.

## Evidencia y alcance vigente

Evidencia histórica de esta implementación: `cierres/RONDA-215.md` y QA preservada cuando esté disponible. El contrato no sustituye los resultados ejecutados ni certifica hardware físico. No repetir cierres ni sus runners pre-cierre sobre el árbol actual. Estado acumulado hasta216 y exclusiones: reporte principal.
