# Procedencia · hito 0.13.0

## Fuente activa única: Voyager 1.6.7

Proyecto proporcionado por el usuario mediante Drive: `voyager-1.6.7-proyecto.zip`.

SHA256 del ZIP original:

```
8d88bdf458f3b0441f6ef8b9bf1a1392ea0229c15af3cbcb78dc81ed1879b1b7
```

Las fuentes bajo `original-1.6.7/` se usan sólo para extracción de arte, datos y vectores de comparación. No son dependencias de ejecución: el ejecutable no carga JavaScript ni necesita navegador. Desde 0.4 todas las herramientas de construcción consultan esa carpeta. La fuente anterior 1.6.6 y las entregas antiguas están archivadas en Drive; consultar `LIMPIEZA.json` y los comprobantes de respaldo.

El port conserva trabajo parcial iniciado en 0.2. Regenerar los recursos con 1.6.7 no implica que todos los módulos del juego estén traducidos o validados; consultar `MATRIZ-1.6.7.csv`.

## Recursos de escena y presentación

`world.bin` es una instantánea de `new Planet({seed:12345,widthTiles:256})` conservada para QA. Desde 0.8 el terreno en ejecución se genera en C++ y ya no lee ese archivo ni lo usa como fallback. Los fotogramas de actores se rasterizan con `@napi-rs/canvas` desde funciones originales; puede haber diferencias respecto a Canvas de un navegador. No abarcan toda la animación procedural.

El terreno se recompone con un port C++ de Strata. Panoramas y vegetación se extraen de las funciones originales; cielo, nubes y desplazamiento se calculan nativamente. Luz local, interfaz y actores siguen incompletos. Las referencias de entorno comparan subsistemas, no una partida completa.

`startup.vyp` contiene capas originales, estados gráficos de interfaz y sprites recortados de actores, con muestreos a 30 poses/s. Tiempo, movimiento, meteoros, partículas ambientales, fundidos y barrido de película se ejecutan en C++, no como vídeo ni JavaScript. Audio de intro: datos originales de partitura con sintetizador SDL propio; identidad con Web Audio no demostrada.

Las comparaciones de la película no son idénticas; ver README y `qa/startup-comparison.json`. La cabina coincidió en ambas muestras comparadas. El arte original no recibe una licencia nueva.

## Gestión de partidas 0.4

`slots_ui.js`, `saves.js` y etiquetas de `texts.js` 1.6.7 sirven de referencia para selector/confirmaciones y política de Continuar. `save-policy-golden.txt` se genera ejecutando funciones originales, y lo consume la prueba C++ en ambas arquitecturas. Comparación visual del selector de guardado vacío ES/EN en `qa/slots-comparison.json`, con diferencias de rasterizado declaradas.

Persistencia nativa independiente: v1 legado y v2 con metadata/miniatura/checksum. No equivale a JSON/IndexedDB de la web ni importa partidas web. Tres manuales más auto nativo índice 3; el auto original usa índice 6 porque además tiene banco importado. No se reutilizan índices web sin conversión. El banco importado, exploración/galaxia completas y equivalencia visual de todos los estados están pendientes.

## Ajustes/audio/vista 0.5

`settings_panel.js` es la referencia de estructura, etiquetas y navegación. La consola C++ es una adaptación de píxeles, no se declara identidad con el panel DOM/CSS. `mixer.js` y `effects.js` se ejecutan en `tools/export_settings.cjs` para producir `settings-golden.txt`; `foley_bank.js` produce `wind-golden.f32`, 41895 float32 mono/22050Hz. El sintetizador nativo sigue su semilla xorshift, filtros y envolvente; sólo ese timbre está trasladado. La salida SDL utiliza interpolación y ganancia lineal con rampa; no reproduce el compresor completo de Web Audio. Las preferencias de canales sin implementación no generan efectos falsos. El zoom amplía el área de mundo dibujada y su apuntado inverso; no cambia coordenadas/colisiones físicas ni amplía el HUD.

## Banco/intercambio 0.6

El banco importado se basa en separación, cupo, confirmaciones y política de `SaveSystem` 1.6.7. `tools/export_save_bank.cjs` ejecuta `resumeRecord` original para diez vectores adicionales; también genera un JSON sintético correcto con `writeSaveFile` original para verificar que el port no lo acepte como si ya pudiera restaurarlo. La interfaz del banco reutiliza el diseño `slots_ui.js` (cuatro pantallas vacías local/importado ES/EN comparadas). Las pantallas de selección/ruta de intercambio son sustitutos SDL propios, no copias del diálogo DOM/OS.

`src/save_exchange.hpp` implementa un contrato nativo separado y limitado, descrito en `NATIVE-EXCHANGE.md`. No se atribuye al parser JSON/CRC32/ediciones original una traducción que aún no tiene. No hay generación de mundos ni importación de estados desconocidos, ni se descartan silenciosamente campos de una partida web.

