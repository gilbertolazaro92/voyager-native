# Música ambiental137 — contrato134

## Unidad e integración

`journey_music.hpp` reproduce diez perfiles de bioma más CAVE, selección de instrumentos, escalas, raíz/densidad, pasos de0.72s/8porcompás, resiembraFNV por clave semilla:tema:compás, primera nota tras0.08s y goteos4.8–10.6s. RNG privado, independiente del mundo y de efectos. `journey_music_synth.hpp` genera siete timbres en el dispositivo existente de JourneyAudio; no necesita archivos de audio, JavaScript, navegador ni un segundo dispositivo.

`journey_music_theme.hpp` observa SOLO estado autorizado: superficieFlight oReturn ya llegado, EVA libre/noórbita, profundidad≤14 fuera de cueva; dominante al umbral0.25 del blend de ocho tiles, orden estable de empates. CAVE exige pecho bajo crust original, aire actual y una celda vecina3×3 que el ruido original identifica como caverna natural. Un pozo excavado sin caverna natural no da músicaCAVE; no confundir superficie actual perforada con crust retenida. Semilla del cuerpo=World.seed en las recetas actuales. Sin cambios a generación/kernel/ecología ni guardados.

Órbita, tránsito, llegada y estación normalS0/interiores salen antes de consultar mundo. No se abre fortaleza/F0. Vuelo histórico sin ground usa habitat/crust existente; Return lee superficie y recursos actuales, nunca copia histórica. Sin viajes/recursos nuevos.

## Reproducción, límites y diferencias declaradas

- Canal existente `levels[1]` música, multiplicado por master/levels[0], sin reutilizar volumen de máquinas/foley. Nivel0/dispositivo ausente no genera notas; falloSDL no impide jugar/guardar.
- Fundido lineal de0 a0.16 en3s; cambio detema/semilla retira el anterior en3s, manteniendo sólo sus colas, sin secuenciar notas nuevas. Salida de zona sin tema:0.18s+0.08s de retiro. Rampas interrumpidas parten de su valor actual.
- Pausa, foco perdido, mute, cierre, panel/libro, releaseRequired y cambio de generación cancelan inmediatamente colas musicales, como el bus nativo ya hacía con el mundo. Reanudar/reload inicia lane fresca; no reproduce historia guardada. Lease0.18s del Host también retira música si éste deja de enviar ticks. Dibujar nunca refresca lease ni cambia secuencia/modelo.
- Reloj de muestras22050Hz, no dt/clocksimulador; no ráfagas de notas atrasadas tras suspensión. Tablas se construyen antes de abrirSDL; callbacks usan memoria fija,48voces y4lanes. Exceso descarta sólo sonido; identidadserial impide que una voz vieja use el gain de una lane reemplazada. Sin acceso disco/red/alloc en muestreo o resiembra.
- Siete timbres: flute(sine+triangle), strings(doble saw detunado), marimba(doble sine), percussion(triangle con caída), crystal(doble sine), drip(sine descendente) y pad(saw+triangle). Envolventes/timing/frecuencias/detunes/filtros de perfiles originales. Wavetables1024/mips con armónicos acotados y filtrosbiquad nativos; NO PCM idéntico al motorWebAudio, ni prueba de calidad auditiva/hardware. La mezcla final se limita a[-1,1].
- Coste/latencia/FPS reales enAtom/GMA950 no medidos. Estado sólo de presentación, no campos Native/Journey/State nuevos; el callback no retiene punteros al mundo.

## Comparación y QA proporcional

`tools/oracle-music134.cjs` ejecuta el módulo original137 sin modificar con espíasWebAudio/timers; ejecuta playBeatVERBATIM con sink de notas. Selección usa lampArea y expresiónsoundscapeVERBATIM, métodos originalesPlanet naturalCaveAt/biomeBlendAt. Fuentes originales enmusic137-source134, SHA cotejado contra inventario126; snippets pierden sólo export paraVM. Corpus nuevo:1792notas/44claves,9trazasgain,2352celdasnaturales,3840selecciones. Regeneración nueva debe ser byteexacta; no sustituye PCM de navegador.

CPU: notas/instrumentos/pitch/duración/amplitud exactos dentro1e-10Hz, cruces decompás/fundidos/empates/semilla0/uintmax, cuevas versus túneles/puertas, sietePCM finitos/acotados, silencio final, lease, clear, saturación y ceroalloc a tema estable y cambiante. SDLdummy/GL1.4: Hostreal en superficie/cueva natural/pozo excavado/Returnpagado con seis mejoras reales, S0normal/órbita/tránsito/interior, canal0/no-device; tecladoM/ratón/R3virtual, pausa/foco/panel, redraw/resize, F5/UIreload/nuevoHost y archivos/recursos/RNG intactos ante callback. Fixturescave/pozo son posiciones explícitas de prueba, no recorrido físico desde la nave. Return sí recorre embarque/estación/compras/regreso/desembarque reales usando fixture133 sin modificar.

Regresiones84(CPUPCM/eventos/SDLruta082/dispositivo fallido), libro114 y viaje118, sin relajar comparaciones históricas. Humo arranca/carga/F5/reanuda. Cambios privados de audio, noApp/Strata/economía/formatos: no dispara matrizcompleta por rutina. Resultados finales y No probado en el único cierre `cierres/RONDA-134.md`; no nuevo jugable/ZIP/subidaDrive.
