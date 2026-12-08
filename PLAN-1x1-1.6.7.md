# Plan vigente — Voyager1.6.7 individual → Linux nativo

## Contrato

**Entrada PC (instrucción permanente): mouse, teclado y mando. NO implementar controles táctiles; no son un pendiente del port.** Los originales táctiles se conservan sólo como autoridad histórica, no se ejecutan ni se trasladan.

Genuinamente nativo, sin navegador/envoltorio web ni motorJavaScript en ejecución. Linuxi686/SDL2/OpenGL1.4, AtomN270/2GB/GMA950/Void. Gráficos/mecánicas individuales1×1, incluida película, música, menús y estados completos. OpenGL1.4 no justifica simplificar el estilo. **Multijugador excluido**, no se reintroduce por trasladar módulos compartidos.

Desarrollo temprano: no invertir trabajo nuevo ni garantizar migraciones. Priorizar transaccionalidad, rechazo de corrupción y no sobrescribir originales. Respaldos propios/versionados en «VOYAGER - Respaldos / Voyager Nativo - Linux i686 - Port1x1» antes de limpiar copias anteriores. Conservar referencias y pruebas que realmente se usan.

## Secuencia

1. Referencia y arnés diferencial; contrato y límites por módulo.
2. Arranque/presentación/música, menús/ajustes y persistencia segura.
3. Generación/arte/persistencia de planeta y estados EVA secos.
4. Herramienta, mochila, recogida y contenedores individuales.
5. Supervivencia, medios/ambiente/ecología y recuperación.
6. Naves/galaxia/viaje y persistencia de expedición.
7. Resto de módulos individuales y progresión.
8. Recorridos completos y equivalencia visual/lógica/sonora; ajuste en hardware.

Las dependencias pueden exigir cambiar el orden, pero cada ronda cierra un bloque coherente con pruebas antes de añadir sistemas adyacentes. No sumar verdes por mostrar un icono o conservar datos de un sistema no jugable.

## Estado vigente0.46.0

046: claros compactos originales en primeras recetas locales de jardín ampliado sin territorio primario, después de agua real;3trípodes+2velarias, huella/pastoreo/aves/guardado24 y sentidos de disparo conectados. SelectorPC añade horizonte de prueba+0/96/192/320, no catálogo orbital. Contrato `reference/POCKET-1.6.7.md`. QA/cierre propios `qa/closure46.json` (autoridad posterior alZIP). Resto de módulos no se declara completo.

## Base anterior0.45.0

Se mantienen presentación/música, menús/ajustes/partidas parciales, generación/arte/identidad de planeta, EVA seca/IK, broca/mochila, acceso/cabina terrestre y bodega recuperable, ecología, siembra, clima/exposición, huellas/audio y faros de casco/nave. No equivalen a los módulos completos originales. Sin medición nueva de EM250.

**Bloque045:** patrullas normales móviles de superficie/cueva: drones y R-1 con sondeo original, movimiento/apoyo, aviso comprometido y emisor visible, refugio de rampa, disparos o rayo, persecución por impacto, botín por ID y continuidad23 transaccional. Conserva recetas locales explícitas peligro2; sin catálogo/assignRisk ni fortaleza. AyudaPC multiobjetivo original y arte R-1 procedural contrastado. Ver `reference/PATROL-1.6.7.md` y resultados efectivos45; no completa fortalezas/guardianes/interiores/órbita/naves/taller/viaje ni mide hardware físico.

**Bloque044:** sonda terrestre peligro2 en recetas locales yermo nuevas, unidad de fuego8/cadencia .18/bloqueo2/calor, escudo100/recarga25/demora4, impactos/paredes/persecución/aviso/retorno, botín determinista sin duplicación y continuidad22. Ratón/teclado/mando, V/LT y X/L/clic/RT. Original sin débito de munición material para esta herramienta. Contrato `reference/COMBAT-1.6.7.md`; resultados efectivos44. No confundir subconjunto de sonda con roster/fortalezas/interiores/órbita/combate de naves ni catálogo orbital. Audio/HUD adaptados, sprites de sonda y herramienta contrastados; hardware físico pendiente. Las exclusiones históricas de combate/escudo se sustituyen sólo por este bloque; no son prohibiciones para próximos bloques. Telemetría/cartuchos ambientales originales no causan daño por sí mismos.