## Validación de intercambio web 0.7

`tools/export_web_contract.cjs` ejecuta el lector y el orden de ediciones originales sin modificar. El lector JSON C++17 y CRC32 son propios, no incorporan un motor JS. Catálogo de 18 IDs de carga derivado de inventory.js, no inventario jugable. 754 casos del lector, 225 comparaciones, cuatro recetas de límites, 2 649 comprobaciones/entradas de robustez por arquitectura y ocho capturas SDL ES/EN. Se declaran límites globales adicionales y alcance no universal en WEB-SAVE-CONTRACT.md. Validar no significa convertir, ni restaurar estados, ni implementar LR-01 jugable. No se toca el archivo revisado.

## Generación inicial 0.8

`tools/export_generation.cjs` ejecuta Planet/util/orbital_climate 1.6.7 sin modificar y exporta 44 terrenos completos, sus perfiles y metadatos iniciales; 495 vectores ruido/fBm. `src/world_generation.hpp` porta esa etapa inicial; runtime sólo habilita el planeta de referencia mientras el arte siga precalculado. Huella inicial FNV derivada del flujo VYW1 original. 42 364 comprobaciones por arquitectura; 3 052 148 tiles sin diferencias; pruebas SDL sin fixture. Se incluye partida sintética v2 del ejecutable i686 real 0.7 con procedencia/hash adyacentes; no datos de usuario. Ver GENERATION-1.6.7.md para alcance/dominio y dependencias de libm, ecología, renderer y persistencia aún pendientes.

## Campos geológicos 0.9

`tools/export_terrain_fields.cjs` usa los 44 casos originales de generación y añade sólo acceso de exportación a inks para obtener oráculos, sin cambiar fórmulas ni rasterizador del juego. `src/strata_fields.hpp` porta tintas, folio y paletas; Strata::generate conecta perfiles/biomas de la misma instancia generada al renderer. Ya no se lee terrain-fields.bin al jugar. 12 302 514 bytes exactos, 1 041 placas / 3 717 120 píxeles; RGB opaco/alfa exactos, semitransparencia bajo tolerancia Canvas declarada. 28 527 checks por arquitectura, sanitizadores64 y SDL sin mundo/campos. Vegetación/horizonte y persistencia por planeta siguen pendientes. Detalle: TERRAIN-FIELDS-1.6.7.md.

## 0.10.0 — arte procedural de paisaje/plantas bajas

`landscape.hpp` traslada fórmulas/primitivas/paletas de land_horizon.js y herb/leaf/herbShape de land_flora.js, más hongo/cristalillo/hueso de vegetation.js, todos de la referencia1.6.7. `export_landscape.cjs` genera oráculos sin modificar esos módulos. Ver LANDSCAPE-1.6.7.md para muestras, tolerancias y límites. La app genera estas capas en C++; los árboles y otros recursos aún usan arte exportado. Sin intérprete JavaScript ni navegador en ejecución.

## 0.11.0 — árboles/copa/raíces

`tree_art.hpp` traslada roble/conifer/succulent/sapling/tiny/spec/plantShape/botanicalHit/raíces y brisa de land_flora.js1.6.7 y muerto/cristal/seco de vegetation.js1.6.7. Escena alimentada por árboles/biomas generados enPlanet, sin originalFoliage ni lectura scenery.vyp. `export_trees.cjs` añade sólo exports de inspección de caches/roots al ejecutar la referencia, no cambia algoritmos. Datos RGBA comprimidos y pruebas enreference/tree-generation, límites enTREES-1.6.7.md. No árboles simplificados ni imágenes generadas porIA.


## 0.12: arranque y tamaños nativos

Optimización C++ del compositor existente: no se regeneran ni reducen los recursos originales. El oráculo `startup-compositor-0.11.hpp` es el Canvas anterior con namespace y rutas de include adaptados; se conserva sólo para QA. `startup-frames-0.11.tsv` recoge las huellas de322fotogramas anteriores. El selector de resolución de ventana es una adaptación SDL nueva, no un traslado del selector de escaladoDOM original. No introduce dependencias de ejecución ni multijugador.


## 0.13.0 — posiciones ambientales generadas en ejecución

`atmosphere.hpp` traslada buildStars/buildClouds/drawStars/drawClouds de render.js1.6.7; los presets provienen de core/effects.js. `export_atmosphere.cjs` ejecuta esos métodos sin modificarlos y registra campos/fillRect, no rasteriza un Canvas sustituto. Oráculos comprimidos enreference/atmosphere-generation. El encabezado visual_data.hpp ya no contiene las posiciones exportadas, aunque visual.json se conserva para QA/herencia. Ningún JavaScript/JSON/oráculo se carga al jugar.

