# Audio de expedición084 — contrato acotado

El host opt-in `--journey-*` conecta un dispositivo SDL estéreo F32 a22050Hz. No cambia Journey, controlador, escena, persistencia, física ni autoridad de recursos. No comparte el dispositivo/mixer deApp habitual: son entradas excluyentes del ejecutable.

## Fuentes e integración

-18timbres del original1.6.11 y cama `turbine`: capas originales exportadas una vez mediante `tools/export-journey-audio84.mjs`. El exportador se niega a sobrescribir el corpus. `reference/journey-audio-084/manifest.json` fija original y PCM independiente; no es audio producido por el código C++ que se prueba. JavaScript sólo se usa como herramienta de desarrollo, nunca runtime del juego.
- `journey_audio_data.hpp` conserva las capas; `journey_audio.hpp` reutiliza el sintetizador nativo de golpes y sintetiza la turbina con el algoritmo original. Banco precalentado antes de abrir SDL.
- Observador de fases/umbrales reales: rampa/escotilla/pasos de acceso, dos encendidos, tren, contacto de patines, captura/atraque/salida y servicio del astillero. Reserva con histéresis25/28 y emergencia. Generación/carga/foco/pausa rearman sin reproducir eventos históricos. No se infieren efectos desde dibujo ni se consume RNG del mundo.
- Dos turbinas independientes con ganancia/pan/pitch de referencia; offset derecho.439s, menor ganancia orbital. Heartbeat.18s: si se bloquea el hilo principal, el callback suelta las camas hasta silencio; pausa/foco/modal limpian inmediatamente.
- Resultado `Saved` sólo después del resultado del repositorio: aviso de éxito. `Reloaded`, intercambio/servicio y rechazo/error tienen señales diferenciadas. `PublishedUncertain` NO suena como éxito; no se anuncia checkpoint si no se ha hecho.

## Memoria y tiempo real

16voces fijas,2camas, contadores acotados por enumeración de18cues; sin asignación/síntesis/IO/locks deSDL desde el callback. Mezcla interpolada estéreo, salida limitada[-1,1]. El hilo principal toma el lock de dispositivo para cambios; el observador y sus cadenas se ejecutan fuera del lock. Destrucción cierra el dispositivo antes de liberar mixer. No dispositivo o error de apertura no impiden juego ni guardado.

Ganancias originales de familia/master leídas de `settings.txt` si existe, SIN crear carpetas/reescribir configuración. Silencio local de sesión con `M`, `R3` o clic en `AUDIO`; arrastrar desde el botón no propaga acciones al mundo. `--journey-silent`, `--journey-no-audio`, `--journey-volume 0..100`. Silencio/volumen local NO se guardan en partida/config.

## Límites

Esto NO certifica paridad total del soundscape: sin viento/ambiente/meteorología/música/fauna/EVA libre/minería de superficie en Journey, sin reverb ni automatización WebAudio; el bus nativo tiene interpolación, limitación y tiempos propios. No añade permisos de acción. No se han probado altavoces, DAC, mando físico ni Atom/GMA950; dummy sólo verifica callback/vida útil y PCM, Mesa sólo GL. Tampoco nuevas rutas, retorno estación→planeta, Native30, autosave ni slots normales.

QA elegida: oráculo PCM original y observador real CPU, regresión SDL082 completa, teclado/ratón/mando virtual, callbackSDLdummy/foco/pausa/mute/lease/feedback/transiciones/no-device, i686 y ASan/UBSan64/32 con LSanCPU separado; App dualCLI y controles habituales afectados. Pruebas históricas no se alteran ni se regeneran corpus ausentes.
