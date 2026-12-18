# Cierre 244
Fecha: 2026-12-18T07:22:06+00:00
Nivel: UI de menú del port (Créditos) — visor «NOVEDADES 1.8.x». Binario 0.242.0 (`VY_PORT_VERSION`, sin bump esta ronda). Orden del usuario: «Continúa con la siguiente ronda de implementaciones» + delegación de la elección («Elige tú la más recomendable para la estabilidad»).

Resumen ejecutivo: la ronda-244 añade al menú del port el visor «NOVEDADES 1.8.x» (acceso desde Créditos), con el contenido VERBATIM es/en de los bloques 1.8.1 y 1.8.0 del changelog oficial 1.8.1 (la referencia del port desde la ronda-235). PLUMB UI PURO: no toca simulación, guardado, rutas GL existentes ni el menú raíz (consola horneada de 7 filas intacta).

Por qué esta elección (delegación del usuario, «lo más recomendable para la estabilidad»):
- El audio 1.8.1 pendiente NO es cableable aditivamente: los 25 cues pendientes llevan justificación individual (AC-01/Alondra no portado, morph no portado, tablero de abordaje no portado, decisiones Q1 sobre tonos, minado por material ya cableado); cablearlos inventaría comportamiento (prohibido).
- El campo `next` del plan 243 proponía «tablero de salida/abordaje»: es un sistema de juego NUEVO (pantalla + instante de salida, scope propio), NO el cambio más estable. Se pospone documentadamente; los candidatos ronda-245+ (tablero → AC-01 → morph) siguen en cola y requieren orden expresa.
- §5.2 panorama clásico: sólo restan datos/decisión con hardware EM250 (no disponible).
- Resultado: el bloque de menor riesgo posible que sigue siendo contenido real del port.

Qué cambió (esta rama, commits posteriores a 9f8fb6a):
1. `src/changelog_data.hpp` (NUEVO) — bloques 1.8.1/1.8.0 (name/date/changes es+en) verbatim del fuente con el saneo mínimo documentado: `↔ (U+2194)→<->`, `− (U+2212)→-`, `&→and` solo en nombres EN. La fuente 5x7 del juego (uiGlyphs) no incluye esos glifos (`glyph()` devolvería nullptr → desaparecen sin aviso); el resto del texto del 1.8.x entra tal cual. `lines()` construye intro + entradas + nota PORT:. Auditoría de codepoints: sólo quedan letras latinas (+acentos á/é/í/ó/ú/ñ/ü soportados por la fuente), dígitos, `:`, `.`, `,`, `-`, `/`, `(`, `)`, `%`, `+`, `<`, `>`, `'`, `·` (U+00B7, presente).
2. `src/secondary_ui.hpp` — `SecondaryUI::changelog(es, scroll)`: plato completo 480×270, título NOVEDADES 1.8.x, líneas envueltas a 440 px (C::words), 20 visibles, stride 10, pie con «Lineas X-Y de N» y atajos; bullets (`- `) en #f7ecd1, encabezados en #ffcf6b. Créditos: 4 botones (contacto / repetir / NOVEDADES / ESC Volver), creditsFrame 164→170, credit(i) a 24 px de ritmo.
3. `src/startup_state.hpp` — `Page::Changelog` (al final del enum), pageName «changelog», `Navigation::count()`: Credits 3→4, Changelog=1.
4. `src/frontend.hpp` — `Page::Changelog`: rect → botón Volver (controlsBack), render → `SecondaryUI::changelog(es, changelogScroll)`; activate: i==0 → Créditos(2). Créditos: i==2 → Changelog, i==3 → Title(5) (antes i==2). event(): FLECHAS/WASD/PGUP/PGDN (teclado) y DPAD/LB/RB (mando) hacen scroll con clamp 0..64, ANTES del move() genérico; ESC/BACKSPACE/B → Créditos(2). `change()` pone `changelogScroll=0` al abrir. Contadores: ninguno nuevo.
5. `tests/changelog244_tests.cpp` — CHANGELOG244_CPU_PASS entries=2 lines=10/10: verbatim+orden+fechas, ausencia de ↔/−/&, nota PORT: única, raster determinista (doble render byte-idéntico), es≠en, no-vacío (>400 px), scroll clamp 9999 sin OOB/crash, scroll desplaza contenido.
6. `tools/check-changelog244.py` — CHANGELOG244_STATIC_PASS: verbatim saneado (mismo mapa) de los 4 bloques vs `changelog.js`, saneo residual, cableado (Page::Changelog, botón, workflow), ronda-243 intacta (25 pendientes), plan 244 id/closure, README documenta.
7. CI (`SDL tests`): paso nuevo «Run changelog244 CPU contracts (round-244)» (build g++ + run) y «Run changelog244 static contracts (round-244)» list-checker; el orden coloca CPU tras audio243-estático y antes de portal243_sdl_tests. Sin cambios en el resto de pasos.
8. README: nota ronda-244 en la sección «Licencias»; pendientes audio SIGUEN en 25; versión 0.242.0 intacta.

