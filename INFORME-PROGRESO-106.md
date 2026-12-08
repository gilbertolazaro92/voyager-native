# Progreso lado a lado — original 1.6.11 vs. port 0.106.0

**Corte: fuentes 0.106.0 · 3 de diciembre de 2026.** Actualización solicitada expresamente del informe comparativo. El informe 102 y sus evidencias se conservan intactos; esta edición no es una nueva campaña completa del original.

## 1. Balance honesto

**Estimación global: 58 % del alcance individual objetivo; margen orientativo 53–63 %. Sin aumento redondeado respecto al informe 102.** Es una valoración técnica ponderada, no una medición automática, porcentaje de código ni estimación del tiempo restante.

El port mantiene una superficie base ampliamente funcional y una Expedición local experimental con vuelo, visita/servicios del astillero y regreso. Las rondas 103–106 han mejorado la autoridad de recursos, reducido reconstrucciones innecesarias y reunido simulación ya existente; 106 añade el servicio efectivo del traje cautivo durante el regreso. Eso merece crédito técnico, pero **no equivale a cerrar un nuevo gran bloque de contenido**.

**Bloqueo principal sin resolver:** volver del astillero, desembarcar y continuar toda la EVA/minería/daños/recuperación/ecología con mejoras y recursos actuales, terreno excavado y archivo conjunto. La EVA de la superficie base sí funciona; la EVA de regreso en Journey sigue cerrada. El nuevo tick 105 y el servicio 106 no deben confundirse con ese hito terminado.

**Fuentes frente a ejecutables:** esta revisión describe fuentes 106 y sus consumidores probados. Último paquete jugable x86_64=102; i686=086. Las funciones nuevas 103–106 no se incorporan por sí solas a esos binarios. No se ha emitido una distribución jugable 106.

## 2. Leyenda y criterio

- **J:** integrado en un recorrido de App/Host nativo; no certifica paridad total. Para novedades 106 se indica expresamente que aún son fuentes, no una distribución nueva.
- **P:** parcial o ruta restringida; falta continuidad, integración o contenido.
- **N:** núcleo preparado y probado, sin recorrido completo equivalente.
- **F:** no hay equivalencia jugable acreditada; puede existir infraestructura.
- **Fuera de alcance:** táctil, multijugador, chat/red webxdc, Windows y ejecución en navegador. No se cuentan como deuda.

Se conserva el inventario comparativo 102 para áreas no modificadas y se revisan los consumidores actuales de recursos, física, superficie y archivo. No se ha rehecho una auditoría exhaustiva función por función ni todas las pruebas históricas. Un archivo.hpp o un contador de tests no convierte por sí mismo un sistema en jugable.

## 3. Comparación lado a lado

### Presentación, controles y soporte

| Sistema | webxdc 1.6.11 | Port — fuentes 0.106.0: estado y límite |
|---|---|---|
| Arranque, título, introducción y menús | Escenas de presentación, inicio, pausa y acceso a la partida. | **J.** Frontend nativo, secuencias y menús integrados. No se certifica identidad audiovisual de todas las escenas. |
| Ajustes, ayuda, calidad y resolución | Configuración y asistencias del juego web. | **J.** Paneles, perfiles de calidad y adaptación de ventana nativos; funcionamiento comprobable sin navegador. |
| Controles | Interacciones web adaptadas a sus dispositivos. | **J.** Ratón, teclado y mando SDL. El mando virtual está probado en arneses; no equivale a certificar todos los mandos físicos. Táctil excluido expresamente. |
| Audio y feedback | Ambientes, eventos, acciones, música/secuencias según escena. | **P.** Audio nativo y numerosas señales de superficie/Expedición conectadas. Falta paridad global. La prueba nueva usa audio dummy, no altavoces reales. |
| Motor y plataforma | JavaScript/Canvas dentro de webxdc. | **J para la base nativa.** C++/SDL2/OpenGL 1.4, sin navegador ni JavaScript de ejecución, sin shaders/FBO propios. Últimos ejecutables distribuidos: x86_64=0.102.0; i686=0.86.0. Esta ronda sólo actualiza fuentes. |

