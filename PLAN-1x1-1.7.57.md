## Proximidad216 — atraque y restauración de jardines

Bloque55: ocupación efímera por columna para las2254consultas de obstáculos de cada búsqueda de atraque y para restaurar lotes de árboles plantados. Una máscara de1bit/columna (máximo128KiB, sin estado retenido) conserva las reglas distintas de floor delatraque y truncado dela siembra, sin envolver coordenadas externas. La búsqueda conserva orden, reservas, coste y desempates215. El jardín se valida y prepara antes de publicar; su máscara se actualiza sólo en ese lote. Ante falta de memoria o cota excedida, recorrido completo exacto sin asignaciones opcionales. La siembra directa, semilla, crecimiento, talas, RNG, arte, simulación y formatos no cambian. Contrato `reference/COLUMN-PROXIMITY-216.md`; QA ylímites en `cierres/RONDA-216.md` al cerrar. No mejoraFPSglobal prometida, ni nuevosíndices paraaves/atraquevuelo continuo; solar56App yartearco52 siguen pendientes. Sinjugable/ZIP/Drive rutinarios.

# Plan activo — base1.7.57 / fuentes0.215.0, migración parcial

## Orden vigente
Actualizar a1.7.57, retirar referencias antiguas innecesarias y continuar implementaciones. Orden posterior a205: optimización gráfica como primera prioridad (sustituye contenido antes de optimización). Consultar dudas de diseño/lógica, no autorización archivo por archivo. Fortalezas/oleadas/F0 siguen aplazados; S0 ordinaria incluida; accesibilidad descartada.

## Alcance205
1. Fuente1757 verificada y delta763 archivos offline; no etiquetar sólo versión ni afirmar port global.
2. Lema bilingüe original en portada/Jugar/fondo congelado de intro. Misma posición y operaciones del menú nativo.
3. Renombre visual de sexto preset aOriginal, sin cambiar IDsupremo, parámetros, configuración o resolución. No activar automáticamente optimizaciones51–55.
4. Retirar subset1756 duplicado, recuperable desde Git fijado; conservar referencias con consumidores y deltas necesarios. Fixtures201 sin binarios ya incorporados al mantenimiento previo.
5. QA proporcional: scope estricto, restauración/oráculo independiente, CPU203 y App/HostSDL real con guardado/recarga. Resultados sólo en cierre205. Sin distribución/Drive nuevos por rutina.

## Bloque206
Contextos auxiliares de fondo integrados: mezcla alloc-free con caché exacta por contenido y112filasRGBA de cielo. Ver `reference/BACKGROUND-CACHE-206.md`. Cierre206 requiere CPU64/i686/SAN, comandos205 yHostRGBA exactos, humo203 conguardar/recargar. No declarar todo52 implementado.

## Bloque207
Índice circular de render53 y equivalentes de selección/socavación55 integrados, no treeNearWeb inventado. Contrato `reference/FLORA-INDEX-207.md`; verificar comandos/píxeles206, CPU64/32/SAN, OOM, cosecha/replantado y humo203. Otros consumidores55 (siembra/aves/atraque) no acelerados por declaración.

## Bloque208
Diagnóstico54 optativoHost implementado (terminal, 6temporizadores×240, percentiles, contadores reales). Auditoría52/56 distingue cachesyaexistentes, arcoWeb sinconsumidor yLowLightAppclásico noadaptado. Ver `reference/GRAPHICS-DIAGNOSTICS-208.md`. No cierre global detodaslasoptimizaciones.

## Bloque209
Fallback exacto alrecorridooriginal antebad_alloc deíndicesopcionales, antesdecallbacks; preservaloot/flags despuésdeexcavar. No rollbackficticiodelterreno. CPU64/32/SAN yreutilización SDL208conF5/cargafría; contrato `reference/FLORA-FALLBACK-209.md`.

## Bloque210
Controles independientes de nueve efectos en pausaHost, perfil efectivo acotado sin heap, preferencias separadas y herencia exacta209. Contrato `reference/GRAPHICS-EFFECTS-210.md`. Pruebas explícitasCPU64/32/SAN, comandos/píxeles209 y SDL/GL1.4 con teclado/ratón/mando virtual; humoUI203. No completado51: quedan45/ilimitado, escala interna real y adaptativo, además de Appclásico/portada.

## Bloque211
Limites30/45/60/ilimitado y persistencia/controlesApp+Host; entryHost/gestorSTEP60Hz independiente del dibujo, cap.05/max3. AcumuladorApp literal yQAHost/Manager render-only conservados. Matriz completa porConfig/App, contrato `reference/PRESENTATION-PACING-211.md`. No escala0.5–4/adaptativo aún, ni cierre global51–56.

## Siguientes bloques
- Selector de partidas: miniaturas reales todavía pendientes. Diseñar captura sin bloquear/contaminar el guardado, límites y publicación segura antes de incorporar datos nuevos. No confundir con migración/importación de partidasWeb.
- Auditar equivalencia del haz1756/57 con LowLightSurface nativo existente, sin doble parche. Distinguir rutas App/Journey e interiores.
- Continuar contenido ordinario pendiente según pruebas/oráculo, sin afirmar Sol/campaña completa.
- **Prioridad inmediata posterior205:** opciones51 yconsumidores55/52 aún faltantes tras53integrado207, con equivalencia, invalidaciones, memoria acotada y mediciones. Medición54 y opciones51 según alcance; resolver dudas concretas antes de cambiar calidad adaptativa o límites de dibujo. Ver inventario `reference/GRAPHICS-OPTIMIZATIONS-1757.md`. Contenido/miniaturas quedan en segundo plano.