**Bloque043:** presentación térmica de EVA con14anclas materiales/IK, tizne2.4s/juntas1.15s, dos bocas de llama y filas cortadas por aire real, enfriamiento/a bordo/retorno, composición sólo en alfa del traje y continuación21. No cambia daño/retorno/caudal042 ni inventa quemaduras residuales. Contrato `reference/SCORCH-1.6.7.md`, batería `tools/check-scorch.sh`; resultados/cierre efectivos43. Geometría/operaciones originales comparadas; blend/nearest nativos no acreditan toda la escenaCanvas. Sin daño ambiental de catálogo, combate/vuelo ni lava interior. Este bloque sustituye el pendiente de tizne/llamas anotado históricamente en042, no amplía sus verdes a otros sistemas.

**Bloque042:** lava finita en superficie local abrasada nueva; periodo24/caps4-2/presupuesto conjunto48, contacto/viscosidad/daño térmico después de caudal, retorno041 con anclas fuera de lava y guardado20 con contacto persistente. Atlas original y tinte de silueta; halo radial adaptado. `reference/LAVA-1.6.7.md`, `tools/check-lava.sh`, resultados efectivos en `qa/final42.log` y acta. **No completo:** tizne por placa/llamas, lava interior/catálogo, reacciones, combate/vuelo. No lava retroactiva. Este estado042 prevalece sobre las exclusiones históricas039–041 anotadas abajo; no amplía sus verdes al resto del juego.

**Bloque030 cerrado:** relieves naturales comunes de cuevas: anclas por bioma, distribución sin cruzar muros,480 estampas originales en atlas fijo, visibilidad oculta por terreno, contraste del faro y desaparición por minería. Formato v12 con sello propio, ausencia histórica preservada, transacción de carga/banco; no se introducen relieves en túneles excavados ni en partidas antiguas sin sello. Evidencia `qa/internal-notes30.json`, `reference/RELIEF-1.6.7.md`, `tools/check-relief.sh`.

**Bloque031 cerrado:** 🟢🔵 trípodes terrestres de territorios primarios de jardín (familia/pastoreo/EVA/jet/lluvia/suelo excavado) y selector de las7recetas ya soportadas con entrada de semilla uint32. Continuación v13 validada y ausencia histórica preservada; dibujo procedural sin texturas nuevas. 🔴 Aves, patrullas jugables y `pocketMeadow/settle` fuera de este bloque. Evidencia `reference/PRAIRIE-1.6.7.md`, `qa/internal-notes31.json`, `tools/check-prairie.sh`. No se usa este subconjunto para marcar completo el módulo de fauna.

## Próximos bloques y condiciones

Cerrar bloques coherentes según dependencias: completar observación natural con sus dependencias reales o producción, medios y supervivencia con retorno; navegación/vuelo requiere motor, recuperación y persistencia de expedición completos. No anunciar vuelo/galaxia por el acceso terrestre. Las grutas especiales tienen dependencias de estructuras/líquidos: no simularlas con adornos comunes ni fuentes de agua ficticias. No añadir salud/muerte sin recuperación ni disparo sin calor/coste/reglas completas. Avance global no reestimado contando tests ni módulos. Multijugador excluido.

**Bloque032 cerrado en código/QA:** 🟢🔵 velarias de observación en territorios primarios existentes, vuelo físico también fuera de cámara, posado sobre copas/suelo reales, descanso/lluvia/EVA/tala/minería, dibujo procedural original y continuación transaccional14 con ausencia histórica. Regresión031 completa enfocada: no se cambia su PRNG ni su arte. 🔴 Patrullas/combate y `pocketMeadow/settle` siguen fuera; sin hábitat jugable ni vuelo de nave por admitir esos argumentos en fixtures. Evidencia `reference/SAILS-1.6.7.md`, `qa/internal-notes32.json`, `tools/check-sails.sh`. El cierre de respaldo/limpieza se registra después del ZIP en `qa/closure32.json`.

