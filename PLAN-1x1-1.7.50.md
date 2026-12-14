# Histórico1750 — plan activo trasladado a PLAN-1x1-1.7.56.md en204

Este archivo conserva las decisiones y el historial anteriores; no se eliminan originales ni pendientes al actualizar la guía. La adopción1756 es parcial, con el comportamiento nativo203 preservado.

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

# Ronda201 — Selene jugable y entrega64 explícita

Consumidor real de field::placeSelene050 en su luna HOME/G00: sitio determinista en base natural, veta13/faceta extraíble, descubrimiento245x178 y consola21x19 con apoyo real, consumo de1cristal actual sólo al activar. Lectura estable posterior sin premio; veta agotada exige importar. Native42 sella anclas/progreso y envuelve31–41; normaliza sólo cristal intacto a su overlay previo para serializar dentro, restaura Selene después overlays antes broken. No retrofit ni mundo nivel nuevo. Integración State/SaveMeta/Tool/SurfaceFlight/Return, recepción de consumo único y archivo conjunto, reservasN01, arte de módulos/plataforma/consola/cristal y ayuda con rumbo envuelto. Found y tonos de interacción confirmados/deduplicados (audio/arte adaptados, no réplica Web exacta). Pruebas focales completas por economía y guardado, oráculo SeleneSite/Ship sin cambios, baseline200 y viajes/S0/Return/IO/OOM/SDL. Cierre único201; después compilar Linux x86_64 por petición explícita y ZIP nuevo con demo aislada, arranque extraído y hashes/ABI. Sin subidaDrive ni paquete32. Siguiente: contenido ordinario de Sol/superficie pendiente, no optimización ni fortalezas/oleadas/F0.

## Historial previo (no lista vigente de pendientes)

# Ronda200 — red de rastros entre emplazamientos reales

Unidad200: `field_notes`1750 sobre anclas nativas ya existentes; red determinista por ID, centro B03 preferido o galería/puesto próximo al acceso, enlaces envueltos por el horizonte y pistas según tipo de destino. ParteL07, placaD12 y repetidorB03 consumidos por controles reales. Lectura durable por fuente, sin marcar el objetivo ni recursos. Native41 explícito y bounded, no retrofit, conserva parte histórico199 sin red. Integración SaveMeta/State/capture/Journey/Return y guardas de topología. Original1750 independiente, frozen199, fallos de asignación/corrupción, viajesS0/Return, SDL/F5/recarga y regresión consola182; resultados sólo cierre200. Contenido primero, no optimización/huellas/UIgeneral. Siguiente: Selene y dependencias ordinarias aún no completas; no introducir fortalezas/oleadas/F0. Sin nuevo paquete/Drive ni promesa hardware/paridadWeb.

## Historial previo (no lista vigente de pendientes)

# Voyager Native — fuentes0.199.0 / base1.7.50 parcial

**Contenido primero.** Bloque B‑03 ampliado: aviso de Alondra al aproximarse una nevada (20 s, sólo receptor en línea y mundo visible bajo), cerrojo por ciclo que persiste al guardar, meteorología también durante vuelo bajo, tarjeta física L‑07 en el laboratorio asociado y parte de campo con rumbo este/oeste y pista del cable azul. Mensajes de descubrimiento, recuperación, montaje y consulta; tonos de interacción490/760Hz, cable visible y sensor sujeto al traje al transportarlo. Sin objeto portátil, premio ni consumo de stock.

**Partidas:** Native40 explícito envuelve31–38 sin anidar39 y guarda el cerrojo. Native39 se conserva literal hasta una interacción B‑03 explícita; no se añade B‑03 a mundos que no lo tenían. Guardar no conserva abierto el parte (modal efímero independiente de cofre y biblioteca). Un binario anterior199 no lee40. No se promete continuidad exacta de partículas/RNG del cielo.

**Alcance:** controles reales E/X/B, ratón, pausa/foco, F5/recarga; versiones de escritorio adaptadas, no réplica Web. QA reproducible: `tools/check-beacon199.py` oracle/native/i686/sanitizers/sdl/smoke, baseline independiente198, original1750 inmutable. Resultados certificados exclusivamente por `cierres/RONDA-199.md` cuando exista. No probado: EM250/Voidmusl/FPS/audio o mando físicos, SDL32/sanitizado ni campaña completa Sol/Selene/Web. Fortalezas/oleadas/F0 aplazadas; S0 ordinaria y acceso experimental conservados. UI general pausada.

