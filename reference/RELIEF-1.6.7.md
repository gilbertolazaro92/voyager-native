# Relieves naturales comunes — ronda030

Autoridad: `original-1.6.7/src/game/cave_relief.js`, `cave_relief_art.js`, `grotto_drip.js` (`grottoEyes`/`seesStone`), `headlamp.js`, `land_ink.js`, `eva_model.js`, `world.js`, `util.js`. SHA256 originales en `relief-1.6.7/report.json`.

## Traslado

`src/cave_relief.hpp`: dos pasadas de prioridad por contorno/fondo con32bandejas, hash JS firmado, cobertura por siete pasos ortogonales sin cruzar roca, orden original de apoyos y anclas dobles. Mapa exclusivamente `World.original`, corte por perfil virgen `crust`. Se almacena sólo el resultado disperso por columnas; no se censa el planeta por cuadro. Roca huésped estricta1–8: no reinterpretar minerales10+ como soporte, siguiendo la autoridad.

Seis pieles por bioma/orientación: blades/teeth/rime/basalt/sandfold/schist. `tools/export_relief.cjs` ejecuta el arte original;480 estampas y720 mitades de16×16 (184320píxeles útiles) se empaquetan en atlas512². Recursos en `assets/relief.rgba.gz`; original capturado en `reference/relief-1.6.7/atlas.gz`. Datos RGBA sin premultiplicar, filtro nearest y source-over GL fijo. El runtime no ejecuta JavaScript ni genera estampas.

Visor sólo libre/subterráneo: ojo `(EVA.x,EVA.y-EVA.h*.67)`; alcance estricto142/211px, DDA compartido con faro, apoyo vivo por material exacto, mitad secundaria condicionada por la primera. Alpha `.7/.9 + .35*catchesLight`, techo1; redondeo JS. Relieve antes de luz de cueva/actores/tinte, tras terreno/vegetación/clima. No botín, colisión, luz propia, animación ni consumo.

## Persistencia

v12 añade después de BOOTS11 `RELIEF12 edición semilla columnas filas`. Edición1 exige identidad/dimensiones exactas; edición0 exige los otros tres valores0. El formato/checksum nativo y la validación de continuación protegen manual/auto/banco. Nuevo juego admite1; carga1–11 se instala sin relieves, re-guardado12 escribe0 y conserva esa ausencia. El sello es de generación natural, no exploración ni posiciones nuevas derivadas de una mina. Las anclas se regeneran antes de aplicar el mapa minado; validez visible consulta únicamente los bloques actuales. Carga fallida no altera jugador, relieves, mochila, lámpara ni recursos de escena.

## Límites

El mapa nativo no tiene todavía cúpulas/grutas especiales. No se trasladan máscaras de sus habitaciones ni terrazas especiales, y no se inventan gotas/líquidos; el constructor sólo recibe el mundo natural actual del subconjunto nativo. Una vez portadas las estructuras habrá que extender su autoridad de mapa original y sello antes de permitirlas. No es traslado de `grotto_field` ni de hidráulica.

## Evidencia

34mundos (28planetas originales independientes, seis geometrías envueltas de1–65columnas),3624anclas exactas,1480consultas/11017partes visibles. CPU32/64:56648checks por arquitectura. GL32/64:58checks/33frames,720partes y cuatro opacidades contra compositor CPU independiente, maxRGB1. Byte-exactitud del atlas exportado y subido a GL; no una promesa general de Canvas/GL a coordenadas fraccionarias.

Prueba SDL reali686: cueva natural, T, pausa, guardado/reiniciov12, clic de broca y minería persistente, un solo upload de atlas. Regresión enfocada:14suitesCPU y11GL por arquitectura,12interactivasSDL. ASan/UBSan CPU64 sin incidencias. No se ha repetido `tools/validate.sh` entero ni medido FPS en Atom/GMA950.
