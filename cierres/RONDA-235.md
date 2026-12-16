# Cierre 235
Fecha: 2026-12-16T18:00:00+00:00
Nivel: cambio de base (referencia del port), no implementación de gameplay. Binario 0.235.0 (`VY_PORT_VERSION`).
Orden del usuario 2026-12-16: «cambia a versión base 1.8.1, está en drive».

Fuente y verificación (honesto):
- Drive: `voyager-1.8.1-github.zip` — id `10z2LmotxLu-W8kuunjUP-JdCdSQnT8O2`, 16 585 983 B, md5 `696e74988ef65dab0ef54574e01e2142`, folder `1.8` (`1dWO8G84lkSDR1KnYkvsf-xJWW257-Z7u`), subido 2026-12-16T16:08Z.
- El sandbox no puede descargar el zip de Drive (devolvería ~22 MB de base64 inline; límite del conector 100 MB pero el contexto no lo admite). El árbol se obtuvo de `https://codeload.github.com/gilbertolazaro92/voyager-xdc/zip/refs/tags/v1.8.1` (tag **v1.8.1** = commit `4605987be79c2310478f4210b800c3429ff92702`, 2026-12-16T16:01Z, repo **público**). Tamaño del zipball 16 627 574 B (md5 `b3c30f5c...`): **los bytes del Drive no son idénticos al zipball de codeload**; identidad byte Drive↔tag **no verificada**. Se acepta el tag como fuente por provenance y por orden expresa del usuario.
- Manifiesto `reference/BASE-181-DELTA-235.json` (227 505 B): 793 ficheros, **426 same / 92 changed / 275 new / 245 removed** vs `new_sha256` de `BASE-1757-DELTA-205.json` (baseline 1.7.57). Todos los SHA-256 se computaron sobre el árbol del tag. SIN `delta_archive` (audio ~15 MB + reorganización de docs; el zip vive en Drive).

Qué cambió en 1.8.1 (diagnóstico del delta):
- **Audio offline** (el grueso): 146 assets CC0/CC-BY (1 CC-BY 4.0 `windPass` con atribución en `docs/AUDIO-CREDITS.md`), 13 MIDI originales (nuevo `combat.mid`), `voyager-gm.sf3` (MIT) + spessasynth_lib; `voyager.xdc` de 11,46 → 2,76 MiB (−76 %); loaders offline endurecidos con validación SHA-256.
- **Reorganización de repo**: docs consolidadas (~245 docs 1.7.x → 10 docs nuevos); fixtures `docs/capturas` → `test/fixtures/...`; raíz sin `voyager.xdc`/`index.html`/`icon.png`; `.github/workflows` (ci/release) nuevos; `test/fixtures` movidos; `scripts/release.py` nuevo; `font.py`/`font_extra.py`/`art.py` sin cambios (`same`).
- **Módulos JS con cambios** (92): mayormente 13 módulos con llamadas `audio.tone()` (mixer/foley_bank/sound_events/soundscape…), `flight_scene.js`, `eva_model.js`, `field_combat.js`, `slots_ui.js`, `scene_game.js`, `main.js`, `jump_drive.js` (SF3?), `intro_score.js`, `encounter_score.js`, `biome_music.js`; además `make.py`, `package.json`, `README.md`, `docs/*` (consolidados) y muchos tests web.
- **Simulación y formato de guardado: sin cambios** — `save_file.js`/`saves.js` no cambian; `texts.js` **idéntico byte a byte** a 1.7.57 (`17ba2b69…`) ⇒ los textos que el port clava siguen siendo válidos en 1.8.1; `smoke.js` sólo cambia `VOYAGER_VERSION` → "1.8.1".

Cambió en esta ronda:
1. `src/build_identity.hpp` — `VY_BASE_VERSION` 1.7.57→**1.8.1**, `VY_PORT_VERSION` 0.234.0→**0.235.0** (el tag v0.234.0 existente queda inmutable).
2. `reference/active-version.json` — version 1.8.1; source_directory `reference/base181-source235`; puntero Drive (nombre/id/md5/bytes) + tag/commit; scope `GUIDE_1_8_1_PARTIAL_NATIVE_235_BASE_SWITCH`; port_source_version 0.235.0.
3. `reference/base181-source235/` — snapshot curado 7 ficheros análogos a base1757-source205 (docs: `IMPLEMENTACION.md` 4 128 B, `PRUEBAS.md` 4 854 B, sin sufijo de versión; resto homólogo).
4. `reference/BASE-181-DELTA-235.json` — manifiesto completo con hashes.
5. `README.md` (raíz) — 0.235.0/1.8.1; `.github/workflows/build-release.yml` — notas 217–235 + default tag v0.235.0 + "referencia 1.8.1 PARCIAL".

No implementado (deliberado): **el contenido de 1.8.1 no está en el port** — sin audio CC0/CC-BY ni 13 MIDI ni `voyager-gm.sf3`; tampoco changelog 1.8.x en el menú del port. Requiere ronda propia y orden del usuario (la atribución CC-BY `windPass` debe figurar en el port si se embebe).
No probado: EM250/FPS; arranque del juego; identidad byte del zip de Drive (ver arriba). CI sólo verifica el host en syntax-only; ningún código de juego cambia en esta ronda salvo build_identity.
Hashes: corpora intactos; fórmulas aves intactas; formato de partidas intacto; RNG intacto; render intacto.
Git: rama `arena/3848099c-voyager-native`; push de rama; **sin merge a main, sin tag, sin release** (requieren orden expresa). PR #8 sigue abierto con la ronda-234 + esta.
