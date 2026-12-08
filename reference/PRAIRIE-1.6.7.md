# Fauna terrestre de pradera — ronda031 / 0.31.0

## Subconjunto trasladado

🟢🔵 Familia terrestre: dos trípodes adultos y una cría, apoyos/andar/pastoreo, espera de rezagados, interés y protección ante EVA, alarma/huida ante jet, cierre por lluvia y rechazo de suelo excavado. Arte original, patas/pezuñas/cabeza/bocado y cría a escala. Selección determinista de **territorios primarios** de jardín sobre el planeta virgen; pausa y exclusión por distancia/nave como en el original. Ningún animal edita terreno, consume vegetación/fibra ni produce botín.

🟢🔵 Selector de planeta de prueba: normal/jardín/desierto/yermo/abrasado/helado/regolito; semilla completa uint32 por teclado, retroceso, aleatoria, predeterminada, confirmar/cancelar. Sólo afecta a Nueva partida. CLI `--planet-type` y `--planet-seed`; preferencias `planetType` y `planetSeed`. No es galaxia ni viaje.

🔴 Aves, posaderos, patrullas jugables, disparo y claros compactos de reserva (`pocketMeadow/settle`) pendientes. No se garantiza un grupo en todo jardín: se mantienen las restricciones geológicas del original, no se aplana el planeta ni se planta un claro artificial. Ejemplos primarios de256columnas: semillas27,31,35,40,43,52,54. Semilla27: centro tx177, x2840px. En planetas normales o estériles no se crean grupos.

## Autoridad y comparación independiente

Fuentes intactas en `reference/original-1.6.7/src/game/`: `prairie_sites.js`, `prairie_life.js`, `meadow_herd.js`, `prairie_art.js`, `field_combat.js` y dependencias de generación. SHA256 exactos en `reference/prairie-1.6.7/report.json`.

`tools/export_prairie.cjs` ejecuta fuentes originales en VM sólo durante desarrollo. Expone `groupAt/tripod` sin cambiar sus cuerpos; extrae `firstWall` literalmente y sustituye las dependencias ajenas de noche/librea por stubs explícitos. El PRNG del constructor consume también las dos fases de aves originales antes del reloj del grupo aunque aquí las aves no se implementen.

Oráculo:119planetas (7recetas, uint32 extremos, anchuras256/512/704 y base320),10territorios primarios;12escenarios/19200pasos con pausas de interés, lluvia en límites.02/.14, jet en.04, costura, desniveles, minería y estímulos opcionales de disparo/patrulla;3000segmentos de visibilidad. Se comparan estados discretos y PRNG exactos, continuos con tolerancia2e-7;512poses/6291456píxeles RGBA exactos. La integración jugable no activa disparo ni robots. Reexportación idéntica de los5archivos de corpus.

CPU32/64:35661944comprobaciones por arquitectura. GL1.4 real bajo Mesa/Xvfb:512poses sobre fondo opaco, errorRGB máximo0;530cuadros totales y3012comprobaciones por arquitectura, continuidad2400pasos con recargas repetidas, transacciones inválidas, formatos históricos, selector, modales, minería, calidades/resoluciones/zoom. SDL reali686: selector/teclado/configuración, familia activa, pausa, reinicio de proceso v13 y EVA/jet. ASan/UBSan64CPU y los3012checks del juegoGL:PASS (fugas desactivadas sólo en GL por bibliotecas de plataforma). Tras interrumpirse la recompilación ampliada conO1/debug por `cc1plus Killed`, se reconstruyó conO0/g0 y límite de memoria del compilador; la ejecución final completa pasó. Registro `qa/prairie-sanitizer-final31.log`.

No es equivalencia general de Canvas a coordenadas subpíxel ni evaluación de FPS en Atom/GMA950. La prueba RGBA usa coordenadas enteras, como el dibujo integrado. La batería enfocada `tools/check-prairie.sh` pasa15CPU+12GL por arquitectura y13interactivasSDL; no se afirma ejecución completa del arnés histórico.

## Guardado nativo13

`PRAIRIE13 enabled count` después de `RELIEF12` y antes de `META2`. Un registro por territorio con tx, reloj/cierre/interés; si hay rutina iniciada se conserva todo su PRNG, meta, espera, plazos, rastreo, miedo/retirada/recuperación y centinela opcional. Cada animal guarda desplazamiento/posición/dirección, fase/marcha, cabeza/andar, ocultación/modo/tarea, pastoreo/bocado y reloj de mandíbula opcional. Adulto/cría/lado y geología del sitio se regeneran, no se confían al archivo.

El lector reconstruye los territorios desde la identidad y el aterrizaje virgen. Rechaza cantidades/IDs ajenos, NaN/inf, estados desconocidos, límites imposibles y direcciones fraccionarias; el checksum cubre todo. La carga aplica la continuación sólo tras validar el resto del planeta. No hay avance fuera de línea. Activación/dibujo se recalculan al reanudar. El clima se sigue reiniciando al cargar, como antes; la familia conserva su estado y responde después al nuevo parte.

Formatos1–12: ausencia de fauna preservada incluso al volver a guardar en13 (`PRAIRIE13 0 0`). No se insertan animales retroactivamente en jardines históricos. 0.30 y anteriores no leen13; conservar copia para volver atrás. No se altera el contrato de importación web ni se emula fauna no implementada.

## Coste y recuperación

Máximo4grupos/12animales por las reglas originales, sólo grupos activos se simulan. Polígonos por scanline y líneas Bresenham enviados al batch de rectángulos fijo GL1.4; buffers de geometría pequeños en pila, sin atlas nuevo, textura por pose, FBO, shader o raster de sprite por cuadro. Los relojes/PRNG de fauna no comparten azar con clima, botín ni efectos.

El corpus generado se incluye en el respaldo de la ronda y se retira del workspace tras verificarlo. Para regenerar: `npm ci --ignore-scripts --no-audit --no-fund`, `node --experimental-vm-modules tools/export_prairie.cjs`; retirar después `node_modules`. Compilar/jugar no requiere Node ni los corpus. Véase `WORKSPACE.md`.