**Último jugable entregado:196 i686** (no incluye197–199); sin paquete, subidaDrive ni respaldo rutinario199.

## Historial anterior

#198 — B‑03 físico en nuevas superficies heladas ampliadas

Integración de contenido prioritario: generación sólo fresh perfilado frozen ampliado, sensor enterrado→recuperado→montado, receptor por mundo sin ítem portátil, reservas/apoyos y meteorología local persistente Native39. Sin retrofit histórico ni paridad global fieldLayout/Sol/Selene. Pendiente B03: aviso global nieve y rumbo L07. Matriz completa64/i686/ASanUBSan/oráculo original1750/baseline197/IO/OOM/CAS/viajes/revisitas/S0/SDLminería-E-mando virtual-foco-pausa-F5-recarga-salida. Autoridad resultados: cierre único198 cuando exista. Sin ZIP/Drive rutinarios; último jugable196 conservado. Fortalezas/oleadas/F0 aplazadas, interfaz general pausada, accesibilidad descartada. Optimizar después.

## Historial previo

#197 — contenido jugable: anfitrionesL07/D12 en primeras visitasG00

Prioridad explícita posterior196: contenido antes de optimización. Selección original1750 sponsors→canHost→fallbacklab/dome sobre reservas nativas inmutables de ancho base; excluir fortalezas y no introducirfieldLayoutWeb/Selene. Integrar en creación realFreshOrigin/primer destino, no sólo consulta. Sellar VESTIGES31rev2 sóloG00nuevo y conservarrev1literal enpartidas. Baseline196independiente+CPU64/i686/san+oráculoJSsobre reservasnativas+OOM/IO/CAS/corrupción+viajes/revisitasS0+HostGLconentradaF5reloadsalida yregresióncontroles. Sin nuevojugable197. Entrega196i686yaDriveverificada no repetir. Pendientes siguientes: demás contenido ordinario y Sol/especiales autorizados; no optimizar por rutina ni anunciar totalidad.

## Planes anteriores — históricos

#196 — contadorFPS presentado, HUD sin solapamientos

Implementar medidor efímero de cadencia real deSwapWindow, no ticks de simulación: refresco0.5s, decimal<10, esperaFPS-- y reinicio de foco/minimización. Placa lógica204,4,72,12 en hueco superiorcentral; reservar antes de avisos/cobertura, ocultar con paneles. Clásico conserva su espacio existente yF2 con formato común acotado. Mantener main/propietarios/guardados literales195 y no añadir consultasGPU/esperas/IO. QA reloj64/i686/san, reserva de todos los obstáculos y avisos,264RGBAcontra195 fuera deplaca,320/640/960/odd/HiDPI, bucleSDL/Swap real, foco y182literal/humoF5reload. No se cambia otraUI ni se promete soluciónFPS. Próximo: costes medidos del frame principal y validación físicaEM250.

#195 — alfaCPU exacto; recorteGL alternativo rechazado

Lote seguro195: probar scissor con nearest/alpha/rotaciones y bordes físicos enteros; al detectar diferencias, retirar por completo el candidato de runtime y mantener planos194. Integrar alternativaCPU acotada: camino identidad sin redondeo, LUT256 para fundido uniforme y cálculo de color sólo tras descarte. No omitir alpha0 ni alterar currentColor. Comparación194 literal deHost y helpers, resizeHost real incluyendo641/1366,264frames por renderer llvmpipe/softpipe; CPU64/i686/san,5paresalternados y regresión182/carga/F5/reload. Sin promesa deFPSglobal: ahorroCPU aislado no certifica frame ni EM250. Siguiente: costes medidos del frame principal manteniendo calidad; interfaz sigue pausada.

#194 — terreno agrupado y respaldo operativo