## Invariantes
Tres resoluciones480×272/800×450/960×540; IDs3/5/6, sin640×360. Banco nuevo3manuales+AUTO separado y6legacy protegidas enExperimental. Tab inventario, pausa única y diagnósticos a terminalLinux. No cambiar esquemas de guardado o reinterpretar partidas antiguas al cargar. Los planes1750/1756 y cierres anteriores son históricos; no reejecutarlos como ronda actual.

Fuentes anteriores y referencias retiradas están enGit y respaldoDrive ya verificado. El original137 completo sigue siendo necesario para la cadena offline; no eliminar por antigüedad. Último jugable entregado203/base1750 está archivado enDrive, no local;205 no genera otro.

## Resolución del mundo212 — Host/gestor, opt-in

Pausa → Ajustes → Gráficos → Resolución y adaptativa: escala raster real50–400% por25 y adaptación opcional con techo manual, histéresis y presupuestoCPUdraw+Swap. Predeterminados100%/OFF: sin FBO ni reloj de adaptación. HUD/radar/modales nativos, sin alterar zoom, controles, simulación, partidas ni tres resoluciones aprobadas. FBOEXTGL1.4 detectado y acotado a64MiB (128MiB transitorios al reemplazar); dimensiones/limitación/fallo visibles, fallback nativo y reintento explícito. Preferencias separadas con falloIO no destructivo. No cambia OpenGL ni añade selectorSDL.

Contrato y límites: `reference/WORLD-RESOLUTION-212.md`; resultados de QA en `cierres/RONDA-212.md`. No certificaciónFPS/hardware ni portglobal51: efectos/escala/adaptación deAppclásico y portada, otros55/App53/56 y arco52 siguen pendientes. No jugable/ZIP/Drive rutinarios.

## Contextos clásicos213 — cielo y vegetación visible

SceneArt/Appclásico reutiliza el índice circular207/209 para seleccionar árboles yplantas, conservando margen100/24, orden, shortest-wrap ysprites212. Si el índice no obtiene memoria, recorre la lista original sinrepetir dibujos. Cielo clásico con caché fija decolores, biomix/daylight exactos, estrellas vivas yfallbackoriginal fuera dealto2048. Ningún cambio de calidad, simulación, controles, partidas o tresresoluciones. Contrato `reference/CLASSIC-RENDER-CONTEXT-213.md`; QA/mediciones efectivas sólo en `cierres/RONDA-213.md` ylogs. No prometeFPS físicos.

Pendientes:51opcionesindependientes/escala/adaptación deAppclásico yportada,56solarApp,otros55 yartearco52. OpenGL sin selectorSDL;sinjugable/ZIP/Drive rutinarios.

## Efectos clásicos214 — preferencias del mundo

F2 → Gráficos → Efectos permite ajustar nueve opciones de dibujo, también desde portada para la próxima partida: nubes, horizonte, estrellas, límite de partículas meteorológicas, variantes de terreno, halo solar, viento visual, resplandor de lava y mezcla del horizonte. Flechas izquierda/derecha reducen/aumentan; Enter, ratón o A activan; teclado y mando recorren todos los controles. Restablecer y elegir un preset (incluidas teclas1–6) eliminan las excepciones. Bilingüe ES/EN.

Reutiliza `JourneyGraphics210` y el perfil global `graphics-effects.txt`, fuera de partidas. PRESET conserva exactamente la imagen nativa213, incluidas las diferencias de viento App/Host. Cambia sólo dibujo; no generación, RNG, física ni formatos. El límite meteorológico no crea partículas adicionales: como máximo dibuja las ya existentes (array160). Portada permite configurar el mundo, no modifica su arte Canvas ni la introducción. Escala/adaptaciónApp y solar56 continúan pendientes. Contrato `reference/CLASSIC-EFFECTS-214.md`; QA efectiva en `cierres/RONDA-214.md` al cerrar. Sin nuevo jugable/ZIP/Drive ni promesaFPS.

## Render clásico215 — escala del mundo y adaptación opcional

F2 → Gráficos → Render mundo: escala50–400%, adaptaciónOFF por defecto, dimensiones/estado efectivos, reset100/OFF y reintento. Reutiliza FBOEXT/política212 intactos y `render-presentation.txt` global separado de partidas. Mundo realmente rasterizado a otra resolución, HUD a la resolución interna elegida sin esa escala extra; zoom/ventana/cámara/entrada no cambian. FaltaEXT/recursos: fallback nativo explícito. 100% conserva imagen214 y no crea recursos opcionales. Adaptación aprende sólo del CPUrender+present+Swap elegible, sin promesaFPS ni cambio de simulación/RNG. Portada configura el mundo, pero su arte y la intro no se escalan. Contrato `reference/CLASSIC-RESOLUTION-215.md`; resultados efectivos en `cierres/RONDA-215.md` al cerrar. Solar56App/otros55/arco52 pendientes. El jugable214i686 entregado no incluye215; sin nuevo jugable/ZIP/Drive rutinario.
