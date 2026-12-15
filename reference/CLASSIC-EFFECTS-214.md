# Efectos independientes en App clásico214

> Contrato técnico de la implementación indicada, conservado por sus reglas e invariantes. Estado global y pendientes vigentes: [reporte216](../ESTADO-IMPLEMENTACION-Y-CONTINUIDAD-216.md). Las listas de QA y pendientes originales se consultan en Git `ronda-216:reference/CLASSIC-EFFECTS-214.md`, no son instrucciones de ejecución sobre HEAD.

## Frontera y consumidor real

Adaptación parcial del bloque51: reutiliza `JourneyGraphics210` sin modificarlo. Un perfil global por Frontend, cargado desde `graphics-effects.txt` junto a las preferencias de presentación. No se incorpora a Config, Native, Journey, snapshot ni codecs. Host y App leen/escriben el mismo esquema `VOYAGER_GRAPHICS_EFFECTS 1`; no hay sincronización externa en caliente. No selectorSDL ni cambio de renderizador: sigue SDL2/OpenGL1.4.

`App::background/worldDraw` consumen la Quality derivada de ese perfil: estrellas, nubes, capas de horizonte, variantes de atlas, halo solar, viento visual en nubes/vegetación. Dos booleanos controlan resplandor de lava y mezcla de las capas del horizonte. Con mezcla apagada sólo se elimina la interpolación del panorama: no la mezcla de bioma de terreno/cielo/clima.

Sin excepciones, los seis presets conservan los valores e imagen213. Se preservan peculiaridades nativas: App hereda `q.wind` (OFF en ultrabajo), no `canopyWind` heredado de Host; lava y mezcla del horizonte siguen ON incluso si otros campos históricos del preset son falsos. El primer ajuste de viento invierte el valor efectivo App, sin cambiar la política Host210.

## Meteorología: sólo techo de dibujo

PRESET envía literalmente `-1` al parámetro ya existente de `Field::draw`. Un valor explícito envía `q.maxParticles`. No modifica `Field::step`, count, intensidad, RNG, spawn, viento mecánico ni generación; no copia otro propietario meteorológico. La preferencia admite0..220 por compatibilidad210, pero el array real tiene160 entradas y el dibujo sigue limitado por count, intensidad y partículas vivas. No garantiza220 partículas ni aumenta la densidad simulada. Todas las nueve opciones son visuales, no calidad adaptativa ni ahorroFPS garantizado.

## Interfaz y persistencia

F2 → Gráficos → Efectos, desde portada o partida. Portada permite editar las preferencias que consumirá el mundo; no cambia el arte Canvasportada/intro. Se añade Graphics11 en la zona libre326,187,132,20, al final del orden de controles, preservando hitboxes previos y Tab zoom→resolución→FPS→portada. Effects contiene opciones1..9, reset10 y volver0. Volver retorna a Graphics con foco11. Flechas/tab/Enter, ratón y mando recorren/activan; F2 cierra y el modal bloquea simulación. Idiomas ES/EN y foco de ventana conservados.

Izquierda/derecha ajustan contadores (estrellas de10 en10; partículas de20 en20) o invierten booleanos; Enter/clic/A incrementan/invierten. Cada opción conserva PRESET hasta su primer ajuste. Restablecer y seleccionar un preset (botones o1–6) limpian todas las excepciones. Zoom, resolución, límite de presentación y audio no las limpian.

Guardar es inmediato y atómico mediante el escritor210. Un fallo mantiene el perfil efectivo de sesión, no corrompe el anterior, muestra estado en ajustes y emite `GRAPHICS_PREFS_ERROR`. El modo diagnóstico puede ajustar memoria pero no escribe el perfil. Carga limitada a8192 bytes; encabezados/filas inválidos conservan el contrato210 de recuperación. Una edición posterior o reset reintenta guardar, sin bucle de IO.

## Evidencia y alcance vigente

Evidencia histórica de esta implementación: `cierres/RONDA-214.md` y QA preservada cuando esté disponible. El contrato no sustituye los resultados ejecutados ni certifica hardware físico. No repetir cierres ni sus runners pre-cierre sobre el árbol actual. Estado acumulado hasta216 y exclusiones: reporte principal.