Continuar rendimiento (interfaz pausada): agrupar XY/UV del terreno en128quads fijos, flush antes de cambiar atlas, mantener geometría/UV/cache/modelos literales y ahorrar modulación blanca. QA exacta contra193: superficies/fases, fracciones, costuras, profundidad, edición, modos de textura, evicción y estadosGL heredados; carga/guardado/reanudación en regresión. Medir medianas alternadas, no equiparar menos llamadas a más FPS físicos. Limpieza respaldada y cotejada en Drive antes de borrar; dependencias históricas de pruebas se conservan. Último jugable193, no distribución194 automática.

# Prioridad vigente193 — rendimiento, interfaz pausada

Orden posterior del usuario: resolver el rendimiento del juego principal169 en EM250 (<10FPS); no limitarse al análisis.193 optimiza envío y rasterizado de rectángulos sin bajar resolución/arte ni cambiar dueños o partidas. QA: diferenciales RGBA exactos, microcasos GL de alpha/fracciones/capacidad/estados, fases actuales y carga–guardado–reanudación. La medición local sirve para verificar la optimización, NO para afirmar FPS físicos; comprobar en Atom/GMA950 antes de dar por resuelto el reporte. No continuar interfaz ni accesibilidad ni eliminar acceso experimental. Cierre ligero, sin distribución rutinaria.

## Plan de integración anterior — interfaz pausada

# Plan vigente del port PC — referencia1.7.50

## Base y estado

- Fuentes0.192.0, guía1.7.50 **parcial**. Base anterior137 e implementación heredada614 preservadas. Histórico de bloques hasta144: `PLAN-1x1-1.7.37.md`, cierres y contratos individuales; no reescribirlos como si usaran1750.
- Procedencia, inventario755archivos/delta137 y reconstrucción exacta: `reference/BASE-MIGRATION-1750-145.md` y `reference/BASE-1750-DELTA-145.json`. Adopción145 no equivale a integrar los cambios funcionales1750.
- Orden expresa mantenida: **fortalezas, oleadas y F0 aplazadas**. No portar combate, cofres, guarnición, silueta orbital, reentrada, bancos de pruebas o bootstrap de esas ramas aunque estén corregidos en1750. S0 ordinaria sí permanece incluida.

## Siguiente implementación normal

1. **ORBE: oro→CR1:1, integrado146.** Tabla autoritativa de siete materiales y descripciónES/EN originales1750, cotizaciónUI con Oro, selectorUNO/TODOS efímero al comando existente y adenda nativa del cuaderno sin reescribir traducciones137. Pago libre/favoritos/bodega/saldo seguro/orden ascendente/retorno sin formato nuevo. Validación final en `cierres/RONDA-146.md` con matriz completa y contrato `reference/GOLD-146.md`. No recontar este bloque como avance nuevo.
2. **Perfiles151, carta152 y primer cruce153 integrados parcialmente.** Journey8 publica débitoRI01 y llegada completa atómica, mundos por estrella/cuerpo y retorno, superficie y viajes naturales remotos. 154 añade traspaso legítimo a S0 remotas, servicios pagados/salida y memoria regional inerte con Journey9; un único recibo actual conserva todos los recursos y serial del molino. NO es campaña completa: siguientes horizontes/retornos galácticos, sin fingirlos con cambio de escenario. S0 original preservada. Matriz por estado compartido; cierres153/154 para pruebas realmente ejecutadas.
3. **ComprasORBE integradas147 y otras diferencias normales.** Dos mostradores:TX20/10CR con recibo por apertura y metalesCu1/1CR,Fe1/2CR. Cotización/espacio/favoritos/bodega/pagoatómico/guardado/retorno sin formato nuevo; cierre147 acredita matriz económica. No recontar compras ni oro146. Revisar archivos mixtos por comportamiento, no copiarlos enteros. Conservar terreno/economía/capacidades efectivamente jugadas y los contratos previos. CuadernoEVA143, carta144 y paneles142 ya están integrados: no recontarlos como avances nuevos.
4. **Unificación final de acceso, propuesta.** Integrar todas las funciones de Expediciones en Nueva partida/Continuar/Cargar antes de retirar el botón experimental separado. Confirmar el diseño final con el usuario y verificar acceso/importación a partidas existentes. No se retira ahora ni se elimina funcionalidad; fortalezas no son requisito para unificar el port autorizado sin ellas.