### Mundo, EVA y superficie

| Sistema | webxdc 1.6.11 | Port — fuentes 0.106.0: estado y límite |
|---|---|---|
| Catálogo de sistemas, cuerpos y semillas | Estrellas, planetas, lunas y propiedades procedurales. | **J/P.** Generación, inspección y selección de nueva partida integradas. Elegir un cuerpo al crear partida no es viajar hasta él. |
| Terreno, estratos y excavación persistente | Mundo procedural, minerales y modificaciones del jugador. | **J.** Generación y ediciones guardadas; se distingue el terreno natural de las excavaciones. No se repuebla con estructuras nuevas al cargar un terreno antiguo. |
| Conjunto completo de emplazamientos originales (`fieldLayout`) | Ensambla lugares, reservas, recursos y encuentros del cuerpo. | **N/P.** Hay ensamblado mecánico y ramas integradas, pero no el conjunto completo en la partida. Es una de las causas de que catálogo equivalente no signifique mundo totalmente equivalente. |
| Movimiento EVA, jet y acceso a nave | Desplazamiento, física, traje, rampa, escotilla y cabina. | **J en superficie base; P global.** La EVA normal funciona. En Expedición la cabina y el vuelo tienen otro dueño; no existe todavía desembarque de regreso con EVA completa. |
| Minería y herramienta | Alcance, orientación, tiempos, rotura y recursos. | **J.** Minería real con mochila, excavación y recursos; núcleo usado por App. No disponible como EVA libre en Journey/Expedición. |
| Servicio del traje durante el regreso | Player.service recarga escudo después de su demora; ScrewUnit enfría/desbloquea sin disparar en cabina. | **Integrado en fuentes 106.** El dueño ReturnFlight actualiza recibo, State y física juntos. Mantiene máximos comprados, guardado y suspensión por modal/foco. No disponible todavía en el binario distribuido102; no habilita EVA. |
| Mochila, favoritos y recogida | Pilas, límites, protección y botín. | **J.** Inventario real, selección/protección y operaciones de pilas. No se atribuye ninguna función multijugador. |
| Bodega y transferencias de cabina | Envío y retirada entre mochila y nave. | **J/P.** Superficie y cabinas habilitadas de Expedición; cantidades y favoritos sobre stock vigente. En regreso exige nave realmente aterrizada y cabina permitida. |
| Flora, árboles, cultivo y recolección | Vegetación, crecimiento y efectos de excavación. | **J/P.** Sistemas de superficie integrados, conservados por el estado CPU; no todos los lugares/ecosistemas originales están cerrados. |
| Pradera, fauna y aves | Vida ambiental, desplazamiento, reacciones y representación. | **J/P.** Fauna terrestre/aves y vegetación participan en la superficie; cobertura local, no certificación de todos los contenidos originales. |
| Agua, flujo e inmersión | Agua superficial/subterránea, excavación y traje. | **J/P.** Líquidos, colas de simulación e interacción local integrados. No están conectados a una EVA de regreso de Expedición. |
| Hielo, rotura y sincronización | Placas, apoyo, fractura y agua. | **J/P.** Simulación y estados de superficie funcionales. Quedan límites de catálogo/recorrido y paridad global. |
| Lava, contacto térmico y quemaduras | Medio volcánico, peligro y efectos persistentes. | **J/P.** Integrados con daños y estado térmico en superficie. No equivalen a supervivencia Journey completa. |
| Clima, día/noche, iluminación y ambiente | Meteorología, luces y feedback de exposición. | **J/P.** Sistemas locales y luces funcionales. No se afirma reproducción exacta de todos los relojes/partículas al cargar ni de todas las escenas originales. |
| Muerte, carga sellada y recuperación | Pérdida/retorno y continuidad local. | **J/P.** Recuperación de superficie integrada; no devuelve fraudulentamente la carga sellada. Falta unirla a la expedición extendida. |
| Termoxita e iolita | Depósitos y extracción según cuerpo. | **J/P.** Extracción y persistencia; geología de catálogo en recetas/opciones habilitadas. No se ha conectado todo el reparto de `fieldLayout`. |
| Cuaderno y descubrimientos | Registro de hallazgos y consulta. | **J/P.** Cuaderno conectado a la superficie y a los inventarios que le corresponden; no se da por terminada toda la bitácora/progresión del original. |
| Combate terrestre y patrullas | Robots, proyectiles, daño, escudo y botín. | **J/P.** Combate real de superficie con IA y pago por dueño; no incluye por ello interiores, asedios ni combate orbital. |
| Vigilia de pradera y sondas | Encuentros y estados activos/dormidos según lugar. | **J/P.** Ramas optativas de nueva partida de catálogo: pradera elegible y sondas de cuerpos áridos/helados. Se conserva la ausencia/dormancia; no se añaden retroactivamente a cualquier guardado. |
| Relieve de cuevas frente a grutas de goteo completas | Relieve, lugares especiales y sus registros. | **P/F.** Hay relieve de cueva integrado. No se acredita el recorrido completo de grutas de goteo y todos sus eventos como sistema jugable equivalente. |

