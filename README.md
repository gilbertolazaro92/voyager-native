# Voyager Native0.216.0 — base1.7.57 (migración parcial)

## Proximidad216 — atraque y restauración de jardines

Bloque55: ocupación efímera por columna para las2254consultas de obstáculos de cada búsqueda de atraque y para restaurar lotes de árboles plantados. Una máscara de1bit/columna (máximo128KiB, sin estado retenido) conserva las reglas distintas de floor delatraque y truncado dela siembra, sin envolver coordenadas externas. La búsqueda conserva orden, reservas, coste y desempates215. El jardín se valida y prepara antes de publicar; su máscara se actualiza sólo en ese lote. Ante falta de memoria o cota excedida, recorrido completo exacto sin asignaciones opcionales. La siembra directa, semilla, crecimiento, talas, RNG, arte, simulación y formatos no cambian. Contrato `reference/COLUMN-PROXIMITY-216.md`; QA ylímites en `cierres/RONDA-216.md` al cerrar. No mejoraFPSglobal prometida, ni nuevosíndices paraaves/atraquevuelo continuo; solar56App yartearco52 siguen pendientes. Sinjugable/ZIP/Drive rutinarios.

## Render clásico215 — escala del mundo y adaptación opcional

F2 → Gráficos → Render mundo: escala50–400%, adaptaciónOFF por defecto, dimensiones/estado efectivos, reset100/OFF y reintento. Reutiliza FBOEXT/política212 intactos y `render-presentation.txt` global separado de partidas. Mundo realmente rasterizado a otra resolución, HUD a la resolución interna elegida sin esa escala extra; zoom/ventana/cámara/entrada no cambian. FaltaEXT/recursos: fallback nativo explícito. 100% conserva imagen214 y no crea recursos opcionales. Adaptación aprende sólo del CPUrender+present+Swap elegible, sin promesaFPS ni cambio de simulación/RNG. Portada configura el mundo, pero su arte y la intro no se escalan. Contrato `reference/CLASSIC-RESOLUTION-215.md`; resultados efectivos en `cierres/RONDA-215.md` al cerrar. Solar56App/otros55/arco52 pendientes. El jugable214i686 entregado no incluye215; sin nuevo jugable/ZIP/Drive rutinario.

## Efectos clásicos214 — preferencias del mundo

F2 → Gráficos → Efectos permite ajustar nueve opciones de dibujo, también desde portada para la próxima partida: nubes, horizonte, estrellas, límite de partículas meteorológicas, variantes de terreno, halo solar, viento visual, resplandor de lava y mezcla del horizonte. Flechas izquierda/derecha reducen/aumentan; Enter, ratón o A activan; teclado y mando recorren todos los controles. Restablecer y elegir un preset (incluidas teclas1–6) eliminan las excepciones. Bilingüe ES/EN.

Reutiliza `JourneyGraphics210` y el perfil global `graphics-effects.txt`, fuera de partidas. PRESET conserva exactamente la imagen nativa213, incluidas las diferencias de viento App/Host. Cambia sólo dibujo; no generación, RNG, física ni formatos. El límite meteorológico no crea partículas adicionales: como máximo dibuja las ya existentes (array160). Portada permite configurar el mundo, no modifica su arte Canvas ni la introducción. Escala/adaptaciónApp y solar56 continúan pendientes. Contrato `reference/CLASSIC-EFFECTS-214.md`; QA efectiva en `cierres/RONDA-214.md` al cerrar. Sin nuevo jugable/ZIP/Drive ni promesaFPS.

Fuente1757 verificada:763archivos,754iguales/7modificados/2nuevos/1retirado frente1756. Delta y restauración offline exacta en `reference/BASE-MIGRATION-1757-205.md`; plan activo `PLAN-1x1-1.7.57.md`.

Implementación205: lema original «Descubre el universo» / «Discover the universe» en portada, Jugar y fondo congelado de intro; sexto preset visible comoOriginal enajustes y pausa, sin alterar IDsupremo ni valores. No se activan automáticamente cachés/índices/perfilador/calidadadaptativa. No paridadglobal.

Limpieza autorizada: subset1756 duplicado retirado con recuperación32/32 desdeGit; deltas y corpus con dependencias se conservan. Mantenimiento previo incorpora fixtures201 sin ejecutables y sus rutasQA. No nuevas compilaciones distribuidas ni subidaDrive por rutina; la última entrega203 está archivada enDrive y ya no local. Guardados, tres resoluciones480×272/800×450/960×540,3manuales+AUTO y6legacy conservados. F0/fortalezas/oleadas aplazados; optimización gráfica como primera prioridad.

Resultados ejecutados y límites sólo en `cierres/RONDA-205.md` cuando exista. QA elegida: restauración yrechazos, oráculo1757, CPU203, Appreal yHostSDL/GLconguardar/recargar. Sin i686/SAN por cambios detexto/presentación sin dueños/formatos. No hardware/FPS/paridadglobal.

## Presentación211 — límites30/45/60/ilimitado

Ajustes yF6App/pausaHost admiten los cuatro límites, persistentes fuera de partidas; predeterminado30 intacto. El ciclo conserva30→60 y añade45→SIN LÍMITE. App mantiene su acumuladorSTEP literal; los entry loopsHost/gestor desacoplan dibujo y actualización usandoSTEP60Hz/cap.05/máximo3, en lugar de dt variable por frame. Las rutasQA de Host/gestor continúan render-only. El contadorFPS delHost recibe también las presentaciones del gestor trasSwap. Corrección de crucetaizquierda/derecha en ajustes de pausa (R3 no es izquierda).

Contrato y límites: `reference/PRESENTATION-PACING-211.md`; resultados sólo en `cierres/RONDA-211.md` cuando exista. Matriz completa declarada porConfig/App compartidos; no equivalencia de trayectorias con el antiguo dt variable bajo jitter ni FPS físicos garantizados. Escala interna0.5–4 y adaptativo optativo siguen pendientes; no son zoom ni tamaño de ventana.

## Efectos independientes210

Pausa → Ajustes → Gráficos → Efectos independientes: nubes, horizonte, estrellas, partículas meteorológicas, variantes de terreno, halo solar, viento visual, resplandor de lava y mezcla de horizonte. PRESET conserva el dibujo209; ajustes optativos con preferencias separadas de partidas, perfil cacheado sin heap y reset al elegir preset desde pausa. Cero partículas conserva el velo. No cambia simulación ni resoluciones. Contrato `reference/GRAPHICS-EFFECTS-210.md`; QA definitiva y límites en `cierres/RONDA-210.md` cuando exista. No FPS medidos ni adaptación automática. Siguen pendientes45/ilimitado, escala interna real/adaptativo y opciones equivalentes en Appclásico/portada.

## Robustez del índice209

Si elíndice opcional no puede reservar memoria, render, selección ysocavación vuelven alrecorrido completo original, sin omitir sprites nirecompensas. Lareserva sehace antes deloscallbacks: nunca se repiten comandos omaterial parcialmente emitido. Ver `reference/FLORA-FALLBACK-209.md` ycierre209. No protege otrosmalloc deldriver/arte ni sustituye pendientes51/52/55/56.

## Diagnóstico gráfico208

`VOYAGER_DIAGNOSTICS=1 ./jugar.sh` activa enelHost métricas optativas deCPU porfase, ventana240/p95/p99, cachés y candidatos de vegetación, dimensiones/píxeles reales. Salida sólo terminalLinux, sinHUD/persistencia ni calidadadaptativa oculta; apagado pordefecto. APIstart/pause/reset/snapshot disponible paraQA. No mideGPU niFPS físicos. Ver `reference/GRAPHICS-DIAGNOSTICS-208.md` y cierre208 para pruebasylímites.

Auditoría52/56: los presets nativos ya sonconstexpr ylos contextosCanvas no existen; arcoorbitalWeb aún sinarte nativo, no optimización ficticia. Journey yaadmite hazdiurnoLowLight; Appclásico aún requiere adaptación compartida. **No están terminadas todas las optimizaciones:** opciones51/escala/adaptativo, otros consumidores55 yla rutaAppclasica siguen delimitados enelcontrato208.

## Vegetación circular207

Índice espacial para dibujo de árboles/plantas, selección de herramienta y soporte al socavar. Conserva candidatos en orden original, selección inversa nativa, raíces/copias en costuras y mundosestrechos; detecta cambios de coordenadas/contenido sin guardar direcciones. Tala, crecimiento y replantado se leen en vivo. QA y límites: `reference/FLORA-INDEX-207.md` y `cierres/RONDA-207.md`. No equivale a portar todos los consumidores55 ni nuevas opciones51. Sin cambios de calidad/simulación/partidas.

## Contextos gráficos206

Mezcla de biomas sin Strata temporal ni asignaciones, caché por contenido/ancho/foco y112filasRGBA del cielo por entradas exactas. Integrado en fondoHost y mezclador estático de clima; sin reducir calidad ni cambiar simulación/guardados. Memoria adicional acotada8752bytes por fondoCPU64. No implementa todo52 ni índices53/55. Contrato y pruebas: `reference/BACKGROUND-CACHE-206.md`; resultados finales y límites en `cierres/RONDA-206.md`. CPU64/i686/sanitizadores, comandos205 independientes, comparaciónHostRGBA y regresión203; sin promesaFPS físico, paquete o Drive.

## Historial anterior

# Voyager Native0.204.0 — base1.7.56 adoptada (migración parcial)

Actualización de referencia solicitada: original1.7.56 descargado y verificado; inventario762archivos con728iguales/23modificados/11nuevos/4retirados frente1750. Delta completo y restauración offline; originales1750/oráculos/retirados conservados. Detalles: `reference/BASE-MIGRATION-1756-204.md`. Plan activo: `PLAN-1x1-1.7.56.md`.

**No es un port funcional completo1756.** Sólo cambia `build_identity.hpp` en el código nativo; simulación, render, economía, preferencias y partidas siguen como203. Las novedades gráficas/cachés/índices/perfilador51–55 quedan clasificadas, no activadas automáticamente. Para el haz1756, JourneySolarLight/GL ya contemplaLowLightSurface: auditar equivalencia y App antes de aplicar otro parche. No se prometen mejorasFPS.

Se mantienen las tres resoluciones480×272/800×450/960×540(sin640×360), banco nuevo3manuales+AUTO conlegacy6protegidas, pausa/inventario originales y diagnósticos en terminal. Fortalezas/oleadas/F0 siguen aplazados; S0 ordinaria conservada. Última entrega: **0.203.0 Linux64/base1.7.50**, ZIP intacto; esta actualización no recompila/sube automáticamente204. QA proporcional de referencia/scope/restauración, CPU203 e integraciónSDL/F5/recarga/Selene; resultados sólo en cierre204 cuando exista, no hardware ni paridadglobalWeb.

## Historial anterior

# Voyager Native0.203.0 — resoluciones y continuidad de pausa

Petición203: retirar **640×360** del selector interno, conservar **480×272, 800×450 y 960×540**. El tamaño físico de ventana sigue independiente y se puede redimensionar libremente. IDs de preferencias históricos conservados:3/5/6; el retirado4 migra a800×450 (ID5 al guardar), sin reinterpretar5como960 ni tocar calidad/zoom/audio/partidas. Configuraciones históricas0–3 siguen en el mínimo; entradas inválidas no sustituyen la última válida.

Continuación UI: selector de pausa muestra fecha/hora local REAL de modificación del archivo Journey validado, no tiempo de partida ni fechaWeb inventada. Se obtiene del mismo descriptor leído, sin escribir ni añadir sidecars; el título también recibe el dato. AUTO tiene fila de texto sin miniatura como el original y sigue ausente de Guardar. Audio indica1/2–2/2; teclado/rueda cambian página y Volver está disponible en la segunda. Miniaturas reales aún pendientes; no borrado ni importaciónWeb añadidos sin consulta.

Conserva banco normal3manuales+AUTO, carga deAUTO/legacy6en copia exclusiva, diagnósticos sólo en terminal, pistas originales y Experimental secundario. Sin nuevo esquemaJourney/Native ni cambios de economía/terreno. QA203: migración/roundtrip/históricos/CAS/IO/fecha/FD64–i686–ASanUBSan, geometría del selector contra1750 inmutable, regresión202/Selene enSDL, y App real con ratón/teclado/resize/ciclos/reinicio/ID4. Sólo el cierre203 certifica los resultados ejecutados. Sin paquete ni subidaDrive solicitados;201distribuida permanece intacta y no incluye202/203. Hardware y paridadglobalWeb no certificados.

## Historial anterior

# Voyager Native0.202.0 — pausa y presentación original (base1750 parcial)

Cambio solicitado por el usuario: Esc/P/Start abre una única pausa con Continuar, Guardar partida, Cargar partida, Ajustes, Radar y Salir al menú; las operaciones exclusivas del port quedan bajo Experimental. Tab/I/Select abren/cerran el inventario, como controls.js1750. M/Y abre el mapa, no silencia ni guarda; F5 conserva guardado rápido actual. El ratón sobre PAUSA abre esa misma pausa. Se mantiene cierre seguro antes de salir y regreso al título/gestor por el bucle vigente; el ejecutable directo termina al cerrar su sesión.

Los diagnósticos nativos («Accion aplicada», confirmaciones de checkpoint, recarga, rechazos, etc.) se escriben en stdout de la terminal Linux de `jugar.sh`, ya no generan tarjetas superpuestas ni pie técnico permanente. Se conservan avisos originales integrados (Selene/B03/rastros) y pistas contextuales del original en vez del párrafo de instrucciones técnico. No se ha migrado TODO el HUD ni cada aviso Web; no se afirma paridad global ni píxel exacto.

Consulta posterior aprobada: las seis expediciones anteriores de voyager-native-expeditions siguen intactas en Pausa > Experimental > Expediciones anteriores; cargarlas crea una copia de trabajo nueva, no escribe sobre la anterior. El selector normal sigue las filas del original, con miniaturas aún vacías en vez de imágenes inventadas, y no permite guardado manual en AUTO. Cargar AUTO crea una copia de trabajo exclusiva para que F5/los checkpoints de viaje nunca escriban el registro automático. El autoguardado tiene su CAS separado y no limpia/reescribe una ranura manual; errores se anuncian en terminal y suspenden su propio programador.

El usuario eligió integrar, no ocultar: Ajustes de audio (mute y9canales sincronizados), gráficos (6calidades, zoom75–180 con puntero inverso coherente, límite30/60FPS aplicado en bucles Host/gestor); preferencias fuera de la partida. Ajustes es una adaptación nativa con controles reales, no el DOMWeb completo (sin selector de resolución interna/portada de App dentro de la expedición). Radar pasivo LandingRadar1750, fases/altura235/scan.1s, proyección de frenado/apoyos/rampa, sin escribir física/terreno; panel/esquema adaptado. No piloto automático.

Guardar/Cargar muestran tres ranuras manuales y un autoguardado aparte, en el banco NUEVO XDG_DATA_HOME/voyager-native-game-slots (también Continuar/Cargar del título): snapshot COMPLETO del dueño actual, no inventario parcial ni formato Web/App. Guardar en vacía publica exclusivamente; sobrescribir una válida requiere confirmación (Cancelar predeterminado), revisión exacta mostrada y CAS bajo lock. No se sobrescriben ranuras corruptas/symlink ni se borran partidas. Cargar siempre confirma el posible descarte y prepara/valida una escena candidata antes de reemplazar la actual; la manual elegida pasa a ser la sesión vigente de F5; AUTO y anteriores se abren en copia exclusiva. El autoguardado sólo escribe su registro separado. Fallo prepublicación conserva el registro anterior, publicación con fsync incierto se informa honestamente. No cambia el esquemaJourney/Native42 ni genera contenido sobre partidas antiguas.

QA202: oráculo JS original sin modificar (pausa/Tab/radar) y pruebas CPU/IO/CAS/históricos + i686/ASanUBSan y Host SDL real con teclado/ratón/foco/ranuras/ajustes/mineríaSelene/F5. Sólo `cierres/RONDA-202.md`, cuando exista, certifica los resultados finales. Sin nuevo ZIP/jugable/Drive solicitado en esta ronda: la distribución201 ya entregada NO contiene estas correcciones. Fortalezas/oleadas/F0 aplazadas, S0 ordinaria y acceso experimental conservados. Esta petición sustituye la pausa anterior del trabajo de UI general; accesibilidad no añadida.

## Historial anterior

# Voyager Native — fuentes0.201.0 / base1.7.50 parcial

**Contenido jugable primero: Selene.** Puesto integrado en su luna real del sistema de origen G00, no añadido a sistemas extrasolares. Emplazamiento determinista original ya preparado ahora tiene consumidor real: descubrimiento, eco/rumbo en la ayuda, módulos y plataforma adaptados al terreno, consola y veta de cristal visible. Extrae el cristal con la herramienta habitual, vuelve a la consola e instala con E/X. Consume un cristal actual una sola vez; si la veta se agotó, pide traer cristal de otra veta. No regala materiales ni abre un interior N01 ficticio.

**Persistencia Native42:** conserva anclas verificadas, descubrimiento, activación y excavaciones al guardar, viajar/S0 y volver. Se inserta la veta sólo en nuevas superficies elegibles; cargar una partida histórica no instala Selene ni repone minerales. Native42 envuelve una sola vez el estado completo31–41; sólo su celda forzada intacta se normaliza para el formato interior, nunca se rellenan hoyos. Una versión anterior201 no lee42. Persisten los rastros L07/D12/B03 de200 y el acceso experimental.

**Controles y entrega:** teclado, ratón, mando virtual y F5/recarga mediante Host SDL existente. Arte y sonido adaptados al escritorio, no réplica píxel/onda. El usuario pidió compilar64 para probar; `tools/build-linux64-201.py` prepara el ZIP Linux x86_64 sólo desde el cierre201, sin reemplazar196 ni subirDrive. El paquete incluirá un escenario nuevo junto a la consola, sin cristal regalado, con carpeta de prueba exclusiva. Los resultados y requisitos ABI reales quedan en los logs de entrega y su manifiesto, no se presuponen por las pruebas de arneses.

QA reproducible: `tools/check-selene201.py` oracle/native/i686/sanitizers/sdl/smoke. Original1750 inmutable SeleneSite/Ship sobre bases nativas; comparación de interacciones, corruptos/IO/CAS/OOM y vuelta S0/Return. Baseline200 independiente41/31 y registros40/38 seleccionados de la evidencia200 (no toda la matriz histórica repetida). Sólo `cierres/RONDA-201.md`, cuando exista, certifica ejecución. No probado: EM250/Voidmusl/FPS/audio/mando físicos, SDL32/sanitizado ni campaña completa Sol/Web. Fortalezas/oleadas/F0 aplazadas; S0 ordinaria incluida, UI general pausada y optimización posterior.

## Historial anterior

# Voyager Native — fuentes0.200.0 / base1.7.50 parcial

**Contenido jugable primero.** Rastros cruzados enlazan emplazamientos reales L‑07, D‑12 y B‑03. Parte físico en laboratorio y placa de sondeo en galería (x212±19); E/X/B consulta un rumbo este/oeste que envuelve el horizonte y una pista del acceso, pozo o sensor del destino. La baliza en línea transmite su rastro hacia otro puesto. No se inventan objetivos ni se descubren o leen destinos por consultar una fuente; sin recompensas ni cambios de stock.

**Persistencia:** red por IDs estables, un enlace por emisor; lectura durable por fuente. Native41 explícito envuelve31–40 una sola vez, valida procedencia y enlaces, conserva red al viajar/S0/Return. Ausencia histórica preservada: no adopta redes al cargar mundos antiguos. El parte199 de B‑03 sigue accesible sin red. El modal se cierra al recargar, no se olvida la lectura. Un lector anterior200 no lee41. No es importador de partidas Web.

**Controles y límites:** reutiliza el modal propio199 con guardadoF5, pausa/foco, ratón y mando virtual; no es UI general nueva. Textos y arte adaptados al escritorio. QA reproducible `tools/check-notes200.py` oracle/native/i686/sanitizers/sdl/smoke, baseline199 independiente y original1750 inmutable. Sólo `cierres/RONDA-200.md`, cuando exista, certifica resultados ejecutados. No probado: EM250/Voidmusl/FPS/audio/mando físicos, SDL32/sanitizado ni campaña completa Sol/Selene/Web. Fortalezas/oleadas/F0 aplazadas; S0 ordinaria y acceso experimental conservados. UI general pausada; optimización posterior al contenido.