## Criterios de trabajo

Ritmo alto con bloques coherentes y verificables. Plan nuevo ANTES de producto. QA enfocadaCPU/SDL+humo en presentación/referencia; completa si toca dueños compartidos/guardado/economía o si el usuario pide hito. Un cierre≤15líneas por ronda mediante tools/round_close.py, commit/tag nuevos. Sin amendar/reetiquetar ni restaurar históricos para aparentar archivos presentes. Sin informes/recibos/manifiestos/TARQA auxiliares de cierre; conservar sólo logs de diagnóstico locales.

No jugable/ZIP/subidaDrive por rutina. Última distribución correctiva solicitada169 (i686); las fuentes170 no implican nueva entrega. Limpieza169 completada; no repetirla al implementar. Original137, delta1750, Git, partidas, QA y entregas necesarias preservados; operativos externos fueraZIP/Drive.

ObjetivoLinuxi686/SDL2/OpenGL1.4/AtomN270/2GB/GMA950, sin afirmar rendimiento por Mesa/Xvfb; ni navegador/JSruntime/shadersFBO/multijugador/táctil. No equivalencia de partidasWeb ni paridad global por actualizar el número de referencia. Última estimación orientativa del alcance previo~70%(65–75%)/14–22rondas: revisar por familias contra1750 sólo autorizado, sin cuenta atrás por rondas o archivos.

##148 — paneles de ingeniería (presentación privada)
RC-08: mezclas exactas libres/capacidad después de débito sin tirar RNG; astillero: coste/recursos/ubicación pieza; Sistemas: cotización actual/razones/avisos ESEN1750. Sin dueños/pagos/formato nuevos. QA enfocada CPU+SDL/humo, único cierre148. No recontar compras147, oro146, cuaderno143/carta144 ni paneles142. Campaña interestelar y perfiles completos siguen pendientes; fortalezas/oleadas/F0 aplazadas.

##149 — navegación orbital local (interfaz privada)
Carta de órbita física Flight/Returnllegado: snapshotinmutable/época0/órbitas+planetas+lunas+S0, selección PC y ofertas previas BodyPlan/BeginTransit/Deferred, sin autoridad nueva ni recetas/perfiles alterados. Natural conserva confirmación cancelar-default; S0 acción previa; fortalezas no viajan. QA original1750 geometría+Scene/SDL/humo carga/guarda y regresiones. Navegación interestelar y migración global de perfiles aún pendientes, no recontar149 como campaña.

##150 — ambiente acústico (consumidor privado)
Viento/seis precipitaciones desde clima real+abrigo/cabina/altitud/luna, fauna observada y chorro EVA aplicado, pasos por material original1750; reusa módulos/bancos nativos existentes enJourneyAudio. Comandos acotados, RNG sonoro no autoritativo, recibos/clock sin duplicar; puertas pausa/servicios/mapas/cargo/foco/mute/no-device y recarga sin reproducción atrasada. Sin otro dueño/simulación climática/guardado/economía. QAoriginal1750+CPU+SDLdummy/humo y regresión musical134literal; ver cierre150. No paridad acústica global: interiores/riesgo/goteos completos pendientes. Perfiles/campaña normal mantienen prioridad pendiente, no recontar150 como su avance.

##151 — perfiles iniciales con procedencia autoritativa
Gestor opt-in selecciona estrella y cuerpo de una galaxia inicial32; FreshOrigin guarda raíz/índice explícitos (CATALOG26 revisión3, receta de terreno2) sin convertir ningún Native histórico. Semilla/espectro/nombre/bandas/S0 derivados y validados; geología/ecología, presencia orbital, destinos locales, parked/archivos, S0/regreso pagado, cielo/luz y mapas consumen el mismo origen. Selector histórico y ausencia de perfil conservados; cuerposfortaleza excluidos en la modalidad nueva. NO campaña/saltos ni chartedSystem/horizontes ampliados. Matriz completa por codec/dueños, baseline byteexact tag150 y original1750 de perfiles/superficies crudas; único cierre151. No actualizar porcentaje por contar rondas ni recontar este bloque como viaje interestelar.