### Navegación, astillero, economía y progresión

| Sistema | webxdc 1.6.11 | Port — fuentes 0.106.0: estado y límite |
|---|---|---|
| Vuelo físico, despegue, órbita y aterrizaje | Nave, maniobras, ascenso y retorno. | **J/P.** Vuelo local en Expedición, tanto salida como regreso. Nave articulada con tren, rampa, motores y RCS representados desde su estado real. No cubre todas las naves/rutas originales. |
| Ida al astillero y regreso al cuerpo de origen | Navegación y visita conectadas con el resto de la partida. | **P, pero jugable.** Cadena local física y persistente de Journey, con salida/reentrada/repetición habilitada. Sigue faltando continuar la EVA completa al volver. |
| Atlas galáctico | Carta, estrellas, rutas y destinos. | **P.** Consulta real de 32 estrellas, sistemas, puertos y planos. Las cotizaciones del atlas usan Sol/G00 de referencia: **no prueban la posición actual, ni conceden viaje o servicios**. |
| Saltos y navegación interestelar | Motor de salto, costes y avance entre sistemas. | **N/F jugable.** Hay cálculo/modelos asociados; no botón/ruta integrada que realice el salto y continúe una expedición en el nuevo destino. Tener reactor cargado no habilita esto. |
| Viajar y volver entre múltiples superficies | Cuerpos visitados, terreno y progreso por destino. | **F/P de infraestructura.** Cuerpo de origen retenido y regreso local; falta campaña multisuperficie con todos los estados conservados y recursos actuales. |
| Astillero ordinario: llegada y recorrido | Cubiertas, puertas, interacción, atraque y servicios. | **J/P en Expedición.** Visita y servicios reales, no sólo un plano consultivo. Parte del exterior/estación conserva representación técnica; no todos los locales originales. |
| Canje y créditos | Venta/canje de materiales con tarifas y saldo. | **J/P.** Servicios ordinarios conectados al stock actual y al saldo persistente. No representa toda la economía/progresión del original. |
| Mejoras EVA y filtros ambientales | Compra, rangos, capacidades y uso en expedición. | **P.** Compra y conservación en estación; capacidades consumidas en los ámbitos conectados y perfil compartido preparado. Falta su uso completo en EVA de regreso con peligros, minería y archivo conjuntos. |
| Prensa y compra de N-01 | Transformación de materiales y adquisición de equipo. | **P.** Operaciones ordinarias de servicio implementadas. Comprar N-01 no equivale a disponer de toda la construcción y producción del hábitat. |
| Hábitat N-01: construcción, salas y producción | Instalación utilizable y sistemas de suministro. | **F/P de preparación.** No está acreditada la cadena completa de construir, entrar, producir y guardar en la partida nativa. No confundir hábitats de fauna con esta construcción. |
| RI-01: compra, instalación y recarga | Pieza, reserva, materiales y condiciones de cabina. | **J/P.** Compra e instalación reales; recarga con termoxita libre, sin gastar favoritos/bodega ocultamente. Integrado también en cabina de regreso aterrizada. Reserva de 100 y bandas visibles; **sin salto integrado**. |
| Equipamiento, almacenes y progresión completa | Equipo y mejoras de traje/nave enlazados a la campaña. | **P.** Subconjuntos de recursos/equipo y almacenamiento conservados en Session/Journey. No se certifica todo el catálogo ni el uso de cada compra en todos los modos. |
| Alcaudón, combate orbital, abordajes y bloqueos | Nave avanzada, encuentros y sistemas orbitales. | **F/N según componente.** Sin recorrido jugable completo equivalente. Física local de la nave y RI-01 no sustituyen este bloque. |