**Último jugable entregado:196 i686** (no incluye197–200). Sin paquete ni subidaDrive rutinaria200.

## Historial anterior

# Voyager Native — fuentes0.199.0 / base1.7.50 parcial

**Contenido primero.** Bloque B‑03 ampliado: aviso de Alondra al aproximarse una nevada (20 s, sólo receptor en línea y mundo visible bajo), cerrojo por ciclo que persiste al guardar, meteorología también durante vuelo bajo, tarjeta física L‑07 en el laboratorio asociado y parte de campo con rumbo este/oeste y pista del cable azul. Mensajes de descubrimiento, recuperación, montaje y consulta; tonos de interacción490/760Hz, cable visible y sensor sujeto al traje al transportarlo. Sin objeto portátil, premio ni consumo de stock.

**Partidas:** Native40 explícito envuelve31–38 sin anidar39 y guarda el cerrojo. Native39 se conserva literal hasta una interacción B‑03 explícita; no se añade B‑03 a mundos que no lo tenían. Guardar no conserva abierto el parte (modal efímero independiente de cofre y biblioteca). Un binario anterior199 no lee40. No se promete continuidad exacta de partículas/RNG del cielo.

**Alcance:** controles reales E/X/B, ratón, pausa/foco, F5/recarga; versiones de escritorio adaptadas, no réplica Web. QA reproducible: `tools/check-beacon199.py` oracle/native/i686/sanitizers/sdl/smoke, baseline independiente198, original1750 inmutable. Resultados certificados exclusivamente por `cierres/RONDA-199.md` cuando exista. No probado: EM250/Voidmusl/FPS/audio o mando físicos, SDL32/sanitizado ni campaña completa Sol/Selene/Web. Fortalezas/oleadas/F0 aplazadas; S0 ordinaria y acceso experimental conservados. UI general pausada.

**Último jugable entregado:196 i686** (no incluye197–199); sin paquete, subidaDrive ni respaldo rutinario199.

## Historial anterior

# Voyager Native — fuentes0.198.0 / base1.7.50 parcial

**Contenido jugable primero; optimización posterior.** 198 conecta B‑03 en nuevas primeras visitas perfiladas a planetas helados ampliados: sensor realmente enterrado, retirada del hielo con la herramienta habitual, recuperación y montaje físico en el mástil. Es una pieza ambiental del mundo, no un objeto de mochila, comercio ni premio. La colocación considera el terreno nativo después de ruinas, minerales y agua; no instala el `fieldLayout` Web.

**Persistencia y protección:** Native39 envuelve una sola vez el estado completo Native31–38 y sella geometría, fase y cielo local en línea (precipitación, reloj, próximo cambio e intensidad). Reserva de construcción/amarre y apoyos protegidos; integración en SurfaceFlight y Return con viajes/revisitas. Ausencia histórica preservada sin adopción al cargar. Un lector anterior198 rechaza Native39; conservar el ejecutable compatible. No es importador de partidas Web ni promesa de simulación idéntica de partículas/RNG meteorológico tras recargar.

**Frontera:** B‑03 aún parcial: faltan los avisos globales de nieve y el rumbo en la bitácora L‑07. Sol/Selene/campaña y fortalezas/oleadas/F0 no se dan por completos; S0 ordinaria sigue incluida. Arte nativo adaptado, interfaz general pausada y accesibilidad descartada por orden del usuario. La ronda197 de anfitrionesG00 se conserva sin alterar mundos antiguos.

QA reproducible: `tools/check-beacon198.py` (oracle/native/i686/sanitizers/sdl/smoke). Oráculo original1750 sobre snapshots nativos, baseline independiente197, corrupción tipada/CRC/OOM/IO/CAS, viajes y Host SDL real. Sólo `cierres/RONDA-198.md`, cuando exista, certifica los resultados. No se afirma hardwareEM250, Voidmusl, FPS, audio/mando físicos ni SDL32/sanitizado.

**Último jugable entregado:196 i686**; no incluye197/198. Entrega196 y enlaceDrive ya verificados se conservan: sin nuevo ZIP, subida ni respaldo completo rutinario.

## Historial anterior (prioridades y pendientes de su fecha)

# Voyager Native — fuentes0.197.0 / base1.7.50 parcial

**Prioridad vigente: contenido jugable; optimización después**, por orden posterior del usuario. Interfaz general pausada y accesibilidad descartada; se conserva el contadorFPS196. Fortalezas, oleadas yF0 siguen aplazados; S0 ordinaria no está excluida.

197 conecta la selección de anfitriones de **L-07/D-12 en nuevas primeras visitas de G00**: preferencia determinista, sustitución si el relieve no admite la huella y ausencia explícita si no cabe en ningún candidato. Se sondea el terreno de **ancho base**, no el ampliado ni el mundo excavado del jugador. Las reservas son las nativas ya existentes (nave, minerales, fauna y robots); no se instala `fieldLayout` Web, Selene ni fortalezas como efecto secundario. Los sitios usan las puertas, interiores, custodios, cofres y créditos integrados anteriormente. No es Sol completo ni un sistema nuevo de recompensas.

**Partidas:** `VESTIGES31 2` sella la nueva receta sólo al crear exteriors perfiladosG00. El lector conserva también la receta1 y valida cada mundo según su receta guardada. No se regeneran exteriores antiguos, no se amplían horizontes históricos y no se añade contenido al cargar. Los envoltorios Native31–38 yJourney siguen existentes; los lectores anteriores a197 rechazan la revisión2. No abrir una partida nueva197 con un binario196.

QA reproducible en `tools/check-home197.py`: oráculo original1.7.50 de selección/emplazamientos sobre reservas nativas explícitas (incluye sustitutos, ningún candidato y orden de visita); baseline independiente196, CPU64/i686/ASanUBSan, corrupción/IO/OOM, viajes/revisitas/S0 yHost SDL/GL real con carga–entrada–F5–recarga–salida. El cierre `cierres/RONDA-197.md` es la autoridad de resultados, no esta descripción del contrato. No se afirma paridad global Web ni prueba físicaEM250.

