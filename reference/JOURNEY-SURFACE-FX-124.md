# Journey124 — líquidos, hielo y huellas del terreno actual

Base1.6.14, fuentes0.124.0. Consumidor privado de presentación en JourneyHost: no dueño nuevo, codec, física, recurso ni paso RNG. App, Strata, surface::State, economía y guardados permanecen byte a byte como123.

## Integración efectiva

- JourneySurfaceFX consume los módulos existentes `water::draw`, `water::drawFrost`, `lava::draw`, `lava::drawGlow` y `feedback::Trail::draw`.
- El Host toma water/lava/trail del GroundSurfaceView actual inicial/Return, o de retainedSystems en vuelo sin superficie activa, y usa el mismo backgroundClock/cámara/mundo. Ningún World se regenera o copia al dibujar.
- Se retiran los rectángulos provisionales de agua/lava de JourneyVisual::habitatImage para no duplicar las capas. Huellas después del terreno y antes de flora; agua, lava y hielo después de flora; halo después del tinte, antes de luces/interfaz.
- Agua conserva transparencia, tapas/celdas cubiertas y fase nativas. Hielo usa las tapas y flash existentes, no el mero color de frost.locked.
- Huellas/flash usan subventanas horizontales menores que media circunferencia para corregir shortestDelta desde el borde izquierdo y repetir todas las copias visibles en mundos estrechos. Se recortan las subventanas, sin duplicar simulación ni modificar marcas/tiempos. Agua y lava ya envuelven sus columnas nativamente.
- JourneySurfaceFXGL mantiene únicamente atlas128×256POT (raster nativo128×144) y halo64×64, carga perezosa única, filtros nearest y GL fijo1.4 sin shaders/FBO. Estado GL restaurado y scissor al área674×445, con escala/letterbox/drawable. Destructor antes del contextoSDL; se rechaza fallo de creación/upload. No retiene punteros de estado.
- Halo nocturno por cycle(hour(clock)), suprimido de día y al llegar a espacio; fracción1-space durante transición. Cambios de celdas y frame no necesitan reupload de texturas.
- Relojes guardados válidos hasta1e12 reducen sólo fases por encima de1e9 por sus períodos (agua5.5s, lava2.5s), evitando conversión nativa fuera de int; no se altera el reloj del dueño.

## Aceptación proporcional

`tools/check-surface-fx124.py` + plan `rounds/000124-superficie.json`, ejecutados por `tools/round_close.py enfocada`. Resultados finales únicamente en `cierres/RONDA-124.md` y logs de su scratch.

CPU: incluye las210aserciones123 sin cambios; diferencial exacto de streamsagua/atlaslava/glow, píxeles periódicos de hielo/flash/huellas contra copias nativas explícitas en16/32/64/128columnas, seam, viewport fraccional, celdas cubiertas, fases y caducidad; bytes de flows/frost/trail invariantes, legacy vacío/rechazos y reloj largo. Este diferencial acredita integración con kernels nativos, NO paridad nueva con JavaScript original.

SDL: compila y ejecuta el consumidor123 literal, manteniendo controles teclado/ratón/mando virtual, fences, luz/cueva/Return, resize, F5 y reanudación. Nuevo arnés124 comprueba texelesGL contra raster nativo, caché, frame/celda actual, halo nocturno/espacio, scissor, estadoGL y destrucción, además de Host real con una celda de lava de fixture en aire válido (no terreno reescrito), F5 y reanudación byte-exacta. Humo separado vuelve a arrancar/cargar/guardar/cargar en perfil aislado con el mismo binario de prueba124. No es un nuevo jugable.

## Límite prudente

Sin matriz i686/sanitizadores ni App/título completo esta ronda privada. SDL/Mesa/Xvfb no acredita AtomN270/GMA950, FPS, sonido/mando físicos o kernel32. Corpus históricos lava/frost1.6.7 ausentes: NO probados, no regenerados. No se afirma imagen completa original ni paridad final: quemaduras/flamas de traje y Rig, otros FX/relieve, estación/interfaz y campaña siguen pendientes. La entrega122dual, partidas y cierres anteriores se conservan. No ZIP/subidaDrive ni jugable rutinarios.
