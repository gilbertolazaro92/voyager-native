# Sonido de acciones existentes — ronda033 / 0.33.0

## Alcance 🟢🔵

Capa acústica original de las acciones ya jugables; no añade recursos, daño, combate, vuelo ni sistemas incompletos para producir sonidos. Sin cambios de formato: guardado nativo14. Todos los estados acústicos son transitorios y se reinician al cargar, sin reemitir eventos históricos. La ausencia de fauna de partidas antiguas sigue intacta.

### Conectado a la simulación, no al dibujo

- Trípodes: `hoof` al cambiar el escalón `floor(gait*3/TAU)`, activos, visibles y walk>.15; nivel/pitch de adulto y cría originales. Se olvida la observación de una manada dormida o al entrar en Alondra.
- Velarias: `wingsRest` al posarse y `wingsUp` al abandonar posada. Escucha cilíndrica `nearSound`: atenuación(1−d/reach)^1.25, pan limitado±.88, alcances135/185px. No se inventan cantos de aves.
- Extracción:6señales `mineSoil/Stone/Ice/Ore/Crystal/Iolite` después de una rotura real, prioridad tile/item como `mineralCue`. Denegación por capacidad con el aviso existente de2.5s; no por cada cuadro.
- Broca sobre objetivo válido: tono cuadrado620–840Hz/.03s/.05 cada acumulación estrictamente>.11s, máximo uno por paso, sin colas futuras. Usa PRNG acústico separado: no desplaza botín, física, clima ni generación. La frecuencia no pretende repetir una secuencia de Math.random del navegador.
- Tala: dos tonos cuadrados180Hz/.12s/.22 y120Hz/.16s/.18, incluso sin botín por saco lleno, como el original. Recolección explícita:520Hz/.06s/.14 triangular. Derribar por suelo excavado no repite el golpe de tala. Siembra exitosa:660Hz/.08s/.18 triangular de interfaz; fracaso→deny.
- Mochila: apertura620Hz/.06s/.18 cuadrada; cierre de usuario→packClose. Movimientos/orden→stack, favorito→mark(.76), depósito/retirada→send/receive, entrega parcial→partial, rechazo→deny. `PackUI::cue` informa del resultado real, no se deduce de un texto traducido. Cancelar colocación o seleccionar un origen no simula transferencias ni produce stack.
- Acceso terrestre: rampMove, hatchOpen, hatchSeal y bootMetal siguen cambios reales de fase, umbrales ramp.07/hatch.02 y pasos de embarque/desembarque. No motores, encendido, despegue ni sonidos de vuelo inexistente.

Se exportan21entradas del banco original; **19 tienen disparadores jugables en este bloque**. `panel` y `detent` sólo quedan preparados y contrastados, sin atribuir interfaces no trasladadas. bootMetal ya existía; se conecta a su contexto real de pasarela. Parámetros fuente en soundscape/sound_events/scene_game/pack_ops1.6.7.

## Mezcla y límites

`action_sound.hpp` conserva observación acotada de4territorios×(3trípodes+2aves), sin punteros a vectores ni dependencia de la cámara. Usa escalones int64 para los relojes grandes admitidos por guardado. `foley_audio.hpp` añade scopesworld/ui independientes de la familia de volumen. Cerrar el mundo no elimina la confirmación de interfaz; perder foco, silenciar o cargar sí libera los efectos pertinentes. En pausa no se acumulan eventos para reproducir después. Deny210ms, hoof75ms, resto28ms; interfaz sin variación de pitch, prioridad superior a pasos/precipitación. Canales existentes Vida/Campo/Nave/Interfaz y Principal/silencio respetados.

16voces PCM fijas, incluidas2reservadas al jet, más8tonos finitos. Sin síntesis, archivos, asignación dinámica o bloqueo dentro del callbackSDL; preparación de muestras fuera del bloqueo. Envolventes finitas y fade10ms; el jet conserva heartbeat para no sonar indefinidamente si se detiene la simulación. Los111122samplesfloat32 nuevos ocupan444488bytes de PCM al preparar el banco, sin nuevos assets ni texturas. No se agregan dependencias de ejecución.

**No se afirma identidad de mezcla final con WebAudio**: el port usa paneo/resampleo nativos y osciladores ideales cuadrado/triangular; no reproduce el oscilador bandlimited ni el compresor del navegador. Exactitud PCM sólo se atribuye al bancoFoley exportado, no a una grabación completa del juego ni al dispositivo físico.

## Oráculo y QA

`tools/export_action_sound.cjs` ejecuta synthFoley y funciones originales intactas `Soundscape.wildlife`, `nearSound`, `mineralCue` y `Soundscape.step` para acceso. Sólo stubs de constantesworld, grotto y yard no usados por este subconjunto; no sustituye las funciones que se comparan. Reporte/hashes de7fuentes y4corpus en `action-sound-1.6.7/report.json`. Node sólo exportador, nunca runtime.

- **321664checks CPU por arquitectura32/64**,21cues/111122samplesfloat32 **maxerror0**.2400pasos de fauna,250eventos de pezuñas/217dealas;1200pasos de acceso y144casos mineralCue. Costura cilíndrica, distancias/umbrales, grupo dormido, cabina, cambio de población y reinicios.
- Pruebas nativas: cooldown75/210ms, scopes, mute/canales, saturación y expiración sin bucles permanentes, tonos y4000pasos de reloj de broca; resultados de movimientos/favoritos/orden/capacidad. No se presenta la secuencia aleatoria del tono como identidad con Math.random original.
- **App32/64:44checks/8frames**, dispositivoSDLaudio real con driverdummy: apertura/cierre, mover/marcar/ordenar/rechazar, tala/planta/saco lleno/apoyo minado, siembra, vuelo físico con desalojo que produce wingsUp, render sin disparadores, carga silenciosa, modales/foco/mute y ciclo real de acceso. GL_ERRORS=0.
- SDL i686/xdotool:4acciones de vegetación/herramienta, señales realmente admitidas por el mezclador y4reinicios entre procesos **sin reemitir sonidos**. `qa/action-sound-interactive33.log`. El dummy confirma callback/admisión, no es una escucha humana.
- **17CPU+14GL por arquitectura y15SDL32**, batería enfocada `sh tools/check-action-sound.sh`: fauna031/032, relieves/faros/huellas/clima/ecología/siembra/bodega/acceso/resolución/EVA preservados. Sin warnings. `qa/targeted33.log`.
- ASan/UBSan64CPU+App PASS; leak-checkCPU activo y App off por driversMesa/SDL. Compilación O0/g0 limitada a1.2GB virtuales, runtime sin ese límiteASan. Ejecución sin dispositivo de audio32/64 PASS: jugabilidad no depende del sonido.
-68src/assets sin cambios respecto032;5src modificados y2headers nuevos.229fuentes originales byteidénticas. `qa/protected33.json`.

## Fuera de alcance 🔴

Cantos nuevos, audio de sistemas no jugables, combate/patrullas, pocketMeadow/settle, líquidos/goteo de grutas no portadas, vuelo/galaxia, supervivencia/recuperación, interfaz completa y equivalencia del mezcladorWebAudio. No se marca completo todo audio ni fauna. Sin benchmark nuevo en AtomN270/GMA950 físico; la confirmación histórica del usuario se refiere a otra versión, no certifica033.
