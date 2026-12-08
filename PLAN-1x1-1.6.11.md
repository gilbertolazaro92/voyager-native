# Estado vigente — ronda106 / servicio del traje vigente durante el regreso

Fuentes **0.106.0 / base1.6.11**. ReturnFlight ahora evoluciona la demora/recarga de escudo y el enfriamiento/desbloqueo de herramienta con el equipo ACTUAL. Prepara y publica juntos Session/origen/recibo, proyección State y física; no recrea el entorno por tick. Modales/transito/foco no generan servicio retroactivo. Sin curación, jet u objetos regalados.

Oráculo original1.6.11 nuevo:24casos/7200ticks, probado CPU64/i686/ASanUBSanLSan64. ConsumidorSDL nuevo y regresión de cabina/RI-01 aprobados; detalles en `ESTADO-PORT-106.md`, `reference/RETURN-SERVICE-106.md` y `qa/validation-records106.json`. Informe lado a lado actualizado por petición expresa en `INFORME-PROGRESO-106.md`:58%orientativo, margen53–63%, sin aumento redondeado.

**Sigue sin EVA libre de regreso.** El dueño ambiental completo y su archivo/publicación conjuntos con recursos actuales siguen pendientes. No Native30/Journey4parciales ni fieldLayoutfresco sobre excavaciones. Últimosjugables64=102/i686086; no distribución106 ni nuevo fullgamebuild. Originales, reporteanterior y entregas conservados; sin podaDrive.

---

# Estado vigente — ronda105 / ciclo completo CPU de superficie consumido por App

Fuentes **0.105.0 / base1.6.11**. La App real consume un único ciclo mecánico CPU con herramientas/minería/vegetación, movimiento/acceso/líquidos/hielo, calor, combate, vitales/rescate, cámara, crecimiento, clima y fauna. Entrada PC resuelta y salida tipada de feedback; pausas/modales y audio/render siguen en App. No se duplicará ese orden para Journey.

QA:170comprobaciones/1220ticks por CPU64, i686 y ASan/UBSan/LSan64;532por App normal64,100en App sanitizada64 y532en App anterior inmediata.57artefactos comparados:49exactos(incluidos15BMP),8sólo fechaMETA2 ychecksumFNV64 validado. No cambian kernels, codecs ni originales. Detalles `ESTADO-PORT-105.md`, `reference/SURFACE-TICK-105.md` y `qa/validation-records105.json`.

**No es todavía EVA de regreso completa.** El tick es in-place como la App previa, no una transacción Journey: falta candidato privado completo, diferencias ambientales y publicación/archivo conjuntos con recursos actuales. ReturnFlight sigue cerrado; sin Native30/Journey4parciales, terreno regenerado ni stock histórico gastable. Últimosjugables64=102/i686086; sin nuevo paquete ejecutable ni actualización del informe comparativo único.

---

# Estado vigente — ronda104 / recursos de regreso preparados sin reconstruir el mundo

Fuentes **0.104.0 / base1.6.11**. ReturnFlight prepara de forma tipada la Session económica, su origen y recibo, y publica con su proyección de recursos sólo tras terminar todas las copias/validaciones. Las transferencias, favoritos e instalación/recargaRI-01 ya no reconstruyen la estación por codec ni copian/reemplazan el mundo, vegetación o líquidos.

Se mantienen compatibilidadSession1, recursos actuales, compras/pagos/protecciones, contexto físico y atomicidad de fallos. En seis operaciones instrumentadas, las reservas con lanzamiento pasan de25221–25582 por operación a90–98; no es una medida deFPS. SeisguardadosCPU+dosBMP+unJourneySDL previos son exactos. CPU64/i686/sanitizadores y SDL64 normal aprobados; detalles en `ESTADO-PORT-104.md`, `reference/RETURN-RESOURCES-104.md` y `qa/validation-records104.json`.

**Todavía no hay EVA libre de regreso.** Falta su simulación ambiental completa y persistencia conjunta con recursos extendidos. Sin formatos nuevos/Native30/Journey4 parciales, stock histórico gastable ni fieldLayout sobre excavaciones. Últimosjugables64=102/i686086; no juego recompilado por rutina, informe comparativo único intacto. QA por dependencias: sin repetir State102, herramienta común ni SDLsan cuando no cambiaron; ownership nuevo sí probado con ASan/UBSan/LSanCPU e i686.

---

# Estado vigente — ronda103 / State de regreso con recursos actuales y publicación conjunta

Fuentes **0.103.0 / base1.6.11**. ReturnFlight adopta State102 con mochila/bodega, salud/escudo/jet y herramienta del recibo **vigente**, no de las bolsas históricas. Sus operaciones de carga/RI-01 preparan Session y State antes de intercambiarlos; la pose sigue la cabina física y se reconstruye al cargar. Panel y dibujo de regreso consumen este State real.

Se conserva el contrato Session1, incluso demora de escudo hasta99 y calor acotado admitido por su codec: una revisión reprodujo y corrigió un rechazo indebido por usar reglas Native más estrictas. Sin truncado/normalización ni ampliación de validadores Native.

Contrato `reference/RETURN-SURFACE-103.md`; estado `ESTADO-PORT-103.md`; `qa/validation-records103.json`. Matriz inicial:1707CPU64,1524CPU32/san64 y33593regresiónState102; matriz final tras corrección:191CPUcada64/32/san64 y230SDLcada64/san64. Comparación previa224SDL, dosBMP y unJourney exactos. La evidencia distingue ambas revisiones; no se presenta la primera como compilación del header final.

**Todavía no hay EVA libre de regreso.** El entorno retenido no se simula ni se guarda como mutable nuevo. Próximo: dueño completo de simulación EVA con diferencias ambientales y recursos extendidos en archivo/publicación conjuntos; no caminar/minar parcialmente ni Native30/Journey4 parciales. Últimosjugables64=102/i686086; no nuevo paquete ejecutable. Informe comparativo único intacto, sin recalcularlo; sin podaDrive ni FPS/hardware nuevos.

---

# Estado vigente — ronda102 / dueño mutable CPU de superficie consumido por App

Fuentes **0.102.0 / base1.6.11**. App contiene una única `surface::State`: terreno, pasajero/acceso, mochila/bodega/cuaderno, anclaje, vegetación/ecología, líquidos/daños, combate/recuperación, clima/relojes y herramientas. Sus nombres históricos son referencias al dueño, no copias. La vegetación ya no depende de destruir una cachéGL. Instalación CPU por staging/intercambio sin asignación y captura mecánica Native centralizada/const.

Contrato `reference/SURFACE-STATE-102.md`; informe `ESTADO-PORT-102.md`; `qa/validation-records102.json`. CPU33593cada64/i686/san64;restauraciónactual76cada;App555normal/san64final;comparaciónpreApp532comunes:57archivos49exactosincl15BMP+8sóloMETA2fecha/checksumvalidado. Caché846ysonido44checks adicionales64. Se detectó y corrigió una diferencia de épocas observacionales del cuaderno; no se enmascaró BOOK15.

**No es todavía dueño EVAJourney con recursos extendidos ni nuevo ejecutable.** Sin Native30/Journey4, sin EVAparcial/stockhistóricogastable/fieldLayout sobre excavaciones. El siguiente consumidor pendiente es Journey con sus recursos/capacidades vigentes y archivo conjunto, antes de escena completa. Últimosjugables64=093/i686086 excluyen094–102; scriptsdualesDebian13 retenidos. QA histórica compactada se mantiene compactada; sin podaDrive ni FPS/hardware/porcentaje global nuevos.

