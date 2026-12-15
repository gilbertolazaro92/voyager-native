# Voyager Native — estado de implementación y continuidad

**Corte documental: fuentes 0.216.0, referencia objetivo 1.7.57, migración PARCIAL.**  
**Código cerrado:** `a4fb3cfc8b82ad2413aa914bde08221f2beed7bd` · etiqueta `ronda-216`.  
**Última implementación:** ocupación por columnas para atraque y restauración de jardines.  
**Próxima ronda de código:** 217; no iniciada en este corte.

Esta edición depurada conserva el reporte solicitado después de216 y añade íntegro el informe EM250 aportado por el usuario. Sólo se cambian documentación y metadatos descriptivos; no es una ronda217 ni una optimización nueva. Se retiraron del árbol activo planes, resúmenes e informes obsoletos, conservados en el historial Git y en el respaldo previo. Los contratos técnicos vigentes se compactaron para retirar sus listas antiguas de pendientes. Los cierres, las pruebas, los datos originales y el código no se modificaron.

**Lectura del informe adjunto:** `documentacion/REPORTE-IA-OPTIMIZACION-VOYAGER-EM250-0.215.0.md` se conserva byte por byte. Describe una copia215 con tres parches locales que **no están en este árbol216**. No se han recibido esos fuentes, ni se han importado/implementado los parches al añadir el documento. Su resultado declarado de24casos no es una prueba ejecutada sobre este proyecto.

## Índice

1. Identidad, alcance y cómo interpretar el estado.
2. Arquitectura y rutas de ejecución.
3. Funcionalidad nativa ya integrada.
4. Gráficos y rendimiento: estado por bloque 1.7.51–1.7.57.
5. Detalle preciso de la última ronda 216.
6. Persistencia, compatibilidad y límites.
7. Lo que falta: implementaciones, auditorías y exclusiones.
8. Punto de continuación y criterios para la ronda 217.
9. Pruebas efectivamente ejecutadas y lo no probado.
10. Paquetes, compilación y recuperación.
11. Discrepancias documentales antiguas.
12. Fuentes de evidencia y mantenimiento de esta documentación.

---

## 1. Identidad, alcance y lectura correcta

| Elemento | Estado exacto en este corte |
|---|---|
| Port nativo | 0.216.0, no 1.7.57 como número de versión del ejecutable |
| Referencia objetivo | Voyager original 1.7.57 |
| Herencia | Sistemas portados desde referencias anteriores, incluida 1.6.14; adaptación incremental, no sustitución global del motor |
| Lenguaje/ejecución | C++17, Linux, SDL2 y OpenGL 1.4; sin navegador ni JavaScript al jugar |
| Último cierre de código | `cierres/RONDA-216.md`, 14 líneas, seis grupos de QA aprobados |
| Último jugable local identificado | ZIP Linux i686 0.214.0; NO contiene 215 ni 216 |
| ZIP del proyecto | Fuentes, recursos, referencias, historial Git y evidencias; NO equivale a un nuevo jugable |
| Prioridad actual | Optimizaciones gráficas y de proximidad autorizadas; preservar calidad, estado y comportamiento |
| Trabajo sin cerrar | No hay una implementación 217 parcialmente editada; el código 216 quedó cerrado y limpio |

### Qué significa cada estado

- **Integrado en una ruta concreta:** existe consumidor nativo real, no sólo una función aislada.
- **Parcial:** hay funcionalidad efectiva, pero no todas las rutas o reglas del original están cubiertas.
- **Pendiente confirmado:** la diferencia está identificada y no se ha implementado en esa ruta.
- **Por auditar:** no existe todavía un inventario exhaustivo que permita llamarlo hecho o ausente. No convertir esa incertidumbre en una lista ficticia de funcionalidades faltantes.
- **Aplazado/excluido:** no debe implementarse automáticamente como parte del trabajo ordinario.
- **Probado:** sólo en el entorno, recorrido y ronda indicados. Un test CPU i686 no demuestra un juego completo SDL de 32 bits, y Mesa no demuestra rendimiento en la GPU objetivo.

No se ofrece un porcentaje global de portado ni una fecha de terminación: no hay una auditoría exhaustiva vigente de todas las diferencias del original. Los recuentos de tests y rondas no sirven como porcentaje funcional.

## 2. Arquitectura: distinguir las rutas

### 2.1 App clásico

Entrada y bucle principal en `src/main.cpp`; presentación de mundo en `src/visual_renderer.hpp`, ajustes y navegación en `src/frontend.hpp` y `src/settings_ui.hpp`. Mantiene su render y composición propios, aunque reutiliza mecanismos de superficie y preferencias compartidas.

Su existencia no implica que cualquier mejora del Host de expedición ya esté aquí. Precisamente las rondas 213–215 añadieron contexto de cielo/vegetación, efectos y resolución del mundo a esta ruta.

**Límite funcional comprobable:** `App::installPlanet` rechaza registros con `rooms`, `credits`, `habitat`, `beacon`, `fieldNotes` o `selene` y dirige a importarlos desde Expediciones. El App clásico no representa por ello todos los interiores, puestos y balizas recientes. La lista funcional del apartado3 corresponde a las rutas donde se integró cada sistema, principalmente Journey/Host para ese contenido; no declara que todo funcione desde el App clásico.