**Bloque033 cerrado en código/QA:** 🟢🔵 capa sonora de acciones existentes: pezuñas/alas con escucha espacial,6materiales de extracción, tonos de broca/tala/recolección/siembra, mochila/bodega y mecanismos/pasos de acceso terrestre.19cuesFoley con disparadores jugables y2sólo preparadas;111122samples de21cues exactos,2400pasos de fauna/1200acceso originales,321664CPU+44App por arquitectura y batería17CPU+14GL/arch15SDL32. Scopesworld/ui, canales, foco/mute y carga silenciosa, sin cambios de guardado14. 🔴 Mezclador completoWebAudio y sonidos de sistemas aún no jugables fuera. Evidencia `reference/ACTION-SOUND-1.6.7.md`, `qa/internal-notes33.json`, `tools/check-action-sound.sh`; respaldo/limpieza en `qa/closure33.json`, posterior alZIP.

**Bloque034 cerrado en código/QA:** 🟢🔵 cuaderno de campo: descubrimiento por stock, conocidos/sin leer, avisos diferidos4.8s, fichas originales es/en, consultaK/ratón en cabina estable, modal aislado y continuación15.3000pasos originales/60panelesRGBA/2Foley6175samples; sin cambio de reglas de recursos ni arte existente. 🔴 En034 el mando y resto de consolas estaban pendientes; táctil excluido del portPC por instrucción vigente; referencias textuales a sistemas no portados no los implementan. Evidencia `reference/FIELD-BOOK-1.6.7.md`, `tools/check-field-book.sh`; QA/respaldo al cierre en `qa/internal-notes34.json`, `qa/closure34.json`. No se reestima progreso global contando este bloque.

## Validación por ronda

- Fuente original1.6.7 conservada y hashes, oráculos originales independientes, corpus de bordes/costura/entradas inválidas.
- Pruebas C++ en32/64, `-ffp-contract=off`, sin fast-math ni instrucciones propias del host.
- Guardado/carga y errores probados sin reemplazar estado válido ni originales; no migraciones nuevas.
- GL1.4/SDL reales enQA, regresiones anteriores sin sustituir oráculos para ocultar diferencias. Separar exactitud de campos, píxeles originales, comparaciónCPU nativa y smoke tests.
- Sanitizadores; reconstruir desde ZIP extraído, comprobar igualdad de fuente/pruebas/recursos y CRC/hashes finales.
- Subir ZIP/LEEME/estado/SHA con nombre propio, verificar tamaño/huella/ubicación; sólo después eliminar copias verificadas y temporales.
- Semáforo verde/rojo con azul junto al subconjunto de la última ronda. Alcances parciales y hardware pendiente explícitos.

## Limpieza y hardware

**Workspace mínimo solicitado por el usuario.** Conservar código nativo/original1.6.7, exportadores/tests, recursos activos y registros pequeños de procedencia. Los corpus generados se restauran/regeneran sólo para la prueba necesaria y se eliminan tras verificar el respaldo propio de la ronda. No acumular ZIP, capturas, binarios de pruebas o sanitizadores, cachés ni node_modules entre rondas. La limpieza autorizada sustituyó la antigua política de retener todos los corpus localmente. No tocar partidas personales ni respaldos históricos de Drive. `WORKSPACE.md` documenta la recuperación selectiva.

Avance orientativo sigue10–15%; no estimarlo contando pruebas. Falta medir FPS/memoria/pausas del traje, mochila, creación y guardado en EM250. Xvfb/llvmpipe no emula Atom/GMA950. El feedback de fluidez es evidencia cualitativa útil, no números de rendimiento inventados.

**Bloque035 implementado/QA PASS — entradaPC:** mandoEVA/herramienta/mira/jet, Xacceso, Viewmochila/bodega, L3cuaderno (adaptación nativa), navegación y hotplug. Autoridad/oráculo12000pasos y arnésSDL virtual en `reference/PC-CONTROLS-1.6.7.md`; 19CPU+16GL por arquitectura y16SDL32 PASS; respaldo/cierre en qa/closure35.json al terminar. Pausa parcial ofrece ayuda en lugar de radar; sin inventar mapa, combate, modoarma, despegue o vuelo. Teclado/ratón permanecen. No se reestima progreso global por cantidad de atajos.