---

# Estado vigente — ronda101 / combate y ecología ejecutados por App mediante núcleo compartido

Fuentes **0.101.0 / base1.6.11**. App consume encuentros, apuntado ratón/mando, disparo/recarga, crecimiento y fauna/aves de `surface_runtime.hpp`. Mantiene el orden de feedback, simulación y meteorología; sin inventario paralelo ni regeneración de terreno. La apariencia del arma usa ahora el perfil explícito de capacidades, en lugar del perfil por defecto implícito.

Contrato `reference/SURFACE-ENCOUNTER-ECOLOGY-101.md`; informe `ESTADO-PORT-101.md`; evidencia `qa/validation-records101.json`. CPU30122cada native64/i686/san64; restauración actual76cada; App532normal/san64 (incluye combate58 y ecología960ticks/20checks). Comparación con App previa:57artefactos,49exactosincl15BMP,8sólofecha/checksumMETA2validado. Referencia de integración C++ previa con headers comunes, no oráculoJS nuevo.

**No se habilita EVA libreJourney, nuevo formato ni distribución ejecutable.** Native1–29/Journey1–3 y recursos actuales separados del stock histórico. Próximo: dueño mutableJourney completo y guardado conjunto; noEVAparcial/Native30/fieldLayout sobre excavaciones. Últimosjugables64=093/i686086 no incluyen094–101. Timeouts090/091codecIO32san siguenINCOMPLETE. Sin podaDrive ni afirmación de FPS/hardware/porcentaje global.

---

# Estado vigente — ronda100 / materialización dinámica compartida

Fuentes **0.100.0 / base1.6.11** (no versión1.0 ni porcentaje). App y SurfaceFlight consumen el mismo staging CPU completo: acceso/pasajero, mochila/bodega/cuaderno, huellas/fauna, agua/hielo/lava, geología y procedencia, recuperación/salud, combate/patrullas y memoria térmica. Fallback de quemaduras ahora antes de publicar el mundo. Journey usa los líquidos materializados; carga de vuelo mantiene su proyección sincronizada sin regenerar terreno/campos/anclaje.

Contrato `reference/SURFACE-SYSTEMS-100.md`; informe `ESTADO-PORT-100.md`; recibos `qa/final100.json` y `qa/validation-records100.json`. CPU33440cada normal64/i686/san64LSanON(incl33170base099),dueñoactual81native/76matrices;App454yJourneySDL152normal/san64LSanOFFMesa;cargo48cadaCPU. Mismo454Appprevia:47archivos39bytesexactosincl11BMP,8sóloMETA2fecha/checksumtrasFNV. No oráculoJSnuevo ni corpus histórico regenerado.

**Aún no dueñoEVAJourney mutable ni ejecutable nuevo.** Recursos actuales de ReturnFlight siguen separados del Native histórico, sin EVAparcial/Native30/fieldLayout sobre excavaciones. Native1–29/Journey1–3 intactos. Últimos jugables64=093/i686086 excluyen094–100; scriptsdualesDebian13 intactos. Timeouts090/091codecIO32san siguenINCOMPLETE. Respaldo/limpieza100 sólo tras recibosbackup100/closure100 completos; sin podaDrive/FPS/hardware/porcentaje global nuevos. Pendientes099resueltos antes de iniciar100.

---

# Estado vigente — ronda099 / restauración y entorno retenido integrados

Fuentes **0.99.0 / base1.6.11**: App y SurfaceFlight comparten restauración Native, terreno excavado/metadatos completos y hábitat con cortes/siembra/RNG/corteza natural/anclaje. Journey dibuja árboles/raíces/plantas conservados y volúmenes guardados de agua/hielo/lava; cachéLRU64 acotada, sin simular recursos desde el dibujo ni regenerar campo.

Contrato `reference/SURFACE-RESTORE-099.md`; informe `ESTADO-PORT-099.md`; QA `qa/final99.json`. CPU33170 normal64/i686/san64LSanON; dueño pagado/IO81nativo y76reducido32/san64; App430 yJourneySDL148normal/san64LSanOFFMesa. Mainprevio430checks:47artefactos39bytesexactos(incl11BMP),8sóloMETA2fecha/checksumtrasFNV. No oráculoJS nuevo: comparación de integración y rastersC++existentes. Relanzar/aterrizar en otra longitud no mueve el anclaje natural; campos históricos no se convierten en recursos actuales.

**Todavía no es dueñoEVAJourney mutable ni jugable nuevo.** Faltan simulación de superficie con recursos/capacidades actuales y publicación/archivo conjunto. Native1–29/Journey1–3 intactos; no Native30 ni fieldLayout sobre excavaciones. Últimos jugables64=093/i686=086; no incluyen094–099. Líquidos visuales simplificados, sin paridad audiovisual ni hardware/FPS. Scripts dualesDebian13 preservados. Timeouts codecIO32san090/091 siguenINCOMPLETE. Respaldo/cierre enbackup99/closure99 cuando presentes; sin podaDrive ni nuevo porcentaje global.

---

# Estado vigente — ronda098 / capacidades originales del traje integradas

Fuentes **0.98.0 / base1.6.11**: seis rangos derivados del equipo actual en movimiento/jet, escudo, arma y recuperación del núcleo compartido; defaults base preservados. Journey/ReturnFlight leen el equipo vigente, nunca stock del Native histórico; panel muestra recursos/máximos reales. No segundo inventario ni formato nuevo.

Contrato `reference/EVA-CAPABILITIES-098.md`; informe `ESTADO-PORT-098.md`; QA `qa/final98.json`. Oráculo nuevo original1.6.11:4096perfiles,51200ticks,1000arma/320servicios/92recuperación; comparador1536031checks normal64/i686/san64. Dueño actual pagado/roundtrip176checks; App364+JourneySDL103 normal/san64; combateApp58, vuelo/superficie4842, guardadoacceso1243 y reactorretorno188. Regresión47artefactos:28bytesexactos,11píxelesexactos,8sólofechaMETA2/checksum validado. No oráculo de costa/render por esos vectores.

**Todavía no es EVA Journey completa ni un jugable nuevo.** Falta dueño de superficie actual con terreno/ecología/líquidos/daños, anclaje y guardado conjunto. Native1–29/Journey1–3 intactos; no Native30 parcial ni geología regenerada. Últimos jugables64=093/i686=086, ninguno incluye094–098. Scripts dualesDebian13 preservados. Timeouts codecIO32san090/091 siguenINCOMPLETE; sin porcentaje global/FPS/hardware nuevos. Respaldo/limpieza propios mediante recibosbackup98/closure98, sin podaDrive.

---

# Estado vigente — ronda097 / núcleo real de superficie extraído y reintegrado

Fuentes **0.97.0 / base1.6.11**: App ya usa un núcleo común para movimiento/acceso, minería/cosecha, líquidos/hielo, térmica/quemaduras, caída, sellado de carga y recuperación del traje base. Vistas prestadas del estado existente; sin simulador duplicado, SDL/IO ni inventario nuevo en el núcleo. Audio/render/input/AI siguen en App en su secuencia explícita.