### Lugares, interiores y sistemas finales

| Sistema | webxdc 1.6.11 | Port — fuentes 0.106.0: estado y límite |
|---|---|---|
| Vestigios, laboratorios, cúpulas y cofres | Emplazamientos visitables, acceso, salas y botín. | **N.** Emplazamiento/anclajes y cofres preparados; no se instalan como cadena completa de lugares visitables en App. |
| Baliza B-03 y retorno de sensor | Emplazamiento, nieve, extracción/entrega y registro. | **N.** Mecánica de datos/eventos portada, sin ciclo completo App/render/audio/guardado jugable. |
| Guardianes, vigilancia y contraseñas | Interacción interior, combate, acceso y recompensa. | **N.** Núcleos de guardia/sala/interacción preparados; faltan ubicación real, escena y continuidad global. |
| Fortalezas, salas, guardias y asedio | Fortaleza visitable, combate y saqueo. | **N/F jugable.** Generación/consulta y mecánicas de interiores existen, pero no la toma de una fortaleza como recorrido completo del jugador. |
| Pecios orbitales e interiores | Señal, aproximación, amarre, abordaje y contenido. | **N.** Modelo de pecio y acciones; sin cadena completa de vuelo/escena/IO jugable. |
| Selene, portales y otros lugares especiales | Sistemas y eventos ligados a lugares concretos. | **N/F según lugar.** Hay planificación/datos en algunos casos, no una ruta final integrada de contenido especial. |
| Control de robots, flota y colonias individuales | Progresión/sistemas enlazados al jugador y al mundo. | **F para equivalencia jugable.** No se acredita un ciclo individual completo en el port. Las partes que sólo dependan de red quedan fuera de alcance, no se cobran como deuda. |
| Historia, bitácora, desbloqueos y campaña completa | Progresión articulada entre sistemas y lugares. | **P/F.** Registros locales y de expedición no equivalen a una campaña completa terminable con todos los desbloqueos. |

### Guardados, continuidad y calidad de entrega

| Sistema | webxdc 1.6.11 | Port — fuentes 0.106.0: estado y límite |
|---|---|---|
| Ranuras, banco, importación/exportación y autoguardado base | Gestión de partidas del juego web. | **J/P.** Repositorios y formatos nativos propios con controles de corrupción; banco/ranuras y autosave de superficie. **No** es compatibilidad automática de archivos webxdc/JavaScript. |
| Archivo de Expedición y gestor | Estado de juego articulado dentro de las escenas originales. | **J/P.** Gestor y archivo Journey separado, guardado explícito, fases y recursos vigentes; no se anuncia autosaveJourney global ni atomicidad entre cualquier archivo externo. |
| Estado CPU de superficie | Estado del mundo dentro de las escenas web. | **Implementado y usado, no sólo preparado.** App consume `surface::State`; vegetación ya no depende de la vida del renderer. Desde 105 la App consume también el ciclo CPU completo; no cierra por sí mismo la continuidad EVA de Journey. |
| Expedición única con mejoras, terreno y supervivencia | El jugador progresa entre actividades conectadas. | **P crítico.** El State con recursos actuales ya está adoptado; falta ejecutar y archivar conjuntamente su simulación ambiental completa dentro de Journey. No se permite gastar la mochila histórica como si fuera actual. |
| Paridad visual, sonora, funcional y hardware final | Referencia del juego original. | **P.** Numerosas pruebas por subsistema y escenas. Sin campaña diferencial exhaustiva, sin certificación Atom N270/GMA950 ni mediciones físicas nuevas de FPS. |