### 2.2 Journey / Host de expedición

`src/journey.hpp` reúne la expedición y sus transiciones; `src/journey_host.hpp` es el consumidor SDL/GL. Los módulos `journey_*` cubren presentación, entorno, luces, menús, sonido y adaptadores. `src/surface_state.hpp`, `src/surface_runtime.hpp` y los demás `surface_*` reúnen estado y mecánicas de superficie.

Hay viajes, estado persistente y recursos actuales compartidos entre superficie, regreso y servicios. No se debe volver a construir un segundo inventario o una segunda economía para añadir una pantalla o un efecto.

### 2.3 Gestor, bancos y acceso experimental

El banco normal incorporado en 202 tiene **tres ranuras manuales más autoguardado independiente**. El banco anterior de **seis expediciones** permanece en Experimental. No son dos nombres para el mismo almacenamiento ni se migraron/sobrescribieron las seis anteriores al crear el banco nuevo.

Las cartas clásicas consultivas no son equivalentes a las órdenes de viaje de Journey. Un mapa que muestra sistemas o cotiza una ruta no demuestra que esa pantalla ejecute el salto.

### 2.4 Referencia original y adaptación de escritorio

Los módulos originales preservados y los deltas se usan para comparación/restauración y oráculos; no son un segundo runtime del juego. La adaptación PC conserva contratos de comandos y estado, pero no promete reproducción visual, de partículas o de todos los detalles de Canvas Web.

## 3. Funcionalidad ya integrada

Esta relación consolida los cierres y consumidores identificados. Describe familias funcionales efectivas; sus límites particulares siguen en los contratos y cierres citados. No es una recertificación completa de cada mecánica durante la elaboración de este documento.

### 3.1 Superficie y subsistemas nativos

- Generación nativa, terreno y excavación; herramientas y tiempos de extracción; mochila, bodega, favoritas y transferencias mediante los dueños existentes.
- Ecología con árboles/plantas, tala y pérdida de soporte; siembra con semillas, fases de crecimiento y continuidad guardada; fauna de pradera y aves ya existentes.
- Acceso físico a nave, cabina, embarque/desembarque y vuelos/estados de superficie utilizados por la expedición.
- Agua, hielo y lava nativos, presentación del entorno y adaptación de traje/herramienta.
- Encuentros y combate ordinarios ya portados, sin extender esta afirmación a fortalezas u oleadas.
- Libro de campo, cuaderno de equipo, recuperación de cargas y proyecciones del stock actual.

Evidencia: código `surface_*`, integración Journey/App y cierres de las rondas correspondientes. Los contratos intermedios097–105 se retiraron del árbol activo porque sus límites describían etapas superadas; son recuperables desde Git `ronda-216:reference/`. No interpretar «sin Journey EVA» de una etapa antigua como estado actual.

### 3.2 Expedición, navegación y servicios ordinarios

- Cadena de salida, tránsito, llegada, regreso, reanudación y repetición de expedición; recursos actuales reconciliados con el mismo dueño, no premios reconstruidos a partir de stock histórico.
- S0 ordinaria, tanto local como remota, con llegada, servicios y salida legítimos. **S0 no está dentro de la exclusión de F0.**
- Perfiles estelares jugables en expediciones nuevas con procedencia explícita (151), consulta desde la estrella guardada (152), cruce interestelar real con RI-01 pagado (153) y S0 remotas (154). El tramo de cruce implementado es pacífico: no demuestra combate orbital/bloqueos ni una campaña galáctica completa.
- Horizontes y anchos ampliados en superficies perfiladas nuevas/primeras visitas (155), con sello persistente `CATALOG26v4`; los anchos ya guardados no se sustituyen al cargar.
- Cartas orbitales/locales y atlas; selección, confirmación y consultas según permisos de cada ruta. El LR-01 galáctico es consultivo: la carga sigue en su mundo, no hay recuperación remota implícita (156).
- Economía y compras integradas: venta de materiales, oro libre a CR, compras ORBE y recursos/mejoras en los servicios existentes (141–148). Las cifras, restricciones de favoritas, capacidad y consumo se consultan al dueño actual.
- Mejoras EVA, protecciones, herramienta minera, módulos y servicios de reactor ya integrados en las familias de paneles correspondientes; no confundir un panel con una economía alternativa.

Cierres de referencia: 141–154 y 156; contratos Journey anteriores explican la construcción progresiva de la cadena. Las marcas `PREPARATORY` de algunas claves antiguas describen la ronda de origen de un módulo, no anulan integraciones posteriores.

### 3.3 Emplazamientos y progresión ordinaria

