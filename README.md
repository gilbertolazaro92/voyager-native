# Voyager Native0.225.0 — referencia1.7.57 PARCIAL

Port Linux en C++17, SDL2 y OpenGL1.4. Sin navegador ni JavaScript al jugar. **Usar la referencia1.7.57 no significa paridad funcional global.**

## Leer sólo esto para orientarse

1. **[Estado de implementación y continuidad216](ESTADO-IMPLEMENTACION-Y-CONTINUIDAD-216.md)**: implementado, parcial, pendiente, diferencias App/Journey, pruebas y punto de continuación. Es el reporte consolidado solicitado por el usuario. Aún describe el corte216; la ronda217 se resume en [cierres/RONDA-217.md](cierres/RONDA-217.md) hasta el mantenimiento documental posterior.
2. **[Plan vigente](PLAN-1x1-1.7.57.md)**: siguiente trabajo y prioridad de rendimiento EM250; las rondas218/219 cubren Fase1 §4.3/§6.1 (nave/actor) y §4.4 (terreno); la ronda220 cubre Fase1 §4.1 (EVA/herramienta App, clave ambiental local); la ronda222 cubre Fase1 §5.3 (llamas), §6.2 (buffers de spans) y §5.4 (cadencia de `glGetError()`); la ronda223 cubre la carta orbital local (VIAJAR deshabilitado con motivo real) y la aceptación de LLEGADA con Enter/A en la propia pantalla; la ronda224 verifica la suite de contratos JOURNEY80 en verde y corrige la fabricación de créditos 0 en el HUD de vuelo con metadatos de créditos desconocidos; la ronda225 implementa la exposición solar del App clásico.
3. **[Informe EM250 aportado](documentacion/REPORTE-MEDIDAS-PENDIENTES-VOYAGER-EM250-0.215.0.md)**: con estados anotados a partir del código actual. Leer la aclaración siguiente.
4. **[Compilar](COMPILAR-DEBIAN13.md)**: scripts Debian/multilib y sus límites. No usar una receta Debian como instalador universal para Void.

## Informe de optimización vigente

El nuevo informe sustituye al anterior. Está anotado contra **el código216 actual**, aunque su texto de origen nombre215. Marca **YA IMPLEMENTADO**, **PARCIAL**, **PENDIENTE** y **CONDICIONAL**, con rutas concretas y límites de verificación. Mantiene íntegro el texto recibido entre las notas añadidas.

Ya existen el batching/atlas/cachés base, deduplicación de spans, CabinCompositor, revisión de subida porslot, diagnósticoCPU y flagsi686. Las nuevas medidasP0/P1 deEVA clásica (App) quedaron cubiertas en la ronda220; **sigue pendiente** el panorama por capas (§5.1) y la medición físicaEM250; las llamas (§5.3/§6.2) y la cadencia de consultasGL (§5.4) quedaron cubiertas en la ronda222. No confundir sus prerrequisitos con la solución completa. Esta tarea sólo sustituye y revisa documentación, no optimiza el motor ni mideFPS físicos. Detalle en el informe y apartado8 del reporte de estado.

## Estado mínimo que no debe perderse