**Último jugable entregado:196 i686**, compilado a petición y verificado enDrive: [descargar](https://drive.google.com/file/d/15TBy-7MC6oCMirFVK1MAh-DH_5dUm2Fs/view). ZIP4093818bytes, SHA256`bfde2c8d4697eca9959a45a3b9232200c1a6b343a713a7e935f54484b212066f`; requiereGLIBC2.38/GLIBCXX3.4.32/SSE2, EM250/Voidmusl no probados. **No incluye197**. Se conservan entregas anteriores; sin nueva distribución197 ni respaldo completo rutinario.

## Historial anterior (prioridades y pendientes de su fecha)

# Voyager Native — estado de fuentes0.196.0

Fuentes **0.196.0 / base1.7.50 parcial**. **Prioridad: rendimiento del juego principal en EM250; interfaz general pausada**, con la excepción explícita del contadorFPS solicitado196. El HUD normal muestra **FPS** en una placa propia superior central (204,4,72,12 sobre visor480x270), separada de ubicación/reloj, salud, combustible y controles. El espacio se reserva antes de colocar avisos y cobertura ambiental. Se oculta junto con el HUD al abrir paneles/pausa/cierre; no se superpone a éstos. El HUD clásico conserva su placa existente y leyendaF2, con el mismo formato acotado.

El contador usa intervalos entre presentaciones reales después deSwapWindow, **no ticks ni dt acotado de simulación**. Refresca cada0,5s aproximadamente, muestra un decimal bajo10FPS y un entero en el resto, y espera con `FPS --` hasta tener muestra. Reinicia al cambiar foco/minimizar/restaurar. El presupuesto de frames deQA no se publica comoFPS interactivo. Dibujar no avanza el contador; el estado es efímero, sin partidas, configuración, comandos niIO. No incorpora glFinish, esperas ni consultasGPU al juego.

QA196: reloj y formatoCPU64/i686/ASanUBSan;264comparaciones contra195 con **cada píxel fuera de la placa idéntico** y desaparición completa con pausa/paneles. Se comprueban reserva de avisos/controles, fuente compacta/HiDPI,320/640/960, ventanas641/1366, foco, bucleSDL/Swap con reloj real y guardados byteexactos, más regresión182 y humo de carga–F5–reanudación. Capturas320/640/960 inspeccionadas. Resultado oficial: `cierres/RONDA-196.md`. No es certificación física ni mejora deFPS: EM250 sigue pendiente.195 conserva su ahorroCPU de alfa, sin ganancia global demostrada, y el recorteGL194 original.

Último jugable entregado: **193 i686**; sin nueva distribución196 automática. Respaldo193+incremental194 ya verificado, no repetido. Accesibilidad descartada por orden del usuario, no es requisito pendiente.

## Historial de integración

Los apartados siguientes conservan el alcance en la fecha de cada bloque; sus pendientes se actualizan en el resumen vigente y en `reference/INTERFACE-AUDIT-192.md`.

En la fundación N-01: En Expediciones, sobre suelo libre,
abre **Replanteo N-01 / fundar con kit**, elige una pila EVA no favorita y revisa
la confirmación separada. **Verde sólo valida el terreno; no funda por sí solo**.
Confirmar revalida el footprint actual y consume exactamente un maletín de esa
pila. Cancelar, consultar sin kit y F5 sobre el plano no reservan ni gastan stock.
Sólo se admite un puesto por mundo. El kit se compra en ORBE por20iolitas con el
servicio ya existente; no hay regalo, bodega remota ni cobro adicional.
El exterior se despliega en3.1s de ticks aceptados. Se protegen los apoyos contra
perforación y el puesto reserva el aterrizaje de Alondra. La silueta nativa es
funcional, no una declaración de paridad gráfica con el original. **Interiores,
renombrado y armario del hábitat NO están habilitados todavía**.
Native35 guarda identidad de sistema/cuerpo, posición, cuatro pies, acceso y
progreso como entorno de ese mundo. Envuelve una carga completa25..34 sin anidar35;
longitud, checksum y campos tipados se validan. Los archivos anteriores siguen
sin adoptar hábitats ni cambiar de formato. Lectores anteriores a164 no leen35.
El puesto permanece en su mundo en viajes locales, parking Gxx y visitas S0;
el kit sólo existe en el stock actual. Se usan candidatos SurfaceFlight/ReturnFlight
y el recibo Session existentes para publicar entorno+consumo sin estado parcial.
Esto **no** activa `part::Sources.habitation` ni abre un locker regional provisional.
Foco, pausa, neutral, selección explícita y stamps cercan la confirmación. El plano
no avanza el mundo; F5 conserva su vista efímera y recargar la cierra. La demo legacy
rechaza35 antes de instalar mundo/GL: importar y continuar desde Expediciones.
QA prevista y reproducible en `tools/check-foundation164.py`: originales1750,
compatibilidad congelada163, CPU64/i68632/ASan+UBSan+LSan, fallosOOM/IO/CAS,
viajes reales/locales/Gxx/S0 y Host SDL/GL14 con teclado/ratón/mando virtual.
El cierre oficial `cierres/RONDA-164.md` es la autoridad de pruebas terminadas.
No probado: App completo, SDL sanitizado, hardware/FPS/audio/mando físicos,
partidasWeb ni paridad global. Fortalezas/oleadas/F0 siguen aplazados; Expediciones
se conserva. Sin nuevo jugable/ZIP/Drive por rutina.

# Ronda163 — replanteo N-01 consultivo

Fuentes **0.163.0 / base1.7.50 parcial**. En EVA, sobre la superficie, el panel
ofrece **Replanteo N-01 / solo consulta**. Flechas o stick desplazan el plano;
los botones laterales lo mueven16unidades, dentro del rango original76..174.
Se proyectan cuatro apoyos y el acceso sobre el terreno actual, con los motivos
originales de rechazo: pendiente, suelo hueco, nave, EVA, estructuras, flora y filón.
La consulta nativa funciona incluso sin maletín. Muestra kits EVA libres/protegidos
pero NO los reserva ni consume: no es todavía `beginPlan/found` del original.
**Verde no funda**. Fundación persistente, hábitat, interiores y armario siguen
pendientes de la autoridad de almacenamiento por mundo y sus traspasos.
El plano es efímero y no tiene colisión. Mientras está abierto no avanzan mundo,
arma, clima ni recursos; foco, pausa y liberación de controles aíslan su entrada.
F5 guarda la partida y conserva la vista; recargar la cierra. Enter predeterminado
cancela. No se introduce ningún formato, saldo ni inventario alternativo.
Las reservas son sólo las entidades nativas existentes: no se regenera fieldLayout
ni se fingen edificios Web ausentes. Expediciones se conserva; fortalezas/oleadas/F0
siguen aplazados. Sin promesa de paridad global o hardware/FPS físicos.
QA declarada:771casos originales1750, ambos propietarios inicial/Return byteexactos,
sanitizadores focales de geometría, SDL/GL con regresión162/161 y humo de guardado.
Resultado oficial en `cierres/RONDA-163.md` al cerrar. Sin ZIP/Drive/jugable nuevo.

# Ronda162 — respuesta audiovisual de interiores

Fuentes **0.162.0 / base1.7.50 parcial**. L-07 y D-12 incorporan ambiente
interior, pasos metálicos alternados y sonidos de servo, escudo, traje, impacto y
herramienta que ya emitía el combate. Los avisos de carga, pulsos/proyectiles,
estallido, escudo, caída de restos y recibo de recogida leen el runtime existente;
no crean daño, recursos ni tiempo de juego desde el render.
El bucle ambiental caduca si deja de recibir ticks; foco, pausa, paneles, mute y
recarga cortan/reinician su presentación sin reproducir historia. Se amplía el
banco/counters de audio a96 plazas comprobadas (69 cues), manteniendo familias,
prioridad de alarma y overlay explícito. No cambia ningún formato de guardado,
cuenta, mochila ni propietario de mundo. El audio no necesita campos persistentes.
Locker aplazado: requiere hábitat/bunk y almacenamiento legítimo por mundo; no
se habilita un almacén remoto provisional. Expediciones se conserva. Fortalezas,
oleadas y F0 siguen fuera; no se afirma paridad global ni audio/FPS/hardware físicos.
QA declarada: original1750 (288 filas/16 PCM, estallido y pasos), regresión150,
callback/observer con ASan+UBSan+LSan, Host SDL/GL y regresión161 literal, más humo
real de carga/guardado/recarga. Resultado oficial en `cierres/RONDA-162.md` al cerrar.
Sin ZIP, subida Drive ni jugable nuevo en esta ronda ordinaria.

# Ronda161 — canal de custodios L-07 / D-12

Fuentes **0.161.0 / base1.7.50 parcial**. Al entrar en una cámara con custodio
activo y sin respuesta se abre su canal de contraseña: tres códigos deterministas,
una sola oportunidad, espera de sincronización y liberación de controles.
PC: 1/2/3, ratón o flechas/mando + Enter/A; Esc pausa, F5 guarda. No se puede
cancelar para combatir sin resolver el canal. Aceptada: custodio desactivado y
restos de chatarra ×3 + Fe/Cu; denegada: sigue la defensa, sin segundo intento.
Los restos se recogen físicamente con la mochila existente; no se abonan CR.
`answer` y `drop` usan el guardado previo; el modal no se persiste ni cambia los
códigos al recargar. La cuenta portable160 sigue única y «VACÍO» aparece primero.
Expediciones se conserva. Locker, fortalezas/oleadas/F0 y paridad global siguen
fuera; tampoco se acredita hardware/FPS/audio/mando físicos. Resultado oficial
en `cierres/RONDA-161.md` al cerrar; sin ZIP/Drive/jugable por rutina.

# Ronda160 — saldo portátil y créditos L-07

Fuentes **0.160.0 / base1.7.50 parcial**. Cofres físicos L-07 y saldo inicial único,
transferible a Session/S0 y consumible por servicios existentes. Native34 es un
envoltorio acotado de Native25–33 literal con cuenta y remanentesCR: no genera
contenido al cargar históricos ni adapta automáticamente guardadosWeb. En el retorno,
Session conserva la autoridad y Surface sólo es su proyección transaccional; los
mundos aparcados y entornos de retorno llevan saldo cero, nunca otra cuenta.
PC: E/X junto al cofre (≤25), tomar1/todos por teclado/ratón/mando; F5 guarda
saldo y remanente juntos. Bolsa llena/favoritas no bloquean CR; sin depósito.
La demo antigua rechaza34 y orienta a **Expediciones**, que se conserva.
Dialogo/locker/fortalezas/oleadas/F0 siguen fuera. Ver `cierres/RONDA-160.md`
para el resultado oficial y lo no probado; sin ZIP/Drive/jugable rutinarios.

# Ronda159 — cofres de materiales D-12

Fuentes **0.159.0 / base1.7.50 parcial**. Cofres físicos D-12, retiradas parciales a la mochila única y remanentes persistentes Native33, tanto al inicio como en el retorno pagado/S0. E/X junto al cofre abre/cierra; selección PC por teclado, ratón o mando. CR L-07 y diálogo siguen pendientes. Cierre único: `cierres/RONDA-159.md`. Sin ZIP/Drive/jugable rutinarios.

# Histórico158 — interiores y custodios de vestigios

Fuentes **0.158.0 / base1.7.50 parcial**. Entrada/salida, recorrido PC, combate y materiales, cargas interiores y persistencia Native32 con dueño único. Cofres/CR/diálogo pendientes. Cierre único: `cierres/RONDA-158.md`.

# Histórico157 — exteriores de vestigios

Fuentes **0.157.0 / base1.7.50 parcial**. Exteriores L-07/D-12 persistentes en primeras visitas perfiladas; apoyos protegidos y sin recompensas ni interiores ficticios. Cierre único: `cierres/RONDA-157.md`.

# Histórico156 — señales LR-01 entre mundos

Fuentes **0.156.0 / base1.7.50 parcial**. Índice consultivo de cargas selladas, guía local exacta y enlaces a cartas por estrella/cuerpo. Cargas únicas por mundo; sin recogida remota ni migración silenciosa de claves. Validación/cierre único: `cierres/RONDA-156.md`. Detalles y límites del bloque al final.

## Histórico154 — estaciones ordinarias entre estrellas

Fuentes **0.155.0 / base1.7.50 parcial**. Tras un cruce real, la S0 del sistema actual ya permite el circuito completo: tránsito físico, llegada guardada, captura/paseo, servicios pagados, salida consumida una sola vez y regreso a la superficie. No se inventan estaciones donde el perfil no tiene puerto. El salto confirma expresamente el **cuerpo INICIO de llegada**; inspeccionar otro perfil no cambia ese destino.

El traspaso prepara un nuevo dueño de estación con los recursos actuales, fuel físico y herramienta mejorada exacta. La estación anterior queda sólo como **memoria inerte** (salas vistas, reloj, temporizadores y contador), nunca como inventario, saldo o recibo gastable. Cada puerto recupera su propia memoria al volver. Mochila/bodega/favoritos, créditos/mejoras, RI01 y serial global del molino conservan el dueño actual; ORBE remoto cobra las tarifas existentes. Las referencias a piezas almacenadas se redistribuyen entre progreso local/remoto sin duplicarlas ni materializar un planeta.

**Journey9** representa el tránsito a una S0 remota y la memoria regional. Cancelar antes del primer traspaso vuelve al Journey8 original byte a byte. Lectura1–8 preservada; lectores anteriores a154 no admiten9. Se mantienen los límites de mundos/bytes de153 y hasta31memorias de otras estaciones. Habitación/locker activos no representables o alias de semillas se rechazan antes de partir, sin borrar datos. No equivale a implementar bases remotas ni almacenamiento interactivo nuevo.

QA por dueños/codec/economía: oráculo1750 de visitas ordinarias, circuito pagado con regreso y segunda visita remota, memoria/serial global, fuentes de piezas, corrupciónCRC-válida, OOM muestreado, fallosIO/publicación incierta y escritor obsoleto; CPU64/i686/ASan+UBSan, SDLGL real y humo. Resultado oficial sólo en `cierres/RONDA-154.md` con `tools/round_close.py completa --plan rounds/000154-regional-stations.json`. No probado: juego principal completo, hardware/FPS/audio/mando físicos, guardadosWeb, SDL sanitizado ni paridad/campaña global. Fortalezas/oleadas/F0 aplazadas; Expediciones permanece. Sin jugable, ZIP o subidaDrive rutinarios.

---

# Ronda153 — primer cruce interestelar persistente

Fuentes **0.153.0 / base1.7.50 parcial**. En una expedición perfilada151 con regreso pagado real, RI‑01 instalado y órbita/cabina física, la carta permite **Preparar salto → Confirmar** (Cancelar predeterminado). La llegada completa y el débito20/40/60 se publican juntos en un único registro; consultar, cancelar o recargar no cobra. El salto guarda también los cambios actuales. No usa fuel de maniobra ni TX de bodega ni exige reserva para volver.

**Journey8** conserva los mundos excavados por estrella/cuerpo, mochila, bodega/favoritos, equipo/mejoras, vitales, cuaderno y recibo actual único. Permite jugar la superficie remota, viajes naturales locales y volver al mundo original. Los entornos aparcados son inertes, no otro dueño de inventario. Límites prudentes:64mundos totales,24aparcados locales y12MiB por registro; se rechaza antes de publicar si no cabe. Los formatos1–7 siguen siendo históricos sin ubicación adoptada; lectores anteriores no admiten Journey8.

**Límite explícito:** el recibo sigue anclado a la última S0 legítima. Las S0 remotas todavía no tienen traspaso de dueño y están bloqueadas, no excluidas del objetivo. La S0 original continúa accesible al regresar. No es campaña completa ni ampliación de horizontes/retornos galácticos. Fortalezas, oleadas y F0 aplazadas; Expediciones permanece. Un salto sin reserva puede dejar aislado al piloto.

Validación por matriz completa al tocar guardado/economía/dueños: original1750 `jumpQuote/arrivalRecord/engageDrive` en host singleplay instrumentado; CPU64/i686/ASan+UBSan, corrupciónCRC-válida, OOM muestreado, fallosIO antes de rename y publicación incierta, regreso/excavación/stock, SDLGL real y humoF5/recarga/nuevoHost. El resultado oficial estará sólo en `cierres/RONDA-153.md`, generado por `tools/round_close.py completa --plan rounds/000153-interstellar-crossing.json`. No se afirman Appprincipal, hardware/FPS/audio/mando físicos, guardadosWeb ni paridad global. Sin jugable, ZIP o Drive rutinarios.

---

# Ronda152 — navegación desde la posición estelar guardada

Fuentes **0.152.0 / base1.7.50 parcial**. La carta de una expedición perfilada151 se sitúa en su estrella **guardada**, no en SOL: radios20/40/60, ruta de menor consumo y menos escalas, primer tramo y ciclo de puertos parten del mismo origen. Los controles **Origen guardado**, **Primera escala** y **Referencia SOL** sólo seleccionan; nunca trasladan la nave. Las partidas históricas sin esa procedencia conservan la carta de referenciaG00 y no reciben una ubicación inventada.

La ficha de sistema muestra el perfil real y una **cotización consultiva** del original1750: reservaRI-01 actual, coste directo, restante y motivos (misma estrella, cerrada, alcance, cabina/órbita, núcleo, carga). La carga se lee del dueño actual de regreso/estación, no de inventarios congelados ni del fuel de maniobra. TX libre en EVA/bodega excluye favoritos; mineral del destino: **sin sondear**. No se promete recarga por los puertos de una ruta ni se exige una reserva de vuelta.

**El cruce interestelar aún no está integrado:** no existe botón de salto, débito, reserva, nuevo guardado ni cambio de escenario desde esta carta. Su transacción atómica de llegada, recursos y mundos entre sistemas requiere una ronda propia y matriz de persistencia. Fortalezas/oleadas/F0 aplazadas y Expediciones conservado.

QA enfocada por presentación/lectura privadas: original1750 (192orígenes de ruta, 24480cotizaciones), CPU/Scene, regresión literal144 y perfil151, SDLGL real con teclado/ratón/mando virtual/foco/resize, humoF5/recarga/nuevoHost. Resultado oficial exclusivamente en `cierres/RONDA-152.md` mediante `tools/round_close.py enfocada --plan rounds/000152-live-navigation.json`. Sin recompilar/distribuir el juego principal ni ZIP/Drive rutinarios; no se afirma hardware real ni paridad global1750.

---

# Ronda151 — perfiles estelares en expediciones nuevas

Fuentes **0.151.0 / base1.7.50 parcial**. En el gestor de Expediciones: **F8 → ELEGIR ESTRELLA / PERFIL REAL**. La semilla introducida es aquí la raíz galáctica; se elige explícitamente una de sus32estrellas y después un planeta o luna nofortaleza. Crear abre una rama independiente con recursos iniciales: **no es un salto, no traslada inventarios y no adopta la ubicación desde la carta**. El flujo histórico de elegir cuerpo directamente sigue disponible, con sus opciones y cancelación predeterminada.

La partida guarda raíz galáctica e índice estelar; semilla del sistema, espectro K/G/A, nombre, bandas y puerto se regeneran y validan desde esa procedencia. Terreno y geología/ecología usan el perfil del cuerpo real. Viajes locales pacíficos, mundos visitados inertes, S0 ordinaria donde existe, regreso y mejoras pagadas conservan el mismo origen. Mapas, encuesta de destinos, luz solar y cielo lo consultan también; la carta estelar continúa siendo referencia G00 de la galaxia correcta, no GPS ni permiso de salto.

Compatibilidad: los orígenes históricos no se convierten. `CATALOG25 1` y `CATALOG26 2` conservan sus bytes; los nuevos perfiles usan **`CATALOG26 3 sistema cuerpo galaxia indice`** dentro de los formatos Native26–30 existentes. Un lector anterior rechazará esta revisión desconocida: no abrir las ramas perfiladas con un binario antiguo. Se mantiene la receta nativa de anchura **cruda** del catálogo; no se declara migrada la ampliación de horizontes de `chartedSystem` ni la campaña interestelar.

QA completa justificada por identidad/codec/dueños: oráculo original1750 (192sistemas/17superficies crudas), baselines Native literales del tag150, CPU64/i686/sanitizadores, SDLGL normal/instrumentado y humo real de creación–carga–F5–recarga/nuevoHost. Resultado oficial en el único `cierres/RONDA-151.md`, mediante `tools/round_close.py completa --plan rounds/000151-stellar-origin.json`. Sin App/jugable distribuido ni afirmación de rendimiento en hardware real. Fortalezas/oleadas/F0 aplazadas; Expediciones se conserva. Sin ZIP/Drive por rutina.

---

# Ronda150 — ambiente acústico en Expediciones

Fuentes **0.150.0 / base1.7.50 parcial**. Integración de `sound::Field`, `sound::Wildlife` y el chorro granular nativo en el consumidor real JourneyAudio: viento espaciado y seis precipitaciones a partir del clima del dueño actual, abrigo por profundidad, atenuación en cabina/altitud y silencio atmosférico en lunas; pasos de fauna y aleteos observados, chorro EVA sólo con empuje aplicado y pasos según el material original. No se añade una simulación paralela de clima ni se adopta presencia desde el catálogo.

Observador acústico privado, RNG sólo sonoro y comandos de capacidad fija preparados antes del mutexSDL. Cada recibo/tick aceptado se consume una vez; callback sin acceso al mundo. Pausa, servicios, mapas, mochila, foco, silencio y recarga cortan el audio sin acumular eventos. El reloj acústico se reconstruye al reanudar: no se guarda. Los bancos ya existentes se cotejan contra el original1750, no se regeneran ni se amplían por rutina.

QA enfocadaCPU/oráculo1750 y SDLdummy/GL14+humo real de carga–F5–recarga/nuevoHost; alcance y resultado oficial en el único `cierres/RONDA-150.md`, mediante `tools/round_close.py enfocada --plan rounds/000150-soundscape.json`. La regresión histórica adicional action_sound1.6.7 no está disponible por ausencia de su pcm.gz: no se reconstruye; se declara NOprobada. No equivale a escuchar altavoces reales ni a paridad acústica global (interiores, riesgo y goteos completos pendientes). Dueños, recursos, economía, formatos y App intactos. Sin ZIP/Drive/jugable nuevo. Perfiles/campaña interestelar siguen pendientes; fortalezas/oleadas/F0 aplazadas y Expediciones conservado.

---

# Ronda149 — carta orbital local interactiva

Fuentes **0.149.0 / base1.7.50 parcial**. Carta orbital ligada a la **órbita física actual**, disponible en vuelo inicial y regreso ya llegado. No usa la semilla del terreno como identidad ni la referencia G00 de la carta estelar. Diagrama fijo en época0 con órbitas, planetas, lunas y astillero ordinario; selección por punto, flechas, rueda y mando, ficha del cuerpo actual/visitado y avisos.

Seleccionar NO viaja. La acción de la carta reutiliza las ofertas vigentes del panel: los naturales abren su confirmación existente con **CANCELAR predeterminado**; S0 conserva la acción local ya existente y sus validaciones de combustible/guardado. Los destinos hostiles no habilitados siguen bloqueados y las fortalezas muestran «No porteado / En construcción», sin consumo. Cerrar/reanudar no persiste el mapa. Catálogo, terreno, recetas, pagos, dueños y formatos intactos; las listas previas siguen disponibles.

QA enfocadaCPU/oráculo original1750+SDL y humo real de guardar/cargar; sin matriz rutinaria por tratarse de presentación/input privados. Único cierre `cierres/RONDA-149.md` vía `tools/round_close.py enfocada --plan rounds/000149-local-orbit-map.json`; no informes auxiliares, ZIP, Drive ni jugable nuevo. NO es campaña interestelar ni migración global de perfiles. Fortalezas/oleadas/F0 aplazadas, botónExpediciones conservado.

---

# Ronda148 — paneles de prensa y RI-01

Fuentes **0.148.0 / base1.7.50 parcial**. Presentación integrada sobre los dueños existentes, sin cambiar pagos, RNG, inventarios ni formatos de guardado:
- **RC-08:** nueve mezclas exactas; sólo se ofrecen las realizables con tierra/piedra libres. Comprueba el hueco después del débito en copia, para ambos minerales posibles, sin anticipar el sorteo. Si sólo cabe uno, avisa HUECO PARCIAL y conserva el rechazo atómico del modelo. La animación no añade un cooldown nuevo. Lote de8, salida1, TX/IO50%-50%.
- **Astillero RI-01:** 30IO+20CR, recursos libres actuales, razón legible y ubicación de la pieza (mochila/bodega/almacén/instalado). Comprar no instala ni recarga; instalación en cabina desde mochila.
- **Sistemas:** carga/cantidad libre/avisos actuales y razones ES/EN del original1750. Bandas de reserva no habilitan viajes interestelares. Sin tocar los controles ni dueños transaccionales.

QA enfocada+humo real con oráculo1750 independiente1131casos, regresiones CPU142/147 y SDL120. No matriz i686/sanitizadores porque sólo cambia presentación privada. Resultado final sólo `cierres/RONDA-148.md` mediante `tools/round_close.py enfocada --plan rounds/000148-engineering-panels.json`. Sin informes de cierre auxiliares, TARQA/ZIP/Drive ni jugable nuevo. La última distribución solicitada sigue siendo142. Fortalezas/oleadas/F0 aplazadas, Expediciones conservado; no paridad global1750 ni validación de hardware/FPS/audio/mando físicos.

---

# Ronda147 — compras completas de ORBE

Fuentes **0.147.0 / base1.7.50 parcial**. En A-01 se añaden dos mostradores normales: **20 termoxitas por10CR** (lote indivisible) y **cobre1por1CR / hierro1por2CR** (compra unitaria; no confundir con tarifas de venta). Se accede desde la tienda real; selección/cotización no compra, cada confirmación válida prepara y publica stock/saldo juntos. Si no cabe todo, no se cobra. No se rellenan pilas favoritas ni se entrega a bodega; tampoco se recarga reactor/combustible ni se cura al jugador.

El lote muestra RECIBIDO y no puede repetirse en la misma apertura. Volver a tienda y abrir otra vez permite otra orden pagada. Recargar cierra el modal: el recibo es efímero, los materiales y CR sí persisten; no se añade formato de partida. Los metales se compran de uno en uno, sin espera económica nueva; los fences de entrada exigen soltar antes de repetir. El retardoWebde0.32s del panel de lotes no se reproduce como reloj nuevo: se usa la nueva confirmación neutral nativa y el recibo por apertura. El kernel nativo además rechaza lotes en pausa/cabina/inventario/viaje/mapa; el original delega esos bloqueos a su UI.

Pruebas proporcionales al riesgo: **matriz completa porque cambia economía y dueños compartidos**, no por rutina. Oráculo1750 independiente926casos de Inventory/port_counter/orbe_metals, pago atómico y fallosOOM/IO, UI SDL real y guardado/retorno, regresiones de canje146/servicios142/economía69 y ruta120. Resultado final sólo en `cierres/RONDA-147.md` (≤15líneas), generado con `tools/round_close.py completa --plan rounds/000147-orbe-purchases.json`; logs en scratch local. Sin actas/recibos de cierre adicionales, TARQA/manifiestos auxiliares, ZIP, subidaDrive ni jugable nuevo.

Fortalezas/oleadas/F0 aplazadas; botónExpediciones conservado. Perfiles/campaña interestelar, Appmain/hardwareAtomGMA950FPS/audio-mandofísicos/partidasWeb/paridadglobal1750 **no probados**.

---

# Ronda146 — oro en ORBE y lotes de canje

Fuentes **0.146.0 / guía1.7.50, migración parcial**. ORBE A-01 canjea **1 oro libre por 1 CR**; siete materiales con tarifa/cotización autoritativas. Selector efímero **UNO/TODOS**: se conserva TODOS como predeterminado; UNO vende un lote, TODOS sólo si el saldo completo cabe. Favoritos y bodega nunca se gastan; orden ascendente, resto conservado, pago candidato atómico y saldo entero seguro. DescripcionesES/EN originales1750 y adenda nativa en las fichas del cuadernoEVA; traducciones/oráculos137 históricos intactos.

Contrato `reference/GOLD-146.md`, plan `PLAN-1x1-1.7.50.md`, cierre único `cierres/RONDA-146.md`. Validación económica completa prevista en el plan: original1750 independiente, CPU nativo/i686/ASanUBSan, SDLGL1.4 normal/sanitizado y humo con F5/recarga/nuevoHost, guardado/retorno y regresiones históricas. El cierre, no este índice, acredita el resultado final.

**Fortalezas, oleadas y F0 siguen aplazadas**. Expediciones se conserva; unificación de funciones en Nueva/Continuar/Cargar es propuesta de fase final, no retirada actual. Sin nuevo jugable ni subidaDrive; última entrega142. No se acredita hardware/FPS/paridadglobal/guardadosWeb1750.

---

# Ronda145 — nueva base de referencia1.7.50

Fuentes **0.145.0 / guía1.7.50, migración parcial**. Proyecto original verificado y comparado con137:706archivosiguales,33modificados,16nuevos,0retirados. Referencia completa reconstruible sin red desde137+delta exacto. Se actualizan identidad y plan, **no se declara implementada toda1.7.50** ni cambia el juego integrado hasta144.

**Fortalezas, oleadas y F0 siguen aplazadas por orden expresa.** El canje normal de oro1:1 enORBE queda identificado para la siguiente implementación con matriz económica; no se activa en esta adopción. Contrato `reference/BASE-MIGRATION-1750-145.md`, planvigente `PLAN-1x1-1.7.50.md`, cierreúnico `cierres/RONDA-145.md`. Oráculos/historia137 conservados.

El botónExpediciones **se conserva**. Propuesta de fasefinal: unificar sus funciones enNueva/Continuar/Cargar y, tras validar acceso a partidas, retirar sólo la entrada experimental separada. No es retirada inmediata ni eliminación de funcionalidad. Sin nuevo jugable/Drive; última entrega142. No hardware/FPS/paridadglobal/guardadosWeb1750 acreditados.

---

# Ronda144 — carta estelar de consulta en expedición

Fuentes **0.144.0 / guía1.7.37, migración parcial**. Carta de32estrellas con rutas orientativas desdeSOL, puertos/códigos y consulta de sistemas/cuerpos, integrada con teclado/ratón/mando enJourney. Usa procedencia real; sin saltos, consumo, comandos de viaje, superficies nuevas o cambios de guardado. Fortaleza/F0 no se habilitan. Inspección de sistemas usa el catálogo nativo **parcial**, no acredita perfiles completos137 ni campaña interestelar.

Contrato `reference/ATLAS-144.md`; cierreúnico `cierres/RONDA-144.md`. Oráculo137 y QA enfocadaCPU/SDLHost/foco/resize/F5/recarga/nuevoHost, regresiones126/143/libro114 y humo. CuadernoEVA y libro de campo independientes. Sin portapapeles/red/nueva entrega/jugable/Drive; última distribución142. Estimación~70%(65–75%)/14–22rondas orientativa retenida, no cuenta atrás. No hardware/FPS/partidasWeb/paridadglobal137; fortalezas/oleadas/F0 aplazados.

---

# Ronda143 — cuaderno de equipo EVA de consulta

Fuentes **0.143.0 / guía1.7.37, migración parcial**. Diez fichas: siete mejoras y tres protecciones, también pendientes; estado/rango, efectos, costes CR y Cu/Fe, rutas B-01 y ORBE, instalación y guías paginadas. Datos del dueño actual de estación/retorno, sin compras ni cambios de economía o formatos. K/L3 conserva el libro de campo.

Contrato `reference/GEAR-BOOK-143.md`; cierreúnico `cierres/RONDA-143.md`. QA proporcional: oráculo137, CPU y HostSDL/GL1.4 con teclado/ratón/mando virtual, foco/resize/F5/recarga y regresión114/142. Protección nominal75%, **sin inventar lectura ambiental actual**. Nave/RI/AC y sistemas excluidos no incorporados. Sin nuevo jugable ni subidaDrive; la entrega142 permanece vigente. LimpiezaPOST142 archivó las versiones antiguas: no se vuelven a exigir copias locales122.

Estimación orientativa retenida:~70%(65–75%)/14–22rondas; no avance certificado ni cuenta atrás por ronda. No hardware/FPS/partidasWeb/paridadglobal137; fortalezas/oleadas/F0 aplazados.

---

# Ronda142 — paneles de servicios y entrega64 solicitada

Fuentes **0.142.0 / guía1.7.37, migración parcial**. Siete mejoras EVA con rango/efecto/precio/MAX; páginas de módulos/entorno separadas, filtros cotizados, kit20IO con stock libre/cooldown y seis canjes con lotes/resto/tasa. Todo lee los modelos actuales: sin nuevos precios, cobros, recursos ni formatos.

Contrato `reference/SERVICE-PANELS-142.md`; cierreúnico `cierres/RONDA-142.md`. Oráculo137+CPU+SDLGL, compras/favoritos/paginación/F5/recarga y regresión120. **Petición expresa: compilar sóloLinux64bits y subir proyecto y jugable aDrive**. El humo usa el ejecutable real nuevo y menú Nueva/Continuar/Cargar; la herramienta de entrega verifica ZIP extraído y todos sus hashes tras cerrar. Resultados/enlaces de entrega fuera del proyecto congelado;122dual se conserva. No32bits esta ronda; no hardware/FPS/paridadglobal/Web ni fortalezas/oleadas/F0.

Estimación orientativa vigente:~70%(65–75%)/14–22rondas, no porcentaje certificado ni cuenta atrás que reste una unidad por ronda. Restan comercio137/libro/banco/perfiles/navegación/campaña normal y consolidación.

---

# Ronda141 — mejora minera comprable, persistente y aplicada al terreno

Fuentes **0.141.0 / guía1.7.37, migración parcial**. B-01 ofrece dos niveles: ×1,25 por3CR+2Cu y ×1,50 por6CR+2Cu+1Fe. Sólo mochila no favorita, débito atómico y sin curar/rellenar. Factor desde equipo actual en excavación real, retorno y otros cuerpos naturales; no cambia botín, alcance o flora.

Contrato `reference/MINING-UPGRADE-141.md`; cierreúnico `cierres/RONDA-141.md`. Taller nativo v4 discriminado sólo cuando hay mejora, legado v3 sin cambios; lectores antiguos rechazan v4 en vez de perder equipo. No compatibilidad con partidasWeb. Matriz por economía/persistencia: oráculo137, CPU/i686/ASanUBSan/SDLGL normal e instrumentado/humo; alcance y resultado definitivo en cierre/logs. Sin ZIP/Drive/jugable;122dual intacta, fortalezas/oleadas/F0 aplazados.

Estimación orientativa140 **sin recalcular por contar una ronda:** ~70% (65–75%),14–22rondas. Se revisará por bloques; no certificación de paridad ni cuenta atrás mecánica.

---

# Ronda140 — cinco muebles de servicios S0

Fuentes **0.140.0 / guía1.7.37, migración parcial**. Dispensador ORBE con cajas/pinza/venta real, banco EVA con diagnóstico, taller de nave con bobina RI01, armería AC02 y recicladora RC08. Integrados al anclaje, cámara y reloj/temporizadores del Visit real; sin cambiar economía, recursos ni formatos. Desaparecen los marcadores de arte pendiente de estos cinco servicios, no los pendientes económicos1.7.37.

Contrato `reference/SERVICES-140.md`; cierreúnico `cierres/RONDA-140.md`. Oráculo independiente de416casos/82.176comandos y QA CPU/SDLGL/humo, con compras/reciclaje pagados, cinco salas, controles, foco/pausa/resize y F5/recarga. Sin nuevo ZIP/Drive/jugable;122dual intacta. No paridadglobal/hardware ni fortalezas/oleadas/F0.

**Planificación orientativa, no porcentaje certificado:** ~70% (65–75%) del alcancePC autorizado, **14–22rondas restantes**, excluyendo fortalezas. Método, pendientes y límites en el contrato140 y plan vigente; no se calcula contando pruebas o rondas.

---

# Ronda139 — arquitectura y cámara de cubiertas S0

Fuentes **0.139.0 / guía1.7.37, migración parcial**. Muelles, vestíbulo, alas y salas reciben estructura procedural, suelo, ventanales, rótulos y puertas137; cámara según nave/EVA, apertura visual por proximidad, luces y motas. Todo conectado a Visit real, con una lámina POT de caché por sala actual y sin cambios de economía ni guardados.

Contrato `reference/DECK-139.md`; cierreúnico `cierres/RONDA-139.md`. Oráculo original137 de comandos/cámara, CPU/SDLGL/humo, recorridos reales, controles y F5/recarga. Los muebles especializados de servicio conservan marcador técnico explícito; no se afirma paridad de píxel Canvas global, NPC radio, perfilesK/A ni hardware/FPS. Sin ZIP/Drive/jugable; fortalezas/oleadas/F0 aplazados.

---

# Ronda138 — exterior y maniobras de estación S0 normal

Fuentes **0.138.0 / guía1.7.37, migración parcial**. Casco y cielo procedurales S0, nave articulada en aproximación/captura/salida, balizas y transición a la cubierta técnica existente. Todo parte de la visita real, sin modificar economía, servicios, recursos ni formato de guardado. Caché privada de una estación con dos texturas POT OpenGL1.4.

Contrato `reference/STATION-138.md`; cierreúnico `cierres/RONDA-138.md`. Oráculo original137 de geometría/cielo/poses y QA CPU/SDLGL/humo con carga/F5/recarga. Cubiertas completas/NPC radio/perfiles estelares/hardware/FPS/paridadglobal no acreditados. Sin ZIP/Drive/jugable; fortalezas/oleadas/F0 aplazados, normales/S0 incluidos.

---

# Ronda137 — llegada de materiales y altura suave del cielo1.7.37

Fuentes **0.137.0 / guía1.7.37, migración parcial**. Los materiales confirman su llegada al saco con tono mundial880Hz, sin repetirse por dibujo o recarga. Sol, cuerpos y nubes reciben una altura suavizada al embarcar, ascender y desembarcar, desde pasos físicos reales. Ambos efectos son locales: no modifican recursos ni formatos de partidas.

Contrato `reference/FEEDBACK-137.md`; cierreúnico `cierres/RONDA-137.md`. Oráculo137, CPU/SDLdummy/OpenGL1.4 y humo cargar/F5/recarga, con vuelo/descenso y regreso pagado. Sin audiofísico/FPS/paridadglobal137 ni nuevo ZIP/Drive/jugable. Fortalezas/oleadas/F0 aplazados; normales/S0 incluidos.

---

# Ronda136 — focos articulados y sonido de iluminación1.7.37

Fuentes **0.136.0 / guía1.7.37, migración parcial**. Despliegue y repliegue de focos de la nave, soportes y haces que siguen su posición, servo espacial según la distancia del jugador y confirmación sonora del casco por teclado, ratón y mando. Integrados al Host actual y al regreso; pausa/foco/modal/recarga sin sonidos fantasma, sin modificar recursos ni guardados.

Contrato `reference/RIG-136.md`; cierreúnico `cierres/RONDA-136.md`. Oráculo137 de animación/montajes/tonos y QA CPU/SDLdummy/OpenGL1.4/humo con F5/recarga. No audiofísico/FPS/paridadglobal137/interiores/sourceOnly. Sin ZIP/Drive/jugable; fortalezas/oleadas/F0 aplazados, normales/S0 incluidos.

---

# Ronda135 — copas dinámicas de árboles1.7.37

Fuentes **0.135.0 / guía1.7.37, migración parcial**. Árboles vivos y en caída usan la brisa con el mismo reloj y viento actuales del dueño, también tras el regreso. Caché64LRU con dos estados, sin crecimiento por fotograma; cactus/plántulas/fallback no duplican raster. Tronco, raíces y máscara de selección permanecen fijos.

Contrato `reference/CANOPY-135.md`; cierreúnico `cierres/RONDA-135.md`. Oráculo137 de selección/raster/máscaras y pruebas CPU/SDLGL/humo, con pausa/foco/F5/recarga y Returnpagado. El clima transitorio se reinicia al cargar según contrato previo; no se guarda viento en las imágenes. No paridadCanvasglobal/hardware/FPS. Sin ZIP/Drive/jugable; fortalezas/oleadas/F0 aplazados, normales/S0 incluidos.

---

# Ronda134 — música por bioma y cuevas naturales1.7.37

Fuentes **0.134.0 / guía1.7.37, migración parcial**. Música ambiental de diez biomas y cuevas naturales, siete timbres sintetizados, secuenciaRNG propia, fundidos3s y canal musical existente. Un pozo excavado no se confunde con cueva natural. Pausa/foco/mute/panel/recarga retiran voces sin modificar simulación, recursos ni formato de guardado.

Contrato `reference/MUSIC-134.md`; cierreúnico `cierres/RONDA-134.md`. Comparación original137 de secuencia/selección/fundidos, CPU/SDLdummy/GL/humo, superficie/cueva/Returnpagado/S0normal. No PCMidéntico aWebAudio/audiofísico/FPS/global137. Sin nuevo ZIP/Drive/jugable. Fortalezas/oleadas/F0 aplazados; normales/S0 incluidos.

---

# Ronda133 — socavado visible de árboles y plantas1.7.37

Fuentes **0.133.0 / guía1.7.37, migración parcial**. Excavar el apoyo real de flora activa caída de árboles y flyers de madera/fibra/cristal desde transiciones confirmadas. Sin cambiar botín/kernel/guardados: si la mina agota espacio, la flora retirada puede animarse sin premio adicional. Galerías profundas/precortados/bolsa bloqueada no inventan efectos.

Contrato `reference/UPROOT-FX-133.md`; cierreúnico `cierres/RONDA-133.md`. Oráculo SceneGame137VERBATIM, CPU/SDLGL y humo; superficie inicial y regreso con mejoras pagadas, pausa/F5/reload sin replay. No canopydinámico/audioflyer/global137/hardware. Sin nuevo ZIP/Drive/jugable;122dual/índices remotos protegidos. Fortalezas/oleadas/F0 siguen aplazados, normales/S0 intactos.

---

# Ronda132 — nubes originales y clima real1.7.37

Fuentes **0.132.0 / guía1.7.37, migración parcial**. Sprite original de nubes, tres capas/parallax, tintes por bioma y cobertura/velocidad/opacidad por el parte meteorológico actual. Lunas/sinatmósfera y calidad0 sin nubes ni texturas; fadealtitud y cache12POTGL1.4. Sin alterar clima simulado, recursos, RNGmecánico ni guardados.

Contrato `reference/CLOUD-WEATHER-132.md`; cierreúnico `cierres/RONDA-132.md`. Oráculo de comandos originales y PNG independiente, CPU/SDLGL/humo con carga/F5/reload. No paridadCanvasglobal/hardware/FPS; vuelo retenido sinWeather usa calma explícita, skyAlt137/perfilesglobales pendientes. No ZIP/Drive/jugable nuevo;122dual e índices remotos protegidos. Fortalezas/oleadas/F0 aplazados, normales/S0 intactos.

---

# Ronda131 — sol y cuerpos celestes reales1.7.37

Fuentes **0.131.0 / guía1.7.37, migración parcial**. Sol por distancia y planeta padre en lunas, satélites reales en planetas catalogados, arteprocedural con anillos/cráteres y cache24. Sin luna nocturna inventada en cuerpos catalogados; sin cambios de órbitas/recursos/guardados. ContextoG Journey actual; perfilesgalácticos/skyAlt137 completos pendientes.

Contrato `reference/SKY-CELESTIAL-131.md`; cierreúnico `cierres/RONDA-131.md`. Oráculo original137 sin modificar, rasterRGBA exacto y QA CPU/SDLGL/humo. Sin nuevo ZIP/Drive/jugable. Fortalezas/oleadas/F0 aplazados, S0/normales intactos. Estimación provisional15–25rondas restantes del delta autorizado, no porcentaje ni fecha; desglose en contrato. Último122dual e índices remotos preservados.

---

# Ronda130 — materiales hacia el saco1.7.37

Fuentes **0.130.0 / guía1.7.37, migración parcial**. Materiales con arco hacia el sacoHUD tras minería o retirada de plantas confirmadas; vida.42s, colas acotadas y PRNGvisuallocal. No altera premios/terreno/guardados; mochila llena conserva semántica original (planta retirada puede animarse sin botín). Tala manual129 preservada, sin inventar flyers nuevos para árboles.

Contrato `reference/MATERIAL-FLYERS-130.md`; cierreúnico `cierres/RONDA-130.md`. Diferencial de tres métodos originales137 ejecutadosverbatim, CPU/SDLGL1.4/controles y humo F5/carga. Sin ZIP/Drive/jugable nuevo; último122dual intacto. Fortalezas/oleadas/F0 aplazados, S0/normales intactos. Los ZIP128/108/119/original comprimido están sólo enDrive tras limpieza por capacidad; fuentes/original extraído/corpus/QA siguen locales. Históricos abajo.

---

# Ronda129 — fragmentos y tala manual1.7.37

Fuentes **0.129.0 / guía1.7.37, migración parcial**. Fragmentos del bloque realmente roto y árbol cortado en dos secciones con el raster nativo actual; hechos confirmados por la herramienta, sin editar botín/terreno/PRNGmecánico/formatos desde render. Colas efímeras acotadas, pausa y carga sin replay. Fortalezas/oleadas/F0 siguen aplazados; destinos normales/S0 intactos.

Contrato `reference/HARVEST-FX-129.md`; cierre único `cierres/RONDA-129.md`. QA enfocadaCPU/diferencialoriginal137, SDLGL1.4 con teclado/ratón/pad mapeado y humo cargar–F5–reanudar. Tala por socavar, FXhierbas/canopydinámico y paridadglobal137 pendientes. No ZIP/Drive/jugable nuevo pedido129; respaldo128 y última entrega122dual se conservan. Históricos abajo.

---

# Ronda128 — luz solar y linterna de baja luz1.7.37

Fuentes **0.128.0 / guía1.7.37, migración parcial**. Exposición solar según distancia real (lunas usan padre), con mundo exterior más oscuro al mediodía y linterna/focos activos en baja luz; HUD fuera del tinte. Todo desde el dueño actual, sin cambiar recursos, terreno, guardados ni permisos de viaje. Fortalezas/oleadas/F0 siguen aplazados, S0 normal intacta. No animaciónservo/audio/perfilesestelares completos en este bloque.

Contrato `reference/SOLAR-LOW-LIGHT-128.md`; cierre único `cierres/RONDA-128.md`. Se ejecutan diferencialoriginal137, enfocadasCPU/SDL y humo; no matrizcompleta/hardware. **Respaldo de fuentes aDrive solicitado expresamente esta ronda**, ZIPverificado con referencias/QA/bundleGit, no jugable nuevo. Última distribución ejecutable122dual intacta. Secciones siguientes históricas.

---

## Corrección127 — ficha orbital legible

Fuentes **0.127.0 / guía1.7.37, migración parcial**. Se evita que el HUDde cargas se superponga a la ficha atmosférica al confirmar un destino natural; reaparece al cerrar el modal. Sin cambios de viajes, recursos ni guardados. Cierre: `cierres/RONDA-127.md`.

# Actualización126 — Inicio de migración a1.7.37, fortalezas aplazadas

Fuentes **0.126.0 / guía1.7.37**, migración **parcial desde1.6.14**. Los planetas fortaleza ahora aparecen como destinos informativos: seleccionarlos muestra «No porteado / En construcción», sin iniciar viaje ni consumir recursos. Oleadas, estaciónfortalezaF0 y sistemas asociados quedan fuera por orden del autor; **la estación solarS0 y los destinos normales siguen habilitados**.

La confirmación de viajes naturales muestra la nueva ficha de atmósfera1.7.37 junto al clima del destino. Catálogo contrastado con175sistemas/1575cuerpos del original nuevo. No basta este bloque para declarar migrados el resto del vuelo, arte, física o guardadosWeb1.7.37. Native/Journey/Station actuales permanecen intactos.

Plan vigente: `PLAN-1x1-1.7.37.md`; contrato e inventario: `reference/BASE-MIGRATION-126.md` y `reference/BASE-137-DELTA-126.json`. Cierre único: `cierres/RONDA-126.md`. QA proporcionalCPU/SDL real y humo cargar–F5–reanudar; sin matriz completa, ZIP/Drive ni jugable nuevos. Última distribución **122dual/base1.6.14** intacta. Las secciones siguientes son históricas.

---

# Actualización125 — Traje y herramienta sobre el medio actual

Fuentes **0.125.0 / base1.6.14**: Journey incorpora hollín, brasas y llamas del traje con los módulos nativos existentes; agua/lava tiñen cuerpo y herramienta según el volumen actual. Raster/rig/origen redondeado de EVA nativos, herramienta reflejada y quemaduras limitadas al traje opaco. Sin otro reloj/estado ni cambiosApp/Strata/State/recursos/formatos.

Contrato: `reference/JOURNEY-SUIT-125.md`. Cierre único: `cierres/RONDA-125.md`; QA enfocadaCPU/SDL con diferencial contra SceneArt y regresiones123/124 literales, más humo cargar–F5–reanudar. No matriz completa ni paridad global/hardware acreditados. Rig/sonido de nave, otrosFX/relieve/estación/campaña siguen pendientes. Sin ZIP/Drive/jugable; última distribución **122dual** intacta.

---

# Actualización124 — Agua, lava, hielo y huellas nativos

Fuentes **0.124.0 / base1.6.14**: Journey sustituye líquidos planos por agua con fase/transparencia, atlas animado de lava con halo nocturno, hielo/rotura y huellas de los módulos existentes. Mismo terreno, flows y reloj actual o retenido; sin segunda simulación ni cambiosApp/Strata/State/recursos/formatos. Copias periódicas de huellas/flash y clippingGL al mundo, sin pintar sobre interfaz.

Contrato: `reference/JOURNEY-SURFACE-FX-124.md`. Cierre único: `cierres/RONDA-124.md`; pruebas enfocadasCPU/SDL, regresión123 literal y humo cargar–F5–reanudar. No matriz completa, paridad visual global ni hardware físico acreditados. Quemaduras/Rig/otrosFX/relieve/estación/campaña siguen abiertos. Sin ZIP, Drive ni nuevo jugable: última distribución **122dual** intacta.

---

# Actualización123 — Ambiente del dueño actual y cierre ligero

Fuentes **0.123.0 / base1.6.14**: tinte día/noche, clima de la simulación actual y luces nativas de casco/botas/Alondra integrados en Journey. Linterna: L, LB o botónLUZ; su preferencia es privada del host. Sin segundo reloj/clima, cambios de recursos, codecs ni dueños compartidosApp/Strata/State. Geometría excavada actual para oclusión; lucesGL1.4 con clipping al mundo, sin oscurecer la interfaz.

Contrato y límites: `reference/JOURNEY-ENVIRONMENT-123.md`. **Único cierre breve:** `cierres/RONDA-123.md`; commit+etiqueta, sin ZIP, Drive, actas/recibos separados ni nuevo jugable. Pruebas enfocadasCPU/SDL y humo del host123, no matriz completa ni hardware físico. Última distribución solicitada sigue siendo **122dual**. Históricos siguientes conservan su contexto original.

---

# Actualización122 — Terreno y estratos nativos en la expedición

Fuentes**0.122.0 / base1.6.14**: Journey sustituye el suelo plano por las placas nativas de materiales, inclusiones, contactos geológicos y paredes de cueva. Usa el mundo editado y la corteza/biomas retenidos del dueño actual, inicial o Return, sin regenerar planetas ni rellenar excavaciones. CachéCPU128placas y un atlasGL1.4 de2MiB, con actualización por cambios reales y liberación al cerrar el host.

Se añade un oráculo independiente NUEVO de1.6.14:168placas en siete tipos, antes/después de excavar y tres detalles. El corpus histórico ausente no se regenera ni cuenta como ejecutado. Detalles: `reference/JOURNEY-TERRAIN-122.md`; resultados efectivos en `qa/validation-records122.json` y recibos de cierre. Iluminación dinámica, clima/FX y estación siguen pendientes de unificación. No paridad global ni rendimiento físico acreditados.

Esta ronda modifica fuentes, **no distribuciones jugables**. Se conservan119x86_64/108i686 y los guardados existentes, sin formato nuevo.

---

# Actualización121 — Fondos nativos en la partida completa

Fuentes**0.121.0 / base1.6.14**: la expedición inicial y el regreso con equipo comprado consumen cielo por bioma/hora, sol/luna, nubes y horizonte nativos desde su entorno actual. App y Journey comparten los comandos de fondo existentes; las cachés sólo conservan arte derivado y dibujar no avanza el mundo ni modifica recursos. Se usa la calidad guardada al abrir el host.

**Primera capa de integración visual, no paridad final:** terreno/estratos, iluminación, otros efectos y arte de estación siguen pendientes de unificación. No cambia el guardado ni los viajes admitidos. Contrato: `reference/JOURNEY-BACKGROUND-121.md`. QA dirigida en `qa/evidence121/`; los recibos finales determinan lo realmente aprobado. Últimos jugables119x86_64/108i686 intactos; esta ronda no crea otra distribución.

---

# Actualización120 — Viajes locales con el equipo actual

Fuentes**0.120.0 / base1.6.14**: tras comprar mejoras en el astillero, la Alondra puede viajar también a otros cuerpos **pacíficos del mismo sistema**, conservando traje, recursos, herramienta, almacenamiento y libro actuales. En órbita física: guardar con F5, Tab → Viaje natural → confirmar; el tránsito puede cancelarse antes de llegar. Después hay que aceptar la llegada y se puede descender/desembarcar como hasta ahora.

Los entornos visitados se guardan completos y sin otro inventario gastable. Al volver al astillero se retiene el cuerpo actual como destino del siguiente regreso, no se restaura forzosamente el primer planeta. Journey7 conserva el tránsito pendiente con dueño extendido y los descubrimientos de objetos comprados/consumidos antes de EVA; se siguen leyendo1–6. No se habilitan hostiles, fortalezas, combate orbital ni otros sistemas. [Contrato120](reference/PAID-NAVIGATION-120.md).

**Esta ronda actualiza fuentes, no ejecutables distribuidos**. Se conservan los últimos paquetes solicitados119x86_64/108i686. QA dirigida en `qa/evidence120/`; no rendimientoAtom/GMA950 acreditado desde el sandbox.

---

# Actualización119 — Nueva partida con vuelo

Fuentes0.119.0/base1.6.14: **Jugar → Nueva partida** ahora crea un registro completo en una ranura vacía, con confirmación cancelable, y entra directamente al circuito de la Alondra. **Continuar** reanuda el registro completo guardado más reciente; **Cargar** muestra las seis ranuras compartidas con el gestor. «Antiguas / sólo superficie» mantiene las partidas Native anteriores sin migrarlas ni sobrescribirlas.

El origen del título elige semilla/cuerpo del sistema; desde configuraciones locales antiguas se anuncia el inicio recomendado antes de crear. No requiere demos ni abrir el gestor para empezar. E embarca, Espacio inicia despegue y W/arriba asciende una vez sentado; Tab abre panel, F5 guarda. No combate orbital/interstellar ni viajes naturales desde equipo comprado todavía. Detalles y límites: `reference/TITLE-GAME-119.md`.

**Los ejecutables distribuidos no se actualizan al editar fuentes**: último jugable64=0.118.0 y32=0.108.0. Esta integración119 requiere compilar las fuentes actuales (`bash recompilar.sh --x86_64` o `--i686`). No nuevo paquete jugable rutinario en esta ronda.

---

# Actualización118 — Viajar entre cuerpos pacíficos conservando la superficie

**Fuentes0.118.0 / guía1.6.14.** Desde una órbita física de una expedición inicial completa, el panel ofrece viajes a planetas/lunas pacíficos del mismo sistema. Selección→confirmación con cancelar predeterminado→tránsito1,7s→llegada explícita→descenso/EVA reales. Al regresar se recupera el terreno visitado y sus sistemas persistentes, con la **misma tripulación/stock actual**, sin recargas gratuitas ni otra partida independiente.

Journey6 guarda de forma conjunta el dueño actual, entornos completos estacionados sin mochila/bodega duplicadas y tránsito pendiente. Cancelación, IO, reanudación y copias pasan por el repositorio habitual. **Bloque acotado:** no destinos hostiles/fortalezas, viajes interestelares o redirección desde el regreso con equipo comprado; esos casos no se simulan ni se habilitan sólo desde el atlas. [Contrato118](reference/LOCAL-NAVIGATION-118.md) · [acta118](ESTADO-PORT-118.md).

Los paquetes distribuidos siguen115x86_64/108i686; no incluyen118. Ver QA definitiva en `qa/evidence118/` y recibos de cierre/respaldo118, sin nuevo porcentaje o rendimiento físico acreditado.

---

# Actualización117 — Crear y jugar una expedición desde el gestor

**Fuentes0.117.0 / guía1.6.14, sin subir a1.7.12.** F8/RB o **NUEVA EXPEDICION** abre la creación con semilla reproducible, elección de planeta/luna del catálogo y confirmación con cancelar predeterminado. Se prepara todo el suelo y se publica Journey5 activa en una ranura vacía; después se entra al host real para jugar/guardar/reanudar. No requiere generar/importar un Native externo ni traslada stock de otra partida.

La App habitual y el gestor comparten ahora su receta de creación, no dos generadores divergentes. Se conserva la política histórica del origen recomendado y las variantes completas existentes de los explícitos (iolita/Vesperita/pradera/sondas donde corresponden). **No es viaje entre cuerpos, campaña multisuperficie, banco de mejoras ni paridad completa del original.** [Contrato117](reference/FRESH-EXPEDITION-117.md) · [acta117](ESTADO-PORT-117.md).

Últimos paquetes jugables permanecen x86_64 **0.115.0** e i686 **0.108.0**, ninguno incluye116/117. Verificación de esta ronda en `qa/evidence117/`; sin porcentaje global o rendimiento físico nuevo.

---

# Actualización116 — Importar y jugar el suelo completo

**Fuentes0.116.0 / guía1.6.14.** El gestor importa Native24–30 con EVA inicial completa activa desde su primer guardado, incluso lejos de la nave: sin teletransportar, reponer mineral o copiar un segundo stock. F7/LB o **PARTIDAS LOCALES** abre el explorador de los Native locales sin modificarlos. Selección y confirmación explícitas; cancelar por defecto. Journey1–5 existentes se copian exactamente y muestran su versión real. [Contrato116](reference/INITIAL-IMPORT-116.md) · [acta116](ESTADO-PORT-116.md).

Los ejecutables distribuidos siguen siendo x86_64 **0.115.0** e i686 **0.108.0**; no incluyen116. El índice de historial/entregas retiradas del workspace está en `/home/user/archivo-historico/LEEME.md`. No se ha actualizado un porcentaje global ni acreditado rendimiento físico.

---

## Contexto del port hasta115 · guía1.6.14

Port parcial para **Linux, C++17, SDL2 y OpenGL1.4**, orientado al equipo histórico AtomN270/2GB/GMA950. Sin navegador, JavaScript de ejecución, shaders/FBO ni multijugador. Sólo ratón, teclado y mando; táctil está excluido, no pendiente.

## Estado actual

**Guía verificada:** `reference/original-1.6.14/`, procedente del ZIP fuente facilitado por el usuario. La comparación con1.6.11 y los límites de adopción están en [las notas de cambio](reference/PORT-LINUX-CAMBIOS-1.6.11-a-1.6.14.md). Se conservan los originales1.6.7/1.6.11 y sus corpus sin regenerarlos.

La superficie base tiene movimiento/EVA, minería, flora/fauna, líquidos, combate, recuperación y persistencia en los ámbitos documentados. La **Expedición local experimental** conecta vuelo, astillero, servicios, recursos actuales y regreso. El modelo del regreso ya ejecuta el tick terrestre completo sobre un candidato privado, concilia sus recursos actuales y guarda el entorno persistente junto con el viaje. **La ronda111 conecta la EVA del regreso a la escena PC real**: desembarco, caminar/saltar/jet, herramienta sostenida y arma, reembarque y archivo del mismo dueño. Es una integración experimental, no paridad completa ni un nuevo paquete ejecutable.

### Ronda115

- **Vesperita natural integrada:** geodas de cuevas en partidas nuevas explícitas del catálogo experimental con iolite habilitada. Facetas de puntería y racimo original, tile16→Vesperita18, extracción indivisible4, dureza/sonido y descubrimiento en el libro actual.
- **Native30 completo:** añade identidad de geodas conservando todos los bloques persistentes y seleccionando explícitamente las modalidades anteriores27/28/29 (sin extra, pradera o sondas). Una geoda excavada no reaparece; las partidas1–29 mantienen su ausencia. Journey5/4 incorporan el Native completo sin otro esquema ni stock histórico gastable.
- Probado el circuito mineral realmente extraído→ORBE→regreso con el terreno vacío y el stock gastado, además de App/SDL y controles PC. No se afirma equivalencia del `fieldLayout` completo: se conserva el orden de capas nativo anterior. El contrato detalla fixtures de acceso/túnel y límites.
- [Contrato115](reference/GEODES-115.md) · [acta115](ESTADO-PORT-115.md). Sin nuevo jugable ni prueba física Atom/GMA950/FPS. Banco de portada y campaña/navegación multisuperficie siguen pendientes.

### Ronda114 (histórica)

- **Libro de campo en la expedición actual:** K o L3, o botón del panel, sólo en cabina terrestre estable con suelo completo activo (inicial113 o regreso110). Catálogo de19 materiales, fichas, iconos, usos originales y marcas de no leído.
- Consultar una ficha conocida marca su lectura en el State vigente; no cambia bolsas, créditos ni Session, no descubre materiales por abrir la vista. La lectura sobrevive al guardado y al circuito real de estación/regreso sin nuevo formato.
- Modal PC: flechas/stick/cruceta, páginas izquierda/derecha, Enter/A o ratón para abrir, Esc/B para índice/cerrar. No pasan movimiento, herramientas ni F5 al mundo mientras está abierto; cerrar y luego F5 confirma la lectura. Aviso de nuevos materiales y sonidos originales `logEntry`/`pageTurn`, sin repetirse al cargar.
- [Contrato114](reference/JOURNEY-BOOK-114.md) · [acta114](ESTADO-PORT-114.md). No geodas nuevas, navegación ni otro jugable.

### Ronda113 (histórica)

- **EVA inicial completa, de activación explícita:** en el panel Tab/Back, «Activar EVA inicial completa». Conserva el modo anterior para partidas/recorridos heredados; no se activa ni sustituye recursos silenciosamente al importar.
- Tick terrestre compartido: movimiento/salto/jet, minería/taladro/arma, clima/ecología/líquidos, daños/rescate y recogida, mochila/depósito y favoritos. Misma escena PC/puntería/Foley que el regreso; no otro bucle parcial.
- Journey5 guarda el entorno persistente Native completo con los recursos iniciales actuales y el frame físico separado. Despegue, cancelación/carga del primer tránsito, aceptación real del astillero y regreso conservan la excavación y no reviven el inventario original.
- Ver [contrato113](reference/INITIAL-GROUND-113.md) y [acta113](ESTADO-PORT-113.md). Sin Native30 ni nuevo jugable. Los reinicios de transitorios al cargar siguen siendo los del contrato Native/110; no se promete snapshot exacto de clima/proyectiles.

### Ronda112 (histórica)

- La mochila se abre también en EVA del regreso; permite proteger pilas lejos de la nave. Enviar materiales requiere estar a diez tiles o menos del pie de la nave; retirar o cambiar la protección de bodega sigue exigiendo cabina cerrada.
- El panel muestra cargas selladas, identificador, orientación, profundidad y motivo de bloqueo. «Seguir otra carga» y «Recoger carga» usan teclado, ratón o mando; sólo se recoge la selección alcanzable, segura y con espacio suficiente, nunca parcialmente.
- Las balizas se dibujan en su anclaje actual y la recogida usa el sonido original. Carga, favoritos, retirada de fila, Session/recibo y archivo se concilian en el mismo dueño; una repetición no duplica recursos.
- Envío de coincidentes corregido para los19materiales, incluida vesperita. Ver [contrato112](reference/GROUND-CARGO-112.md) y [acta112](ESTADO-PORT-112.md). No nuevo ejecutable jugable.

### Ronda111 (histórica)

- E / X / clic derecho: desembarcar o embarcar dentro del alcance físico. Espacio / A: salto fuera o acción primaria de nave dentro. A-D / stick izquierdo: movimiento; W / stick arriba: jet.
- C / RB / clic izquierdo en el mundo: herramienta sostenida. Q / B: alternar taladro/arma; ratón o stick derecho apuntan. Tab / Back: panel; F5 / Y: guardar; Esc / Start: pausa.
- Cámara, actor/herramienta, flora/fauna/combate y HUD leen el State actual; feedback de pasos/salto/aterrizaje/extracción usa Foley existente. Foco, panel, cambio de dispositivo, rampas y cambios de modo exigen soltar controles.
- Journey4 de110 sin otro formato ni otra mochila. Ver [contrato111](reference/JOURNEY-SCENE-111.md) y [acta111](ESTADO-PORT-111.md). No nuevo fullgamebuild/distribución.

### Ronda110 (histórica)

- Tick compartido105 sobre un State completo independiente; terreno, flora, líquidos, encuentros, recuperación y recursos se publican juntos o no se publican.
- Journey4 conserva todo el entorno persistente Native1–29 con un sentinela vacío y la Session actual como única autoridad de bolsas/equipo. Journey1–3 mantienen su contrato previo. No es un checkpoint exacto de los transitorios del runtime: véase [el contrato110](reference/JOURNEY-GROUND-110.md).
- Recorrido de modelo: regreso, desembarco, minería, archivo/recarga, reembarco, segunda visita al astillero y segundo regreso sobre la misma excavación.
- Controller/SDL mantienen bloqueados los controles de suelo de Return4 hasta su integración, evitando una EVA parcial por importar un guardado. Sin nuevo ejecutable jugable.

### Ronda107

- Vesperita se añade como objeto nativo18, sin renumerar los18objetos anteriores.
- Mochila/bodega, organización y favoritos, ficha19del libro y canje en ORBE a4unidades libres por1crédito.
- La nueva oferta es consumida por el panel/controller reales; pagos, recibos, retorno con State actual y archivo conjunto conservan el stock.
- **No se implementan todavía las geodas**, el tile16 minable, su arte/faceta/extracción ni el nuevo gesto del banco de portada. No hay adquisición de Vesperita desde el terreno nativo en esta ronda. Las fixtures de stock no se presentan como minería jugable.
- Los formatos mantienen su forma, pero los lectores antiguos no conocen el objeto/ficha nuevos: conservar copias antes de volver a un binario anterior.

Detalles y QA: [ESTADO-PORT-107.md](ESTADO-PORT-107.md), [contrato107](reference/STOCK-107.md), `qa/validation-records107.json`. Plan vigente: [PLAN-1x1-1.6.14.md](PLAN-1x1-1.6.14.md).

**Fuentes y ejecutables no son lo mismo.** Ronda108 prepara por petición expresa **jugablei6860.108.0/base1.6.14**; la últimax86_64sigue0.102.0/base1.6.11. Los recibos `qa/build108-i686/package-verification.json` y `qa/playable108-backup.json` acreditan prueba/empaquetado/respaldo al terminar cada fase. No se recompilóx86_64. El informe106 permanece como corte histórico111/106; esta ronda no recalcula el porcentaje global.

## Ronda108: prueba física y entrega i686

[Guía del paquete y hardware](HARDWARE-i686-108.md), [estado108](ESTADO-PORT-108.md). Nuevos informes opt-in del GL real, arquitectura, memoria y tiempos; separación de presupuesto determinista y sonda por reloj. Script `probar-hardware.sh CARPETA_NUEVA [2..60]` con perfiles aislados, sin tocar partidas ni forzar softwareGL. No es un avance de EVA/geodas/campaña: el hito funcional pendiente continúa intacto.

El script necesita un binario nuevo con soporte de diagnóstico: **el `bin/` histórico del workspace se conserva sin reemplazarlo**. Usa el paquete108 o recompila explícitamentei686 primero. El lanzador del paquete108eligei686incluso en un host64.

## Ronda109: staging privado del viaje

Las llegadas, revisitas y regreso preparan candidatos privados desde la historia ya validada, sin volver a generar el planeta para clonar cada dueño. La historia compartida es inmutable; el State del regreso tiene copias propias de terreno, flora y líquidos y recibe sólo los recursos actuales. Los lectores de disco y sus límites siguen siendo estrictos.

Esto cierra una dependencia de ownership, **no habilita aún EVA libre al regresar**. Sin nuevo formato parcial ni ejecutable distribuido. Véase [estado109](ESTADO-PORT-109.md). Últimos jugables: i686108 y x86_64102, sin reemplazar los binarios históricos del workspace.

## Compilar en Debian13

Los scripts no instalan paquetes ni modifican partidas automáticamente:

```sh
bash recompilar.sh --deps             # instrucciones de dependencias
bash recompilar.sh --plan --ambas     # muestra órdenes, sin compilar
bash recompilar.sh --check --ambas    # sondas pequeñas, no juego completo
bash recompilar.sh --ambas           # compila ambos destinos secuencialmente
# Alternativas: --i686 o --x86_64
```

Salidas: `bin/voyager-native-i686` y `bin/voyager-native-x86_64`. Con poca RAM puede usarse `OPT_LEVEL=1`. Un host sólo32bits no puede ejecutar un resultado64bits. La compilación con el ABI de la distribución no certifica otras bibliotecas ni hardware físico.

`./jugar.sh` usa los binarios presentes: **no incorpora automáticamente cambios de fuentes que no se hayan recompilado**. `recompilar-i686.sh` se conserva como acceso especializado32bits. No reconstruir una distribución por rutina para ejecutar QA focalizada.

## Controles y partidas

- **F1:** guíaPC de la escena. Los controles dependen del contexto; las acciones que aún no tienen recorrido integrado no se consideran jugables por figurar en un manual original.
- Superficie base: mochila **I**, libro **K** cuando corresponde, acceso contextual **C**, guardado/carga **F5/F9**, pausa **Esc**. Consultar la guíaPC para herramienta, apuntado, mando y catálogo.
- Expedición experimental: **F5** guarda su registro conjunto; **Tab** cambia el foco del panel o cierra la tarjeta de sistemas, **Esc** pausa. El panel muestra el contexto legítimo, no permisos para viajar a destinos no integrados.
- Datos: `$XDG_DATA_HOME/voyager-native-dev-0.20/`; preferencias: `$XDG_CONFIG_HOME/voyager-native-prototype/`. Los valores HOME se usan cuando esas variables no están definidas.
- No hay compatibilidad automática de todas las partidas webxdc. Cargar no convierte el terreno antiguo en un mundo recién sembrado ni permite gastar el inventario histórico de Journey como si fuese actual.

Conservar copias de guardados y exportaciones antes de probar ejecutables antiguos. No borrar partidas para resolver una carga rechazada.

## QA y desarrollo

```sh
# Ronda110: ejecutar secuencialmente; no construye el juego completo.
python3 -B tools/check-returned-surface110.py native
python3 -B tools/check-returned-surface110.py i686
python3 -B tools/check-returned-surface110.py sanitizers

# Contenido Vesperita107 (batería independiente):
make check-reference107
make check-reference107-i686
make check-reference107-sanitizers
```

Son pruebas CPU/consumidor enfocadas, no una distribución del juego. SDL usa Mesa/Xvfb y mando virtual; no certifica FPS, sonido físico o todos los mandos comerciales. Los ensayos históricos incompletos y corpus ausentes no se convierten enPASS por actualizar la guía.

Los recibos de cierre están en `qa/closure*.json`; los respaldos cotejados, en `qa/backup*.json`. El workspace mantiene los insumos necesarios y compacta metadata histórica sin perder sus bytes. Véase [WORKSPACE.md](WORKSPACE.md) antes de lanzar recetas antiguas. El historial detallado está en los documentos `ESTADO-PORT-*.md`, contratos `reference/` y respaldos; se retiró de esta portada la acumulación de estados obsoletos para no confundirlos con el estado vigente.

## Ronda155 — horizontes de primera visita (base1.7.50 parcial)
Nuevas superficies perfiladas del gestor y primeras visitas naturales/interestelares fijan ancho según política1750. `CATALOG26 4` guarda procedencia estelar y sello v1/semilla/ancho; recetas2 y envolturas Native26–30/Journey1–9 siguen sus dueños. Lectores anteriores rechazan los nuevos sellos: requieren155. Mundos existentes sin sello conservan ancho/terreno/receta; no hay ampliación ni regeneración al cargar o revisitar. `baseWidth` sigue el catálogo bruto; iolita/geodas/calor usan cuotas escaladas existentes sin entregar minerales a inventario. Cartas por estrella muestran ancho guardado o propuesta de primera visita sin crear Planet ni mutar PRNG/recursos.
Validación/resultado único: `cierres/RONDA-155.md`. Matriz exigida: oráculo original1750 (1728 resoluciones/23 superficies/firma completa, cuotas y sellos históricos/comprometidos), baselines Native literales del tag154, CPU64/i686AtomSSE2/ASanUBSanCPU, SDL/GL1.4 real y humo. Fallos IO/OOM/CRC válido y persistencia de terreno editado/ancho; circuitos locales, saltos, S0 remota y retorno pagado sin duplicar cargas. Sin atribuir PASS fuera del cierre oficial. SDL sanitizado no previsto: CPU sanitizado y SDL real separados. NO probado juego principal completo, hardwareAtom/GMA950/FPS/audio/mando físico, partidasWeb ni paridad/campaña global. Sin ZIP/Drive/jugable ni cierre auxiliar.
Límites: fortalezas/oleadas/F0 aplazadas; contenidos/vestigios extra por horizonte y retornos galácticos aún pendientes. Expediciones no se retira.

## Ronda156 — LR-01 entre mundos, con cargas locales únicas
Índice consultivo de cajas del mundo actual, los mundos locales aparcados y las estrellas visitadas: resumen de cantidad/pilas/favoritas, anclaje y profundidad con clave nativa `(semilla de sistema, raíz/estrella opcional, cuerpo, id local)`. **No se renumeran cajas antiguas ni se adopta el ledger central/ids globales Web**: las cargas siguen en su único entorno Native autoritativo. Historias/recibos duplicados y candidatos de tránsito no se suman al índice. La consulta lee sólo procedencia/RETURN19 de entornos inertes ya validados; no regenera Planet ni guarda materiales en otra autoridad.
Panel LR con páginas PC, guía local exacta guardable y recogida física existente (selección, alcance y capacidad completos; no parcial), enlace a carta estelar preseleccionada o cuerpo orbital local. Consultar no viaja, paga ni recoge a distancia. La selección visual es privada; guiar modifica sólo la selección Recovery del dueño actual, revalidando estrella/cuerpo/id y contexto. Recogida usa el plan original de pilas/favoritas, el mismo dueño de mochila/Session, y no puede resucitar una caja al volver de otro mundo/S0. Sin nuevo formato Native/Journey ni migración silenciosa.
Validación y resultado únicos: `cierres/RONDA-156.md`. Oráculo1750 independiente de `returnPlan/unsealLoad` y cuerpo exacto `localReturns`; baselines byteexact del tag155; matriz CPU64/i686AtomSSE2/ASanUBSanCPU + SDL/GL1.4 y humo, fallos IO/OOM/CRC válido/selección caducada, guardado/recarga y circuitos locales/estelares/S0. Corpus archivales explícitos de cajas y recursos no se afirman obtenidos jugando; regresión113 añade caída fatal y recuperación reales. No se declara PASS fuera del cierre oficial. SDL sanitizado no previsto: CPU instrumentada y SDL real separados.
NO probado juego principal completo ni hardware Atom/GMA950/FPS/audio/mando físicos, partidasWeb, campaña/paridad global. Interiores LR, ledger central Web/ids globales, vestigios extra por horizonte, fortalezas/oleadas/F0 fuera de este bloque. Expediciones se conserva. Sin jugable/ZIP/Drive ni cierres auxiliares.

El circuito156 de recogida pagada y retorno estelar valida combustible de traje mejorado distinto del centinela Native100. El lector MobileReturn instala primero el frame guardado validado antes de proyectar Session; conserva formato e igualdad estricta de recursos, y rechaza discrepancias y exceso de capacidad sin reemplazar la partida viva.

## Ronda157 — exteriores de vestigios en primeras visitas
Primeras visitas **perfiladas** del gestor y destinos naturales/interestelares nuevos conservan presencia explícita de exteriores L-07/D-12, incluso cuando no cabe ningún sitio. `Native31` compone geología30 y ecología27–29 sin cambiar Journey1–9. Coordenadas, apoyos y cortes de cúpula (máximo seis por sitio) pertenecen al único entorno del mundo; no se generan al cargar/revisitar ni se añaden a Native1–30. Requiere lector157 para los nuevos31.
El algoritmo1750 de colocación consume una instantánea de reservas **nativas** inmutables: terreno natural/geología actual, nave, flora/fauna y bases de encuentros existentes. No se importa otro fieldLayout ni Selene ausente, ni se afirma paridad global con Web. Los cortes se aplican sin minería ni recompensa y sus apoyos se protegen antes de progresar la herramienta. Superficie GL1.4 con siluetas simplificadas celadón/ámbar y aviso de puerta: **interior aún no porteado**. Sin acción de entrar falsa, cofres, guardias, créditos ni segundo dueño de recursos.
QA exigida: oráculo independiente1750 `placeVestiges/fixedFoot/ruinNear` sobre instantáneas explícitas planas/con caverna y cortes reales; integración nativa/Native31/importación/Manager/guardado/recarga, recorridos natural/Gxx/S0 sin regenerar o duplicar recursos, baseline literal156, rechazoCRC/OOM/IO y minería de apoyo con control negativo. Matriz CPU64/i686AtomSSE2/ASanUBSanCPU + SDL/GL1.4 y humo. Resultado único: `cierres/RONDA-157.md`; no se atribuye PASS fuera del cierre oficial.
NO probado juego principal completo, hardware Atom/GMA950/FPS/audio/mando físicos, SDL sanitizado, partidasWeb/campaña/paridad global. Interiores/cofres/guardias de vestigios, Sol/homeHosts/beacon y fortalezas/oleadas/F0 fuera del bloque. Expediciones se conserva. Sin ZIP/Drive/jugable ni cierre auxiliar.

## Ronda158 — interiores L-07/D-12 y custodios
`Native32` se activa al entrar por primera vez en un exterior31 existente. Conserva visita/posición interior, custodio por sitio (vida, pose y materiales pendientes) y localizadores de cargas interiores. No cambia colocación/apoyos/cortes ni añade vestigios o habitantes al cargar históricos1–31. Journey1–9 mantiene su envoltorio; los nuevos32 requieren lector158.
Entrada E/X desde umbral válido, recorrido100×factor de traje y salida física al mismo umbral (también bajo tierra). Física/ambiente exterior suspendidos en sala; custodios originales1750, tiro de3, pulsos, daño de traje y chatarra/hierro/cobre recuperables según capacidad/favoritas. Se reutiliza `watch_pc` sobre el único Surface/Session transaccional: sin saldo CR, equipo ni mochila alternativos. Perder señal sella la carga mediante Recovery existente con proxy físico en la puerta y localizador `(id local, sitio, x interior)`; sólo la misma cámara a24unidades permite abrir. LR/HUD lo indican como interior, no como baliza exterior; rescate sale de la visita y conserva guardia/carga. No se adopta el ledger central/ids globales Web.
Host SDL/GL1.4 muestra sala y custodio mediante geometría simplificada (no paridad artística Web), EVA/herramienta, avisos de ataque, proyectiles y materiales. Teclado/ratón/mando virtual, cambio de modo por actividad, focos/pausa/modales/generación y audio efímero tras tick aceptado. Proyectiles/aim/temporizadores de ataque no se archivan; recargar reinicia esos transitorios, no la vida ni los materiales del custodio. Cofres dibujados PEND. no interactúan: créditos/cofres y diálogo se dejan para integración posterior del saldo portátil.
QA exigida: oráculo1750 independiente33módulos con3200pasos de combate PC y1440de `walkHab`, baseline literal del tag157 para Native históricos26/30/31 y Journey8/9, integración inicial y retorno con mejoras pagadas/S0, rescate/recuperación de cámara, corrupciónCRC/tipos/OOM/IO/DirectorySync incierto. Matriz CPU64/i686AtomSSE2/ASanUBSanCPU+LSan y SDL/GL1.4/humo. Resultado único: `cierres/RONDA-158.md`; no atribuir PASS antes del cierre oficial.
No juego principal completo/hardware Atom-GMA950/FPS/audio-mando físicos/SDLsan/partidasWeb/campaña o paridad global. Sin cofres/CR/diálogo interior, Sol/homeHosts/beacon ni fortalezas/oleadas/F0. Expediciones se conserva. Sin ZIP/Drive/jugable rutinarios ni cierre auxiliar.

La demo App antigua rechaza Native32 antes de instalar mundo/GL y orienta a importar desde **Expediciones**, donde sí existe el dueño completo y la escena de interiores. Su guarda se prueba contra App real; no equivale a validar o distribuir el juego principal completo.

## Ronda159 — cofres físicos D-12 y remanentes Native33
Sólo abrir un cofre D-12 activa Native33 sobre el mundo31/32 existente; cargar Native1–32 no genera cofres ni modifica sus bytes. `CHESTS33` conserva dos bolsas de ocho huecos por sitio (L-07 vacías, sin autoridad CR), validadas como remanentes por hueco/id/cantidad contra la generación1750 con semilla del cuerpo y tx. Sin depósito, protección de cofres, armario personal ni reroll. El wrapper Journey1–9 no cambia; los nuevos33 requieren lector159. La demo antigua los rechaza antes de instalar mundo/GL: usar Expediciones.
Apertura E/X con EVA libre dentro del mismo D-12 a≤25 del cofre; teclado/ratón/mando eligen tomar1 o la pila (máximo64). El panel congela la simulación y revalida alcance al retirar; respeta mochila llena y pilas favoritas, se cierra con E/X/Tab y al recargar, sin reponer contenido. Save F5/Y conserva incluso la retirada parcial. Los materiales se publican por `commitGround` o `commitSurface` + Session/S0 existentes, no mediante punteros a copias ni una segunda mochila/cuenta. La proximidad no exige matar al custodio: reproduce ese contrato1750.
QA exigida: original1750 independiente180casos/29módulos de generación/traslado, límites25/capacidad/favoritas, Native33/CRC/corrupción tipada/OOM/IO/CAS/DirectorySync incierto, baseline literal158 para Native32 y regresión158, viaje natural/revisita y retorno pagado/S0. Los recorridos de prueba emplean posiciones de vista guardada explícitas junto a puerta y nave; no acreditan transitabilidad continua de kilómetros hasta la cúpula. CPU64/i686AtomSSE2/ASanUBSanCPU+LSan y SDL/GL1.4/humo. Resultado oficial únicamente en `cierres/RONDA-159.md`; no atribuir PASS antes del cierre.
CR de cofres L-07 aplazados: la expedición inicial no transporta una cuenta económica representable; requiere resolver esa autoridad y todos sus traspasos con Session/S0 antes de habilitar cobros. Diálogo, locker, Sol/homeHosts/beacon y fortalezas/oleadas/F0 fuera de159. Sin juego principal completo, hardware/FPS/audio/mando físicos, SDLsan ni paridad global/Web. Expediciones y entregas anteriores se conservan; sin ZIP/Drive/jugable nuevo.


## Ronda165 — interior N01, base1.7.50 parcial
Acceso E / X (o ratón derecho) al N01 terminado, EVA libre en suelo a menos de25 del umbral. Esclusa266 y camarote340: recorrido100×factor de traje, puertas36/229, clamps14 y antirrebote. Salida física al terreno en la escotilla, no a la nave. Dentro se enfrían marcas; NO se ejecutan minería, tiro, física/clima exterior, recarga de combustible ni curación automática. Guardado de sala/x/dirección, con animación reiniciada al cargar como1750. Render nativo GL1.4 simplificado; armario y placa se muestran pendientes, sin inventario alternativo ni acceso al locker regional.
Native36 contiene una visita actual sobre Native35; checksums/longitudes/tipos e identidad ambiental estrictos. Sin visita, Native1–35 y Journey1–9 conservan sus formatos/bytes. El Native ambiental de la visita actual viaja junto al frame físico validado y el único recibo Session; sólo el aparcado inerte elimina visita. No se porta habitation regional ni stock a otros mundos. State y ambos dueños publican candidato completo; controles/UI/audio distinguen hábitat de vestigio. Expediciones se mantiene y la demo antigua rechaza el nuevo Native antes de instalar mundo/GL.
QA requerida por dueños/guardado: original1750 independiente662filas/1280pasos de caminar, corpus164/163 y regresiones literales164/163/161, Native35 y Journey frozen164, Native36 tipado/CRC/recursión/inyecciones, OOM/IO/CAS y DirectorySync incierto, inicial y retorno con kit ORBE pagado; SDL teclado/ratón/mando virtual, foco/pausa/F5/reload y humo. Resultado oficial sólo en `cierres/RONDA-165.md`, sin anticipar PASS. Los fixtures usan vistas físicas archivadas explícitas junto a escotilla; no acreditan travesía continua de kilómetros.
No probado: juego principal completo, SDLsan, hardware/FPS/audio/mando físicos, paridad artística/global, partidasWeb, multiplayer, armario/renombrado. Fortalezas/oleadas/F0 aplazadas. Limpieza de regenerables y respaldo de fuentes en Drive autorizados expresamente en esta ronda; no distribución de jugable ni podas futuras/Drive autorizadas. Preservar fuentes/Git, logs/evidencia comprimida, referencias originales reconstruibles, históricos, entregas, partidas y protocolos externos; estos últimos fuera del respaldo.

## Ronda 166 — Armario N01 por mundo

Expediciones conserva un armario ambiental de ocho huecos junto a x186 del camarote (E/X a distancia ≤25, construcción terminada y EVA libre). Ofrece depósito/retirada de una unidad o pila y protección explícita de favoritas EVA/armario; respeta capacidad y pilas receptoras protegidas. No es el armario regional, no viaja como recurso portable y no concede acceso remoto en S0. Native37 envuelve exactamente Native35/36 con longitud/checksum FNV-1a64 y validación tipada; cargando se cierra el modal sin tocar su contenido. Ambos dueños preparan stock y recibo antes de publicar. Fuentes0.167.0; base1.7.50 parcial. Renombrado/placa, fortalezas/oleadas/F0 siguen pendientes. Sin distribución, nueva limpieza ni respaldo Drive en esta ronda.

## Ronda 167 — Placa y renombrado N01

Placa del camarote en x247±25: E/X abre editor local, sin mover stock ni consumir recursos. Texto SDL/UTF8 y teclado virtual de letras/números/acentos, ratón y mando; Enter firma, Tab/X/B cancela. NFC Unicode15.1 → mayúsculas → A-Z/ÁÉÍÓÚÜÑ/0-9/espacio/punto/guion, recorta espacios y limita a18 como1.7.50. Entrada PC/paste acotada256bytes, sin ICU ni JS en ejecución. El borrador vive solo en Scene: F5 guarda únicamente nombre firmado y conserva borrador, recargar lo descarta. Native38 opt-in sobre35/36/37, checksum FNV64/longitud/validación tipada; nombre propio por mundo conservado en parking/local/Gxx/S0 junto al armario ambiental, nunca título global ni permiso regional. UnicodeData15.1 y licencia en reference/name1750-167; generación reproducible. Fuentes0.167.0/base1.7.50 parcial; sin reclamar paridad global ni multiplayer/claim/fortalezas/oleadas/F0. Sin nuevo jugable, ZIP, Drive ni limpieza. Escalado de texto640 preexistente pendiente.


## Ronda168 — mínimo de resolución y jugable i686 solicitado
Selector: **480×272, 640×360, 800×450 y 960×540**. Se retiran240×135,320×180,400×225 y480×270; las preferencias antiguas inferiores migran al mínimo y las superiores conservan su tamaño. IDs del archivo de ajustes estables; no cambia Native/Journey ni partidas. Fuentes0.168.0/base1.7.50 parcial, Expediciones preservado. Build i686 y limpieza solicitadas expresamente: paquete y verificación aparte después del cierre, sin subida/podaDrive. Conservar originales, partidas, historia, evidencias y respaldos únicos. No se atribuye corrección global de texto640 ni hardware/FPS.


## Ronda169 — ajuste de imagen al tamaño de ventana
El render clásico usa ajuste continuo16:9 al área dibujable, también al maximizar: no espera al siguiente múltiplo entero. Por ejemplo,1024×600 presenta1024×576 centrado, no960×540. No estira ni recorta; conserva solo las franjas necesarias por proporción. El raster interno480×272/640×360/800×450/960×540 no aumenta automáticamente. Ratón e inventario usan el mismo viewport; no se cambian partidas ni economía. Fuentes0.169.0/base1.7.50 parcial; Expediciones y exclusiones se mantienen. Corrección de entrega i686168 reportada en EM250 y limpieza explícita del workspace, sin borrar originales/historia/partidas ni Drive. Hardware físico pendiente de confirmación.


## Ronda170 — legibilidad vectorial en ventanas pequeñas
HUD y etiquetas del panel/gestor de Expediciones usan fuente compacta3×5 de píxeles físicos enteros si la fuente original quedaría por debajo de1px por celda. Avance mínimo4px, acentos españoles y fallback, truncación visible y ajuste de párrafos por ancho disponible. En tamaño nativo o mayor se conserva la fuente original5×7. No cambia geometría de botones, ratón, mandos, estado, economía ni guardados. Fuentes0.170.0/base1.7.50 parcial. Textos ya rasterizados en Canvas/libros no se rediseñan en este bloque; no se afirma legibilidad global. Escalado169/selector168/Expediciones y exclusiones se conservan. Sin nuevo jugable, ZIP, Drive ni nueva poda rutinaria.


## Ronda171 — visor original1750, primer bloque de interfaz

Se retiran el encabezado «VISTA EXPERIMENTAL», las bandas técnicas y la columna permanente. El mundo ocupa el ancho completo con zoom uniforme y recorte vertical centrado; no hay estiramiento ni framebuffer nuevo. Puntería y límites de ratón usan la inversa del mismo encuadre. El visor480×270 superpuesto presenta ubicación/reloj, vida/escudo, propulsión, herramienta, bolsa y rumbo con placas, indicadores e iconos de1.7.50. Tab/Back o MENU abre las acciones; I o la bolsa abre inventario; Esc/Start mantiene pausa, L/LB luz, M/R3 silencio y F5/Y guardado. Los controles consumen el clic antes de usar herramientas. Los voladores de materiales confirmados siguen llegando a la bolsa.

Los paneles de acciones y cierre incorporan las piezas de esmalte originales. **Esto inicia, no termina, la sustitución completa de menús**: inventario, servicios y cuadernos conservan sus operaciones y composiciones nativas previas; falta portar sus distribuciones originales, iconografía completa y gestor. No se presenta un recolor como paridad global. No cambian partidas, economía ni exclusiones de fortalezas/oleadas/F0. Fuentes0.171.0/base1.7.50 parcial; sin nuevo jugable, ZIP ni Drive. Última distribución169 no incluye170/171.


## Ronda172 — inventario original integrado en Expediciones

La lista de carga y su columna de acciones se sustituyen por la ventana de inventario412×214 del original1.7.50, sobre lienzo480×270: rejilla4×4, selección, iconos originales de los19objetos, cantidades/favoritas, detalle y pestañas EVA/ALONDRA. La bodega de32huecos tiene dos páginas reales; el clic sólo selecciona huecos de la página visible. Ratón y render usan los mismos rectángulos. Flechas/stick recorren la rejilla; F/X o Enter/A pasan a acciones; I/Tab/B o X de la ventana cierran sin usar la herramienta del mundo. F5 y los controles de guardar/recargar/descarte/pausa siguen accesibles en una franja PC.

Se mantienen los comandos existentes de enviar/retirar/proteger/coincidencias e instalación RI-01 cuando corresponde, las cantidades nativas1/10/64 y las restricciones reales de cabina, enlace y favoritas. Ver la bodega no concede permiso de retirada. **Adaptación de presentación, no implementación completa de pack_ops**: no se ofrecen mover/ordenar/mitad ni cantidad exacta arbitraria, que requieren otro bloque funcional. Servicios, gestor y otros menús aún conservan composiciones anteriores. No cambian dueños, formatos ni economía. Fuentes0.172.0/base1.7.50 parcial; sin jugable/ZIP/Drive nuevo.

**Informe físico del usuario:** la169 da menos de10FPS en el **juego principal** de una EM250. No es una medición de Expediciones171/172 ni diagnóstico de la causa. El usuario eligió continuar la interfaz antes de investigar rendimiento. El problema queda abierto, no corregido ni atribuido al nuevo HUD; no se conocen aún resolución, ajustes ni perfil de tiempos de esa prueba.


## Ronda173 — cuatro paneles comerciales ORBE originales

En Expediciones, ORBE A-01 sustituye la columna comercial por las cuatro ventanas originales1750 sobre480×270: tienda348×173 con maletínN-01, canje354×180 con las siete filas, loteTX345×155 y metales348×166. Filas, botones y puntero comparten los rectángulos del original; se conservan esmalte e iconos. Seleccionar una fila **no compra ni vende**: la confirmación separada opera sólo sobre el material elegido. Canje ofrece UN LOTE/TODOS; metales compra UNA unidad (Cu1CR, Fe2CR); el lote entrega20TX por10CR con recibo por apertura; N-01 sigue costando20iolitas libres. No se implementa economía nueva ni una segunda cuenta.

Flechas/stick recorren controles; Enter/A selecciona o confirma el control enfocado. Ratón usa los objetivos visibles. Tab/E/Q/B vuelve a tienda o cierra el servicio; Esc/Start conserva pausa. Una franjaPC mantiene guardarF5, recargar, descarte con confirmación y pausa. Eventos de modal, clic vacío, controles deshabilitados y confirmación mantenida no llegan a herramientas ni movimiento. Los límites reales de saldo/espacio/favoritas/bodega/demora se conservan. La selección, los paneles y el recibo de vista son efímeros: cargar conserva los recursos pagados, cierra la vista y exige reabrir físicamente el servicio; no se cambia el formato de partida.

Alcance de esta unidad: presentación e input de esos cuatro paneles, no toda laUI ni nuevas compras. TallerEVA, ingeniería/molino, pausa, gestor y otros cuadernos aún requieren composición original. Sin investigar ni declarar corregido el informe169<10FPS del juego principalEM250; continúa la prioridadUI indicada por el usuario. Fuentes0.173.0/base1.7.50 parcial; sin nuevo jugable/ZIP/Drive.

## Ronda174 — cinco vistas originales de taller e ingeniería

Se amplía la unidad de interfaz a **cinco vistas**: taller EVA (siete ramas, incluida minería), protección ambiental (tres filtros), adquisición RI-01, sistemas RI-01 (vacío/instalado) y recicladora RC-08. Geometría480×270 de1750 y diez sprites de mejora/filtro generados del original; bobina/molino reutilizan el arte nativo original. Ratón, flechas/Enter y stick/A comparten selección y confirmación separadas. Elegir fila o mezcla no consume recursos. El recibo de reciclado exige «OTRO LOTE» antes de confirmar de nuevo.

Los comandos existentes conservan saldo, precios, favoritas, capacidad, cabina y demora: adquirir el núcleo entrega una pieza, no lo instala ni recarga; la instalación sigue en inventario de cabina y la recarga usa sólo termoxita EVA libre. Persisten recursos pagados y mejoras, no selección/mezcla/recibo ni modal. FranjaPC conserva F5, recarga, descarte confirmado y pausa. Alcaudón figura pendiente y **no tiene acción**. Sin cambios de economía, dueños o formatos; no es toda laUI original terminada.

Fuentes0.174.0/base1.7.50 parcial. Pausa, gestor y otros cuadernos quedan para las siguientes unidades. El informe169 de menos de10FPS en el juego principalEM250 sigue pendiente, por prioridadUI explícita; ninguna afirmación de mejora de rendimiento. Sin jugable/ZIP/subidaDrive de esta ronda.

## Ronda175 — gestor/bitácora original adaptado a PC

Diez páginas del gestor usan composición de bitácora1750: ranuras, exploración de archivos, entradas de banco, confirmación de importación, destino de exportación, confirmación de copia, semilla, cuerpos, confirmación de creación y estrellas. Paleta extraída del CSS original `SaveDesk` y estructura cabecera/cuerpo/estado/pie; **adaptación nativa, no copia píxel a píxel del diálogo web**. Se conserva el flujo PC de seis ranuras, los objetivos existentes y el acceso a Expediciones: no se sustituye por los bancos ni el formatoWeb1750.

Proyección de presentación de solo lectura; renderer separado de operaciones. Filas, barra de acciones y ratón comparten geometría. Fuente original a480×270, selección visible y rutas largas abreviadas mostrando también el final en el detalle. Teclado/mando, semilla editable, F5/F6/F7/F8, cancelar predeterminado, rechazo de corruptos, copiar sin reemplazar y apertura del Host mantienen sus operaciones anteriores. No cambia JourneySlots, archivos, guardado, recursos ni el juego principal.

**Orden vigente confirmado:** terminar la interfaz y **después diagnosticar y resolver el mal rendimiento del juego principal en EM250** (informe169: menos de10FPS). Rendimiento todavía pendiente; no atribuir causa ni corrección a esta ronda. Pausa y cuadernos restantes aún no terminados. Fuentes0.175.0/base1.7.50 parcial; sin nuevo jugable/ZIP/subidaDrive.

## Ronda176 — pausa VT-02, recuperación y salida

Pausa centrada con esmalte, tipografía y composición de `hud.renderPause`1750; confirmación de recarga con el marco y los dos botones de `renderSlotConfirm`. AdaptaciónPC: la pausa usa lienzo480×236 y reserva34px inferiores para acción seleccionada, controles y resultado; hasta diez operaciones nativas por página, sin reordenarlas ni suprimir las deshabilitadas. Dibujo y ratón usan los mismos rectángulos; Cancelar sigue siendo la opción predeterminada del descarte, a la izquierda. La recarga confirmada descarta sólo memoria: **no elimina la partida del disco**.

El diálogo de salida conserva sus tres opciones: guardar y salir sólo con durabilidad confirmada, volver por defecto y descartar cambios locales sin borrar disco. Se conservan los comandos, autosave y cercas de generación/foco/soltar controles. Pausa consume el lienzo completo en juego, vuelo, tránsito, S0, inventario y servicios; continuar restaura el contexto subyacente, sin transacciones mientras esté pausado. Placa, armario, cofre, custodio, replanteo y cuadernos/mapas mantienen sus contextos de entrada anteriores; no se añaden opciones web inexistentes de ajustes/radar/multijugador.

Fuentes0.176.0/base1.7.50 parcial. QA y resultado oficial: `cierres/RONDA-176.md`; no confundir Mesa/Xvfb con hardware. **Otros cuadernos y paneles siguen pendientes: la interfaz global aún no está terminada. Después se diagnosticará y resolverá el mal rendimiento del juego principal en EM250**, todavía sin causa identificada ni corrección acreditada. Sin nuevo jugable, ZIP o subidaDrive rutinaria; el jugable169 se conserva.

## Ronda177 — libro de campo y cuaderno EVA a lienzo completo

En Expediciones, el libro de campo conserva el render original ya existente (índice, fichas, iconos, conocidos y sin leer), ahora sobre480×270 completos, sin columna lateral. Ratón y dibujo aplican la misma escala; el pie Índice/Cerrar y K/Enter/flechas/B/Escape mantienen sus acciones. Se añade X explícita en el margenPC. La lectura usa el `BookRead` existente y sólo se persiste al guardar; consultar o dibujar no descubre materiales.

El cuaderno EVA adopta el índice original `gear_panel`1750: siete módulos y tres filtros, iconos originales reutilizados174, niveles y estados del propietario actual, incluidos los no instalados. Las fichas se amplían a456×258 como adaptaciónPC para **conservar íntegros los textos, doce líneas y páginas nativas previas**; no es copia píxel a píxel. Volver, anterior/siguiente y X comparten rectángulos con el ratón. Se permite altura de texto suficiente para no recortar trazos de líneas con acentos. No se añade compra, instalación, medición ambiental ni sistema Alcaudón; `JourneyGearBook` y los comandos de `JourneyScene` permanecen sin cambios.

Fuentes0.177.0/base1.7.50 parcial. Resultado QA oficial en `cierres/RONDA-177.md`. Las pruebas SDL114/143 antiguas presuponen la columna y no se declaran compatibles; se prueban los mismos límites en el Host actual y se conserva la regresión CPU143 literal. **Cartas, mapas y otros paneles siguen pendientes; después de terminar la interfaz se diagnosticará y resolverá el rendimiento del juego principal en EM250**, aún sin corrección acreditada. Mesa/Xvfb no prueba FPS del equipo. Sin ZIP, nuevo jugable ni subidaDrive rutinaria.

## Ronda178 — carta orbital local y ficha LR-01

Carta orbital sobre480×270 completos, sin columna lateral: cabecera y botones originales1750 Cerrar/anterior/siguiente/Viajar, junto al diagrama nativo de época fija. Dibujo y ratón comparten rectángulos; selección, cancelación, confirmación natural y ruta S0 conservan comandos y permisos anteriores. No se añaden colonia, flota o controles web sin operación nativa. El diagrama sigue siendo el nativo, no una reproducción píxel a píxel del original.

LR-01 adopta la ficha centrada376×192 y la llave original `return_art.keyIcon`, con los resúmenes reales de carga sellada, mundo, clave local, protegidas, caída y anclaje. Se mantienen anterior/siguiente, Guiar, Recoger y Cerrar; los enlaces consultivos de estrella/cuerpo pasan a la franjaPC inferior. No hay recogida remota, carga duplicada ni nuevo propietario; capacidad y cámara interior se revalidan como antes. Controles deshabilitados siguen visibles con el motivo del rechazo. El clip local incluye el avance del último carácter y los acentos; las flechas son trazos explícitos para no depender de glifos ausentes.

Fuentes0.178.0/base1.7.50 parcial; QA oficial: `cierres/RONDA-178.md`. Scene, Controller, propietarios, formatos, Atlas y originales/históricos permanecen intactos. SDL149/156 históricos presuponen la columna y no se declaran PASS; QA178 usa el Host actual. **Atlas, confirmación de viaje y otros paneles siguen pendientes: la interfaz global no está terminada. Después se diagnosticará y resolverá el mal rendimiento del juego principal en EM250**; Mesa/Xvfb no acredita FPS del equipo. Sin ZIP, subidaDrive ni nuevo jugable rutinarios.

## Ronda179 — bloque de navegación: cuatro vistas relacionadas

Por petición del usuario se agrupan más implementaciones por ronda: **carta estelar, ficha de sistema, confirmación del salto y confirmación del viaje local**. Las cuatro usan lienzo480×270 y rectángulos compartidos por dibujo/ratón; se conserva la proyección, catálogo y trazado nativo de rutas. No se inventan sistemas visitados, estimaciones minerales, flotas, colonias ni recursos disponibles. La carta distingue el origen guardado de la referencia sin procedencia; Origen, primera Escala, Puerto, Ruta, Código y SOL siguen siendo consultas sin viaje ni cobro. Código muestra coordenadas, no copia partidas.

La ficha de rumbo toma composición, paleta y geometría382×185 de `galaxy_ui.sheet`1750: reserva RI-01, ida y llegada, stock TX libre EVA/bodega, mineral local sin sondear, disponibilidad y S0 ordinaria. AdaptaciónPC: los cuerpos del catálogo se inspeccionan uno a uno en el pie, con nombre, clase, riesgo, inicio, fortaleza aplazada, clima, tamaño y atmósfera; inspeccionar no cambia el arribo fijo del salto. La confirmación explícita nativa permanece, aunque el original no tiene esa segunda decisión; Cancelar predeterminado, guardado y descuento único permanecen en los mismos comandos/propietarios.

La confirmación local adopta la placa380×207 de `atlas_chart.dossier`, con el resumen orbital real y dos botones explícitos. No se muestran las entradas genéricas de libro/EVA/Atlas mientras se confirma: el despachador ya rechazaba abrirlas en ese estado. Fuera de la confirmación se conserva su acceso. La ficha no genera terreno ni estima mineral; solo la confirmación inicia el viaje real. Textos locales admiten el avance del último carácter y acentos completos.

Fuentes0.179.0/base1.7.50 parcial; QA y cierre oficial: `cierres/RONDA-179.md`. Scene, Controller, Chart, propietarios, formatos y economía permanecen literales178. Los SDL152/153/178 históricos con coordenadas laterales no se declaran PASS: QA179 retiene sus casos relevantes y adapta el manejo a los targets actuales. **La interfaz global aún no está terminada; faltan otros paneles. Después se diagnosticará y resolverá el mal rendimiento del juego principal en EM250.** No probado en hardware ni acreditados FPS con Mesa/Xvfb. Sin nuevo jugable, ZIP o subidaDrive rutinarios.

## Ronda180 — interiores: placa, armario, cofres y custodios

Bloque de cuatro familias de interfaz sobre lienzo480×270: **editor de placa N-01, armario local, cofres de materiales D-12 y créditos L-07, canal privado del custodio Lab/Dome**. Placa y cofre conservan medidas/paletas originales1750; el canal reproduce túnel, tres respuestas y cuatro retratos originales (Lab/Dome dormido/despierto), cotejados píxel a píxel. No muestra pistas ni selecciona la respuesta correcta. AdaptaciónPC: armario8+EVA16 en tres columnas, cofre4×2 y acciones directas1/Pila/Protección existentes; no se añaden transferencias ni inventarios propietarios.

Dibujo y ratón comparten rectángulos; se mantienen teclado, mando, pausa, foco, F5 y recarga. El editor muestra la previsualización normalizada y contador del borrador: F5 guarda únicamente la placa firmada. Inventarios protegidos, capacidad, sobrante y pago único siguen gobernados por los comandos originales. Scene, Controller, propietarios, economía y formatos permanecen literales179. La proyección de datos es efímera, no autoridad ni nueva serialización. Ingeniería ya se portó en174 y no se duplica.

Fuentes0.180.0/base1.7.50 parcial; cierre y QA oficial: `cierres/RONDA-180.md`. QA específica incluye oráculoJS original, CPU de mecánicas seleccionadas166/167/159/161 y sus recorridos SDL adaptados al nuevo lienzo (no se declaran PASS los antiguos SDL laterales); regresiones179 (sólo identidad esperada adaptada en scratch),177 y176. Se inspeccionan capturas960×540/640×480. **La interfaz global sigue pendiente, incluido replanteo; después corresponde diagnosticar y resolver el mal rendimiento EM250.** No probado hardware/FPS, audio o mando físicos, i686, sanitizadores ni App clásico completo. Retratos estáticos por estado, no animaciónWeb completa. Sin ZIP, Drive ni nuevo jugable rutinarios.

## Ronda181 — replanteo N-01: terreno, kits y confirmación

La interfaz de replanteo adopta la **placa superior dinámica y los cuatro controles inferiores de `supplyPanel(kind=plan)`1750**, manteniendo el mundo y el plano sin construir visibles. El motivo de terreno válido/rechazado proviene del mismo cálculo nativo; no se vuelve a generar terreno ni se cambian apoyos, accesos o reservas. Se retira la antigua columna y la ayuda obsoleta «placa pendiente».

Se agrupan las vistas de **selección de kit, validación del emplazamiento y confirmación de fundación**. AdaptaciónPC: hasta16 huecos EVA simultáneos en dos filas, cantidades reales, marca geométrica del kit elegido y totales libres/protegidos. No se ofrecen como libres los kits protegidos ni los de bodega. Los controles comparten rectángulos con dibujo/ratón; se mantienen movimiento continuoA-D/stick, desplazamiento16, teclado/mando, pausa, foco, F5 y recarga. El segundo paso conserva Cancelar predeterminado; mover el plano revoca la confirmación. Ni consulta ni selección reservan o consumen stock; sólo el comando existente de confirmación consume un kit EVA. F5 no serializa el plano y recargar lo cierra.

Fuentes0.181.0/base1.7.50 parcial; QA y cierre: `cierres/RONDA-181.md`. OráculoJS original ejecutado para geometría/paleta; corpus y pruebas de mecánicas163/164 seleccionadas, recorridoSDL adaptado de replanteo/fundación y regresiones180 (sólo identidad esperada adaptada en scratch) y176. Casos16kits, sin kits, sólo protegidos, selección del último hueco, rechazo/deshabilitado, no repetición, construcción y persistencia; capturas960×540/640×480 inspeccionadas. Scene, Controller, dueños, simulación, economía, formatos y pruebas históricas permanecen literales180. **No se declara terminada la interfaz global**: quedan otras vistas, avisos de navegación y pulidoHUD; después se diagnosticará y resolverá el rendimiento EM250. No probado hardware/FPS, i686, sanitizadores, App clásico completo ni audio/mando físicos. Sin ZIP, Drive ni nuevo jugable rutinarios.

## Ronda182 — consola de expedición y vistas de recorrido

Bloque agrupado: **menú general de acciones en superficie/vuelo y estación, tránsito local, llegada pendiente y regreso al planeta**. El menú contextual abandona la columna antigua y reutiliza la composición original `hud.renderPause`1750 ya validada en176, sin volver a implementar la pausa. Se conserva el orden de operaciones, diez filas por página, selección, comandos y permisos; dibujo y ratón usan los mismos rectángulos. El encabezado distingue ACCIONES de RECUPERAR ante un fallo de guardado. Las etiquetas largas se abrevian, con detalle ampliado en el pie y estado de almacenamiento separado. Abrir Tab no ejecuta el comando de pausa.

Las tarjetas de recorrido son **adaptacionesPC con esmalte/medidor originales**, no una réplica de una pantallaWeb ni una nueva autoridad. Muestran origen/destino y tiempo transcurrido/restante del modelo real. Llegar al100% no acepta ni entrega automáticamente: se mantiene el guardado previo y la aceptación explícita. Cancelar, aceptar y regresar conservan sus condiciones y recursos; la tarjeta de regreso desaparece sólo al alcanzar la órbita real. Con acciones fijadas por Tab el modelo conserva su comportamiento previo; al soltarlas avanza el viaje. Pausa, foco, inventario, recuperación de fallos y servicios dedicados mantienen prioridad y aislamiento.

Fuentes0.182.0/base1.7.50 parcial; cierre/QA: `cierres/RONDA-182.md`. Scene, Controller, input, dueños, economía, formatos y pruebas históricas permanecen literales181. QA: oráculoJS original de menús reejecutado; CPU de ocho estados reales, páginas, geometría, datos y pureza; SDL teclado/ratón/mando virtual, foco, fallo real de escritura/reintento, cancelación exacta, tránsito natural/S0, llegada guardada, regreso y recarga. Regresiones179/181 con sólo identidad esperada adaptada en scratch y176 literal; capturas960×540/640×480 inspeccionadas. **La interfaz global todavía no se declara completa:** siguen detalles del HUD y revisión de paneles restantes; después corresponde diagnosticar y resolver rendimiento EM250. No probado hardware/FPS, i686, sanitizadores, App clásico completo ni audio/mando físicos. Sin ZIP, subidaDrive ni nuevo jugable rutinarios.

## Ronda183 — detalles del visor y preparación de respaldo

El HUD muestra el **nombre del mundo del catálogo** (no el ID), cacheado para un solo origen, y el **bioma real** bajo el pasajero o la nave. El resumen EVA adopta `Hud.samples`1750: totales por material, orden original, iconos y cola `+N` de tipos ocultos; las pilas favoritas siguen separadas e intactas en el inventario. El botón I conserva su destino. El selector usa el raster nativo original de la herramienta, recortado29×21, con bandas de calor finitas y sin texturas nuevas. Los avisos largos admiten dos filas y no tapan la recuperación. No se añade temporización ni cola de toasts todavía.

Auditoría estática de despachos actuales: inventario172, comercio173, ingeniería174, gestor175, pausa176, cuadernos177, carta/LR178, navegación179, interiores180, replanteo181 y consola/rutas182 ya tienen compositor dedicado. **Esto no acredita paridad global:** siguen pendientes indicadores ambientales del HUD, ayudas multilínea/exploración, colocación y caducidad originales de avisos, y comprobación transversal de pantallas/entrada del App clásico. No repetir estos paneles como si aún no estuvieran implementados. El rendimiento del juego principalEM250 (<10FPS informado en169) se abordará después de completar la interfaz; aún sin diagnóstico ni mejora acreditada.

Fuentes0.183.0/base1.7.50 parcial; cierre/QA oficial en `cierres/RONDA-183.md`: oráculo original1750 ejecutado para1292 resúmenes y diez nombres de bioma, CPU de proyección/pureza/límites, Host SDL real con teclado/ratón/mando virtual/foco/resize/guardado y regresión182 (sólo identidad adaptada en scratch). Se preservan dueños, Scene, Controller, entrada, formatos y economía literales182. Mesa/Xvfb no acredita hardware/FPS; i686/sanitizadores/Appclásico/audio-mando físicos no probados.

**Excepción explícita de esta entrega:** el usuario solicita salvar proyecto y auxiliares en Drive, y limpiar sólo después de verificar los respaldos. El empaquetador toma ahora la versión autoritativa de `build_identity.hpp`, rechaza discrepancias con `active-version.json` y exige commit/tag exactos; no confunde el `package.json` histórico de herramientas167 con la versión del port. Incluye historiaGit, referencias y QA, sin jugable nuevo ni protocolos operativos externos. Inventario, enlaces, verificaciones y resultado de limpieza se registran fuera del proyecto una vez realizadas; no se afirma aquí que una operación futura haya terminado. No se borra contenido remoto.

## Ronda184 — exposición, ayuda completa y avisos del visor

Se agrupan tres mejoras del HUD de Expediciones: **Expuesto / A cubierto / Sellado**, **ayudas multilínea completas** y **cola de tres avisos** con duración2.6s/desvanecido final0.55s. El indicador consulta el techo actual de toda la anchura del traje, incluidos costura e hielo colisionable; apertura/cierre es cubierta, N-01 y estación son estancos y las cámaras Lab/Dome sólo cubiertas. No se inventan porcentajes ambientales, inmunidad, daño ni progreso de exploración.

Ayudas y mensajes usan el ajuste de palabras y búsqueda de huecos del original1750: las placas, controles, saco, indicador, recuperación y ayuda inferior son obstáculos. Se priorizan los avisos nuevos; si un texto no cabe, no invade otro control. La ayuda ya no pierde su final por un truncado de una sola línea. Se retira únicamente el antiguo textoHP/ESC duplicado que asomaba detrás del visor en N-01 y cámaras; salud/escudo siguen en el HUD y la ayuda recuerda que N-01 no cura.

La cola es presentación efímera, no un nuevo registro: envejece sólo con frames válidos del Host, nunca al dibujar. **AdaptaciónPC explícita:** el reloj se detiene sin foco o con el HUD oculto por un menú/diálogo, para no perder avisos sin verlos. La última explicación de `notice()` se conserva en menús y errores aunque caduque la tarjeta; no desaparece un bloqueo de guardado. Repetir un guardado real con el mismo texto crea otro aviso, mantener F5 no lo repite; un guardado sin cambios no inventa éxito nuevo. Recargar descarta la cola anterior y un Host nuevo no recupera toasts guardados. Autoguardado produce sólo el mensaje final, no dos tarjetas.

Fuentes0.184.0/base1.7.50 parcial; cierre/QA oficial `cierres/RONDA-184.md`. Oráculo fresco con1377 casos ejecuta `words`, `notice`, `exposureAt`, `exposureBadge` y `Hud.toast/update` originales; CPU de ajuste/geometría/colisiones/pureza y Host SDL real con F5, autoguardado, fallo real de escritura/reintento, menú/foco/mando virtual, recarga e interiores. Regresiones183/182 conservan sus aserciones y sólo adaptan la identidad esperada en scratch. Capturas960×540 y640×480 inspeccionadas. Scene, Controller, entrada, propietarios, formatos, economía y tests históricos permanecen literales183; `exposure.hpp` se reutiliza sin cambios.

**No se declara aún paridad global de interfaz.** Falta revisión transversal del App clásico y de pantallas/indicadores restantes; no se ha añadido exploración persistente por un cambio visual. Después corresponde diagnosticar y resolver el informe169<10FPS del juego principalEM250. Sin medición de hardware/FPS, i686/sanitizadores/App clásico completo ni audio/mando físicos. Cierre ligero, sin nuevo ZIP, jugable, subidaDrive ni poda de históricos; el respaldoDrive verificado sigue siendo183 y el último jugable169.

## Ronda185 — entrada dinámica, partidas y ajustes

La portada y Jugar ya no dependen de un raster de seis filas parcheado para mostrar una séptima. `Frontend::title/rect` utiliza la geometría original1750 de consola y teclas de esmalte, con **siete acciones nativas de raíz y seis de Jugar**, selección y ratón en los mismos rectángulos, y etiquetasES/EN. Se conservan los accesos experimentales, el orden/semántica de acciones y los recursos de fondo/nave anteriores; no se habilita tripulación multijugador ni fortalezas.

Las ranuras normales y su confirmación usan el mismo esmalte con detalle/diagnóstico acotado por palabras y glifosUTF8, sin perder Cancelar predeterminado ni permitir reemplazar ocupadas/corruptas. Los erroresPending ya no desbordan con una palabra larga. Ajustes mantiene sus tres páginas y todos los controles nativos: textos acotados, identidad vigente y retirada del rótulo genérico obsoleto de efectos pendientes. No se añaden opcionesPortal sin consumidor.

Fuentes0.185.0/base1.7.50 parcial; cierre/QA oficial `cierres/RONDA-185.md`. Oráculo1750 fresco1599casos; pruebaApprealSDL con teclado/ratón/mando virtual/foco/640×480y960×540, estados/config y disco, crear/cancelar/continuar; regresión119 completa con órbita física/F5/Cargar/Nativeantiguo/rechazo de fuente cambiada, regresión184HUD sólo identidad adaptada y aserciones históricas de ajustes con vectores1750 frescos (golden167 ausentes, no fingir restauración). Se preservan `main.cpp`, acciones/eventos/IO deFrontend, controles/valores deSettingsUI y todos los dueños/economía/formatos/entrada, además de assets y tests históricos.

**Auditoría real y siguientes pasos:** `reference/INTERFACE-AUDIT-185.md` distingue consumidores ya compuestos de vistas todavía heredadas: HUD/pausa/mochila/cuaderno/recuperación del App clásico, ayuda y páginas secundarias, selección experimental y funcionesPortal/exploración pendientes. No se declara paridadglobal ni interfaz finalizada. Después corresponde diagnosticar/resolver el mal rendimientoEM250; sin hardware/FPS, audio/mando físicos, i686/sanitizadores o recorrido jugable completo del App clásico acreditados aquí. SinZIP/subidaDrive/jugable/limpieza rutinarios; respaldoDrive183 y último jugable169 conservados.

## Ronda186 — visor y pausa del App clásico

El laboratorio terrestre conserva su acceso y su estado nativo, pero sustituye las bandas técnicas por placas de ubicación/bioma/reloj, vida/escudo habilitados, propulsión real, muestras EVA, herramienta, exposición, ayuda contextual completa y aviso ajustado. El dibujo consulta `surface::State` por referencia constante: no crea un Journey ni otro propietario, ni inventa exploración o medidores deshabilitados. Se reutilizan las piezas visuales1750 con adaptaciónPC para respetar los hotspots existentes de herramienta, lámpara, libro, catálogo y LR. La leyenda de mochila es informativa; no simula un botón de ratón.

La pausa usa las seis acciones nativas en geometría compartida por dibujo/ratón: continuar, guardar, cargar, ajustes, ayuda y título/autoguardado. Se preservan literalmente los manejadores, simulación, formatos, repositorios, economía y entrada. Las ayudas emplean glifosUTF8 originales en vez del emisorASCII antiguo; si aparece la notificación del cuaderno, se sitúan encima sin taparla. Avisos conservan su temporizador previo, sin nueva cola o persistencia.

QA de186 en `cierres/RONDA-186.md`: oráculo fresco1750 para44 casos de lectura y pausa; CPU de límites, conservación, sistemas deshabilitados y glifos; ABIi686 y ASan/UBSan CPU; AppSDL/OpenGL1.4 real con seis acciones, guardado/carga/autoguardado, ratón/teclado/mando virtual y640×480/960×540. Regresiones de entrada185, título119 y guíaApp conservan aserciones; sólo se adaptan identidad esperada y símbolo de entrada en scratch. No equivale a matriz jugable global ni SDL32/sanitizado.

**Pendiente:** mochila/cuaderno/LR/carta del App clásico y páginas secundarias/selección experimental; véase `reference/INTERFACE-AUDIT-186.md`. No se declara interfaz completa ni paridadglobal. Después corresponde diagnosticar y resolver EM250<10FPS: esta ronda no mide hardware ni acredita mejora de rendimiento. Sin nuevo jugable/ZIP/Drive/limpieza; entregas169 y respaldo183 preservados.

## Ronda187 — paneles clásicos de carga, cuaderno y recuperación

Se conserva la composición ya existente de mochila/bodega y biblioteca, comprobada de nuevo contra el original1.7.50, en lugar de sustituirla sólo por estética. Mochila acota botones, nombre/cantidad y notas por glifosUTF8 sin recortar el diagnóstico almacenado; el enlace de una esclusa en movimiento ya no se rotula «Sin enlace». Biblioteca conserva sus19 fichas bilingües, lectura explícita y botones originales; el ajuste de palabras largas respeta los límitesUTF8 y los nombres no invaden la marcaNUEVO. **Adaptación compatible:** los IDs nativos mantienen su orden histórico (vesperita18), no se reinterpretan según el ordinalWeb.

La fichaLR del App clásico adopta el marco376×192 y la geometría original de acciones/paginadores, con arte de llave1750 reutilizado y caja física ampliada. Muestra índice/total, señal consultada frente a señal guiada, caída, columna/profundidad del anclaje y resumen de carga; los paginadores ahora son visibles y emplean los mismos botones que el ratón. Guiar/Apagar no recogen ni viajan. En la caja física, el diagnóstico de huecos faltantes y la recogida local siguen en sus propietarios anteriores. No se inventan nombres de mundo/estrella: este laboratorio sólo posee registros locales, indicados expresamente como tales.

Fuentes0.187.0/base1.7.50 parcial. QA y cierre en `cierres/RONDA-187.md`: oráculo1750 fresco84casos (geometría y textos por IDs estables, arteLR), CPU de conservación/ajuste y AppSDL/OpenGL1.4 con arrastre, cantidades, accionesLR, caja llena/reintento/recogida única, lectura explícita, foco, mando virtual, redimensionado y guardado/cargaNative byte a byte. Regresión histórica de punteroApp intacta, regresión186 sólo identidad esperada adaptada en scratch y regresión177Host literal por el consumidor compartido de biblioteca/guías. `main.cpp`, manejadores, dueños, formatos, economía, datos y tests históricos permanecen literales186.

**Pendiente de interfaz:** carta/consola clásica y pantallas secundarias (apertura/intro, controles, créditos, semilla experimental, ranurasNative y transferencias). No se declara paridadglobal ni App clásico completo. Después se diagnosticará/resolverá EM250<10FPS, aún sin causa medida; esta ronda no acredita hardware/FPS, audio/mando físicos, i686 ni sanitizadores. Sin nuevo jugable/ZIP/Drive/limpieza; respaldo183 y entregas169 preservados.

## Ronda188 — páginas secundarias de entrada y gestión

Fuentes0.188.0/base1.7.50 parcial: controles y créditos dinámicos con marcos/botones1750 compartidos por dibujo/ratón; título de créditosescala2. El origen experimental conserva sus nueveacciones y borrador, ahora con esmalte y etiquetas acotadas; no sustituye la creación normal ni elimina acceso experimental. Slots/ConfirmNative ya compuestos como1750 conservan su diseño y acotan metadatosUTF8/miniaturasmalformadas. Selección/ruta/revisión de transferencias usan placas/actionKey1750, cursorUnicode visible y errores acotados sin alterar el dato almacenado.

`reference/INTERFACE-AUDIT-188.md` documenta la frontera y QA. `main.cpp`, manejadores/IO deFrontend, modelos, formatos y propietarios siguen literales187; el helper compartido sólo añade los signos originalescontact/resume. QA enfocada contraoriginal1750 fresco, AppSDL/GL14, flujoreal guardar→exportar→importar→cargar, no-clobber/cancelaciones y regresiones185/119/187/puntero más exchange histórico con fixtures1750 aislados; resultados oficiales en `cierres/RONDA-188.md`.

**PendienteUI:** carta/consola clásica y auditoría dedicada deapertura/intro; no son pendientes completoslos paneles186/187 ni FullSlots/FullConfirm/Settings185. No se declara paridadglobal, i686/sanitizadores, hardware/FPS ni audio/mando físicos. EM250<10FPS sigue despuésdeUI, sin mejora acreditada. Sin ZIP/Drive/jugable/limpieza; respaldo183 y entregas169 preservados.

## Ronda189 — carta consultiva clásica y vistas relacionadas

Fuentes0.189.0/base1.7.50 parcial: carta local/remota, plano de salas y atlas del App clásico comparten ahora el tratamiento original1750 de carta/botones, conservando proyección, controles y acciones nativas. Fondo determinista90estrellas, órbitas/selección/anillos, información real acotada por glifosUTF8 y planos con puertas reales. S0ordinaria y fortalezas aplazadas se distinguen expresamente. El atlas no altera elrender compartido conJourney: sólo se adaptan aquí sus etiquetas/teclas; C/X es leyenda de copia por teclado/mando, no botónratón inerte.

`reference/INTERFACE-AUDIT-189.md` detalla adaptaciónPC y límites. `main.cpp`, Frontend, `stellar::Chart`, propietarios, modelos, entrada/acciones/hit y formatos permanecen literales188; sólo cambia el dibujo deConsole mediante compositor sin estado. QA original1750, CPU64semillas, regresiones59/66, AppSDL/GL14 y Host179, guardado/cargaNative real y consulta local→plano→atlas→sistema→volver; resultados oficiales en `cierres/RONDA-189.md`.

**PendienteUI:** auditoría de apertura/introChoose/Ready/Film, arte editorial y correcciones de revisión integrada. La estimación comunicada de10–15% restante era aproximada **antes de189**, por bloques, no una certificación deparidadglobal. No se afirma pixelperfect de cuerpos/mapas ni modelo deexploración inexistente. EM250<10FPS sigue después deUI, sin causa ni mejora medida. Sin i686/sanitizadores, hardware/FPS ni audio/mando físicos, ZIP/Drive/jugable/poda; respaldo183 y entregas169 preservados.

## Ronda190 — apertura e introducción auditadas

Fuentes0.190.0/base1.7.50 parcial. `reference/INTERFACE-AUDIT-190.md` registra el cotejo original1750:20variantes completas de cabina ylogoRGBA exactos, fuentes de introducción/arte/música sin diferencias funcionales desde167. No se reexporta arte que ya coincide. NuevoOpeningUI comparte las geometrías de apertura y compone las teclasFilm por primitivas: leyendaB con mando,ESC con teclado/ratón, mismacaja para dibujo/hit y opacidad0.81/0.94 segúnhold. No cambia el flujo originalChoose→Film, interrupciónpending→Ready, done→Title, replay ni las operacionesexperimentales.

Todos los propietarios/modelos/formatos y `main.cpp` literales189. Frontend sólo incorpora estado efímero de leyenda y usa targetscompartidos; resto deacciones/eventos/IO literal189. Film sólo sustituyeFilmKeys, preserva dibujos/montaje/máscara/menúposterior; activosbinarios y pruebasanteriores intactos. QA incluye oráculofresco, CPU, startuphistórico con vectores1750 etiquetados enscratch, AppSDL/GL14 real conES/EN/coldresume/mando/foco/640960, NativeF5/F9byteexacto y regresiones185+119/188. Resultados oficiales: `cierres/RONDA-190.md`.

**PendienteUIactual:** revisiónintegrada final de menús/paneles/transiciones, correcciones que descubra y límites dearteeditorial/adaptaciónPC. Apertura ya no es bloqueentero pendiente, tampoco185–189. No se declara UIcompleta ni paridadglobal; estimación10–15%eraorientativaantes189, no se recalcula mecánicamente. Reducciónmovimiento/alternativasemántica necesitan consumidorPCfuncional, sin controlesinertes. DespuésUI: diagnosticar yresolverEM250<10FPS, aún sin causa ni mejoramedida. Sin i686/sanitizadores, hardware/FPS/audio-mando físicos/campañacompleta, nuevojugable/ZIP/Drive/poda; entregas169/respaldo183 conservados.

## Ronda191 — revisión integrada de capas y transiciones

Fuentes0.191.0/base1.7.50 parcial. La revisión integrada ya se ejecutó: **no queda pendiente entera por repetición del inventario anterior**. `reference/INTERFACE-AUDIT-191.md` distingue los consumidoresAppclásico/Hostnormal y los límites reales. Se reprodujoRED el avisoL:LLAVES que volvía a pintarse encima de la guía abierta sobre mochila; un guardread-only evita la pinturaLR con ayuda/ajustes delante. El pieTitle/Play usa las cadenas1750 de teclado/mando con vueltaESC/B; ignora mousemotion0, elimina leyendaB aldesconectar y actualiza lacaché tras elbarridoFilm por dispositivo. Acciones, guardado, simulación, formatos y propietarios literales190; enmain sólo cambia esa condición de pintura.

QA oficial en `cierres/RONDA-191.md`: seis grupos por gate de main, CPU64/i686AtomSSE2/ASanUBSanLSan conregresiónCPU186literal, AppSDL/GL14 real ES/EN640960 y ruta mochila→guía→ajustes→LR→carta/atlas→pausa→F5/F9byteexacto→F10→Title/coldboot. Regresiones190/185/119/188/guíaPC/187/puntero y Host182 normal(rutas/arribos/checkpoint/reload/falloIO) preservan aserciones; adaptaciones de identidad/main sólo en scratch. No AppSDL32/sanitizado ni hardware/FPS por compilarCPU32.

**Pendientes delimitados:** presentaciónaccesiblePC (movimientoreducido/señaleditorial y equivalente noDOM con consumidorreal), delimitación de diferenciaseditoriales/adaptacionesPC antes de afirmarUIglobalterminada. No controlesinertes ni unificaciónfinal que retireelaccesoexperimentalsinconsentimiento. No repetirfamilias185–190 ni la revisiónintegrada como bloquesenteros pendientes. Laestimación10–15%eraorientativaantes189, sinporcentajenuevo. EM250<10FPSdespuésUI, aún sincausa/mejoramedida; fortalezas/oleadas/F0aplazadas,S0ordinariaconservada. Sinjugable/ZIP/Drive/poda;entregas169yrespaldo183intactos.

## Ronda192 — movimiento reducido de portada, alcance explícito

Fuentes0.192.0/base1.7.50 parcial. En **Ajustes → Gráficos → Portada** se alterna animada/reducida; preferencia persistente independiente de partidas/config/opening. Reduce despliegue, franjas y vaivén enTitle/Play según1750, conservando el reloj editorial y todos los accesos. No alteraFilm, sus tiempos, audio o salto, ni juego/portal. ErrorIO visible, efecto de sesión conservado. No se presenta como modo global ni como soluciónFPS.

QA y límites: `cierres/RONDA-192.md` y `reference/INTERFACE-AUDIT-192.md`. Oráculo12929tiempos, CPU26007, settings histórico literal790 con vectores1750 frescos, AppSDL177+reg190130 y humo85, GL0; teclado/ratón/mando virtual, ES/EN640960, coldboot/IO, conservación de estado y discoF5/F9. Sin i686/sanitizadores/hardwareFPS/audio-mando físicos/campaña completa/lectores de pantalla/detectorOS. NoZIP/Drive/jugable/poda.

**Pendiente concreto:** alternativa semánticaPC para asistencia real (AT-SPI/UIA u otro consumidor funcional), no satisfecha por dibujar foco o imprimir texto. La auditoría delimita las diferencias de arte/flujoPC; no declara UIglobal terminada. Revisiones185–190 y transversal191 ya hechas, no repetirlas enteras. EM250<10FPS sigue después deUI, sin causa ni mejora medidas. Accesoexperimental conservado; no unificación final sin consentimiento; fortalezas/oleadas/F0aplazadas, S0ordinaria incluida.

## Resolución del mundo212 — Host/gestor, opt-in

Pausa → Ajustes → Gráficos → Resolución y adaptativa: escala raster real50–400% por25 y adaptación opcional con techo manual, histéresis y presupuestoCPUdraw+Swap. Predeterminados100%/OFF: sin FBO ni reloj de adaptación. HUD/radar/modales nativos, sin alterar zoom, controles, simulación, partidas ni tres resoluciones aprobadas. FBOEXTGL1.4 detectado y acotado a64MiB (128MiB transitorios al reemplazar); dimensiones/limitación/fallo visibles, fallback nativo y reintento explícito. Preferencias separadas con falloIO no destructivo. No cambia OpenGL ni añade selectorSDL.

Contrato y límites: `reference/WORLD-RESOLUTION-212.md`; resultados de QA en `cierres/RONDA-212.md`. No certificaciónFPS/hardware ni portglobal51: efectos/escala/adaptación deAppclásico y portada, otros55/App53/56 y arco52 siguen pendientes. No jugable/ZIP/Drive rutinarios.

## Contextos clásicos213 — cielo y vegetación visible

SceneArt/Appclásico reutiliza el índice circular207/209 para seleccionar árboles yplantas, conservando margen100/24, orden, shortest-wrap ysprites212. Si el índice no obtiene memoria, recorre la lista original sinrepetir dibujos. Cielo clásico con caché fija decolores, biomix/daylight exactos, estrellas vivas yfallbackoriginal fuera dealto2048. Ningún cambio de calidad, simulación, controles, partidas o tresresoluciones. Contrato `reference/CLASSIC-RENDER-CONTEXT-213.md`; QA/mediciones efectivas sólo en `cierres/RONDA-213.md` ylogs. No prometeFPS físicos.

Pendientes:51opcionesindependientes/escala/adaptación deAppclásico yportada,56solarApp,otros55 yartearco52. OpenGL sin selectorSDL;sinjugable/ZIP/Drive rutinarios.