| Familia | Integrado | Límite que sigue importando |
|---|---|---|
| L-07 / D-12 | Exteriores persistentes, umbrales e interiores, custodios, transferencias de materiales, cofres/remanentes, CR y canal de contraseña; presentación y audio (157–162) | No es prueba de todos los emplazamientos del original ni de una campaña global terminada |
| N-01 | Replanteo, validación, fundación con un kit libre real, exterior/progreso/apoyos; entrada/interior/salida, armario por mundo y renombrado Unicode normalizado (163–167) | No instalar retrospectivamente un hábitat ni duplicar kit/stock al cargar |
| G00 / origen | Anfitriones L-07/D-12 deterministas en primeras visitas autorizadas y receta de geometría 2 con sustitución si no cabe la huella (197) | No equivale a todo el sistema Sol ni a copiar el fieldLayout Web completo |
| B-03 | Baliza en mundos helados ampliados elegibles, sensor enterrado, excavación, recuperación, montaje y lectura; avisos de nieve, parte físico L-07, rumbo y presentación del cable/sensor (198–199) | No generar la baliza en todo mundo helado histórico o sin la procedencia requerida |
| Rastros | Vínculos por identidad entre sitios reales L-07/D-12/B-03, partes y lecturas persistentes, repetidor y tarjetas interiores (200) | No fabricar destinos sólo para justificar un texto |
| Selene | Emplazamiento en la luna real de G00, primeras visitas, cristal extraíble/faceta, descubrimiento, consola que consume un cristal una sola vez, feedback y navegación (201) | Arte/audio adaptados a escritorio; no prueba de paridad integral Sol/Web; ausencia histórica preservada |

Código localizador: `vestige_*.hpp`, `habitat_*.hpp`, `ice_beacon.hpp`, `beacon_*.hpp`, `field_notes*.hpp`, `selene_*.hpp` y `surface_new_game.hpp`. Las lecturas/escrituras de sus extensiones están en `state.hpp` y módulos de registro asociados.

### 3.4 Presentación, interfaz y audio

- Entorno Journey: clima real, día/noche, casco y focos; agua/hielo/lava/huellas, traje y llamas; luz solar por cuerpo real y distancia/padre; cielo, nubes, copas dinámicas, efectos de tala/minería y materiales hacia el saco (123–137).
- Exteriores y cubiertas S0 con muebles y animaciones de servicios (138–140).
- Música ambiental y cues/ambientes nativos integrados en las rutas documentadas (134, 136–137, 150 y contratos de audio anteriores). No prueba de hardware de audio real.
- Familias de inventario, comercio, talleres, gestor, cuadernos, cartas, paneles interiores, replanteo, tránsito y regreso con composición adaptada del original (171–190), más correcciones de avisos/controlador (191).
- Preferencia de portada de movimiento reducido existente desde 192. Su existencia **no reabre un proyecto general de accesibilidad**, fuera del alcance actual.
- Pausa normal Voyager; Tab abre inventario; ajustes y radar reales; diagnósticos técnicos en terminal Linux, no una consola dentro del juego (202).
- Selector con fecha/hora del archivo, AUTO separado sin miniatura y paginación de audio visible (203). **Miniaturas manuales reales siguen pendientes.**
- Lema «Descubre el universo» / «Discover the universe» y nombre visible del sexto preset «Original» (205); el renombre no cambia su ID interno ni los parámetros.

## 4. Gráficos y rendimiento: estado consolidado 51–57

Las etiquetas 51–57 aluden a las bases originales 1.7.51–1.7.57, no a rondas nuevas del port. La tabla elimina pendientes antiguos que ya resolvieron rondas posteriores.

| Bloque original | Estado actual verificable | Pendiente/límite real |
|---|---|---|
| 51 — efectos | Nueve opciones independientes en Host (210) y App clásico (214), perfil compartido fuera de partidas, herencia PRESET y reset | El arte de portada/intro no recibe estos efectos del mundo; configurarlos allí no implica redibujar Canvas original |
| 51 — presentación | 30/45/60/ilimitado, persistencia y controles; bucles Host/gestor desacoplados con STEP 60 Hz, acumulador clásico preservado (211) | No se midieron FPS físicos ni se garantiza rendimiento en todas las máquinas |
| 51 — escala/adaptación | Mundo Host/gestor (212) y App (215) rasterizado realmente al 50–400 %, pasos de 25; adaptación optativa | 100 % y OFF por defecto; FBO EXT opcional y fallback. No cambia cámara/zoom ni la resolución interna elegida |
| 52 — contextos | Mezcla/fondo y 112 filas de cielo Host (206); caché de cielo clásico y consumidores SceneArt (213); perfil efectivo cacheado (210) | Arco orbital/planetario del Web sin arte nativo consumidor equivalente: NO implementado por crear una caché huérfana |
| 53 — vegetación visible | Índice circular Host (207), App/SceneArt (213), orden/filtros propios de cada ruta y fallback OOM (209) | No usar el margen o comportamiento de una ruta para cambiar la otra; validación de coordenadas sigue siendo O(N) |
| 54 — diagnóstico | Host optativo, seis temporizadores CPU × 240 muestras, percentiles y contadores reales a terminal (208) | No instrumentación global de App/portada; no GPU time, ni hit/miss de Strata inventados |
| 55 — herramienta/soporte | Candidatos para selección y socavación (207), recorrido inverso nativo y loot conservados; fallback (209) | No equivale a copiar literalmente treeNear Web ni cambiar desempates |
| 55 — atraque/jardines | Ocupación transitoria por columnas para berth y restauración por lotes (216) | No acelera por ello vuelo continuo, siembra directa de un árbol, aves ni toda generación |
| 55 — aves | Aves ya funcionan y tienen Habitat con buckets/coronas nativos | Auditoría/robustez de invalidación por valores, fallos de memoria y equivalencia de consultas todavía pendientes; no es «aves no implementadas» |
| 56 — baja luz diurna | JourneySolarLight y LightingGL ya tienen LowLightSurface, casco y focos con oclusión y cuerpo real (128 y auditoría 208) | App clásico aún no integra esa política solar compartida con procedencia celeste real; no está terminado globalmente |
| 57 — lema | Integrado en 205, ES/EN | No implica todas las funciones de 1.7.57 terminadas |