Contrato `reference/SURFACE-RUNTIME-097.md`; informe `ESTADO-PORT-097.md`; QA `qa/final97.json`. CPU115 normal64/i686/san64LSanON; App real364checks normal/san64LSanOFF. Comparación con main previo:47archivos,39exactos (incluidas11capturas),8guardados sólo con fecha META2/checksum distintos; FNV validado y resto intacto. Continuidad Native24–29, oráculo minero original1.6.11 de106.212vectores y regresiones agua/recuperación originales retenidas. CorpusCPU originales hielo/lava/quemaduras ausentes:NOT_RUN, no regenerados; sus consumidoresApp sí pasan. Herramienta común de cierre32checks en árbol falso.

**No es EVA Journey completa ni un jugable nuevo.** Journey1–3/Native1–29, recursos y codecs sin cambios; no Native30 ni terreno regenerado. Últimos jugables64=093/i686=086, ninguno incluye094–097. Sigue pendiente dueñoEVA completo con capacidades/recursos actuales, anclaje y guardado conjunto; este bloque elimina la duplicación de mecánicas necesaria para integrarlo. Timeouts codecIO32san090/091 siguen INCOMPLETE. Sin nueva estimación de porcentaje/rondas, ni FPS/hardware. Respaldo/cierre: recibos `qa/backup97.json` y `qa/closure97.json`; no podaDrive.

---

# Estado vigente — ronda096 / RI-01 de la cabina de regreso

Fuentes **0.96.0 / base1.6.11**: instalar la pieza RI-01 comprada y recargar con termoxita libre del dueño actual desde la cabina realmente aterrizada al regresar. Publicación conjunta live/origen/recibo; favoritos y bodega protegidos; modal sin paso de mundo ni encendido. Sin nuevo formato: Journey1/2/3 y Native1–29 conservados, panel efímero.

Contrato `reference/JOURNEY-RETURN-REACTOR-096.md`; informe `ESTADO-PORT-096.md`; QA `qa/final96.json`. CPU188 principal/105 i686/105 san64LSanON; SDL223 normal/san64 teclado/ratón/mando virtual, LSanOFF sóloSDL. Regresiones directas089:194CPU/395SDL y093:56CPU/192SDL; corpus original067:31.748casos PASS sin regenerar. Verificados pagos, retorno/reentrada y partida con7materiales actuales frente a67históricos. Fallos de arnés y timeout de compilaciónSDLsanO1 registrados; escena finalO0/GCCacotado PASS, no se repitieron suites ya válidas.

**Último jugable64=093/i686=086; ninguno incluye094–096.** No juego/App completo compilado, EVA parcial ni Native30; scripts duales Debian13 intactos. EVA completa/guardado/anclaje actual siguen siendo prioridad; este bloque resuelve equipo de cabina, no esa integración. Timeouts antiguos codecIO32san090/091 siguen INCOMPLETE; sin afirmaciones hardware/FPS/ABI ni nuevo porcentaje global. Respaldo cotejado y limpieza propia sin podaDrive.

---

# Estado vigente — ronda095 / nave articulada de Journey

Fuentes **0.95.0 / base1.6.11**: tren y bahías variables, compresión, toberas/gases originales, corrección lateral e inclinación leídas de la física actual. Integración en vuelo inicial/regreso y nave/rampa del muelle D0; sustituye casco rígido/llamas rectangulares y rectángulo atracado. Sin nueva física, economía, controles ni formato.

Contrato `reference/JOURNEY-FLIGHT-ART-095.md`; informe `ESTADO-PORT-095.md`; QA `qa/final95.json`. Oráculo independiente1.6.11 de275imágenes/650checks CPU64/i686/san64 y escenaSDL207 con teclado/ratón/mando virtual. Pruebas acotadas a dibujo/consumidores, sin repetir economía/copia/gestor/IO ni juego compilado. Dibujar/pausar/redimensionar no altera recursos/terreno/partida. Sin paridad exacta de rasterizadores inclinados ni hardware/FPS.

**Último jugable64=093 e i686=086; ninguno incluye094/095.** Scripts duales Debian13 y entregas anteriores intactos. EVA completa requiere aún su dueño de movimiento/minería/líquidos/daños/ecología y anclaje/guardado conjunto; no se habilitó parcialmente. Captura/exterior de estación siguen técnicos; partículas y paridad audiovisual global pendientes. Timeouts codecIO32san090/091 siguen INCOMPLETE.

Estimación solicitada:20–40rondas medianas/grandes, muy orientativa y sin auditoría de desglose, no una promesa ni porcentaje por contador. QA mínima por dependencias, amplia por hitos/riesgo; nunca recortar conservación de partidas ni respaldo cotejado.

---

# Estado vigente — ronda094 / ciclo local repetible e identidad corregida

Fuentes **0.94.0 / base1.6.11**: retorno al planeta → órbita física → mismo astillero → visita nueva con recursos/equipo/favoritos/herramienta y terreno actuales. Combustible físico, cancelación exacta antes de llegada y guardado Journey3 sólo durante tránsito/llegada repetidos; aceptación aplana a estaciónJourney1 sin historial recursivo. Panel, Controller, escena, gestor y copias integrados. Identidad de ventanas/HUD/ayuda/título centralizada; assets originales intactos.

Contrato `reference/JOURNEY-REPEAT-094.md`; informe `ESTADO-PORT-094.md`; QA `qa/final94.json`. CPU65 normal64/i686/san64;32san acotado29. SDL124 normal/san64; regresiones093cargo,092copy/manager y086Appmenu PASS. Ajuste final sólo visual validado repitiendo menú29. Timeouts32san090/091 siguen INCOMPLETE.

**Sin nuevo paquete jugable:** último x86_64=093 (compilación solicitada después del cierre093), último i686=086. Ninguno incluye094. Esto supersede las menciones históricas «último086» de secciones anteriores, sin reescribir sus cierres. Scripts duales Debian13 conservados. Sin EVA incompleta/Native30/saltos; estimación anterior~50%(45–55%), no nueva auditoría por contadores.

---

# Estado vigente — ronda093 / carga de la cabina al regresar

Fuentes0.93.0: mochila y bodega del dueño actual de expedición desde la cabina realmente aterrizada y estabilizada tras el regreso. Transferir/retirar/coincidencias/favoritos; misma autoridad Controller y guardadoJourney2, sin stock histórico gastable ni terreno regenerado. Tránsito/órbita/maniobras bloqueados; encendido revoca. Publicación preparada de live/baseline/recibo, modal sin paso de mundo y controlesPC existentes.

Contrato `reference/JOURNEY-RETURN-CARGO-093.md`, informe `ESTADO-PORT-093.md`, QA `qa/final93.json`. CPU56checksnormal64/32ysan64; dueño32san43; SDL192normal64ysan64; regresión inmediata estación189CPU+521SDL una vez64. Tres compilaciones paralelas agotaron240s antes de tests; matriz completada secuencialmente y diagnósticos conservados. Timeouts de IO/codec32san090/091 siguen incompletos. **No juego/App compilado ni paquete jugable nuevo: último086 NO incluye087–093.** Script dualDebian13 intacto; sin EVA parcial/Native30/saltos;49/100 sin incremento.

---

# Estado vigente — ronda092 / copias portátiles de Journey completo

Fuentes0.92.0: exportación desde una ranura del gestor (F6/X/COPIAR), carpeta y confirmación con cancel predeterminado; importación de Journey1/2 a ranura vacía, además de Native/bancos existentes. Registro canónico completo, sin convertir el terreno histórico en recursos actuales. Fuente cotejada de nuevo, temporal/fsync/publicación exclusiva sin reemplazo, incertidumbre postsync explícita. Copias independientes, no sincronización ni mezcla de inventarios.

