#137 — cierre de transitorios: llegada de materiales y altura del cielo

## Frontera

Fuentes0.137.0, guía1.7.37 PARCIAL. Se completan dos consumidores efímeros del Host que comparten la frontera de paso real/render puro. No se modifican State/Journey/Controller/App, economía, recursos, codecs ni autoridad de entrada. Estaciones normales/S0 siguen incluidas; fortalezas/oleadas/F0 y asociados continúan aplazados. No nuevoZIP/Drive/jugable.

### Materiales al saco

`JourneyMaterialFX::step` conserva la compactación estable y devuelve cuántos flyers alcanzaron inclusive .42s en ese paso. `observe` devuelve ese recibo sólo tras feedback terrestre aplicado, generación vigente y secuencia aún no consumida. La animación avanza también en el fotograma de nacimiento, según el original. No se deduce una llegada a partir de inventario, stock, historial de tiles o del dibujo.

Host consume el resultado inmediatamente DESPUÉS de sincronizar el gate de audio: por cada llegada pide tono880Hz, .04s, triángulo, .12, world/familia7. Sin cola pendiente, IO, aleatoriedad de mundo ni callback nuevo. Foco/pausa/panel/mute/sin dispositivo/canal7=0 impiden emitir; no se guardan recibos para reproducirlos al reanudar. Un flyer retenido durante pausa puede completar legítimamente después. Recarga/fallo cancelan transitorios sin fingir que llegaron; una expulsión por límite24 tampoco llega. Full-bag planta y socavado sin premio conservan feedback cosmético original, no acreditan material ganado. Tala manual no crea flyer nuevo.

Capacidad anterior:24flyers/8tonos. Si llegan muchos en un paso se admiten como máximo24comandos, manteniendo memoria fija; el mezclador puede reemplazar voces cosméticas viejas, nunca datos de la partida. `arrived` cuenta expiraciones visuales y `materialTones` admisiones del mezclador, no muestras audibles ni paridadPCMWebAudio. Render y callback por sí solos nunca completan un flyer.

### Altura suavizada

`JourneySkyAltitude` inicializa/restaura como el original: aboard o mooredWreck → altitude; EVA →0. En cada paso físico nuevo aplica `skyAlt += (target − skyAlt) * (1 − exp(−3.5dt))`, target=aboard?altitude:0. Host entrega dt del paso aceptado; el reloj actual de la nave prueba que hubo avance físico, evitando suavizar por resultados Applied de sólo contexto/primaria, comandos, save o redraw. Nunca usa el tiempo fuera de foco como presupuesto de recuperación.

La identidad es semilla del mundo + faseFlight/Return; el paso por no-superficie y la recarga/fallo invalidan la vinculación. NO es la generación de entrada: ésta cambia al pausar/enfocar y no debe provocar saltos de cielo. Constructor vincula la postura previa al primer tick. Una consulta antes de vincular usa fallback puro equivalente al resetoriginal. El valor no se serializa; recargar a mitad de interpolación recompone la altura del estado físico guardado.

Sol, cuerpos padre/lunas y nubesGL reciben el MISMO valor suavizado. La cámara, terreno, física, spaceBlend y reloj ambientales no cambian. Se conserva la omisión del cielo con spaceBlend1 y demás reglas heredadas. Dos escalares de diagnóstico en los renderizadores permiten comprobar el dato efectivamente consumido; no nueva caché ni crecimiento de memoria.

## Comparación y QA

`tools/oracle-feedback137.cjs` ejecuta updateFlyers y expresiones de inicialización/suavizado VERBATIM desde SceneGame1.7.37, con import original stepBlockBursts. Reutiliza subset130 inmutable, hashes cotejados con inventario126; no copia otra fuente original ni ejecutaJS jugando. Corpus nuevo:120casos de vida/múltiples llegadas y784estados de altura, regen a destino nuevo y comparación completa de bytes. No carga SceneGame completo ni afirma paridad global.

CPU contrasta expiración inclusive/recuento/tonos, altura original, overflow/cancelación/dedup/reload, reloj testigo, consultas puras y ceroalloc estable. Escena real compara archivo completo observando/no observando el feedback. RegresionesCPU130/133/136 conservadas sin modificar tests históricos.

SDL/OpenGL1.4 real Mesa/Xvfb con SDLdummy prueba mineríaC, planta con bolsa llena por ratón, minería por RBvirtual, socavado con último hueco/regreso pagado, pausa/foco/panel/resize asentado/mute/canal7=0/sin dispositivo, cancelación midarc, F5/UIreload/newHost. Vuelo y descenso físicos por teclado comprueban cada incremento de altura y sus consumidoresGL, pausa sin salto, reload y desembarco normal/Return. Regresiones directasGL132/131/130 y tala129, audio84/libro114/viaje118; humo arranca/carga/F5/recarga de minería y vuelo. Conteos de píxeles no miden avance del port.

No probado: Appcompleto/matrizglobal/i686/sanitizadores/AtomGMA950/FPS/audio o mando físicos/PCMWebAudio idéntico/importaciónWeb137/paridadCanvasglobal/interiores/perfilesK-A. Otras diferencias de vuelo/control/Alondra y servicios no se declaran migradas por este cierre.