### Controles y fronteras que deben conservarse

- Resoluciones internas: **480×272, 800×450, 960×540**, IDs de disco **3/5/6**. La antigua 640×360/ID4 migra a 800×450; no se reintrodujo.
- Los nueve controles de dibujo son nubes, horizonte, estrellas, límite de partículas meteorológicas, variantes de terreno, halo solar, viento visual, resplandor de lava y mezcla de horizonte. Cambian dibujo, no generación meteorológica ni RNG.
- F2 → Gráficos → Efectos y Render mundo en App; pausa → Ajustes → Gráficos en Host. Teclado/ratón/mando según las rutas existentes; pruebas con mando virtual no significan mando físico certificado.
- `graphics-effects.txt` y `render-presentation.txt` son preferencias globales separadas de las partidas. No se promete recarga externa en caliente entre ventanas/procesos.
- Escala 100 %: bypass, sin crear recursos opcionales FBO. Adaptación OFF: sin su muestreo opcional.
- Adaptación: piso 50, techo manual, calentamiento 60, ventanas de 30, dos ventanas sobre 1,2× presupuesto para bajar y seis bajo 0,72× para subir, cooldown 60; efecto transitorio no serializado. Mide CPU de render/presentación más Swap, no tiempo de GPU.
- «HUD nativo» significa resolución interna elegida, **no** resolución física del monitor. El presentador final puede escalar el frame a la ventana como antes.
- FBO: detección EXT, límites visibles, tope de textura 16 M texels RGBA/64 MiB, hasta 128 MiB durante reemplazo; fallo explícito y reintento. No requiere otro renderer ni shaders nuevos.
- Continúa SDL2/OpenGL. **No hay selector de backend SDL ni autorización para sustituir el renderer.**

## 5. Última ronda 216: implementación exacta

### 5.1 Archivos de producto

- Nuevo `src/flora_columns.hpp`: clase `FloraColumns216`.
- Modificado `src/ship_surface.hpp`: pertenencia de árboles en `ship::berth`.
- Modificado `src/cultivation.hpp`: helper de candidato y uso de máscara sólo en `cultivation::install` por lotes.
- Identidad actualizada en `src/build_identity.hpp`; contratos, pruebas y documentos de la ronda actualizados según el plan explícito.

No cambió `main.cpp`, el motor de dibujo, los formatos de guardado, la economía, el inventario ni el esquema de Estado por esta optimización.

### 5.2 Atraque

Antes se construía `std::set<int>` de columnas ocupadas y se consultaba durante 161 posiciones candidatas × 14 columnas = **2254 pertenencias** por búsqueda. Ahora la consulta normal usa una máscara temporal.

Se conservan las expresiones flotantes de geometría/coste, el orden de los 161 candidatos, reservas, habitación, ruinas, baliza, muestreo de terreno, comparación estricta del mejor coste y wrap final. No se recalcula por esta mejora el punto guardado de una nave estacionada.

La regla sigue siendo `int(floor(t.x / 16.))` para árboles vivos. No se envuelve la coordenada externa de un árbol al construir la máscara: hacerlo cambiaría el comportamiento de los datos fuera del rango consultable.

### 5.3 Restauración de jardines

Se valida el jardín, se copia a `next` y se verifica que no esté ya instalado. Para lotes de al menos dos árboles se prepara una máscara de ocupación del vector actual. Cada árbol nuevo se prepara con la misma regla determinista, se añade al candidato y se marca su columna. Sólo al terminar se publica el resultado con swap.

Los lotes de cero o un plantado no construyen la máscara. La función pública `candidate` y la siembra directa conservan su recorrido normal; `plant` mantiene consumo de una semilla, favoritas y compactación de historia plantada cortada. Crecimiento/captura no se modificaron.

La regla de cultivo es `int(t.x / TILE)`, que trunca: no es idéntica al floor de atraque para valores negativos. Se preservan ambas reglas deliberadamente.

### 5.4 Cotas y fallos