**Fuera del denominador:** controles táctiles, multijugador, chat/red webxdc y sus interacciones exclusivamente sociales, Windows y runtime de navegador. No se penaliza su ausencia. El objetivo i686 permanece. La ronda 106 ejecuta QA CPU i686, no recompila el juego completo ni sustituye la entrega i686 086.

## 4. Ponderación comparable

Se mantienen las mismas nueve áreas y créditos redondeados del informe 102. La mejora de arquitectura 103–105 y el servicio 106 no cierran por sí solos la continuidad de expedición, los destinos o el contenido visitable, por lo que no justifico sumar puntos globales por cada ronda.

| Área individual | Peso sobre 100 | Crédito106 | Razón principal |
|---|---:|---:|---|
| Arranque, menús, ajustes y audio base | 8 | 6,5 | Frontend funcional; audio/arte global todavía incompletos. |
| Superficies, catálogo, generación e identidad | 18 | 12 | Base amplia; falta ensamblado/contenido completo y continuidad entre cuerpos. |
| EVA, minería, mochila y recogida | 12 | 10 | Núcleo jugable; falta unión completa con equipo y recursos actuales de Journey. |
| Clima, medios, ecología y supervivencia | 12 | 8 | Numerosos sistemas locales, sin todos los entornos/recorridos finales. |
| Combate terrestre, patrullas y botín | 8 | 5 | Superficie integrada; interiores y resto de encuentros pendientes. |
| Naves, navegación, órbita y viaje | 16 | 7 | Existe vuelo/astillero/regreso local conectado, no navegación interestelar ni campaña multisuperficie. |
| Astillero, economía, equipos y progresión | 10 | 6 | Servicios reales, compras, carga y reactor persistentes; uso completo y progresión final pendientes. |
| Hábitat, vestigios, fortalezas e interiores | 12 | 1,5 | Preparación útil, pero poca equivalencia de contenido efectivamente visitable. |
| Recorridos finales, paridad y entrega objetivo | 4 | 2 | Ejecutable64 actualizado y QA enfocada; falta campaña final y hardware objetivo. |
| **TOTAL** | **100** | **58** | **58/100 = 58 % estimado; margen orientativo 53–63 %.** |


El margen 53–63 no es un intervalo estadístico. Los 42 puntos abiertos no son 42 % del calendario: integración, persistencia y validación pueden dominar el esfuerzo restante. Tampoco significa que cada subsistema esté al 58 %.

## 5. Qué cambió realmente desde 102

| Ronda | Cambio real en fuentes | Lo que NO resuelve |
|---|---|---|
|103|ReturnFlight adopta State con bolsas, vitales y equipo vigentes; publicación de recursos/proyección conjunta.|No simula ni archiva toda la EVA ambiental de regreso.|
|104|Preparación tipada de recursos; elimina reconstruir estación/mundo para cada favorito/transferencia/RI-01.|No es una nueva mecánica de mundo ni benchmarkFPS.|
|105|La App consume un ciclo CPU completo y ordenado de superficie, herramientas, daño, combate, clima/ecología y rescate.|No conecta ese ciclo al archivo completo Journey.|
|106|Escudo y herramienta dejan de congelarse durante el regreso activo; recursos, proyección y física se publican conjuntamente.|No permite desembarcar, no cura salud ni regala jet/objetos, no introduce formatos parciales.|

## 6. Verificación nueva de 106 y límites