**Bloque036 implementado/QA PASS — arrastrePC transaccional:** mouse-down/move sólo previsualizan; release compromete selección/arrastre/botón. Cantidades/favoritos/capacidad y permisos actuales, capturaSDL, sellos banco/página/geometría/planeta y cancelación segura; teclado/mando sin cambios de acciones. Oráculo real24000eventos+8000movimientos y arnés SDL/GL/reinicio. Sin sistemas adyacentes inventados. Detalles `reference/PACK-POINTER-1.6.7.md`; 20CPU+17GL por arquitectura y17SDL i686 PASS. Evidencia y respaldo en qa/internal-notes36.json y qa/closure36.json al cierre.


**Bloque037 — guíaPC contextual:** panel gráfico es/en con4páginas/2vistasPC-Mando, ayuda modal sobre EVA/mochila/cuaderno/pausa, navegaciónPC/ratón/mando y regreso al contexto previo; hintsEVA/acceso y leyendasmando. Geometría/paleta de pad_guide original (14rectángulos y2arcos registrados), textos adaptados a bindings reales; sin prometer vuelo/órbita/armas. Táctil excluido, sin deuda. Guardado15/reglas/recursos intactos. Contrato y pruebas `reference/PC-GUIDE-1.6.7.md`, `tools/check-pc-guide.sh`; cifras finales y respaldo en qa/internal-notes37.json y qa/closure37.json. No reestima avance global ni acredita hardware no medido.

**Bloque038 cerrado en código/QA:** 🟢 termoxita jugable en nuevas recetas iniciales locales abrasadas: prospección original, facetas expuestas, extracción5, tinta procedural y capa16 separada de identidadrev1; ausencia histórica preservada. 🟡 Integración geológica parcial: sin catálogo orbital/fieldLayout, iolita ni puesto; no inferir zonas/rich-worlds. No completa thermoxite/galaxia ni reactor. Autoridad y frontera en `reference/THERMOXITE-1.6.7.md`; pruebas `tools/check-thermoxite.sh`; cierre efectivo sólo en `qa/closure38.json`. No hay controles táctiles ni deuda táctil.

## Bloque039 — agua templada

Agua finita cálida en cubetas naturales de nuevas recetas locales garden, minería que despierta caudal, EVA/nado/brazada/salida y continuidad17. Oráculo y límites `reference/WATER-1.6.7.md`; batería `tools/check-water.sh`. Cubetas frías/hielo/lava y supervivencia quedan fuera, no se activan parcialmente. El dibujo rotado es adaptación raster nativa, no equivalenciaRGBA Canvas. GuíaPC incluye nado; sin táctil. No reestima avance global ni acredita FPS/hardware. El cierre y respaldo sólo se afirman en qa/closure39.json, posterior a verificación.


## Bloque040 — agua fría / hielo lacustre

🟢🔵 Cubetas frías naturales de nuevas recetas garden/frozen; placa superior que conserva masa, reposo120/presupuesto4, apoyo/colisión/techoEVA, fractura por caída>5tiles sin propagación, socavado con minería real y continuidad18 (cola/locks/ápice). Referencia `reference/FROST-1.6.7.md`; QA `tools/check-frost.sh`. La placa no produce recurso minable: sólo se mina el terreno que la sostiene, como el original. No hielo geológico ni cambio de apoyo de nave. 🔴 Lava, daño/salud/muerte y recuperación siguen fuera; tampoco fuentes artificiales/grutas especiales. No se reestima avance global ni se promete FPS. Cierre efectivo sólo en `qa/closure40.json` tras respaldo y limpieza verificados.


## Bloque041 — retorno EVA de superficie local

🟢🔵 CargaEVA sellada, llavero/panel/visorPC, anclas seguras tierra/agua/hielo/cuevas y costura; pérdida1.3s/sincronía0.8s/gracia3s, regreso junto a Alondra sin moverla ni rellenar su combustible, recogida íntegra con capacidad/favoritas y continuación19 durante todas las fases. Saludbase100/daño por caída sólo con recuperación habilitada en expediciones nuevas; ausencia histórica preservada. Contrato/oráculo en `reference/RECOVERY-1.6.7.md`, pruebas `tools/check-recovery.sh`; resultados y cierre efectivo en `qa/internal-notes41.json`/`qa/closure41.json`. 🔴 Lava, daño ambiental, combate, interiores/órbita, escudos/upgrades, vuelo/galaxia fuera. Panel/eco adaptados; no equivalenciaRGBA completa ni hardware objetivo medido. SóloPC, táctil excluido permanentemente. No reestima avance global.