Los PNG bajo atmosphere-generation/native-0.12-night proceden del binarioi686 de la entrega0.12 (SHA y procedencia junto a los archivos), no del originalJS. Comprueban que cambiar a generación nativa no altera su imagen fija; la equivalencia con métodos originales usa otro oráculo independiente de campos/órdenes. VerATMOSPHERE-1.6.7.md para cobertura y límites.


## 0.14.0 — contrato nativo de planeta y selector de prueba

planet_identity.hpp y PLANET3 son infraestructura C++ propia, no una transcripción del formato JSON web. Utilizan Options/Planet y firma ya contrastados con44planetas1.6.7. El nombre procede de randomName trasladado; el rango de Otra semilla sigue newSeed de scene_title.js, con random_device/distribución C++ en lugar de Math.random. La pantalla SDL nueva está rotulada de prueba y no se atribuye al mapa/galaxia original. No se generó arte nuevo ni se sustituyeron oráculos. Se preservan lectores antiguos existentes sin invertir en migraciones ni prometer compatibilidad; partidas de esta etapa en directorio separado. Ver PLANET-SAVE-0.14.md.


## 0.15.0 — modelo y cinemática EVA secos

`eva_art.hpp` traslada primitivas/articulaciones y dibujo seco de eva_model.js1.6.7, con cinemática/mezclas de player.js y colisiones actor_terrain. No imágenesIA ni nueva interpretación de gráficos. `tools/export_eva.cjs` ejecuta módulos originales sin modificar para imágenes Canvas, anclajes y evolución de19campos; sólo excluye callbacks aleatorios de polvo/huellas del corpus físico. Fixture de tres planetas originales y siete geometrías sintéticas. Fuentes y hashes en eva-1.6.7/report.json. El guardadoEVA4 es contrato nativo propio, no SaveSystemweb. Artículos de livery, natación, placas térmicas, herramienta y supervivencia no se atribuyen a esta implementación seca. Ver EVA-1.6.7.md.


## 0.16.0 — broca seca y minería de bloques

`tool_art.hpp` traslada la carcasa broca de tool.js/equipment_ink y quarryMark de land_strata; `drill.hpp` traslada selección/encadenado y rama tile de updateTool. No imágenesIA ni nuevas aproximaciones del arte. Oráculo NodeCanvas de fuentes originales sin editar, con harness individual sintético para el método updateTool; hashes por fuente y método extraído en drill-1.6.7/report.json. RGBA del modelo y RGB GPU de composición broca/fisuras exactos en corpus, no promesa para haz/composición global. No inventario/capacidad reales, fuego/calor, plantas/facetas/protecciones, rendimiento especial ni audio completo. Ver DRILL-1.6.7.md.


## 0.17.0 — mochilaEVA y recogida con capacidad

Inventory original1.6.7 se contrasta en54000operaciones sin alterar métodos. Catálogo y patrones/paletas de inventario/pack_icons se generan eninventory_data.hpp; no arteIA. IconosRGBA12/18pxexactos. pack_ui usa geometría/paleta/fuente original para un subconjunto EVA explícitamente parcial; pruebaGPU compara con CPU nativo, no con toda inv_ui.js. harvest integra admisión sin pérdida y rendimiento de minerales para planetas soportados. PACK5 es un contrato nativo propio, no SaveSystemweb. Hashes y límites eninventory-1.6.7/report.json eINVENTORY-1.6.7.md. Bodega/fabricación/disparo y los estados de interfaz restantes siguen pendientes; no se incorpora multijugador.

## 0.18.0 — bodega: depósito/consulta y guardado

`cargo.hpp` traslada política originalcargo.js, arnésVM de fuentescargo/inventory/util sin editar, sóloTILE16 como adaptador del mundo.24000casos/230990checks por arquitectura; política de cabina/transición cubierta en pruebas, no cabina jugable. Depósito exterior conectado al pie geométrico original referido al dibujo actual enspawnX; no berth/posición original ajustada ni rampa/embarque/vuelo. Consulta32huecos/dospáginas, no manipulación interna ni retirada mientras no se porte cabina. `CARGO6` es contrato nativo propio.79GL/arquitectura,24paneles comparados conCPU nativo, no UI originalcompleta. Sin arteIA ni cambio de oráculos anteriores. VerCARGO-1.6.7.md.

## 0.19.0 — Alondra en superficie

`ship_surface.hpp` traslada berth/patines/despeje/foot/deck y apoyos de pose desdeShip1.6.7; reservas originales contrastadas como política, aún sin estructuras montadas. `ship_art.hpp` dibuja patas/anclajes/pasarela exterior desplegada; placa de fuselaje/detalles fijos de outside extraída del modelo original sin reinterpretación ni arteIA. Original draw completo permanece como oráculo,2400geometrías y96imágenes×2escalas. Escala1 RGBAexacta; .8 no idéntica, límites enSHIP-SURFACE-1.6.7.md. No estados de embarque/piloto/cabina/vuelo. Geometría compartida con carga;SHIPv7 contrato nativo propio para x estacionaria, no formato web.