Contrato `reference/JOURNEY-COPY-092.md`, informe `ESTADO-PORT-092.md`, QA `qa/final92.json`. Pruebas dirigidas: helperIO50checks64/32/san64/san32; integraciónJourney52checksnormal64/32 y21san64; SDL93normal64/san64. Sin repetir grandes recorridos del codec32san ni resolver por ello timeouts090/091. **No App/juego compilado ni jugable nuevo: último086 NO incluye087–092.** Scripts duales Debian13 conservados.49/100 sin incremento por contadores.

---

# Estado vigente — ronda091 / autoguardado de expediciones

Fuentes0.91.0: autoguardado sobre el mismo Journey y su revisión exacta, conectado a pausa/pérdida de foco/minimización y a30segundos de cambios con0,5s de controles en reposo. Sin otro dueño de recursos, formato ni hilo. Falla de disco o publicación incierta detienen reintentos automáticos hasta confirmación manual; no recarga implícita. Cierre/descarte explícitos protegidos, tickets revocados y terreno/inventarios actuales conservados.

Contrato `reference/JOURNEY-AUTOSAVE-091.md`, informe `ESTADO-PORT-091.md`, QA `qa/final91.json`. Pruebas por riesgo, no batería histórica global ni compilaciónApp: CPU64/i686 normales, subconjunto sanitizado64 y SDL real64/sanitizado64; planificador32san aislado. IO32san intentado, timeout240s INCOMPLETO, sin PASS/LSan final. Tampoco resuelve timeout090. **Último jugable0.86.0 NO incluye087–091**. Recompilación dual Debian13 conservada para el usuario. Sin EVA libre/minería Journey/saltos/Native30 ni certificación hardware/FPS/ABI;49/100 sin incremento por contadores.

---

# Estado vigente — ronda090 / regreso en nave al planeta de origen

Fuentes0.90.0: salida física aceptada de estación → tránsito local → órbita del cuerpo de origen → aterrizaje sobre el terreno restaurado, con inventarios/favoritos/créditos/mejoras/herramienta/reactor vigentes. Dueño de regreso separado: el Native histórico nunca vuelve a ser stock gastable. Cabina cerrada, sin reset ni EVA parcial. Panel/HUD, controles, audio de vuelo y guardado/reanudación conjuntos integrados.

Contrato `reference/JOURNEY-RETURN-090.md`, informe `ESTADO-PORT-090.md`, QA real `qa/final90.json`. Nueva fase escribe Journey2; fases anteriores conservan Journey1 y el lector acepta ambas. No Native30. Ronda de fuentes y arnés SDL real, sin paquete App nuevo: **último jugable0.86.0 NO incluye087–090**. Sin EVA libre/minería Journey/saltos/autosave Journey ni certificación hardware/FPS/ABI.49/100 orientativo sin incremento por contadores.

---

# Estado vigente — ronda089 / RI-01 instalado y recargado en estación real

Fuentes0.89.0: cadena compra física→pila mochila→instalar desde cabina→sistemas→recarga con termoxita libre→lectura de reserva y continuidad guardada/salida/reentrada. Usa el mismo inventario y Session/recibo vigentes, sin duplicar recursos ni cambiar formatos. Carga0 al instalar, máximo100 al recargar; favoritos/bodega protegidos. No saltos ni retorno al planeta. Contrato `reference/JOURNEY-REACTOR-089.md`, informe `ESTADO-PORT-089.md`, QA real `qa/final89.json`.

Limpieza previa verificada de manifiestos duplicados/caché; fuentes/pruebas/originales/partidas/evidencias únicas y entregas protegidas conservadas. QA escalonada, una regresión principal y i686/sanitizadores enfocados. **Último jugable0.86.0 NO incluye087/088/089.** Sin fullApp nuevo, EVA libre/mineríaJourney/dañoslíquidosconjuntos/Native30/autosaveJourney;49/100 sin inflarporUI.

---

# Estado vigente — ronda088 / carga del astillero activo y en espera

Fuentes0.88.0: el modal mochila16/bodega32 usa ahora el inventario vigente de la estacion, permisos de su MooredShip real, favoritos, cantidades1/10/64 y coincidencias. Publicacion staged de Session y recibo derivado en espera, checkpoints revocados y reset con base completa de recursos, sin mezclar pagos antiguos y bolsas nuevas. Salida/reentrada usan recursos actuales, no la superficie historica. Servicios consumen el stock transferido. Sin cambio de formatos.

Contrato `reference/JOURNEY-STATION-CARGO-088.md`, informe `ESTADO-PORT-088.md`, QA real `qa/final88.json`. Validacion escalonada: pruebas nuevas primero, regresion principal una vez, i686/sanitizadores enfocados segun riesgo. **Ultimo paquete jugable0.86.0 NO incluye087/088.** No fullApp nuevo por costumbre. Sin EVA libre/mineriaJourney/danosliquidosconjuntos/retornoestacion-planeta/Native30/autosaveJourney;49/100 orientativo sin inflar por UI.

---

# Estado vigente — ronda087 / mochila y bodega dentro de Journey

Fuentes0.87.0: inventarios de mochila16/bodega32 consultables en panel de expedicion; envio junto a nave, retiro solo en cabina estable, cantidades1/10/64, coincidencias y proteccion explicita de pilas. Autoridad geometrica cargo existente, copia staged del mismo snapshot completo con terreno restaurado intacto, checkpoint/recuperacion conjunta. No otro inventario ni nuevo formato. Contrato `reference/JOURNEY-CARGO-087.md`, informe `ESTADO-PORT-087.md`, QA `qa/final87.json`.

Ronda de fuentes y arnes SDL real enfocado, sin reconstruir ni entregar App completo nuevo por costumbre. **El ultimo paquete jugable sigue0.86.0 y NO incluye estas funciones087.** No EVA libre/mineriaJourney/danosliquidosconjuntos/retornoestacion-planeta/Native30/autosaveJourney.49/100 orientativo, sin inflarporUI. Respaldos fuente y binario claramente separados.

---

# Estado vigente — ronda086 / expediciones desde titulo y bancos nativos

Fuentes0.86.0. Nueva septima fila EXPEDICIONES en titulo habitual, con autosave normal previo si corresponde y bloqueo si falla; cierre completo App/audio/SDL antes del gestor y nueva App al volver al titulo, sin recursion ni sesiones superpuestas. El gestor acepta bancos nativos exchange/private, lista entradas con volver predeterminado, confirma una fila compatible y exige que TODO el archivo siga identico al publicar. RawNative sigue compatible. Slots y codecs permanecen separados; no conversion web ni recursos compartidos entre ramas.

Contrato `reference/JOURNEY-MENU-BANKS-086.md`; informe `ESTADO-PORT-086.md`; QA `qa/final86.json`. Nuevo paquetei686 con lanzadores y banco de laboratorio identificado. No EVA libre/mineriaJourney/retornoestacion-planeta/Native30/autosaveJourney. Arte/audio/hardwareobjetivo pendientes;49/100 orientativo sin inflar por UI/archivos.

---

# Estado vigente — ronda085 / gestor de expediciones integrado

Fuentes0.85.0. Nuevo `--journey-menu`: seis ranuras propias, explorador Native de solo lectura, preflight y confirmacion con cancelar predeterminado, copia create-only mediante staging/no-replace/fsync, reanudacion y regreso al gestor al cerrar el host. No borra/sobrescribe slots normales ni formatos; detecta corruptos como ocupados y conserva publicaciones inciertas. Teclado/raton/mandoSDL con liberacion/foco/resize/hotplug. Paquetei686 anade `gestor-expediciones.sh` y Native25 de laboratorio identificado.