## Bloque047 — riesgo y vigilancia: núcleo preparatorio, NO activación jugable

🟢🔵 `assignRisk` de catálogo original, elegibilidad y emplazamiento de vigilancia junto al claro, lectura potencial/confirmada con prevalencia del registro, caché por cuerpo y construcción del actor existente. Oráculo original1024sistemas/2300repartos/3952sondeos/14560filas de movimiento. 🔴 La activación anunciada inicialmente se corrige: el inicio original siempre es peligro0; no se injertan patrullas1 en jardines locales ni se añade un selector de peligro ficticio. Sigue pendiente catálogo/identidad de visita, integración fieldLayout y continuación de roster pradera. Sin cambios de App, guardado24, arte ni controles. Contrato `reference/MEADOW-WATCH-1.6.7.md`; batería `tools/check-meadow-watch.sh`; QA y cierre efectivos en `qa/final47.log`/`qa/closure47.json`. No completa combate/fauna/catálogo ni reestima avance global.


## Bloque048 — catálogo crudo, planos y consulta nativa

🟢🔵 Generador original completo de makeSystem: planetas/lunas, identidad/nombres/anchos/órbitas, clima y colores/anillos, fallback lunar, Selene/inicio/riesgo047/fortalezas; planos makeYard/makeFortress con grafos/anclajes/anexos y consultas de servicios; geometría de carta, resolución de ids y puente a superficies originales. Consulta CLI de sólo lectura disponible en32/64 sin ventana ni archivos de partida: `--catalog-seed UINT32`. 🔴 No convierte el catálogo crudo en estado de expedición, no resolveSurfaces/reservas, mapaUI, viaje/estaciones jugables ni patrullas de pradera en partidas locales. Formato24 sin cambios; bucle App existente intacto. Contrato `reference/CATALOG-1.6.7.md`, `tools/check-catalog.sh`; QA/cierre efectivos en qa/final48.log/closure48.json. No reestima avance global.

**Actualización de hardware048:** el usuario probó0.46 en el hardware objetivo y comunicó «todo va perfecto». Validación práctica positiva de rendimiento reportada por el usuario, aceptada para0.46; sustituye el pendiente absoluto de prueba física de esa versión. No aporta cifras de FPS/RAM/latencia, inventario de pruebas ni garantiza rendimiento0.48 o ABI de otra distribución. Las menciones históricas a hardware pendiente se leen con esta actualización. Evidencia qa/hardware-user48.json.


## Bloque049 — galaxia y horizontes (ronda rápida de fuentes)

🟢🔵 Núcleo original de galaxia32–96estrellas/puertos/espectros, nombres/semillas/prefijos estables, cotización de alcance18/36/54, identificadoresV1; puente systemFor/resolveSurfaces con políticaKinner0, anchos/baseWidth/sellosv1/llegada comprometida y presencia histórica, presupuestos de campos/vestigios/cuotas y generación de superficie ampliada; restoreChart/chartState por valor y filtros de sistemas inactivos. 🔴 No navegación/consumo/reactor/mapaUI/fieldLayout ni persistencia de expedición en App. Sin encuentros inyectados, guardado24 y main intactos. Contrato `reference/GALAXY-HORIZONS-1.6.7.md`; QA enfocado `tools/check-galaxy.sh`, evidencia en qa/focused49.log/closure49.json. No reestima avance global.

**Nueva cadencia aprobada por el usuario:** compilación sólo de objetivos afectados, pruebas enfocadas normalmente una arquitectura; controles completos al concluir sistemas importantes o varias rondas, adelantandoi686/guardado/renderizado cuando corresponda. En049 sólo CPU64 y sanitizadores del bloque; sin recompilar el juego ni cadena histórica. Fuente0.49.0, últimos binarios048 sin cambios, respaldo049 de fuentes independiente cotejado antes de podar temporales. No afirmar regresión global/GL/i686/hardware049.


## Bloque050 — ensamblado de superficie de catálogo (fuentes)