- Un bit por columna, una asignación opcional, máximo 1 048 576 columnas = **131 072 bytes**.
- Sin árboles, berth no asigna máscara. Fuera de cota o si falla esa asignación, se responde con recorrido completo exacto sin heap opcional.
- La máscara muere al salir de la llamada/lote. No conserva punteros, revisiones, hashes ni identidad del modelo entre llamadas; no puede reutilizar datos obsoletos al cambiar de mundo.
- No se capturan ni convierten en éxito fallos de validación, copia obligatoria o append. Antes de publicar, el vector recibido permanece intacto.

Contrato completo: `reference/COLUMN-PROXIMITY-216.md`. Pruebas nuevas: `tests/proximity216_tests.cpp`; runner: `tools/check-proximity216.py`.

## 6. Persistencia y compatibilidad

- `state.hpp` reconoce la familia Native hasta **42**. No confundir ese formato con versión 0.216.0 del port.
- Entre las extensiones recientes: Native31/recetas de emplazamientos; 32–34 interiores/cofres/CR; 35–38 hábitat; 39–40 B-03/señales; 41 rastros; 42 Selene. Las envolturas tienen restricciones explícitas: no son campos que puedan añadirse indiscriminadamente a un archivo antiguo.
- `journey_archive.hpp` contempla envolturas `VY-JOURNEY-1` a `VY-JOURNEY-9`; elige la necesaria según contenido real. **No todos los guardados actuales deben convertirse a Journey9.**
- Rondas 202–216 no autorizan regenerar terreno histórico para colocar novedades. La ausencia de emplazamientos en una partida antigua se preserva; las primeras visitas elegibles usan las recetas/procedencias previstas.
- Las acciones económicas consultan stock actual y no deben duplicar recursos al pasar por superficie, regreso o S0. Las operaciones de guardado/banco tienen validaciones y conflictos propios; no se afirma atomicidad universal frente a cortes eléctricos entre varios archivos.
- El autoguardado normal es independiente de las tres manuales. Experimental conserva sus seis ranuras anteriores. Importar/exportar registros nativos no equivale a importar partidas del juego Web.
- El reinicio de algunos transitorios —partículas, clima o efectos según contrato— no es un checkpoint exacto de todo el runtime Web.

## 7. Qué falta por hacer

### 7.1 Pendientes confirmados de la prioridad actual

| ID | Pendiente exacto | Punto de entrada | Condición de cierre |
|---|---|---|---|
| P01 | Robustez/equivalencia adicional de proximidad de aves | `sail.hpp`: `Habitat::bind`, `near`, `crown`, `landingFor`; `sail_state.hpp` | Auditoría de dependencias y baseline; misma selección, orden, duplicados/empates y continuación, también con OOM y sustituciones de igual tamaño |
| P02 | Solar/baja luz diurna en App clásico | `main.cpp`, `journey_solar_light.hpp`, `journey_lighting_gl.hpp`, módulos lighting | Procedencia celeste real cuando exista; fallback neutral cuando no; mismas reglas de cuevas, oclusión, interiores y fases de nave; pruebas antes/después por ruta |
| P03 | Arco planetario/orbital equivalente al original, si corresponde a la ruta autorizada | Inventario de gráficos 52, renderer y horizonte originales restaurables | Primero resolver consumidor y arte nativos; no añadir caché sin salida visible ni afirmar «optimizado» algo inexistente |
| P04 | Instrumentación del App clásico si las mediciones justifican ampliarla | Diagnóstico 208 y puntos de App | Métricas reales, acotadas, opt-in, terminal; no inventar tiempos GPU o contadores sin consumidor |
| P05 | Resto de consultas 55, incluida siembra directa sólo si merece aceleración | `cultivation.hpp`, `prairie.hpp`, `sail.hpp` y otros consumidores auditados | Medición del coste completo; equivalencia de RNG/orden/selección; evitar un índice cuyo coste de validar supere la búsqueda |
| P06 | Tratamiento específico de arte Canvas de portada/intro, si se decide integrarlo | Frontend/renderer original | Definir alcance visual; los ajustes actuales configuran el mundo, no modifican automáticamente estas escenas |

P01 es un **candidato previo aún por auditar**, no una corrección ya implementada ni una prueba de fallo visible en partidas válidas. La prioridad de continuación tras incorporar el informeEM250 se explica en el apartado8. P02 requiere resolver identidad antes de tocar fórmulas solares: no inferir cuerpo o distancia a partir de la semilla del terreno.

### 7.2 Pendientes funcionales y de producto fuera de la prioridad inmediata

- Miniaturas reales de las ranuras manuales: faltan captura, límites, asociación al registro y publicación segura. AUTO ya tiene deliberadamente su fila textual independiente; no añadirle miniatura por imitación.
- Auditoría de diferencias ordinarias restantes de Sol/origen, fieldLayout, encuentros, terreno/ecología, vuelo, progreso y descubrimiento. **No hay un censo exhaustivo vigente**: no afirmar que todo falta ni que está todo completo. G00, L-07/D-12, B-03, rastros y Selene ya tienen las integraciones descritas.
- Recorrido integral de una partida nueva y una antigua a través de toda la cadena autorizada. La QA de cada ronda no sustituye esa validación global final.
- Estabilización/compatibilidad del paquete final solicitado y rendimiento en hardware objetivo real.
- Eventual unificación/retirada de Experimental requiere diseño y migración expresos; ahora se conserva.