Verificación honesta:
- Local (este host): CHANGELOG244_CPU_PASS (10 líneas/es-en, raster determinista); CHANGELOG244_STATIC_PASS; CHANGELOG244 gate de workflow (yaml válido); AUDIO243_STATIC_PASS / AUDIO242_STATIC_PASS / AUDIO241_STATIC_PASS sin cambios (la ronda no toca audio); PORTAL243_CPU_PASS y audio240 CPU verdes de rondas previas siguen aplicables. Sin compilación GL local (este host carece de Mesa/SDL runtime): el visor no se ha PULSAdo en pantalla aquí.
- CI (GitHub Actions, ubuntu-latest + xvfb + Mesa software GL 1.4): **50247819621 verde, 24/24 pasos** (commit 08b1603; build SDL/GL con cabeceras GL reales, eva220, travel238, license239, audio240/241/242/243 estáticos y CPU, sails, grotto243 CPU+save, portal243 CPU, **changelog244 CPU + static**, portal243_sdl_tests — el ciclo título↔expedición — y suit125). El cambio es aditivo de UI: ningún paso previo cambió de veredicto.

Desviaciones documentadas (sin cambios invisibles):
- El campo `next` del plan 243 proponía tablero para esta ronda: pospuesto por delegación explícita del usuario («Elige tú la más estable»); ver §Por qué.
- El historial 0.1.0…1.7.57 del changelog NO se copia (el port es parcial; esos bloques describen la app web/móvil, incl. iOS/Android). Sólo 1.8.x, que es la base del port.
- Saneo de 3 glifos que la fuente 5x7 no tiene (↔ − &); documentado, acotado a nombres y bullets del 1.8.x, verificado por contrato CI.
- Créditos pasa de 3 a 4 botones (contacto 0 / repetir 1 / NOVEDADES 2 / ESC Volver 3); el foco de «ESC Volver» cambia de índice 2 a 3 en esa pantalla. Nada más cambia de layout; el menú raíz (7 filas) no cambia.
- `active-version.json` SIN tocar: su `current_priority` sigue describiendo la release v0.238.0 del viaje a pantalla completa (stale desde que el usuario ordenó rondas 1.8.1); no se reescribe sin orden expresa.
- `reference/active-version.json` tampoco se toca. `classic186_sdl_tests` no se actualiza: la semántica título diferido no cambia con el nuevo botón de Créditos.

No probado: GL/interacción real en xvfb/Mesa fuera del beam de CI de esta run; EM250/GMA950; recorrido interactivo completo (créditos→novedades→scroll→volver) en hardware.
Riesgos: cambio de índices en Créditos (documentado); stride/ancho de líneas del visor puede diferir de la web (port parcial, aceptado); clamp 64 líneas (subir con el contenido).
Git: commits de esta ronda sobre `arena/901cef20-voyager-native`. **Sin merge a main, sin tag, sin release** (requieren orden expresa). Versión 0.242.0 intacta.