🟢🔵 Puente original fieldLayout: Selene geométrico/cristal inicial → birth/ramp → puesto con sleeping → roster con cupos×5/tope15 por familia/zona en fortaleza → iolita con riqueza/cupos/raíces/exclusiones → termoxita respetando columnas previas → grupos/rebaños de pradera → vigilancia sobre suelo editado. Facetas de mineral y superficie fresca por valor con identidad/ancho/base coherentes. Contrato `reference/FIELD-ASSEMBLY-1.6.7.md`, QAenfocado `tools/check-field.sh` y qa/closure50.json. 🔴 No homeHosts/vestigios, aves completas, interaccionesSelene, navegación/visitas, carga de excavaciones/roster o integración nueva en App. Guardado24, fuentes previas/main/recursos y ejecutables048 intactos. Fuentes050, pruebasCPU64/sanitizadores y respaldo propio de fuentes; no nueva compilación del juego/regresión global/AppGL/i686/hardware. No reestima avance global.


## Bloque051 — vestigios y anfitriones (ronda de fuentes)

🟢🔵 Sponsors/candidatos por familia, búsqueda física lab/dome con corte de hasta6tiles no bedrock/mineral y cueva natural, exclusiones de campo050/ediciones históricas, patrocinio efectivo de Sol y sustitución de preferidos sobre terreno base; reparto con bonos luna/horizonte/fortaleza, restauración geométrica por sello estricto y ausencia válida, stored opaco por valor, consultas de proximidad/reserva/apoyo. Contrato `reference/VESTIGES-1.6.7.md`, QA `tools/check-vestiges.sh`, cierre qa/closure51.json. 🔴 No integraciónApp, interiores/cofres/botín/guardias, ice_beacon, visitas/IOde ranuras o migración. Fuentes051, binarios048 sin recompilar, main y todos los fuentes nativos previos/recursos intactos. QAenfocado64/sanitizadores/extracción, sin cadena histórica/AppGL/i686/hardware051. No reestima avance global.


## Bloque052 — baliza de hielo B-03 (ronda rápida de fuentes)

🟢🔵 Núcleo original de emplazamiento frozen ampliado, permiso/sello de cuerpo-estrella, ausencias conocidas no regeneradas, exclusiones por campo/ruinas/líquidos/vegetación, reserva/huella/destape, acciones validadas y eventos originales field→carried→online, laboratorio más cercano y rumbo, JSON por valor y cielo/aviso20s con latch. Contrato `reference/BEACON-1.6.7.md`, QA `tools/check-beacon.sh`, cierre efectivo qa/closure52.json. 🔴 No arte/HUD/audio o controles nuevos en App, no persistencia de visitas/ranuras ni construcción completa del orden progreso/líquidos/placa/amarre real. Corpus con superficies frescas e instantáneas explícitas, crowd sintético identificado. Fuentes052; binarios048, guardado24, main y fuentes nativos previos/recursos intactos. QA CPU64/sanitizadores/extracción y doble oráculo; sin nueva compilación de juego, regresión histórica, AppGL/i686/hardware052. No reestima avance global.


## Bloque053 — cofres locales y custodia persistente (fuentes)

🟢🔵 fillVestiges/saveVestiges por valor con RNG por cofre, topes de restauración contra regeneración, newWatch lab/dome/loom/spool (HP/answer/pose/drop válido sin pago retroactivo) y shape/roomFrame puros; carga/JSON de Inventory8/16/32 en este dominio; consulta de sitio/cofre local/locker, apertura y transferencia parcial de materiales/créditos con alcance25/permisos/favoritos/capacidad/enteros seguros y sin cobro doble. Contrato `reference/CHESTS-1.6.7.md`, QA `tools/check-chests.sh`, cierre qa/closure53.json. 🔴 No IA/combate/diálogo/recogida de custodios, interiores visitables, adaptadores orbital/fortaleza/munición, UI/audio, IO de ranuras/visitas o integración nueva en App. Context exige instantánea actual por llamada, no permiso cacheado. QA CPU64/sanitizadores/doble oráculo/extracción/restauración de corpus; sin recompilar juego ni batería histórica/AppGL/i686/hardware053. Binarios048, guardado24, main y fuentes previos/recursos intactos. No reestima avance global.


