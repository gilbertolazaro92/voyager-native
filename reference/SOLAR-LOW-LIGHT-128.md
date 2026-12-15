#128 — luz solar y baja luminosidad1.7.37 integradas en JourneyHost

> Contrato técnico de la implementación indicada, conservado por sus reglas e invariantes. Estado global y pendientes vigentes: [reporte216](../ESTADO-IMPLEMENTACION-Y-CONTINUIDAD-216.md). Las listas de QA y pendientes originales se consultan en Git `ronda-216:reference/SOLAR-LOW-LIGHT-128.md`, no son instrucciones de ejecución sobre HEAD.

## Integración real

Nuevo `JourneySolarLight`: solarDaylight original en función de distancia y banda habitable, usa distancia del padre en lunas; factor visual1.65interior→1habitable→0.06exterior. Resuelve la identidad desde retainedMeta.origin del dueñoactual inicial o Return, NUNCA desde World.seed; caché acotada de un valor sin punteros World/State. Sin origen histórico conocido conserva factor1. No altera catálogo/temperatura/crecimiento/energía/economía ni resemilla mundo.

`JourneyHost` aplica exposición visual solar antes del tinte diurno/nocturno, sobre la imagen del mundo y no el HUD, desvanecida por spaceBlend y sin aplicarse en órbita. ImplementaciónOpenGL1.4screen/multiply con colores y alpha originales, sin shaders/FBO/texturas adicionales. Restauración de atributos/blend/scissor y transformación; recorte del mundo conserva panel y letterbox. Después del tinte se dibujan las máscaras emisivas existentes de lava y luces.

`JourneyLightingGL`: linterna consulta geometría/pecho y corteza original para priorizar cave→surfaceNight→lowLightSurface; umbraldaylight≤.65, nofinite=false. El casco conserva preferencia/controlesL/LB/ratón y fences existentes. Focos de nave independientes del casco: reglasworkLightTarget1.7.37 para maniobras nocturnas/rango80 y, en baja luz, también de día a cualquier altitud≥0; sin wash de superficie en órbita/pecio. Las carcasas usan el mismo objetivo, sin introducir actores ni recursos. Los predicados puros incluyen exclusiones de visita para estación/interior/aire/tránsito/regreso; el consumidor sólo se ejecuta en la rama planetaria real Flight o Return ya llegado, NO durante viaje/estación.


## Evidencia y alcance vigente

Evidencia histórica de esta implementación: `cierres/RONDA-128.md` y QA preservada cuando esté disponible. El contrato no sustituye los resultados ejecutados ni certifica hardware físico. No repetir cierres ni sus runners pre-cierre sobre el árbol actual. Estado acumulado hasta216 y exclusiones: reporte principal.