Contrato `reference/JOURNEY-SLOTS-085.md`; informe `ESTADO-PORT-085.md`; QA `qa/final85.json`. Importa Native24–29 crudo junto a nave, no bancos multientrada ni guardados web. El gestor es entrada dedicada: no se ha sustituido el menu/slots habituales. EVA libre/mineriaJourney, retorno estacion→planeta, Native30/autosave y hardwarefisico siguen pendientes.49/100 orientativo sin inflar por gestionar archivos.

---

# Estado vigente — ronda084 / audio de expedición integrado

Fuentes0.84.0. El host opt-in añade banco derivado del original1.6.11, turbinas estéreo con lease, acceso/atraque/pasos y avisos de operaciones/guardado. Dispositivo SDL real con callback acotado; pausa/foco/modal silencian, generaciones no repiten historia. M/R3/clic AUDIO y opciones de silencio/volumen; error de dispositivo no bloquea juego. Sólo lectura de niveles existentes, sin modificar partida/config. No cambia física, formatos ni cuerpoApp habitual.

Contrato `reference/JOURNEY-AUDIO-084.md`; informe `ESTADO-PORT-084.md`; QA y límites `qa/final84.json`. Paquetei686 experimental separado. No es soundscape completo; faltan ambientes/meteorología/música y audio de superficie libre en Journey. EVA libre/minería, slots normales, retorno estación→planeta, Native30/autosave siguen pendientes. Sin certificación de dispositivo físico/AtomGMA950/FPS/ABIobjetivo.49/100 orientativo sin aumento por muestras dePCM. Limpieza local conservadora, sin podasDrive.

---

# Estado vigente — ronda083 / presentación de expedición integrada

Fuentes0.83.0. El host opt-in082 incorpora casco/cabina/rampa/apoyos de nave en superficie y EVA procedurales nativos, cámara envuelta con anticipación acotada, cielo orbital/paleta simplificados, instrumentos reales y guía contextual de fases/proximidad/guardado. Avisos multilínea y UTF8 seguro sin convertir espacios en signos de sustitución. No cambia input/permisos/modelos/formatos ni el cuerpoApp habitual.

Contrato `reference/JOURNEY-PRESENTATION-083.md`; informe `ESTADO-PORT-083.md`; QA real y límites `qa/final83.json`. Nuevo paquetei686 experimental separado; las entregas082/074/058 y bins048 se conservan. No es arte completo: nave en vuelo sin tren/inclinación final, estación aún esquemática, sin audio nuevo. EVA libre/minería de superficie, slots normales y retorno estación→planeta siguen pendientes. No afirmar hardware/FPS porMesa ni dispositivos físicos por eventos/mando virtual.49/100 orientativo sin inflar.

---

# Estado vigente — ronda082 / host experimental SDL/OpenGL

Fuentes0.82.0. Modo opt-in `--journey-*` conectado al ejecutable: JourneyScene081, bindings SDL teclado/ratón/mando, vista técnicaGL1.4 de vuelo/tránsito/estación/panel, Outcome visible y cierre con guardar/volver/descarte explícito. No es el arte final ni sustituye el menú/slots normales. El cuerpo anterior deApp permanece intacto: sólo include y dispatch explícito enmain, cotejados y probados.

Guía de prueba e importación segura: `reference/EXPERIMENTAL-082-LEEME.md`. Contrato y límites: `reference/JOURNEY-HOST-082.md`. QA/selección real: `ESTADO-PORT-082.md`, `qa/final82.json`. Paquetei686 experimental separado con demo de laboratorio explícita; no sobrescribe partidas ni entregas058/074/bins048. No navegador/JSruntime/shaders/FBO.

Vista de geometría real técnica, no paridad gráfica/audio. La EVA libre/minería de superficie sigue enApp normal: para este recorrido importar junto a la nave o usar demo. No retorno estación→planeta, nuevas rutas, Native30, autosave ni slots de expedición normales. Faltan audio/arte/cámara finales, hardware/mando físico/AtomGMA950/ABIobjetivo y crash/allocator-exhaustivo. No extrapolar Mesa/Xvfb aFPS.49/100~50% sigue orientativo, sin certificar más juego por una vista de laboratorio.

---

# Estado vigente — ronda081 / QA nativa autorizada

Fuentes0.81.0. El usuario autorizó compilar y probar en081: validación de la cadena075–080 y regresiones afectadas070–074, con i686 y sanitizadores enfocados. Resultados finales y selección exacta en `ESTADO-PORT-081.md` y `qa/final81.json`; los cierres históricos075–080 siguen reflejando lo que se ejecutó entonces, no se reescriben.

Correcciones de JourneyScene: confirmación de descarte de un solo uso incluso ante carga fallida; notificaciones repetidas de foco/pausa revocan también al controlador; activaciones externas de filas deshabilitadas o inválidas requieren liberación antes de gameplay. Test076: helper JSON renombrado por ambigüedad con namespace, sin relajar aserciones/codec. Nueva regresión081 y runner serial reproducible. Contrato `reference/JOURNEY-VALIDATION-081.md`.

Appsrc066/controlesPC/formatos/repositorios/física y ejecutables048/058/074 preservados. No activación App, renderer/audio ni paquete jugable nuevo: binarios deQA no son juego. Siguiente integración SDL/GL necesita su propio arnés y QA. No nuevas rutas, retorno desde estación, Native30 ni autosave.49/100 sin aumento por validación frente a contenido jugable.

---

# Estado vigente — ronda 080 / SIN COMPILAR

Fuentes 0.80.0 preparadas. Sigue «No compiles»: C++075–080 no compilado/ejecutado; tampoco IO/fallos/concurrencia, SDL/GL/dispositivos ni sanitizadores. Appsrc066, controlesPC históricos, binarios048 y paquetes058/074i686 intactos. Sin ejecutable ni formato nuevo.

`JourneyScene` consume y posee el controlador079, sin segundo dueño de recursos. Adapta niveles PC de teclado/ratón/mando normalizado; tickets efímeros generación/revisión, foco/pausa/hotplug/resize/liberación, prioridad UI sobre mundo y diálogo de descarte con cancelar preseleccionado. `JourneyPanel` proyecta HUD, acciones tipadas, layout letterbox/paginación/hit-test y lista de dibujo independiente de renderer. Checkpoint/reintento/recuperación usan la autoridad079; precios/permisos continúan en el modelo. Dos ampliaciones mínimas: controller.releaseInput y Session.departureReady sólo const, sin alterar el gate consumidor.

Es un adaptador preparado, NO una escena jugable activada ni un binding SDL. El host futuro debe mapear teclas y botones W3C, dibujar mundo/panel con texto recortado y presentar los Outcome. Sin render/audio real ni integración App, autosave o rutas nuevas. Contrato `reference/JOURNEY-SCENE-080.md`, informe `ESTADO-PORT-080.md`. QA real sólo estática/Python/pack. Antes de activar: autorización y QA acumulada075–080/afectadas/IO/memoria/i686/SDL/GL.49/100~50% sin aumento por fuentes sin compilar.

---

# Estado vigente — ronda 079 / SIN COMPILAR

Fuentes 0.79.0 preparadas. Sigue «No compiles»: C++075–079 no compilado/ejecutado; tampoco fallos IO, concurrencia, dispositivos físicos ni sanitizadores. App, binarios048 y paquetes058/074i686 intactos; sin nuevo ejecutable ni formato.