## Bloque054 — motor de vigilancia y combate interior (fuentes)

🟢🔵 Reloj por sala, riel/pose de persecución, scan→wind→rest, marca fija/pulso/visibilidad/refugio sólo en puertas reales, proyectiles/segmento-elipse sin cilindro, estados de herramienta cap8..64/calor/soltar, impacto/escudo/vida y eventos sonoros como datos; caída normal o triple chatarra por llamada de diálogo, demora/recogida parcial con favoritos/capacidad y conservación. Contrato `reference/WATCH-1.6.7.md`, QA `tools/check-watch.sh`, cierre efectivo qa/closure54.json. 🔴 Mira/grip/boca son entradas explícitas: no equivalencia nativa de sight/controlesPC. Sin guardOf/gestor de interiores, renderer/audio real, contraseñas/diálogos, visitas/órbita/fortalezas jugables, IO de ranuras o activación en App. Preserva la limitación original de newWatch al recortar pose a336 al restaurar salas de400; no promete roundtrip sin pérdidas. CPU64/sanitizadores/doble oráculo/extracción/recuperación selectiva; sin nueva compilación de juego/regresión histórica/AppGL/i686/hardware054. Binarios048, guardado24, main, fuentes previos/recursos intactos. No reestima avance global.


## Ronda055 — mira PC interior (fuentes)

Implementado snapshot PC→sight/grip/boca→stepWatch054, sin mano/ángulo inyectados desde el oráculo. Sólo teclado/ratón/mando; memoria de stick, escalas y asistencia angular originales. Contrato WATCH-PC-1.6.7.md. QAenfocado CPU64/sanitizadores/doble oráculo, ZIP extraído y recuperación. No activa interiores/gestión de guardias, sampler SDL, dibujo/audio ni App; integración y control amplio diferidos. No rehacer históricos por ronda; binarios048 y save24 intactos.


## Ronda056 — resolución de custodios y ciclo de contraseña (fuentes)

Implementado guardOf con precedencia moor/orbital/sitio y punteros prestados por llamada; gateCodes por identidad y semilla/Unicode; softMotion, gateEnter y gateStepPC con pausa/lost/release/navegación/prioridades/respuesta única. Éxito→breakWatch054 triple chatarra; fallo→guardia vivo orientado. Cotejo con originales y continuación CPU055/recogida054/serialización local053, sin activación de dispatch/panel/sampler/render/audio en App, viajes o persistencia de pecios. QA CPU64/sanitizadores/doble export/extracción y recuperación4→retest→repoda; sin juego/i686/GL/hardware/regresión histórica esta ronda. Contrato GUARDIAN-GATE-1.6.7.md, prueba tools/check-gate.sh y cierre qa/closure56.json. Binarios048/save24 y fuentes previos intactos; no reestima avance global.


## Ronda057 — núcleo del pecio orbital Nácar (fuentes)

Implementado orbital_wreck: anfitrión/identidad, make/record y custodios/loot limitados a remanentes, knownSignal vivo/progreso por cuerpo, radio/escucha/receptor, dock/boardRecord/restoreBoard/moorStep, tránsito real entre tres salas, registro/cinta, cofre orbital con acceso revalidado y transferencias parciales y rescueBoard. Composición nativa con guardias por referencia del diálogo056 y persistencia, sin cambios de fuentes anteriores. Contrato ORBITAL-WRECK-1.6.7.md y tools/check-wreck.sh. Sin instalar vuelo/visitas, persistencia de expedición/slots, UI/arte/audio o dispatch en App. Ronda CPU64/sanitizadores/doble oráculo/extracción/recuperación6→retest→repoda; sin juego/i686/GL/hardware/regresión histórica. Binarios048/save24 intactos; sin reestimación de avance global por módulos.


## Ronda058 — guarnición interior de fortalezas (fuentes)