- Código de la ronda217 cerrado sobre la base216: `ronda-216` = `a4fb3cfc8b82ad2413aa914bde08221f2beed7bd`; ronda217 = Fase1/EM250 §4.2 (`ronda-217`, ventana local del traje EVA de Journey); ronda218 = Fase1/EM250 §4.3+§6.1 (`ronda-218`, sin copia 320×320 con tilt==0 y claves fijas de nave/actor); ronda219 = Fase1/EM250 §4.4 (`ronda-219`, invalidación selectiva híbrida del atril de terreno); ronda220 = Fase1/EM250 §4.1 (`ronda-220`, clave ambiental local acotada para EVA/herramienta App); ronda222 = Fase1/EM250 §5.3/§6.2/§5.4 (`ronda-222`, llamas Journey byte-exactas con celda cacheada por fila, `roots()` con buffers `thread_local` reutilizados y `glGetError()` con cadencia fuera de diagnóstico); ronda223 = carta orbital/LLEGADA (`ronda-223`, VIAJAR deshabilitado con motivo real y Enter/A guarda y acepta en la tarjeta); ronda224 = contratos JOURNEY80 (`ronda-224`, JOURNEY80_CPU_PASS tours=6 checks=1373; créditos desconocidos en vuelo ya no se muestran como 0); ronda225 = exposición solar del App clásico (`ronda-225`, P02 solar56App: resolución celestial cacheada desde `catalogueOrigin`, legado neutro).
- Última mejora216: máscara efímera de ocupación para atraque y restauración de jardines; no implica acelerar aves, siembra directa o todo el vuelo.
- Última mejora225: exposición solar del App clásico (`ronda-225`, P02 solar56App) — el App ya gradúa la escena con un overlay global Screen/Multiply (`src/app_solar_exposure.hpp`, mismo modelo de mezcla e interpolación que el `solar()` de Journey: `GL_ONE/GL_ONE_MINUS_SRC_COLOR` o `GL_DST_COLOR/GL_ZERO`, alfa ≤ .34/.72 según `cycle(hour).light`) tras el mundo y antes del lavado de lámpara/`lavaGlow`; la procedencia celeste es real cuando el guardado la trae (`SaveMeta::origin` → `catalogueOrigin`, resolución del sistema/estrella/luna cacheada en `App::solarLight_` vía `JourneySolarLight::resolve`; luna hereda la distancia del padre; nunca la semilla del terreno); los guardados legacy sin ruta celeste no dibujan nada (fallback neutral, camino histórico exacto). Nuevo endpoint de diagnóstico del panorama Journey (§6.2): `band_bytes`, `frame_builds`/`frame_bytes`, `blend_builds`/`blend_bytes`, `panorama_spans` en `VOYAGER_DIAGNOSTICS counters`. No implica medición EM250, FPS ni paridad SDL/GL.
- Última mejora224: suite de contratos de escena JOURNEY80 ejecutada y verde (`JOURNEY80_CPU_PASS tours=6 checks=1373`, fixtures native24–29 reales); el HUD de vuelo muestra `Cr --` con metadatos de créditos desconocidos en lugar de fabricar 0 (`SurfaceFlightOwner::creditsOption`); la suite ahora abre el panel experimental por el camino real (página Experimental del menú de pausa), pulsa filas deshabilitadas packed (480×270×2), selecciona fila de canje/banco antes de actuar y vende TODOS los restos en la mesa. No implica medición EM250, FPS ni paridad SDL/GL.
- Última mejora223: carta orbital local — el aviso de VIAJAR deshabilitado muestra el motivo real (`JourneyPanel::travelReasonText`: EVA inicial, cabina no sellada, órbita hostil, etc.) en lugar del genérico de guardado; con sesión sucia y VIAJAR habilitado sigue diciendo "El viaje guarda antes de partir."; LLEGADA acepta con Enter/A/Espacio (o clic en la tarjeta) ejecutando checkpoint si dirty y AcceptArrival tras la confirmación en disco (si el guardado falla, no acepta); panel EXPERIMENTAL conserva "Aceptar llegada guardada"; textos sin Tab muerto. No implica medición EM250, FPS ni paridad SDL/GL.
- Última mejora222: llamas Journey byte-exactas con caché por fila/celda en `scorch_art.hpp` (misma semántica que `air()` sólido→cielo→lava/agua; sin recomputar por píxel), `roots()` con buffers `thread_local` reutilizados (§6.2), sonda optativa `FlamesProbe` (`flamesCalls/rootsCalls/airEvals/cellMisses`) y `glGetError()` tras `host.draw()` y en el bucle App con cadencia (cada 64 frames; siempre con `VOYAGER_DIAGNOSTICS=1`) en `src/gl_frame_check.hpp` (§5.4). No implica medición EM250, FPS ni paridad SDL/GL.
- Última mejora220: clave ambiental local acotada (`vy::ambientWindow`, misma aritmética/ventana que `SceneArt::wetTint`) para la decisión de subida de la EVA App y de su herramienta; la existencia del puntero húmedo/caliente ya no fuerza `glTexSubImage2D` por fotograma. Contadores `evaHits/evaBuilds/toolHits/toolBuilds`. No implica medición EM250, FPS ni paridad SDL/GL.
- Última mejora217: ventana local acotada y byte-exacta para las consultas de líquido en `JourneySuitArt::body/hand` (sin clave de pose gruesa ni congelamiento de animación), con contadores optativos. No implica spans distintos, caché de nave, medición EM250 ni FPS.
- Última mejora219: invalidación selectiva híbrida del atril de terreno ante `tiles_!=w.tiles` (huella ±1 sobre el horno/parche, x con wrap; >64 tiles o >96 páginas sucias ⇒ vaciado global; identidad de planeta sigue total). El frame es byte-igual; menos páginas rehorneadas y, en GL, menos `glTexSubImage2D`. No implica medición EM250, FPS ni paridad SDL/GL.
- Última mejora218: sin copia 320×320 con tilt==0 en `flight_art::render` (move, no copia) y claves fijas `FixedKey` para `shipImage`/`articulatedImage`/`evaImage` (mismos campos/orden/comparación exacta; overflow nunca igual → peor caso reconstruye). Contadores `shipStats()` en JourneyHost. No implica medición EM250, FPS ni paridad SDL/GL.
- Efectos independientes App214 y escala/adaptación App215 **ya existen**. Journey ya tenía baja luz diurna; solar56App aplicado en la ronda225 (grado solar del App con procedencia celestial cacheada; legado exactamente neutro).
- Tres resoluciones internas:480×272,800×450,960×540, IDs3/5/6. No640×360. Presets/defaults conservados; mundo100%, adaptaciónOFF.
- Tres ranuras manuales más AUTO; seis expediciones antiguas separadas en Experimental. No adoptar contenido nuevo al cargar mundos históricos.
- Contenido reciente de interiores/N01/B03/rastros/Selene integrado en Expediciones; App clásico no acepta todos esos registros.
- F0, fortalezas y oleadas aplazados; S0 ordinaria sí incluida. Sin selector ni cambio de renderer.
- Último jugable local identificado:214i686, no contiene215–220. Este proyecto fuente no incluye un ejecutable220.
- Sin benchmark físico vigente enEM250/GMA950 para216–220. Mesa/Xvfb y tests32 no sustituyen ese ensayo.