`JourneyController` consume el dueño/registro078, mantiene token exacto, cambios sin guardar, bloqueo de almacenamiento y durabilidad Confirmed/Uncertain/Unknown. Creación y reanudación separadas: no fallback de corrupción a Native. Checkpoint sin repetir acciones, recuperación con descarte explícito si hay cambios/bloqueo, fronteras que exigen checkpoint previo. `JourneyInput` añade generaciones únicas en proceso, liberación tras foco/pausa/carga, flancos y seriales contra duplicación local de comandos. Servicios tipados pasan por permisos reales del modelo. Sin getters mutables ni tokens importados.

Es controlador sin escena: no instancia App ni mapea SDL/teclado/ratón/mando; entrada sólo normalizada para el futuro adaptador PC. No autosave, ledger duradero de peticiones ni nuevas rutas/retorno desde estación. Contrato `reference/JOURNEY-CONTROLLER-079.md`, informe `ESTADO-PORT-079.md`. QA real sólo estática/Python/pack; antes de activar, autorización y validación acumulada075–079/afectadas/IO/crash/memoria/sanitizadores/i686. Se detiene aquí el bloque coherente para no activar una escena sobre C++ sin validar.49/100~50% sin incremento.

---

# Estado vigente — ronda 078 / SIN COMPILAR

Fuentes 0.78.0 preparadas. Sigue vigente «No compiles»: C++075–078, IO/fallos/concurrencia y sanitizadores NO ejecutados. Sin nuevo ejecutable, App ni Native30. Binarios048/paquetes058 y074i686 intactos.

`Journey` integra SurfaceFlight073, tránsito074 y estación075 bajo una fachada con vistas sólo const. `JourneyArchive` guarda en un registro separado la fase soportada: superficie/vuelo actual, tránsito incompleto, llegada pendiente o estación076 completa. `JourneyTransaction` reemplaza ese mismo archivo al partir/avanzar/cancelar/aceptar llegada/salida/reatracar. La llegada ya no depende de coordinar dos archivos. Recursos previos a servicios se derivan sólo durante tránsito inmutable; tras aceptar estación se conserva su sesión vigente sin recargar stock histórico.

No es todo el juego: no retorno desde estación al planeta, nuevas rutas ni escenaApp. Loader de vuelo acotado, distinto del origen orbital congelado076; historia Native/excavaciones/ancla intactas. Sin migración automática de repositorios experimentales anteriores, autosave por tick/servicio ni garantía de rendimiento. Contrato `reference/JOURNEY-RECORD-078.md`, informe `ESTADO-PORT-078.md`. QA actual sólo estática/Python/pack. Antes de activar: autorización y QA acumulada075–078/afectadas/IO/crash/sanitizadores/i686.49/100~50% sin aumento por fuentes no compiladas.

---

# Estado vigente — ronda077 / SIN COMPILAR

Se conserva «No compiles». Fuentes0.77.0 preparadas, C++075/076/077 sin compilar ni ejecutar; sin ejecutable nuevo. Appsrc066/codecs1–29/bins048/paquetes058y074i686 intactos.

`StationTransaction::arriveInto` incorpora la primera sesión realmente llegada074 al dueño075 y publicaUNregistro076 ANTES de captura/primerainteracción. Candidato privado, inventarioACTUAL, historia nativa/orbitalcongelada; create-only sin token para sobreescribir una estación previa. Sólo traspublished=true sustituye destino vacío yconsume tránsito. Si DirectorySync falla, publicación sigue efectiva conaviso. Enfalloprevio conserva eldueño074. Contrato `reference/STATION-ARRIVAL-077.md`.

No añade formato/Native30niAppescena. NO guardaSurfaceFlightmutable/tránsitoencurso ni resuelve transacción entre viejo archivodeviaje y nueva estación. Elcargadorglobaldebe priorizar registropublicado, aún noimplementado. QAreal sóloestática/Python/pack; tests077corrupción/IO/fallos/concurrencia/regresiones nativas preparadosNOejecutados. Próximo: persistencia de estadosprevios con recuperaciónúnica yQAautorizada antesApp. Informe `ESTADO-PORT-077.md`;49/100~50%sin aumento por fuentes nocompiladas.

---

# Estado vigente — ronda076 / SIN COMPILAR

Se mantiene la instrucción previa de no compilar: fuentes0.76.0 preparadas, C++075/076 sin compilar ni ejecutar. Sin ejecutable nuevo; Appsrc066/codecs1–29/binarios048 y paquetes058/074i686 intactos.

`StationArchive`+`StationRepository` preparan un registro conjunto de TODO el dueño de estación075: hold/visita activa, sesión con recursosactuales y origen de visita, contadorUINT64,Nativehistórico exacto yFrameorbitalcongelado. Receipt dehold derivado de única sesiónasentada, no segundo inventarioJSON. Reatraque/recepción en candidato y publicaciónUNarchivo antes delswap; repoIO072 sin cambios. Historia sólo const; no permite cargarFrameen vuelo mutable ni reimportar stocks históricos. Contrato `reference/STATION-ARCHIVE-076.md`.

No es aún guardado deexpedicióncompleta: superficie/vuelo mutables, tránsito074 en curso y aceptación inicialantesdelarribo siguen fuera. SinNative30, escenaApp ni cambio deanchor/fieldLayout. QAreal ahora sólo estática/Python y empaquetado; tests075/076/IO/fallos/concurrencia/sanitizadores/regresiones nativos =NOT_RUN. Próximo: validar con autorización y completar persistencia de estadosprevios antes de activarApp. Informe `ESTADO-PORT-076.md`;49/100~50%sin aumento por fuentes no compiladas.

---

# Estado vigente — ronda075 / SIN COMPILAR

**Instrucción del usuario: no compilar.** Fuentes0.75.0 preparadas, NO verificadas por compilación ni ejecuciónC++. Sin ejecutable nuevo. Appsrc066/codecs1–29/binarios048/paquetes058y074i686 permanecen intactos; el último paquete074 no valida075.

Nuevo receptor `StationExpedition` consume salida física deldueño074 y conserva superficiehistórica inmutable más recursosactuales enhold deESAestación. Reatraque ordinario desde mismosrecursos, no recarga de inventariohistórico ni reinicio de mejoras/reactor/contadorprensa. `DepartureCommit` extrae staging072 compartido sin debilitar bindinghistórico ni publicaciónrepo; `Session` aporta fábrica privada derevisita con herramienta sinrenormalizar yorigennuevo compatible071. Fuentes ytests preparados: **comportamientoC++ pendiente**. Contrato `reference/STATION-RECEIVER-075.md`.

QA ejecutada sóloestática/Python: hashes/allowlists/includes/balancelexical(no parserC++)/ASTPython; herramienta decierre enárbolfalso29checks con rama explícita static-only ysincomandonativo. Compilación, tipos,075/072/074/070/071, ASanUBSan,i686,AppSDLGL: NOT_RUNporpetición. Cierre/respaldo075 registra esta limitación, nuncaPASSCPU. NoAppescena/Native30/guardadoexpedicióncompleta/retornoalplaneta. Antes deactivar, validarC++ yresolverpersistenciaconjunta. Informe `ESTADO-PORT-075.md`. Avance~50%(45–55%),49/100sin aumento porfuentes nocompiladas.

---

# Estado vigente — ronda074 / ejecutable de prueba i686

