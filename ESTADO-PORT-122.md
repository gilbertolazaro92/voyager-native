# Ronda122 — Terreno y estratos nativos en la expedición

Fuentes**0.122.0**, referencia**1.6.14**. Últimos jugables119x86_64/108i686 preservados: esta ronda no produce otra distribución ejecutable ni cambia el formato de guardado.

## Integración funcional

El terreno plano de Journey pasa a usar las placas nativas de **Strata::bake**: texturas y contactos de materiales, inclusiones de mineral, cobertura superficial y paredes de cueva. Funciona en la expedición inicial y Return con equipo comprado, sobre el World editado del dueño actual.

La cota de origen y biomas vienen de la corteza retenida, no de una superficie ya excavada ni de generar otra vez un planeta. El ensamblador sólo prepara los campos de tinta decorativa existentes. El rasterizador Strata, App, mecánicas, recursos, navegación y archivos permanecen sin cambios.

CachéCPU de máximo128placas64×64, claves exactas por valores y préstamo const revocado al terminar cada llamada. Una edición invalida el raster y recalcula la apertura de las columnas; no repone tiles. Un único atlasGL1.4 de1024×512,2MiB, sube sólo revisiones nuevas y se destruye antes del contexto. Sin shader/FBO ni recursos de navegador.

Contrato: `reference/JOURNEY-TERRAIN-122.md`.

## Resultado antes del empaquetado

**PASS:**1933comprobaciones por modoCPU principal/i686/ASan+UBSan+LSan64;453acumuladas por modoSDL normal/sanitizado, incluidas411del arnés121, cero erroresGL. Las11capturasPNG de cada modo gráfico son byteidénticas. Extracción del ZIP y cotejo remoto se acreditan aparte antes del cierre.

## Comparación con el original y QA

Se crea **un corpus NUEVO e independiente de1.6.14**, separado de los históricos:168placas de siete tipos, tres detalles, antes/después de excavar ambas orillas, superficie/cueva y bordes parciales. Se fijan hashes de los nueve módulos originales y las siete fixtures. Mundos/biomas/cotas proceden del originalJS para aislar el rasterizador nativo del generador. Alpha exacta, RGB opaco exacto y tolerancia de des-premultiplicación sólo en translúcidos. El corpus histórico terrain-generation ausente quedaNOT_RUN; no fue regenerado.

La matriz elegida por riesgo cubre CPU principal/i686/ASan+UBSan+LSan64 y SDL/OpenGL normal/sanitizado con App real. Los resultados efectivos están en `qa/validation-records122.json` y `qa/evidence122/`; extracción del ZIP y respaldo se acreditan aparte. El cierre sólo está completo cuando existen los recibos aprobados `qa/completion122.json`, `qa/closure122.json` y `qa/backup122.json`.

CPU incluye las168placas —90parciales y9552píxeles translúcidos comparados—, clipping y seam, shaft excavado, reconstrucción de caché desde corteza retenida, redraw/recarga del dueño real, cambio de identidad con misma semilla, calidad, LRU, sink que lanza y fallos de asignación muestreados. El archivo conjunto inicial/pagado no cambia por dibujar. Se mantiene la regresión enfocada121, no toda la economía/IO120 sin cambios.

SDL incorpora literalmente el arnés121 completo, sólo renombrando main: viaje120 por teclado/ratón/mando virtual, foco, modal/cancelación, F5, llegada/reanudación, suelo inicial/pagado,24redimensiones y App seis calidades/tres horas. Añade framebuffer del atlas comparado contra placasCPU, recorte/alpha/seam/excavación/fondo del mundo con toleranciaGL de1por canal, fuera del viewport intacto, subidas perezosas y borrado real del identificadorGL al cerrar el host. No se sustituyen estas pruebas por sintaxis o CPU.

NativeCPU se compiló antes de añadir el arnésSDL nuevo; se conserva con prueba exacta de140dependencias de compilador (`qa/native-reuse122.json`). No se afirma un hash global de tests idéntico en todos los modos. El resto de la matriz usa el árbol final. Primer intento del exportador encontró una página nula: el original omite páginas totalmente transparentes; se corrigió sólo la representación del oráculo como RGBA vacío, preservando el intento. No se relajaron comparaciones ni modificó el renderer para forzar aceptación.

## Preservación y respaldo

Baseline5304:5295intactos, nueve cambios permitidos con copia previa exacta.1849referencias anteriores conservadas;14entregas/índice protegidos. Frozen1215285rutas disponibles antes de esta ronda, QA anterior exacta. Los53archivos históricos120 archivados deliberadamente siguen en sus índices, no se recrean ni se repite el cierre121 por faltar su ZIP/caché locales.

Se reutiliza el empaquetador común parametrizado: ZIP y cada miembro cotejados con fuentes, extracción/recompilación enfocada, cuatro subidas de ZIP/SHA/acta/verificación y cuatro consultas independientes por nombre/tamaño/MD5/carpeta/no papelera. No se llama descarga remota verificada a un cotejo de metadatos. Sólo se retiran temporales propios reproducibles tras respaldo cotejado, sin borrarDrive ni partidas/corpus originales.

## Límites y siguiente unidad

Esto integra la capa de terreno, **no acaba la presentación ni la campaña**. La penetración estática de luz en paredes ya forma parte de Strata, pero iluminación dinámica/linterna, oscuridad global de cuevas, clima/FX y estación/interfaz siguen pendientes de unificación. Hay coste de comparar los vectores del mundo en cada draw y reconstruir páginas al editar; no se promete coste cero ni FPS.

QA en Xvfb/Mesa/audio dummy y mando virtual: no acredita AtomN270/GMA950, FPS, audio/mando físicos, SDL32/sanitizadores32 ni un juego completo32 por CPUi686. No nuevos enemigos, fortalezas, combate orbital, otros sistemas, campaña completa, banco de portada, táctil o multijugador.

Siguiente bloque coherente: iluminación y clima/FX desde el mismo dueño y reloj, sin segunda simulación ni regeneración del terreno guardado.