### 7.3 Fuera del alcance automático

**Aplazados por el usuario:** planetas fortaleza, combates por oleadas, estación F0 y sistemas asociados. La selección informativa debe continuar sin viaje, consumo ni activación de esos sistemas. No confundirlos con S0 normal.

**No reabrir por iniciativa propia:** selector/cambio de renderer, proyecto general de accesibilidad, multijugador, chat, flotas/servicios sociales o remotos, táctil e importación de partidas Web. Tampoco prometer una campaña narrativa completa no definida por los contratos originales.

## 8. Dónde quedó el trabajo y cómo continuar

**No hay una implementación217 a medio terminar.** El código de producto corresponde a216 y su commit/etiqueta permanecen intactos. La depuración documental se conserva en un commit de mantenimiento posterior, sin cambiar versión ni crear ronda/etiqueta217.

### Prioridad incorporada por el informe EM250

La nueva propuesta de rendimiento pasa por **auditar y medir primero**, no por elegir automáticamente aves/solar como si no se hubiera recibido el informe. Sus fases0–4 y candidatos P0/P1 son una guía futura: esta petición sólo incorpora documentación y depura el proyecto. No se ejecutaron sus optimizaciones ni una compilación nueva.

| Afirmación del adjunto | Código216 comprobado | Tratamiento correcto al continuar |
|---|---|---|
| §4.1: Painter de luces ya agrupa vértices | `JourneyLightingGL::Painter::rect` aún usa glBegin/glEnd por rectángulo; no están `rectBatches`/`rectQuads` de ese parche | Parche descrito no recibido; revisar/diseñar implementación y probarla antes de declararlo integrado |
| §4.2: tinte cacheado por tramo/celda | `JourneySuitArt::tint` y `SceneArt::wetTint` aún consultan por píxel opaco | La comparación de24casos es una declaración del documento externo, no QA actual |
| §4.3: clave fija de nave clásica | `SceneArt::shipKey` y la clave de `drawShip` siguen siendo `std::vector<double>` | No es `std::array<double,34>` en este árbol |
| Targets de pruebas del parche | No existen `test-liquid-tint-cache` ni `test-journey-lighting-batch` en Makefile216 | No ejecutar sus nombres como si estuvieran disponibles ni atribuirles PASS |
| Base del informe |215; proyecto actual216 |216 ya añade ocupación para atraque/restauración de jardines: conservarla, no trabajar contra215 accidentalmente |

**Primer paso concreto de una futura implementación:** fijar baseline216 y del mantenimiento documental, inspeccionar los candidatos y usar instrumentación existente (`hardware::Report`/`JourneyDiagnostics`) con escenas y configuración controladas. Si se dispone del EM250, medir allí renderer/driver, actualización, envíoCPU y Swap por separado. Este entorno no certifica su GPU ni sus FPS. Si no hay acceso físico, separar resultados locales y lo pendiente en el portátil.

Después elegir un bloque acotado según evidencia; no ejecutar todos los candidatos de golpe. Para validar los tres parches descritos se necesitan sus fuentes o una implementación explícita posterior con oráculo independiente. No basta el documento para asumir el código. No congelar animaciones, bajar defaults o duplicar cachés.

### Pendientes técnicos previos conservados

Aves55, solar56App y arco52 siguen como pendientes/candidatos de la tabla7, sin quedar resueltos por el nuevo informe. Para aves, inspeccionar `sail.hpp::Habitat::{bind,near,crown}`, `landingFor`, `cruiseFloor`, `sail_state.hpp` y sus reseteos. `bind` retorna por cantidad y columnas; comprobar mutaciones reales, no declarar un bug sólo a partir de un riesgo teórico. `near` conserva orden por columna y puede repetir columnas envueltas: no sustituirlo directamente por candidatos únicos de207 sin demostrar equivalencia.

Para solarApp, seguir `SaveMeta::origin`/`catalogueOrigin` y el contexto App; Journey ya resuelve cuerpo/estrella/padre de luna. No inferir identidad a partir de la semilla de terreno ni añadir un segundo haz diurno al Host. Cualquier cambio tiene su propio plan217, baseline, pruebas y cierre; no repetir216.

## 9. Pruebas efectivas y límites

### 9.1 Ronda 216: resultado final

Única ejecución oficial: scratch identificado como `216-o7kxued2`; seis grupos PASS, salida 0. No se reejecutó el cierre para redactar este informe.

| Grupo | Resultado efectivo |
|---|---|
| CPU 64 bits O2 | 20 350 checks nuevos; regresión CPU203 literal: 3538 |
| i686/Atom/SSE2 | 20 350 checks nuevos; CPU203: 3538 |
| ASan/UBSan/LSan 64 bits O0 | 20 350 checks nuevos; CPU203: 3538 |
| Siembra App SDL histórica sin modificar | 28 checks, seis renders, tres fases, guardar/cargar, cortar/replantar y soporte; GL0 |
| Host UI203 SDL literal | 1492 checks, guardar/cargar/F5/AUTO/legacy/Selene; GL0 |
| Paridad visual App 215/216 | 18 pares exactos: seis presets × tres resoluciones, con la misma identidad visible216 en ambos lados |
| Portada e intro | Dos pares adicionales exactos |
| Resolución interactiva203 | Tres elecciones, migración, wrap, ratón/teclado, resize y reinicio; GL0 |

