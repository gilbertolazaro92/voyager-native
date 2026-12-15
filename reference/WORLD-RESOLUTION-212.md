# Mundo a resolución interna independiente — ronda212

> Contrato técnico de la implementación indicada, conservado por sus reglas e invariantes. Estado global y pendientes vigentes: [reporte216](../ESTADO-IMPLEMENTACION-Y-CONTINUIDAD-216.md). Las listas de QA y pendientes originales se consultan en Git `ronda-216:reference/WORLD-RESOLUTION-212.md`, no son instrucciones de ejecución sobre HEAD.

## Alcance e integración
Pausa → Ajustes → Gráficos → Resolución y adaptativa, en JourneyHost y en el Host abierto desde JourneyManager. Escala manual50–400%, pasos25; adaptativa **NO** por defecto y escala100. A100 no se consulta extensión/límiteGL ni se crea FBO/textura ni reloj de adaptación. Recursos opcionales previos se retiran al volver a100. La rutaApp clásica/portada NO recibe estas opciones; se conserva OpenGL, sin selectorSDL.

No es zoom, tamaño de ventana ni una cuarta resolución: el mundo completo se rasteriza en otro target, se compone con vecino más próximo y **después** se dibujan HUD, radar, textos/modalesUI en resolución drawable nativa. Las tres resoluciones203 y sus IDs, transformación de ratón/cámara y lógica de simulación permanecen intactos. Los textos que pertenecen al mundo sí escalan. Se vacían los batches antes de cambiar de target.

## Recursos GL1.4 y fallback
Sólo extensiónGL_EXT_framebuffer_object comprobada y sus cinco procedimientos cargados conSDL_GL_GetProcAddress. No se asume que sea core1.4 ni que GMA950 la tenga. TexturasRGBA/POT; límiteGL consultado una vez, 16Mtexels/64MiB máximo por textura, hasta128MiB transitorios al reemplazar. No incluye otros recursos del juego. Sin depth/stencil/shaders/GPUtimers. Plan puro conserva aspecto salvo redondeo entero y limita por hardware/memoria; no acepta menos50%, ni menos100% para peticiones≥100. La página muestra dimensiones efectivas y estado NATIVA/ESCALADA/LIMITADA GPU/SIN FBO EXT/FALLO RECURSOS/LIMITE GPU.

Creación staged: no se publica hasta framebuffer completo, se restauran framebuffer y binding de textura anteriores y se retiran recursos nuevos si falla. Sin extensión/plan viable/recursos, se dibuja nativo **una sola vez**; no replay de callbacks/modelo. Se memoriza tamañoPOT fallido para evitar tormenta de allocations; cambiar preferencias o Reintentar escala permite recuperación. No se fuerza un fallo mediante flags de producción: las tres inyecciones de fallo son argumentos explícitos del arnés al helper privado. El RAII restaura el framebuffer también al salir por excepción; el compositor restaura atributos/matrices/viewport. Host restablece su viewport/proyección nativos antes del HUD. Los objetosGL deben morir antes del contexto como el resto de recursosHost.

## Adaptación opt-in y presupuesto
Control fijo sin heap/historial creciente. Techo = escala manual; piso50; cambios25. Sólo observa feedback explícito postSwap: tiempoCPU de drawHost + esperaSwap, **no** simulación, espera del limitador ni GPUtime. No garantiza FPS físicos ni aceleración global. Presupuesto1000/capms; ilimitado usa objetivo60 sólo para adaptación y no añade límite. Calentamiento60muestras, ventanas30; dos ventanas por encima1.2×presupuesto bajan, seis por debajo.72×suben; cooldown60. Cambio de techo reinicia y de cap limpia ventana. Se ignoran foco ausente, pausa, panel, cierre, QA frames/probe y stalls>500ms. La escala efectiva no se persiste. Si el driver no permite target, seguirá fallbacknativo: bajar una preferencia no fabrica soporte.

Preferencias separadas `render-presentation.txt`, cabecera `VOYAGER_RENDER_PRESENTATION 1`, máximo4096B, enteros conocidos y rango validado. Guarda con atomicWrite existente; falloIO mantiene ajuste de sesión y archivo anterior con aviso visible/terminal. No modifica Config, formatosNative/Journey ni archivos de partida. Reset restaura100/adaptativaOFF. Guardar F5 sólo persiste el mundo normal, no la escala efectiva.

## Evidencia y alcance vigente

Evidencia histórica de esta implementación: `cierres/RONDA-212.md` y QA preservada cuando esté disponible. El contrato no sustituye los resultados ejecutados ni certifica hardware físico. No repetir cierres ni sus runners pre-cierre sobre el árbol actual. Estado acumulado hasta216 y exclusiones: reporte principal.