Fuentes0.74.0; Appsrc066 sin cambios funcionales; codecs1–29 intactos. Nuevo paquete ejecutable `voyager-native-0.74.0-i686.zip` recompila la App integrada actual, con minería065 y atlas066; **sólo i686 esta ronda por petición del usuario**, no política permanente. FuenteApp original conservada; tres cadenas de identidad ajustadas sólo en staging. Binarios048 y paquete058 intactos. El modelo074 NO se activa en la interfaz.

`src/yard_transit.hpp` enlaza dueño073 conSession070: órbita física vinculada→destino ordinario del sistema real→1.7s activo→sesión. Consume dueño sólo tras validar/crear candidato, conserva terreno excavado en la misma asignación, combustibleACTUAL y recursos propios sin inventarios de otros snapshots. Cancelación sólo antes de llegada; origen después histórico/const sin rollback de recompensas. Inicializa a cero sólo campos extendidos inexistentes enNative24–29. Contrato `reference/YARD-TRANSIT-074.md`.

Compilaciones nuevas EXCLUSIVAMENTE32bits, incluidos ASan/UBSan y regresiones073/072. Oráculo original no-contact303ticks; no paridad de tickets/contactos/bloqueos. Paquete completo SDL/OpenGL1.4+assets con QA separada enXvfb/Mesa; **hardware/Atom/GMA950/FPS/ABIobjetivo pendientes**, no se garantizan Voidantiguo/musl con binarioDebian13glibc2.41. Recompilación i686 y diagnóstico incluidos. Falta receptor072consumido/persistencia conjunta/retorno orbital tras servicios antes de activar escena; noNative30parcial. Informe `ESTADO-PORT-074.md`. Estimación~50%(45–55%),49/100sin inflar por tests o compilación.

---

# Plan vigente — Voyager1.6.11 individual → Linux nativo

Este documento prevalece sobre `PLAN-1x1-1.6.7.md` en versión de referencia y estado actual. El contrato técnico y la secuencia de aquel plan permanecen, salvo sus estados históricos y exclusiones ya superadas por las rondas posteriores.

## Contrato sin cambios

Port genuinamente nativo C++17/Linuxi686/SDL2/OpenGL1.4, objetivo AtomN270/2GB/GMA950/Void. Sin navegador, envoltorio web, JavaScript de ejecución, shaders/FBO ni multijugador. Entrada sólo teclado/ratón/mando: NO controles táctiles, tampoco contarlos como deuda. No iniciar Windows.

## Cambio de referencia

- Guía y autoridad para nuevos trabajos: `reference/original-1.6.11` y documentación técnica acompañante. Índice canónico `reference/active-version.json`.
- Original1.6.7, corpus/exportadores y cierres previos permanecen como autoridad histórica. No regenerar goldens antiguos con1.6.11 ni renombrar sus resultados como si ya la probaran.
- Fuentes del port0.73.0; último ejecutable048 y paquete jugable058 intactos. El cambio de guía no declaró paridad: ronda065 integra minería; no declara completo el juego1.6.11.

## Bloque065 — minería1.6.11 integrada

Alcance inferior2filas, radio3.35tiles, corredor superior3alturas/diagonales hasta2tiles según orientación; selección sin puntero, snap/continuación, facetas/vegetación, HUD y cursor de mando−80. Giro temprano sólo para puntero sostenido a terreno/facetas. Oráculos contra módulos y métodos originales1.6.11, no contra goldens1.6.7. Sin cambio de receta/codecs. Ver `reference/MINING-065.md` y evidencia65; el resto del port permanece parcial. La secuencia global continúa por módulos individuales pendientes sin declarar viaje o interiores integrados por este cambio.

Cambios de facciones quedan excluidos por multijugador; icono táctil queda excluido por alcance PC. Limpieza de arte de la guía no autoriza borrar recursos nativos en uso sin auditar consumidores.

## Bloque066 — atlas galáctico de consulta integrado

ConsolaM/Y → atlasG/X/View de32estrellas originales, rangos/cotizaciones desdeSol de referencia, firstLeg/nextPort1.6.11, trazado de mínimo consumo/menos escalas, portapapeles explícito de código de rumbo y consulta de sistemas/planos remotos. Snapshot local por valor y barreras de entrada/persistencia24–29. Sólo consulta: no viaje, carga de combustible, permisos de salto, progreso galáctico ni terreno ampliado. Oráculo independiente de galaxy/bearings/proyección y arnésAppSDLGL1.4; contrato `reference/STELLAR-ATLAS-066.md`. Se mantienen pendientes viaje/reactor/visitas/fieldLayout completo/interiores; inspeccionar un plano no los activa.

## Bloque067 — reactor RI-01 mecánico preparado, NO activaciónApp

Propiedad de piezas en almacenes personales/registro, normalización y reserva100/20, cesta de30iolitas+20CR sin favoritas, guardas de tallerM-01/coreCradle, instalación vacía en cabina, recargaEVA selectiva y jumpQuote con prioridades originales. Valores propios y commits en memoria recalculan ofertas; oráculo31748filas de módulos1.6.11 y contratos de no mutación. Sin cambios en fuentes existentesApp, inventario/guardado24–29/generación; fuenteApp sigue066, controlfuentes067. Contrato `reference/REACTOR-CORE-067.md`.

Pendiente antes de hacerlo jugable: taller/visita real y adquisición de pieza, tarjetaSistemas y acciones de mochila, dueño de reactor persistente con carga transaccional, navegación/estado orbital y llegada completa. No conectar una cotización al botónSALTAR hasta tener transacción de cruce que preserve y restaure todos los dueños; tampoco usarG00 del atlas de referencia como posición real de una expedición local. El nuevo núcleo no activa atajos que eludan esas dependencias.

## Bloque068 — visita mecánica a astillero ordinario y compraRI-01

YardVisit1.6.11 por valor: siete etapas, tiempos originales, interpolación nave/EVA, marcha/puertas/proximidad con prioridad y cooldown, cinco señales de servicio, estadísticas de entrada, snapshot/restore tolerante y uniónseen ordenada. ReactorVisit posee la visita y los recursos067; sólo la interacción junto al fixtureM-01 puede abrir el modalque autoriza compra. Cesta/commit recalculados sinfavoritos/bodega, panel congela cubierta y cerrar revoca. Oráculo12448casos/84186ticks y64recorridos nativos de compra y regreso. Contrato `reference/YARD-VISIT-068.md`.

**No integrado enApp:** sin llegada desde órbita, escena/controlesSDL niNative30. El atlas sigue consultivo; la cabina de superficie y guardados24–29 siguen byteidénticos. No fortalezas/cofres/otros servicios funcionales por devolver sus nombres. Pendiente dueño orbital/llegada, escena y contrato de persistencia de expedición/visita/reactor con rollback antes de habilitarlo. No crearPlanet falso o acceso instantáneo desde unplano para saltar esos requisitos. Controlfuentes068/Appsrc066/bin048/jugable058 diferenciados.

## Ritmo y compatibilidad

Mantener rondas amplias hasta el límite prudente, con QA enfocada normalmente en una arquitectura; controles periódicos más amplios. Cargas transaccionales/rechazo de corrupción y recetas históricas se conservan donde estén comprometidas. No ejecutar fieldLayout fresco sobre una superficie excavada restaurada. Respaldar y verificar antes de podar material no reproducible; limpiar temporales y duplicados comprobados, conservar manifiestos de recuperación. Sin prometer equivalencia total, rendimiento físico o ejecutables nuevos por un cambio documental.

## Ronda069 — economía ordinaria preparada, sin activarApp