## Estructura y documentación imprescindible

- `src/`, `assets/`: implementación y recursos.
- `tests/`, `tools/`: pruebas y herramientas. Los scripts históricos pueden exigir su tag/baseline; no ejecutar cierres anteriores sobre HEAD.
- `reference/README.md`: datos originales/corpus y contratos técnicos conservados. Los originales son datos de comparación/restauración, no instrucciones vigentes.
- `cierres/README.md`: evidencia histórica, no listas de pendientes actuales. Cierres y planesJSON de ronda se conservan intactos.
- `documentacion/DEPURACION-216.json`: inventario de la documentación retirada y prueba de preservación; no otra hoja de ruta.
- En el ZIP: `VERSION-GIT.bundle` conserva historia/etiquetas, incluido el mantenimiento documental; `MANIFEST-SNAPSHOT.json` verifica el paquete. Referencias y QA no versionadas se conservan además en el snapshot.

Se retiraron los planes/resúmenes obsoletos del árbol activo, no se acumulan aquí versiones anteriores del estado. Su recuperación se hace desde Git `ronda-216` o el paquete previo; no se borraron originales, partidas ni historia.

## Reglas al continuar

Medir antes de optimizar; un bloque coherente por ronda. Mantener calidad, animaciones, RNG, simulación, partidas y controles. Memoria acotada e invalidación por todos los valores relevantes. Comparación independiente de raster/framebuffer y pruebas proporcionales; no inventar PASS, FPS o hardware probado. El documento EM250 define candidatos para una futura implementación, no resultados nuevos.

Los recursos y fuentes originales conservan su procedencia y sus condiciones; este mantenimiento no les concede una licencia nueva.