Implementado fort_inside/fort_watch: semillas/guardias/cofres por sala, condiciones de abordaje, limpieza/apertura por cuerpo y líneas ES/EN, vida por visita, scan→wind→rest/pulso/marca y disparo sin apuntar, daño al traje, apertura/retirada de munición AC y material con sobrantes y registro al vaciar. Mantiene peculiaridades reales del registro/progreso y de admisión del cofre; no promete no regeneración en visitas ni persistencia parcial de cofre que el original no cumple. Contrato FORTRESS-INSIDE-1.6.7.md. No YardVisit/caminar entre puertas, renderer/UI/audio real, sampler SDL, IO de visitas/slots, vuelo o activación en App. QA CPU64/32 de058 y dependencia057, ASan/UBSan058, doble export/extracción/recuperación5→retest→repoda. Control amplio periódico: juego completo64 y AppGL1.4 con42checks/3frames/0errores, separado de048; no juego completo32/hardware/batería histórica. Binarios048/save24 y fuentes anteriores intactos. No reestima avance global.


## Ronda059 — catálogo/planos consultables en la aplicación

Cambio de prioridad hacia integración: consola M/ratón/Y real en App y HUD/ayuda actualizados, selección de cuerpos con datos originales, proyección de órbitas/posiciones a t0 y consulta esquemática de nodos/anchors/puertas del astillero/fortalezas. CPU previo reutilizado; no nuevo oráculo de generación ni rediseño de world. Foco/visibilidad, retorno/soltar, exclusión de otrasUI, pausa completa de simulación y pasos de fieldBook, audio de panel/world y desconexión de mando. Instalación/carga de planeta invalidan consola transitoria; no escribe catálogo/selección al save24, sin vincular expedición o sustituir superficie. Pruebas CPU1024semillas/ASanUBSan y App64SDLGL1.4 + regresión de controles/catálogo. Esquema gráfico de referencia, NO mapa1×1 original, no vuelo/travel/servicios/interiores visitables ni arte de estaciones final. Fuentes059 integradas/probadas, no paquete jugable nuevo; binarios048 y paquete058 intactos. Fullgame32/hardware/batería histórica diferidos. Contrato CATALOG-CONSOLE-059.md. No reestima avance global.


## Ronda060 — partida inicial vinculada al catálogo (fuentes integradas)

Opción explícita LOCAL/CATÁLOGO en menú PC; start real de makeSystem, identidad procedural separada de procedencia, nombre/ID enHUD y consola AQUÍ/HERE. Native25 sólo para este origen, comprobado contra cuerpo inicial/receta; locales24 idénticos y no adoptados. Carga por identidad guardada independiente de preferencias, preparación previa al commit; roster seguro de peligro0. CPU512semillas/14954checks y App64SDLGL1.4 102checks/15frames/GL0, guardado/excavación/inventario/intercambio/import/export, continuación mixta30/60Hz y cargas inválidas sin alterar sesión. ASanUBSanCPU y regresión consola/controles/acceso. Sin viaje, galaxia activa, ampliaciones automáticas, fieldLayout completo o interiores; contrato CATALOG-ORIGIN-060.md. Fuentes060 no incluidas en ejecutable058; native25 no abre en ejecutables previos. Binarios048/paquete058 intactos, sin nueva prueba física/i686/global ni reestimación de avance. Cierre qa/closure60.json.


## Ronda061 — elección de cuerpo natural y patrullas por catálogo (App/fuentes)

Menú PC LOCAL/CATÁLOGO ahora recorre planetas/lunas con nombre/ID/tipo/anchura/riesgo y advertencia de fortaleza no visitable. Semilla nueva descarta selección, botón restablece inicio recomendado; aplicar no mueve sesión. App usa makeSurface048 y field::createRoster050 según peligro/cuotas de fortaleza (hasta40); combate/renderer/botín existente realmente conectados, roster cotejado al cargar. Nuevo native26 receta2 con capacidad explícita40/160botines; defaults legacy8/32 intactos. Inicio recomendado25 y local24 recargan exactos. CPU128semillas/1209cuerpos/24571checks, App246checks/30frames/28cuerpos/GL0, ASanUBSan y regresión origen/PC/patrullas. Sin viaje, sistema multisave, fieldLayout completo, puesto dormido, watch especial o interiores. Fuentes no ejecutable nuevo;048/058 preservados, sin hardware/i686/global ni reestimación de avance. Cierre060 completado previamente; propio061 sólo trasGET4. Contrato CATALOG-SELECTION-061.md; herramientas check-selection61 y qa/closure61.json.