- **CPU 64:** 57954 comprobaciones del servicio/propietario;24 casos y 7200 ticks contra el original.
- **CPU i686:** 58060 comprobaciones, incluido el consumidor 096 reducido; mismo corpus completo.
- **ASan/UBSan/LSan64:** 58060 comprobaciones CPU; mismo corpus completo.
- **SDL/OpenGL1.4 real:** 112 comprobaciones del consumidor nuevo y 224 de la regresión de cabina/RI-01, con teclado/ratón/mando virtual, foco/modal y guardado. No hay SDL32 ni SDLsan nuevos porque renderer/input no cambian; el dueño modificado sí se instrumenta en CPU.
- **Regresión principal reutilizada por hashes:** prefijo completo096(188), estación088(190) y reactor089(194), ya aprobados antes de que una fixture posterior del mismo proceso fuera rechazada. No se cuenta ese proceso completo comoPASS ni se repiten esas tres baterías otra vez.
- **Conservación:** herramientas/escudo evolucionan sin gastar o crear bolsas, salud, jet, créditos o terreno; fallos reales de asignación muestreados, rechazo sin mutación, corrupción y falloIO/reintento/resume. No se promete exhaustividad de todos los puntosOOM o cortes eléctricos.

El oráculo nuevo ejecuta métodos literales del original 1.6.11: Player.service y ScrewUnit. Son24 casos / 7200 ticks de servicio cautivo con perfiles base/comprado, demora0–99 y calor/bloqueo admitidos por Session1. Los FX/huellas de Player se sustituyen por stubs sin efecto: **no** es un oráculo de movimiento, render, ecología ni expedición original completa. El corpus es nuevo y separado; los anteriores no se regeneran.

Se prueban rechazos sin mutación, fallos de asignación antes del commit, persistencia/reintento ante fallosIO y reconstrucción exacta desde Journey existente. La regresión 096 adapta sólo su antigua expectativa de que escudo/herramienta permaneciesen congelados a lo largo del vuelo; el oráculo106 comprueba los valores ahora esperados. Se conservan sus controles de bolsas, economía, salud, jet, terreno y recursos ajenos al servicio.

No se recompila el juego completo ni se certifican hardwareAtomN270/GMA950, FPS, audio físico o mando físico. SDL usa Mesa/Xvfb y mando virtual. Los corpus históricos ausentes siguenNOT_RUN y los ensayos antiguos de codec/IO32san incompletos siguenINCOMPLETE. No se extrapolan los nuevos PASS a toda la historia del port.

## 7. Prioridades para que el porcentaje avance de verdad

1. **Cerrar la continuidad EVA de Journey completa**, con candidato privado, terreno excavado, líquidos/ecología/daños/recuperación y recursos actuales publicados/archivados juntos. No más activación parcial ni cambios de menú contados como ese hito.
2. **Navegar realmente entre destinos:** saltos, presencia legítima, llegada y retorno multisuperficie persistentes. El atlas consultivo no concede viajes.
3. **Hacer visitable el contenido preparado:** vestigios, baliza, guardianes, fortalezas, pecios, interiores y lugares especiales sin resembrar guardados antiguos.
4. **Completar progresión y equipos:** hábitatN-01, producción, catálogo restante y uso real de mejoras en los ámbitos pendientes.
5. **Cerrar calidad y plataforma objetivo:** recorridos integrales, paridad audiovisual restante y pruebas físicas sobre hardware/ABI objetivo.

## 8. Trazabilidad

Referencia original 1.6.11 conservada en reference/original-1.6.11; servicio nuevo contrastado con src/game/player.js y field_combat.js. Consumidores actuales: src/return_flight.hpp, station_expedition.hpp, yard_session.hpp, journey_archive.hpp, journey_controller.hpp, journey_panel.hpp, main.cpp y surface_tick.hpp.

Evidencias nuevas: qa/validation-records106.json, qa/evidence106/, qa/failures106.json y reference/return-service-106/manifest.json. Contexto103–105: contratos y cierres respectivos. Reporte previo102 conservado sin cambios. El paquete fuente106 y los recibos de respaldo/cierre acreditan su propia fase; este informe no sustituye esos recibos ni certifica una campaña completa.