##152 — navegación informada, aún sin cruce interestelar
Carta de origen151 guardado (radios/ruta/puertos/primera escala) y consultaSOL diferenciadas; legacy conserva referencia0. Ficha real K/G/A/S0 + jumpQuote1750 consultiva con RI01 actual y motivos en el mismo orden, sin permiso ni débito. TX libreEVA/bodega sin favoritos; local sin sondear. Snapshot privado por apertura, consumidorScene/Host real, ningún estado/codec/owner nuevo. Oráculo1750192orígenes/24480cotizaciones y QA enfocadaCPU/SDL/humo con regresiones. Lo siguiente sigue siendo el cruce atómico multisisistema/recursos/guardado;152noesviaje ni campaña completada.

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


## Ronda160 — cuenta portable y cofres CR L-07
Native34 envuelve un Native25–33 literal con saldo entero seguro y ledgerCR por sitio;
prohíbe anidación, tamaños excesivos y remanentes mayores que la generación1750.
Sólo abrir físicamente un L07 opta por la nueva cuenta/ledger; cargar históricos no
crea dinero, cofres ni salas. La cuenta inicial viaja con el dueño actual; al primer
S0 se instala en Session, y en retornos los cobros se preparan con su recibo antes
de publicar juntos Surface/Session/frame. Mundos aparcados y Native ambiental de
retorno contienen saldo cero; revisitar conserva cofres vaciados y dinero gastado.
Materiales D12/Native33 y Journey1–9 se conservan; no hay cuenta CR en inventarios,
locker personal ni saldo regional gastable. Primera apertura de L07 congela el
combate como los cofres D12 y no exige matar al custodio, conforme al original.
QA exigida: original1750 240casosCR/29módulos, Native32/33 y Journey literales159,
capacidad/favoritas/alcance25/overflow/typed/CRC/OOM/IO/CAS/DirectorySync, cobro
inicial→viaje→S0→compra real→retorno y CR pagados→S0 remota→saltos/revisitas.
CPU64/i686AtomSSE2/ASanUBSan+LSanCPU, SDL/GL14 y humo. Sanitizador con presupuesto
ASan64MB conserva todas las aserciones; SDLsan no previsto. Resultado único en
cierres/RONDA-160.md; no atribuir PASS hasta ejecutar el cierre oficial.
Sin juego principal completo, hardware/FPS/audio/mando físicos, partidasWeb,
paridad global/diálogo/locker/fortalezas. Expediciones se mantiene, sin distribución.


## Ronda161 — canal L07/D12 y panel vacío
Adaptador del kernel guardian_gate existente a State/SurfaceFlight/ReturnFlight,
con identidad systemSeed/Gxx/body/site.id/kind original, sin vector-index ni RNG
compartido. Modal efímero congelando reloj, combate y recursos; espera normal1.6s,
neutral obligatorio y respuesta única. La UI PC no ofrece selección implícita al
Enter/A: elegir código, ratón o navegar primero; foco/pausa/guardado cercados.
Respuesta existente answer y drop son la única autoridad persistente; aceptación
reutiliza breakWatch(true), restos×3+Fe/Cu recogidos físicamente, no dinero ni
abono directo. Rechazo conserva defensa y no permite reintento tras revisitar.
Resultado normal0.9s y release; las mecánicas reduce.24/.38 se contrastan en el
oráculo, pero no se añade una preferencia de movimiento inexistente a la UI PC.
Cinco timbres1750 al mezclador existente, efectos por Result una vez; ambientes
siguen suspendidos bajo modal. CofresCR muestran VACIO primero para no truncarlo.
Matriz por dueños/recibo/economía: oráculo1750 códigos/secuencias/PCM, tag160
independiente32/33/34/Journey, regresiones160 CPU, ambos dueños y OOM/IO/CAS,
CPU64/i686/ASanUBSanLSan, SDLGL14/humo F5/reload y baselineSDL160 sin cambios.
Cierre único161 decide el resultado: no atribuir PASS antes de ejecutarlo.
Siguiente: locker/contenido ordinario aún no integrado y auditoría de accesos;
unificar sólo con diseño final confirmado, sin retirar Expediciones por sorpresa.
Sin fortalezas/oleadas/F0, nuevo codec, jugable, ZIP o Drive.