Implementados workshopRecordv3/cotizaciones, N-01, canje scrap/iron/copper/iolite/termoxita, seis ramas EVA, tres filtros e instrumento y prensa8→1. WorkshopVisit privado une servicios a recorrido real y compraRI-01 conCR obtenidos de materiales.19016casos originales,32visitas completas con salida; CPU64/ASanUBSan/CPUi686 y reactor067/yard068PASS. Contrato `reference/YARD-ECONOMY-069.md`. Tool.fit sólo petición pendiente; sin dañoambiental/escena/controlesSDL/llegada/salto/guardado. Appsrc066/codec24–29/bin048/058 intactos.

Siguiente frontera: completar dueños compartidos/transferencias de expedición y persistencia transaccional (reactor, visita, cuenta/mejoras, serial prensa, herramienta) con reset/snapshot/staging antes de activar escena o llegada. El atlas sigue consultivo. NoNative30 parcial, no permisos de viaje desdeG00de referencia, no fieldLayout nuevo sobre excavaciones. Otros mostradores siguen pendientes.

## Ronda070 — dueño transaccional mecánico y herramienta, sólo memoria

ScrewUnit1.6.11 porta capacidad/calor/bloqueo yfit real, sin alterarcombat históricoApp. Session integra WorkshopVisit069 yUnit opcional, candidata por copia+swap en toda mutación. Checkpoint C++ de recursos/visita/herramienta por linaje/época; restore revoca paneles/entrada, reset invalida época. Entrega one-shot sólo tras salida física y prohíbe rollback/reset posteriores.8464casos originales/76288ticks,64recorridos/2218replays/1280rechazos; CPU64/ASanUBSan/CPUi686 y regresiones067/068/069PASS. Contrato `reference/YARD-SESSION-070.md`. NoApp/escena/llegada/salto/codec ni disco; fuentes070/Appsrc066/bin048/jugable058 diferenciados.

Siguiente frontera: especificar continuidad persistente de expedición real con estos dueños (staging/reset/snapshot/corrupción/migraciones/atomicidad a disco) y transferencia de entrada/salida de presencia orbital auténtica antes de activar escena. Checkpoints efímeros no son partidas; entrega mecánica no autoriza navegación. Otros mostradores siguen pendientes. NoNative30 parcial ni reemplazar superficies excavadas.

## Ronda071 — continuidad a disco del modelo aislado

SessionArchive serializa/valida live+origin, visita completa, inventarios/cuenta/mejoras/filtros/reactor/prensa/locker/logs yherramienta viva sin normalizar calor. RepositorioLinux separado de.vyn con lecturalimitada, lock/token, temporalexclusivo, fsync/rename, conflicto deescritores y estado explícito trasfallo postsync.1287roundtrips/574corrupciones/19casoserror/666comprobacionesdedisco;32visitas; CPU64/ASanUBSan/CPUi686 y070/069. Contrato `reference/YARD-ARCHIVE-071.md`. **No persistencia de expedición real ni entrega atómica entre archivo yApp**: guardarsettled conserva su estado, pero queda pendiente el commit conjunto coneldestinatario. NoNative30, escena/llegada/viaje ni ejecutablenuevo.

Estimación global solicitada:~50%(rango45–55%), poralcance e integración, no rondas/tests/versiones. Matriz ponderada orientativa49/100 ypendientes en `ESTADO-PORT-071.md`. No es una certificación deparidad ni porcentaje jugable. Próximo granbloque debe cerrar expedición real ycruces deestado antes dehabilitar servicios/viaje; sin sobrescribir superficies excavadas ni usar atlas comopresencia.

## Ronda072 — puente de aceptación conjunta, no expedición completa

Handoff une un snapshot real native25–29 validado/aplicado en candidata y Session070/071 en un único registro: transferir dueño de entrada tras cotejar stocks/vitales/tool/semilla/cuerpo, conservar superficie byteidéntica como historia y asentar destinatario + sesión en la misma publicación. No mantiene otro fichero con recursos de salida; errores previos al rename y tokens obsoletos no publican receptor, postsync incierto informa publicación. Rechaza cuenta/equipo/reactor/locker externos no representados por el snapshot de entrada. IO071 extraído en repositorio común sin cambiar su comportamiento. Contrato `reference/EXPEDITION-HANDOFF-072.md`.

Este puente **NO es dueño completo de expedición, Native30 ni commit conApp**: la superficie retenida no contiene los recursos actuales tras la visita, no hay loader jugable ni presencia orbital. No activar escenas, viajes o servicios por el atlas o por el tag de semilla. Próximo bloque debe establecer el dueño real de presencia/escenas y recursos extendidos para consumir esta frontera sin restaurar inventarios antiguos; completar continuidad de superficies/órbita antes de integrar escenaSDL. No continuar indefinidamente con módulos aislados ni llamar «expedición resuelta» a este puente.

QA de072:5recorridos con fixtures realesApp25–29 y excavaciones, corrupción/límites/entrada,25fallosprecommit y5pares de escritores; CPU64/ASanUBSan/CPUi686,071 y oráculos070/069.6fixturesApp24–29 generados bajo SDL/GL1.4 con restauración de terreno exacta (no escenaastillero). Sin ejecutable nuevo, QAglobal/hardware ni corteeléctrico real. Appsrc066/codecs1–29/bin048/jugable058 conservados. Estimación~50%,rango45–55%, matriz49/100 sin inflarla por más preparación; `ESTADO-PORT-072.md`.

## Ronda073 — tramo físico superficie/órbita/retorno poseído, sólo memoria

Flight integraAccess nativo conShip1.6.11: encendido/elevación/vuelo con consigna absoluta, motores/RCS/combustible, barrido cilíndrico, órbita1150/histéresis890, reservas en unión y frenado/descenso/flare/touchdown/retornoEVA con emergencia. SurfaceFlight valida/aplica superficies24–29 y posee su mundo excavado inmutable junto alFrame vivo. Sólo publica candidatas pequeñas por tick, no copias de terreno. Presence se observa desde ese dueño y origen guardado tras ascender físicamente; native24 no adquiere un sistema ficticio. Checkpoints porlinaje/época, noJSON orbital. Contrato `reference/SURFACE-FLIGHT-073.md`.

NoApp/escena/render/input/audio nuevos niNative30; no guardado de vuelo ni dueño completo de expedición. La vistaPresence no es un token/permisodeestación. Tampoco este tramo consume ya el receptor072: el siguiente bloque debe establecer tránsito local hacia destino auténtico y unificar su contexto con recursos extendidos/aceptación antes de conectar escena/servicios. No inferir llegada aS0 desde la altura o desde un plano remoto, ni reusar vistasorbitales después de cambiar el dueño. La superficie histórica no se exporta como continuación viva tras aterrizar en otro anchor: resolver guardado completo sin adulterar recetas existentes.

Oráculo original1.6.11 independiente:36casos/79200ticks/14fases,10455ticks navegables y11177en emergencia.6recorridos sobre fixturesApp24–29 excavados,42replays y rechazos transaccionales;CPU64/ASanUBSan/CPUi686 y regresión072. Sin claims de escenaApp, supervivencia completa, FX, nueva entrega jugable o hardware. Corpus histórico de acceso1.6.7 podado: NOT_RUN, no regenerarlo con1.6.11; catálogo048 también sigue ausente. Fuentes073/Appsrc066/bin048/jugable058 distinguidos; estimación~50%(45–55%) mantenida hasta integraciónjugable.