Cobertura específica: oráculo independiente de ocupación en ambas reglas; 150 pares de atraque y 25 lotes de jardín contra kernels completos215 con sólo namespace renombrado; 70 posiciones de inyección de asignaciones (19 rechazos preservan estado y 51 éxitos, incluido el fallo opcional de la máscara); cinco tipos de planeta × tres semillas × cuatro escenarios, más fallback de atraque sobrecota. Se compara la siembra directa, consumo, ocupación y compactación contra215.

Evidencia persistida: `qa-rounds/qa216/` en el ZIP. Contiene 154 archivos más `SHA256.json`, tres fuentes baseline, dos oráculos, procedencia, logs, tres PNG y hashes de 55 BMP. Los 1964 archivos previos protegidos se cotejaron intactos. Se retiraron 12 ELF temporales propios, 53 238 896 B; sus hashes quedan inventariados. No son ejecutables de distribución ausentes por error.

### 9.2 Medición de 216

Cinco pares alternados O2, 6000 árboles y 8192 columnas; incluye construir índices, validar y copiar. Medianas:

| Trabajo por muestra | 215 | 216 | Alcance de la mejora |
|---|---:|---:|---|
| 100 búsquedas de atraque | 35,025 ms | 6,21016 ms | ≈5,64× en esa operación aislada |
| 8 restauraciones de jardines de 1500 árboles | 75,2697 ms | 2,79896 ms | ≈26,89× en esa operación aislada |

No es un benchmark global de carga ni de FPS. No garantiza mejora en listas pequeñas, mundos muy dispersos o hardware diferente; inicializar la máscara tiene coste.

### 9.3 Cobertura reciente anterior, no repetida íntegramente en 216

- 215: CPU 6385 por arquitectura/variante declarada, oráculo de 4140 feedbacks; SDL App 58 078 checks/GL0; escala/FBO/HUD/adaptación/controles y 18 pares default más portada/intro. Ver logs y cierre215.
- 214: nueve efectos clásicos y sus controles, persistencia y paridad default. No confundir esa QA de fuentes con la compilación i686 posterior.
- 212–213: FBO/adaptación Host y contextos/vegetación App; contratos y cierres conservan el detalle de invalidación, OOM y comparación RGBA.

Los resultados históricos no se convierten en «recién ejecutados en216». Los corpus históricos ausentes de ship/cultivation no se inventaron ni regeneraron para afirmar sus antiguos miles de casos; 216 usa los kernels215 y las regresiones disponibles indicadas.

### 9.4 Lo que NO se probó/certificó

Hardware físico EM250/Atom N270/GMA950; FPS/GPU físicos; musl o ABI de distribuciones antiguas; SDL de32bits con sanitizadores; audio y mando físicos; campaña Web completa; todos los módulos originales por mera inspección de los nombres de archivos. Tampoco se ejecutó una nueva matriz del juego al añadir esta documentación.

## 10. Paquete, compilación y restauración

### 10.1 Archivos de distribución identificados

- Proyecto216 original en Drive: `voyager-native-0.216.0-proyecto.zip`, 65 507 346 B, SHA256 `013fb63322957e6e1925888ffa8743d9127397abf588bd7e9a25a7c7d902897b`.
- Enlace original: https://drive.google.com/file/d/1xA0cNfPYk-UiY7LD2pww7NKAFaYNfutS/view
- El ZIP depurado conserva código, recursos, referencias de datos, QA e historia y sustituye el conjunto documental por el vigente más el adjunto EM250. Su recibo tiene tamaño y hashes propios, no los del ZIP original.
- Último jugable local214i686: 4 283 754 B, SHA256 `63086b1be996dac3967b291bf6e9e7e5b20a917961222f454b65a711236468a4`. No se incluye ni se recompila al documentar216.
- Ese jugable214 fue enlazado dinámicamente con requisitos observados GLIBC2.38/GLIBCXX3.4.32 y bibliotecas SDL2/OpenGL/zlib32; no promesa de Void antiguo o musl. Una compilación futura en otro sistema tendrá su ABI propia.

### 10.2 Qué contiene el proyecto

`src/`, `assets/`, `tests/`, `tools/`, `reference/`, `rounds/`, `cierres/`, archivos raíz y QA conservada; QA externa retenida en `qa-rounds/`. `VERSION-GIT.bundle` conserva historia y etiquetas. `reference/original-1.7.37/` y los deltas permiten reconstruir las bases completas fuera del árbol.

No incluye `.git/config`, credenciales, instrucciones operativas externas, cachés de compilación, perfiles personales ni un binario216 de distribución. El árbol extraído contiene datos no versionados que un `git clone` del bundle no restituye por sí solo.