## Ronda162 — presentación audiovisual interior (sin modelo nuevo)
Seis cues1750 completan las emisiones de combate; bucle room de2s, pasos metálicos
por cruces de fase y señales de escudo/carga/impacto/estallido/caída/recibo. Cama
con lease de180ms, priming sin historia y fences de contexto, generación, foco,
pausa, modal, mute y reload. Banco69 y arrays96 con límite comprobado al precargar;
callback sin síntesis/IO ni asignaciones. UI/alarma según tablas1750 y overlay
explícito de eventos, con consumo duplicado bloqueado. La música de superficie
no sustituye al ambiente de una sala. No toca State/App/owners/serialización,
economía, recursos, RNG ni mecánica de armas/custodio. FX no promete raster global
idéntico: burstInk sí compara comandos exactos; el resto es adaptación GL1.4.
Plan y QA proporcional: `rounds/000162-interior-feedback.json`; cierre único
`cierres/RONDA-162.md`. Sin matriz completa/i686/SDLsan ni hardware/audio/FPS reales.
Siguiente: estudiar hábitat ordinario y almacenamiento por mundo antes del locker;
original exige bunk, ownerAccess y proximidad, no acceso remoto/S0 inventado.
Expediciones preservado; fortalezas/oleadas/F0 aplazados, sin distribución rutinaria.

## Ronda163 — inspección funcional de emplazamientos N-01
Consulta integrada en el panel de EVA superficial, no un módulo mecánico aislado.
`habitat_survey.hpp` adapta footprint/rango/offset1750 con precedencia exacta y
cuatro pies/HATCH; `journey_habitat_survey.hpp` consume terreno editado, suelo de
actor/iceCaps, flora no cortada, filones aún presentes y reservas nativas reales.
No invoca fieldLayout ni fabrica hábitat/puesto/baliza que no exista en el dueño.
Scene mantiene exclusivamente apertura/offset; modal sin tick de owner incluso en
neutral/foco/F5/resize. Plano encima de nave/vegetación, razón y kit libre/protegido;
PC teclado/ratón/stick, pasos16 y límites76..174, defaultcancel, pausa y reload.
El acceso sin kit es extensión CONSULTIVA explícita, no paridad con beginPlan/found
Web. No funda, consume, reserva, renombra ni abre locker; verde sólo describe este
snapshot. No serializa UI ni cambia State/Journey/Session/economía/modelo/App.
Próximo consumidor: la fundación persistente deberá revalidar el mismo footprint
en un candidato con kit libre y publicar hábitat+stock por mundo sin duplicar
recursos en viajes/Return/S0. Esa unidad sí exige matriz completa; interior/locker
después. QA163 proporcional y límites en plan/cierre163, sin distribución rutinaria.

## Ronda164 — fundación persistente (interiores después)

Fundación N-01 desde replanteo163 con pila EVA elegida y confirmación aparte;
State candidato revalida suelo/actores/reservas/stock antes de consumir1maletín.
Native35 es entorno por sistema/cuerpo, no inventario ni saldo adicional; carga
interna25..34 no recursiva, typedlayout independiente para34 y35, ausencia histórica
conservada. Captura/restauración y parking mantienen geometría+progreso, portable
carry sólo mueve recursos actuales. Initial/Return publican candidato+frame y,
en Return, prepareReturnedSurface conserva el recibo Session único. Armario
regional y part::Sources.habitation siguen fuera: no retirar sus rechazos.
Exterior nativo, crecimiento3.1s en ticks aceptados, buriedFoot y reserva de nave;
no puerta/collision/interior/nombre/claim. Consulta sin kit sigue siendo extensión
nativa de sólo lectura. Neutral de modal arma el input sin llamar owner.frame;
selección/confirmación/foco/pausa/stamps/F5/reload no pueden gastar implícitamente.
Matriz completa164 por guardado/owners/economía, con comparación JS1750, frozen163,
OOM/IO y recorridoslocal/Gxx/S0. Próximo: autoridad de interior/almacén propio por
mundo antes de abrir locker. Sin distribución ni retirada de Expediciones.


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
