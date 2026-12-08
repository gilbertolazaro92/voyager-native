#122 — Terreno/estratos nativos en el dueño actual

Fuentes0.122.0/base1.6.14; continuación visual de121. El suelo plano de Journey se sustituye por el rasterizador nativo `Strata::bake`: texturas de materiales, inclusiones de mineral, cobertura superficial, contactos geológicos y paredes de cueva con su penetración estática. No otra simulación, inventario, mundo, permiso de viaje o formato de guardado. No jugable distribuido nuevo.

## Dato real y reutilización

`JourneyHost` elige **el World vigente**, biomas y corteza prístina retenida del dueño inicial o Return. No instancia `generation::Planet`, no aplica fieldLayout, no importa stock histórico y no deriva la cota original de la superficie ya excavada. Los tiles actuales se consultan siempre para horadar, contactos, paredes y apertura. Los adornos de geodas existentes siguen dibujándose después, sobre el mismo dueño.

El algoritmo de `Strata` permanece byteexacto respecto121; App y su consumidor GL tampoco se modifican. El ensamblador de los campos de tinta decorativa reutiliza literalmente el del port: semillas, paletas de paredes, folio de cueva, límite de tierra y mezcla por bioma. Sólo reemplaza `planet.heights/biomes` por **crust/biomes ya retenidos** y deja nulo el puntero al terminar. Son campos de arte, no regeneración de materiales ni otra geología mecánica. Su equivalencia textual se verifica en `tools/check-terrain122-proof.py`.

El render usa placas nativas64×64,4×4casillas. Conserva el redondeo de cámara y detalle1/2/3 de App. Los perfiles gráficos altos que comparten detalle reutilizan las placas. La proyección recorta antes de emitir: mundo674×445, el resto de panel/HUD no recibe texturas de terreno. Se mantiene la proyección cilíndrica también en mundos más estrechos que la vista y en páginas parciales a derecha/fondo.

## Caché y frontera de propiedad

`JourneyTerrain` sólo retiene datos de arte y **copias de bytes para invalidación**, nunca un World, State, Session ni referencia persistente. Clave exacta: semilla, dimensiones, corteza, mapa de biomas y materiales originales. No se confía en un hash reducido ni en la dirección de un objeto. La comparación con tiles actuales detecta cambios sin un contador nuevo en el modelo.

Un cambio de tiles descarta todas las placas y recalcula la apertura actual de cada columna; no hace falta notificación del minado ni arriesgar un radio de invalidez insuficiente en cuevas. Un cambio de identidad reconstruye campos privados, con todas las asignaciones preparadas antes de publicar. Un cambio de detalle descarta placas pero no genera de nuevo campos universales. Coste explícito: comparaciones de vectores cada draw y reconstrucción del caché después de editar; no coste cero/FPS acreditados.

- Máximo128placas CPU con LRU, hasta2MiB de RGBA, más vectores acotados de identidad y campos. Sólo se conserva el último entorno, no un caché por cada planeta visitado.
- Forma admitida:16–2048columnas,16–4096filas y≤1.000.000tiles, dentro del dominio actual; tiles0–16, biomas válidos y corteza finita/alineada. Argumentos inválidos se rechazan sin tocar el dueño.
- Un préstamo const de World existe sólo durante la llamada síncrona y se revoca por RAII incluso si falla un sink o asignación. Las referencias a placas del callback no pueden retenerse.
- Se conserva una revisión monotónica por placa publicada; la expulsión LRU y el cambio de planeta no reutilizan una revisión anterior. Fallos pueden descartar caché o saltar revisiones, nunca rellenar un hueco del mundo o alterar mochila/recibo.

`JourneyTerrainGL` encapsula **su propio** caché CPU y un único atlas1024×512RGBA,2MiB,128slots, nearest. Es propiedad del host/contexto; no un singleton, textura compartida con App ni identificador persistente. Se reserva de forma perezosa, sólo sube placas cuya revisión cambió y se destruye antes del contexto SDL. Dos cachés distintos no pueden reutilizar accidentalmente las revisiones del mismo atlas. No shaders/FBO ni API superior aGL1.4.

El host cierra su lote de rectángulos antes del pase texturado y lo reabre después. El pase deja texturas desactivadas/desenlazadas, sin cambiar matriz, viewport o blending de la escena. Los siguientes sprites/HUD usan sus colores y clipping habituales. El wrapper SDL/App121 se conserva entero, sólo renombrando su main, para comprobar a ambos lados el teardown y el cambio de estadoGL.

## Oráculo y aceptación

El corpus histórico `reference/terrain-generation` no está presente: **NOT_RUN**, no regenerado ni sustituido en silencio. Esta ronda crea un corpus NUEVO y separado `reference/terrain122` desde los módulos originales1.6.14 conservados, con hashes de cada módulo y fixture. Herramienta sólo de desarrollo Node+Canvas, nunca dependencia de ejecución del port.

Siete tipos de planeta,168placas: prístinas y después de excavar ambas orillas, tres detalles, superficie/cueva, corte cilíndrico y bordes parciales. Los mundos/biomas/cotas vienen directamente del originalJS para aislar el rasterizador de cualquier diferencia del generador nativo. Una placa nula del original representa RGBA transparente; se registra como canvas vacío de sus dimensiones, no se omite el caso. Se compara alpha exacta, RGB opaco exacto y RGB translúcido con la tolerancia de des-premultiplicación usada por las pruebas de terreno anteriores. No se llama paridad completa de toda la escena.

CPU: esas168placas, redraw idéntico/reutilización, hueco excavado y carga desde corteza retenida, cambio de identidad bajo la misma semilla, biomas, detalle, expulsión/revisita, clipping/seam, sink que lanza y fallos de asignación muestreados sin mutación del archivo conjunto. Incluye regresión enfocada121 del fondo inicial/pagado y recarga; no se repite toda la economía/IO120 sin cambios.

SDL/OpenGL real: se ejecuta sin alterar aserciones el arnés121 completo —incluye navegación120 por teclado/ratón/mando virtual, foco, confirmación, F5 y reanudación, suelo inicial/pagado,24redimensiones y App seis calidades/tres horas—. Se añade comparación de framebuffer del atlas contra placas CPU con alpha/clipping/seam/excavación/página inferior, tolerancia máxima1por canal por mezclaGL; píxeles fuera del viewport intactos. Se comprueba subida perezosa, ausencia de reupload al repetir, caché real del host y liberación del identificador de textura antes de destruir el contexto.

Matriz prevista: CPU nativo/i686/ASan+UBSan+LSan64; SDL normal/sanitizado, con LSan desactivado sólo para librerías externas de SDL/Mesa. Logs/resultados reales en `qa/evidence122/`, `validation-records122.json`, extracción del ZIP y recibos de cierre. Ninguna afirmación de hardwareAtom/GMA950/FPS, audio/mando físicos, SDL32/sanitizadores32 o distribución completa por una prueba CPU32.

## Fuera de alcance y continuidad

No unifica iluminación dinámica/linterna, oscuridad global día/noche en cuevas, todas las capas de clima/FX ni la estación/interfaz. La penetración de luz de `Strata` ya forma parte de las paredes horneadas, pero no sustituye a `lightArt`. No hostiles, fortalezas, combate orbital, interestelar, campaña completa ni el banco de portada. Próxima unidad visual: iluminación y clima/FX desde el mismo dueño, respetando relojes y ausencia de simulación en draw.