### 10.3 Recuperar Git sin perder el complemento

Restaurar primero en una carpeta nueva. Desde el árbol extraído puede clonarse el bundle a otra carpeta:

```sh
git clone VERSION-GIT.bundle ../voyager-git-216
```

El clon conserva historia; las referencias/QA no versionadas deben conservarse aparte o copiarse de forma deliberada desde el snapshot. Los documentos actuales sí están en el commit de mantenimiento. La documentación depurada pertenece a un commit de mantenimiento posterior; **no modifica el commit ni la etiqueta ronda-216**. El bundle actualizado incluye ese mantenimiento y permite recuperar también los documentos retirados desde216.

### 10.4 Restauración offline de originales

Desde la raíz extraída, con Python3 y destinos nuevos externos:

```sh
OUT=$(mktemp -d)
python3 tools/restore-base1750.py "$OUT/base1750" "$PWD/reference/original-1.7.37"
python3 tools/restore-base1756.py "$OUT/base1756" "$OUT/base1750"
python3 tools/restore-base1757.py "$OUT/base1757" "$OUT/base1756"
```

Las herramientas validan hashes; no requieren descargar de nuevo el original. No ejecutar el contenido original como si fuera un instalador. Mantener los deltas y el original137: son dependencias de restauración, no referencias prescindibles por antiguas.

### 10.5 Compilar y repetir una prueba enfocada

Seguir `COMPILAR-DEBIAN13.md` y los scripts de recompilación del árbol; Linux con compilador C++17, pkg-config, SDL2/OpenGL/zlib para la arquitectura elegida. `make ARCH=i686` necesita dependencias y configuración pkg-config32 correctas; `make` nativo no demuestra compatibilidad con una CPU32. No se recompiló al generar este documento.

Ejemplo de reproducción CPU216 en un entorno preparado, sin usar el script de cierre:

```sh
QA=$(mktemp -d)
g++ -std=c++17 -O2 -ffp-contract=off \
  -I"$PWD/qa-rounds/qa216/oracles" -I"$PWD/src" \
  tests/proximity216_tests.cpp -o "$QA/proximity216" -lz
"$QA/proximity216"
# Opcional: "$QA/proximity216" bench
```

Es una receta, no otra prueba ejecutada al redactar. **No volver a lanzar `round_close.py` con el plan216:** el cierre/tag ya existen. Además, la fase focused del runner216 exige HEAD215 por diseño pre-cierre; no es un lanzador genérico poscierre que pueda repetirse sin preparar su baseline.

## 11. Depuración documental y jerarquía de lectura

Se retiraron del árbol activo los planes de bases anteriores, resúmenes ESTADO115–122/INFORME106, WORKSPACE/USER-REQUIREMENTS acumulativos y notas intermedias de referencia ya superadas. Se retiran también la antigua matriz1.6.7 y el recibo textual aislado de1.6.11; no se borran originales, deltas, corpus, QA ni cierres. Las rutas eliminadas se inventarían en `documentacion/DEPURACION-216.json` y se recuperan desde `ronda-216`/historial, además del paquete anterior.

`README.md` es la única puerta de entrada; este reporte es la autoridad documental de estado. `PLAN-1x1-1.7.57.md` sólo coordina el siguiente bloque; los contratos conservados definen invariantes técnicas. Se eliminaron sus listados antiguos de pendientes que contradecían rondas posteriores. `reference/active-version.json` se redujo a metadatos vigentes, sin claves históricas que afirmaban versiones, formatos o jugables anteriores.

Los cierres y planesJSON de ejecución son **evidencia histórica inmutable**, no una lista de trabajo actual. Las referencias originales contienen documentos históricos como datos de comparación/restauración: no se editan para modernizar sus versiones. Los runners pre-cierre/pinned sólo se ejecutan en su baseline y contexto correctos; para reproducir una ronda histórica, recuperar su tag/entradas. No volver a ejecutar un cierre ya terminado porque una caché local no exista.

El roadmap posterior199 y sus estimaciones no son vigentes. No hay una estimación numérica actual de rondas restantes. Fechas de cierres pueden proceder del reloj del contenedor; se mantienen sin reescribirlas. Un cierre «sin Drive» describe la operación de aquella ronda, no impide que haya subidas posteriores solicitadas.

## 12. Fuentes y alcance de esta documentación

Fuentes primarias: código216 intacto, cierre/plan216, QA216 persistida y contratos gráficos depurados. La evidencia histórica adicional sigue en los cierres y en Git. `documentacion/DEPURACION-216.json` enumera retirados, hashes previos y comprobaciones de preservación; el manifiesto del snapshot verifica los miembros del paquete.

El adjunto EM250 se guarda íntegro con su SHA256. Su autor describe otra copia215: las afirmaciones de parches y pruebas no presentes se distinguen explícitamente en el apartado8. La revisión no implementa esos parches, no completa solarApp ni produce resultados nuevos de rendimiento. La próxima implementación parte del código216 con el mantenimiento documental actual, y tiene su propio plan; no reabre216.