## Ronda031 — familia terrestre de jardín

Port parcial independiente de `prairie_sites.js`, `prairie_life.js`, `meadow_herd.js` y `prairie_art.js`. Autoridad original intacta; hashes y corpus en `reference/prairie-1.6.7/report.json`. Exportador `tools/export_prairie.cjs`:119planetas/19200pasos/3000rayos/512poses. Exactitud32/64 y RGBA/GL verificadas; no se portan aves, claros compactos ni patrullas/disparo jugables. Persistencia nativa13 propia, sin conversión de fauna web. Contrato/evidencia/límites en `reference/PRAIRIE-1.6.7.md`.

## Velarias032

Port físico/arte de sail_route/prairie_sites/prairie_life/prairie_art1.6.7, sin alterar los originales.192copas/28800pasos/115200estados/896poses de oráculo independiente;24,313,965checks CPU por arquitectura incluyendo reanudación. RGBA y GL originales exactos, sin arteIA. Contrato nativo14, no conversión de faunaweb. Fuentes/hashes y límites en `sails-1.6.7/report.json` y `SAILS-1.6.7.md`. Amplía aves/posaderos del subconjunto031, no combate/patrullas ni claros compactos.

## Sonidos de acciones033

`action_audio_data.hpp` contiene21cues exportadas de foley_bank1.6.7;19disparadores jugables conectados.111122samplesfloat32 maxerror0 en32/64. `action_sound.hpp` contrasta wildlife/nearSound/mineralCue y acceso de Soundscape reales;7fuentes originales intactas, hashes en action-sound-1.6.7/report.json. Tonos de scene_game conservan parámetros pero no se afirma equivalencia bandlimitedWebAudio; frecuencia variable de la broca usa azar acústico separado. Sin cambios de física/guardado14 ni arteIA. Alcance/límites en ACTION-SOUND-1.6.7.md.

## Ronda034 — cuaderno

Fuentes originales cabinet/cabinet_ui/inventory/panel_ink y botón de supply_ui; extracción por `tools/export_field_book.cjs`. Informe de hashes/corpus `reference/field-book-1.6.7/report.json`. Catálogo y parámetros Foley generados en headers; lógica/UI C++ en field_book/field_book_ui.3000pasos,60paneles originalesRGBA,2cues6175samples; sin texturas nuevas ni sustitución de originales. `reference/FIELD-BOOK-1.6.7.md` distingue dependencias pendientes y nivel de validación. Save15 conserva conocidos/sin leer con validación transaccional; no añade recursos ni migración garantizada.

## Ronda035 — entradaPC

`pc_controls.hpp`/`sdl_pad.hpp` integran el subconjuntoPC de standard_pad/controls y padToolPoint real. Exportador `tools/export_pc_controls.cjs`;12000pasos originales y hashes en `pc-controls-1.6.7/report.json`. Mando no incorpora JS de ejecución ni recursos nuevos. PruebaSDL virtual/App y regresión32/64; cifras finales en acta/log035. L3 cuaderno y pausa con ayuda en vez de radar son adaptaciones explícitas, no equivalencia total. **Táctil excluido por instrucción del usuario, no deuda.**

## Ronda036 — arrastrePC

Modelo pack_pointer.hpp basado en handlersPC originales sin modificar. `tools/export_pack_pointer.cjs` ejecuta los handlers reales24000eventos e Inventory.move8000casos; fuente/corpusSHA en pack-pointer-1.6.7/report.json. PackUI/App reutilizan inventario/paleta/iconos: no débito hasta release; ghost33x15 y protección por foco/captura/geometría/página/carga. No texturas ni JS de ejecución nuevos. Mezcla teclado/mando cancela ratón como adaptación explícita; UI completa no reclamada, táctil excluido. Estado final en acta/log036.


## Ronda037 — guíaPC

`pad_guide.js` original sin modificar proporciona panel/paleta/silueta por posicionesSTD. `export_pc_guide.cjs` registra órdenes originales en geometry.txt/report.json, no recrea una guía desde reglas propias. `pc_guide.hpp` adapta explícitamente los textos a controles nativos soportados y añade páginasPC/contextos reales. Los círculos son elipsepixel nativa, no antialiasCanvas. Sin texturas nuevas ni JavaScript de ejecución; los oráculos previos siguen idénticos. `PC-GUIDE-1.6.7.md` distingue esta adaptación de equivalencia visual/textual integral. Táctil excluido por instrucción permanente.
