# Informe — Ronda-265: optimización segura del proceso de rondas de Voyager Native

**Especificación aplicada:** `INSTRUCCIONES-IA-OPTIMIZACION-PROCESO-VOYAGER.md` («Optimización segura del proceso de rondas»).
**Fecha:** 2026-12-21 · **Rama:** `arena/901cef20-voyager-native` · **Base:** `2c816850daee21778b26626b54135e62a42edd1b` · **PR:** #24 (abierto)
**Alcance respetado:** sólo tooling y proceso (checkers, registro, workflows, bootstrap local, validadores de coherencia, plantillas). **Cero cambios de código de juego**, cero bump de identidad, cero tag/release/merge, cero oráculo tocado, manifiestos históricos intactos.

---

## 1. Resumen ejecutivo

El proceso de rondas pasa de «memoria + checkers duplicados + batería única de CI» a «un registro explícito ejecutable en un comando local, un inventario central de estado wired/pending, CI en dos niveles y coherencia canónica verificada». **Ninguna garantía se eliminó**: los 23 checkers heredados siguen existiendo y pasan igual; toda la lógica de estado `WIRED_*` duplicada en ~19 ficheros se migró al inventario central (`tools/wired-cues.json` + `tools/wired_core.py`) manteniendo la misma detección; CI sigue ejecutando todo lo obligatorio (SDL/GL, suites CPU, barrido legado) pero en `full-validation`, precedido de un `fast-contracts` de < 2 min; y se añadió cobertura nueva donde CI **nunca ejecutaba nada** (`check-ci259.py`, `check-ci260.py`).

Limitaciones honestas: SDL/GL y Xvfb/Mesa **sólo se verifican en CI** (local carece de SDL2/GL, y no se instala nada con sudo por decisión); `eva_gl_tests` sigue sin ejecutarse en CI (sus fixtures no están versionados — sin cambios respecto a rondas anteriores); las suites CPU legadas siguen ejecutándose únicamente en CI (no se migraron al orquestador local para no ampliar el riesgo); `rounds/METRICS.jsonl` (P2, opcional) **no** se creó (no existe política de obligatoriedad y no se inventan valores retroactivos); `tools/new-round.py` (P1) **no** se creó (se posterga a una ronda posterior a la estabilización completa de P0 en CI).

## 2. Auditoría (§2 de la spec) — antes de tocar nada

### 2.1 Entorno de partida

- HEAD `d17e093` (ronda-264 + informe), árbol limpio, rama `arena/901cef20-voyager-native`, PR #24 abierto, CI de `d17e093` en curso/UNSTABLE en el momento de empezar (`gh run` 50833904264 / 50833917872) — **no verde verificado al inicio**; nada se mergeó ni se tageó.
- Oráculo `reference/` (1.8.2, commit `2ddc71929c8f1a81d9c3ec7465a0da4721002e5c`): **read-only, intacto** durante toda la ronda.
- Baseline de checkers (HEAD d17e093, con `TRAVEL238_ZLIB_*` → `/tmp/zlib-fresh`): **23/23 PASS** (logs en `/tmp/audit-265/check-*.log`).

### 2.2 Tabla de comprobaciones (inventario real, leído del árbol — no inferido de nombres)

| Elemento | Qué verifica | Dependencias | Dónde se ejecutaba (antes) | ¿Se duplica? | Riesgo al moverlo |
|---|---|---|---|---|---|
| `tools/check-travel238.py` (native) | contratos estáticos 238 + compila y ejecuta journey80/travel221/223/229/79 | g++, zlib (`TRAVEL238_ZLIB_*`), git, arbol sin sorpresas (antes: allowlist ronda-238) | CI + local | No | Bajo — ahora admite árbol modificado; allowlist movida a `--scope` |
| `tools/check-license239.py` (focused) | LICENSE byte-exacta MIT 1.8.2 + AUDIO-CREDITS + 146 assets + README «Licencias» | git (ancestry origin/main), ficheros del repo | CI + local | Parcial (patrón de allowlist con travel238) | Bajo — ídem |
| `tools/check-audio240.py` | manifest 146 (120/5/21) + `gen-recorded-data --check` + créditos | python3 | CI + local | No | Bajo |
| `tools/check-audio241.py` | wiring ronda-241; pending 31 exactos; call-sites | python3, `src/` | CI + local | **Sí (estado wired duplicado)** | Bajo tras consolidar (sancionados derivados del inventario) |
| `tools/check-audio242.py` | drillBeam/robotBeam plumb; pending 29→… | python3 | CI + local | **Sí** | Bajo |
| `tools/check-audio243.py` | gruta/portal/reentrada; pending 25 | python3, glob`src/` | CI + local | **Sí** | Bajo |
| `tools/check-changelog244.py` | NOVEDADES 1.8.x verbatim vs `changelog_data.hpp` | python3 | CI + local | No | Bajo |
| `tools/check-alcaudon245.py` | AC-01/Alcaudón CPU-puro | python3 | CI + local | No | Bajo |
| `tools/check-sortie246..251.py` (6) | sorteo AC-01 (motor/cuentas/wiring/controlador/warp/audio) + pending heredado | python3 | CI + local | **Sí** | Bajo |
| `tools/check-morph256.py` | 6 cues morph cableados + pending heredado | python3 | CI + local | **Sí** | Bajo |
| `tools/check-combat257.py` | pista COMBAT en costura `legAir()` + pending heredado | python3 | CI + local | **Sí** | Bajo |
| `tools/check-ci258.py` | workflow contiene pasos CPU 217–257 | workflow YAML | CI + local | **Sí** | Bajo |
| `tools/check-ci259.py` | paso «legacy CPU sweep» + 56 suites verdes cableadas | workflow YAML | **local sólo — CI NUNCA lo ejecutaba** | **Sí** | Ninguno al añadirlo a CI (ya pasaba en local) |
| `tools/check-ci260.py` | censo auditable `rounds/000260-cpu-map.json` | workflow YAML | **local sólo — CI NUNCA lo ejecutaba** | **Sí** | Ídem |
| `tools/check-ci261.py` / `check-ci262.py` | paridad «Continuar» ORDER2 / ediciones en guardados (oráculo 1.8.2) | python3 | CI + local | **Sí** | Bajo |
| `tools/check-ci263.py` / `check-ci264.py` | cues 263/264 cableados, analog mapping, identidades | python3 | CI + local | **Sí** | Bajo (pending heredado ahora de `WC.pending_at(262/263)`) |
| `tools/check-wired.py` *(nuevo)* | inventario central 146 cues: dups/desconocidos/ cobertura; pendientes sin call-site; coherencia manifiestos 243/263/264; identidad | python3 | local + CI (fast) | Centraliza | — |
| `tools/check-manifests.py` *(nuevo)* | identidad↔README↔active-version↔oráculo↔manifiestos (contradicciones) | python3 | local + CI (fast) | No | — |
| `tools/check-all.py --self-test` *(nuevo)* | FAIL/BLOCKED/SKIP/ADVISORY, orden, exit code, fixtures negativos | python3 | local + CI (fast) | — | — |
| suites CPU 217–257 (18 pasos) + `sails_tests` + suites legacy ≤260 (barrido `tools/run-cpu-sweep.py --ci`, 65 suites) | compilación y ejecución CPU-puro | g++, zlib | CI (full) | No (historial 240–252/260) | No se tocaron |
| suites SDL/GL (`eva220`, `suit125`, `journey_panorama_gl_tests`, `portal243_sdl_tests`, `journey_host.hpp` syntax-only) | GL/Escena bajo Xvfb+Mesa | SDL2, mesa, xvfb, g++ | CI (full) | No | No se tocaron |
| `tools/run-cpu-sweep.py` | compilación+ejecución del barrido legado con timeouts y exclusiones documentadas | g++, zlib | CI (full) | No | No se tocó |
| `reference/active-version.json` | docs: versión/oráculo/prioridad | — | **Nada lo consumía** (docs-only por convención) | — | Ahora lo valida `check-manifests.py` |
| `README.md` contadores históricos («quedan 10 de los 146…») | texto por ronda histórica | — | verificado **textualmente** por checkers (contenido por ronda) | Parcial | Sin cambios en su valor; auditados como histórico |
| `git status` / allowlist (`plan['changes']`) en travel238/license239 | control de ámbito pre-commit | git | mezclado con validación técnica | Sí (mismo patrón en 2 checkers) | **Desacoplado en esta ronda** (`--scope`) |
| Workflow (antes 1 job `SDL/GL checks…`, 65 pasos, triggers push main+arena/**+tags + pull_request) | batería completa por evento | Ubuntu runner | CI | — | **Reescrito en dos niveles (§5)** |

### 2.3 Hallazgos vs. documentación existente (`INFORME-PROCESO-RONDAS.md`, ronda-264)

1. El informe anterior decía «23 checkers». Realidad: 23 heredados + 2 nuevos (wired, manifests) = 25 verificaciones invocables; **el registro de `check-all.py` lista 27 entradas** (25 + 2 revisiones de ámbito).
2. El informe asumía que `active-version.json` era la fuente canónica consumida por los checkers. **Falso**: los checkers verifican identidad **textualmente** (regex sobre `build_identity.hpp`/README); el JSON era docs-only. Ahora hay enlace mecánico (`check-manifests.py`).
3. El informe no detectó que **`check-ci259.py` y `check-ci260.py` no se ejecutaban en CI** (sólo en local): el workflow invocaba `run-cpu-sweep.py --ci` pero nunca los contratos estáticos 259/260. Ahora corren en `fast-contracts` (**cobertura añadida, no reducida**).
4. El informe no cuantificaba la **doble batería** por push a rama de PR: `push` (arena/**) y `pull_request` disparaban el job completo ×2 por push. Eliminada (§5.1).
5. El pending heredado «10 en ronda-256 → 5 en 263 → 4 hoy» estaba **copiado como literal `WIRED_*` en ~19 checkers** con 4 variantes distintas. Centralizado.

## 3. Cambios realizados (ficheros y propósitos)

| Fichero | Cambio |
|---|---|
| `tools/check-all.py` *(nuevo)* | Orquestador único: registro explícito versionado (v1), `--static/--cpu/--compile/--fast`, `--scope`, `--self-test`, `--list`, `--ci`; PASS/FAIL/SKIP/BLOCKED/ADVISORY; orden determinista; logs+duración por checker; exit ≠ 0 si obligatorio falla/BLOCKED; SKIP nunca PASA; dependientes de fallidas quedan BLOCKED; sin `\|\| true` ni filtros; works con árbol modificado. |
| `tools/wired-cues.json` *(nuevo)* | Inventario de los **146** cues (5 camas / 120 efectos / 21 tonos), `state` wired/pending, `tier` tracked/pre-tracked, evidencia (ronda + call-site nativo + origen oráculo/manifiesto). 142 wired + 4 pending; pending: `chartStamp` (DO-NOT-WIRE), `drillTick`, `hazardBurn`, `mineOre` — con razón concreta cada uno. |
| `tools/wired_core.py` *(nuevo)* | Núcleo compartido: carga de inventario, `pending_inherited()` (= 4), `pending_at(n)` (histórico), `tracked_ids()`, escaneo de call-sites (`game_src_files()`, `PRECISE`), problemas de identidad. Es la única fuente de estado compartido. |
| `tools/check-wired.py` *(nuevo)* | Checker central: IDs duplicados/desconocidos/cobertura exacta del banco; estados/evidence válidos; tier/round plausibles; coherencia con `rounds/000243|000263|000264` (pending heredado); **ningún pendiente con call-site**; identidad. Soporta `--root <árbol>` (para fixtures). |
| `tools/check-manifests.py` *(nuevo)* | Coherencia canónica sin reescribir nada: `build_identity.hpp` ↔ `active-version.json` ↔ README ↔ `rounds/000252` (commit tag v1.8.2) ↔ banco/manifiesto 146 ↔ inventario central ↔ `remaining_unwired` 264 ↔ históricos 241/243 intactos. FALLO/AVISO/exit 1 solo en contradicción dura. |
| `tools/setup-local-env.sh` *(nuevo)* | Bootstrap idempotente: herramientas (git/python3/g++/make/curl), zlib fija (madler/zlib v1.3.1, commit `51b7f2abdade71cd9bb0e7a373ef2610ec6f9daf`) reutilizada o construida en `.local/zlib` (git-ignored), sin sudo, sin tocar entorno global, SDL/GL = **sólo CI**. |
| `.gitignore` *(nuevo)* | Ignora `.local/` y `__pycache__/`. |
| `tools/check-travel238.py` | Separación: validación técnica (contratos+compilación+suites) funciona con árbol modificado; `git status` vs allowlist ronda-238 movido a `--scope` (consultivo, intacto, nunca en CI); ancestry de baseline intacto. |
| `tools/check-license239.py` | Ídem con allowlist ronda-240 (`--scope`). |
| `tools/check-audio241/242/243.py`, `check-sortie246..251.py`, `check-morph256.py`, `check-combat257.py`, `check-ci258..264.py` | **Eliminadas las copias literales `WIRED_*`/`SANCTIONED_*`**; pending heredado ahora vía `WC.pending_inherited()` / `WC.pending_at(262|263)`; sancionados de audio241 vía `WC.wired_ids()`; escaneos vía `WC.game_src_files()`. Sin cambios de umbrales, mensajes exigibles ni semántica de fracaso. |
| `.github/workflows/sdl-tests.yml` | **§5.1**: `push` ahora sólo `main` + tags `ronda-*` (las ramas se validan vía `pull_request`; una batería por push); `workflow_dispatch` intacto. **§5.2**: `concurrency` con clave `${{ github.event.pull_request.number || github.ref }}`, `cancel-in-progress` sólo en `pull_request` — la validación de main nunca se cancela. **§5.3**: dos niveles — `fast-contracts` (26 pasos, < 2 min objetivo: checkout, self-test, inventario central, coherencia canónica, ci259/ci260 (nuevos en CI) + 20 contratos estáticos heredados) y `full-validation` (`needs: fast-contracts`; 45 pasos: builds SDL/GL, 40 suites CPU, barrido legado, Xvfb+Mesa, syntax-check). Pasos conservados al completo; orden ci258 < sweep < portal243_sdl preservado; comentarios de exclusión intactos. |
| `README.md` | Nueva sección «Proceso de rondas (ronda-265)» (comandos y flujo). |
| `reference/active-version.json` | `current_priority` actualizada a ronda-264/265 (consistente con los 4 pendientes) — **valores de identidad/baseline intactos**. |
| `INFORME-PROCESO-RONDAS.md` | Nota de actualización remitiendo a este informe. |

## 4. Automatización lograda

- **Un comando local**: `python3 tools/check-all.py` (o `--static` para < 3 s). Antes: 23 órdenes manuales distintas con envs (`TRAVEL238_ZLIB_*`) recordadas de memoria.
- **Bootstrap reproducible**: `bash tools/setup-local-env.sh` (zlib 1.3.1 fijada por commit; antes `/tmp/zlib-fresh` ad hoc).
- **CI con fast feedback**: fallo de contrato ⇒ `fast-contracts` falla en segundos y `full-validation` ni arranca (nombre del checker + `::error::` anotado igual que antes).
- **Cero pasos manuales** en la ruta feliz de verificación (allowlist/Git por ronda sigue como `--scope`, y el commit/push sigue policy-driven).
- `check-all.py --self-test` documenta y **demuestra** la semántica (FAIL≠BLOCKED≠SKIP≠PASS) con fixtures — sirve también de canario del propio orquestador en CI.

## 5. Tabla de preservación de cobertura (old → new)

| Cobertura anterior | Cobertura ahora | Evidencia |
|---|---|---|
| 23 checkers heredados, cada uno `python3 tools/check-X.py` | Los 23 siguen presentes, invocados por `check-all.py` (local/CI fast) y por workflow (fast-contracts) | 24/24 PASS estático local post-migración |
| Estado `WIRED_*` duplicado ×19 ficheros (4 variantes) | Única fuente: `wired-cues.json`; verificada por `check-wired.py`; los checkers importan de `wired_core` | grep `WIRED_` en `tools/` ⇒ 0 restos (sólo comentarios) |
| Allowlist mezclada con validación técnica (travel238/license239) | Misma allowlist, intacta, vía `--scope`; validación técnica desacoplada | Ambos checkers PASAN con árbol sucio |
| CI único (1 job, doble batería por push) | `fast-contracts` → `full-validation` (needs), sin doble batería, cancelación por PR | `.github/workflows/sdl-tests.yml` |
| ci259/ci260 ausentes de CI | Ejecutados en `fast-contracts` | nuevo paso + `python3 tools/check-ci259.py` / `ci260.py` PASS local |
| Identidad/README chequeados ad hoc | `check-manifests.py` centraliza contradicciones; identidad sigue también en cada checker | `MANIFESTS_PASS` |
| (Ninguna) detección de inventario corrupto | Fixtures negativos en `--self-test`: id inventado, pendiente→wired, call-site en pendiente, manifiesto contradicho ⇒ FAIL | `SELFTEST_PASS` |
| SDL/GL/suites CPU legadas | **Sin cambios** (full-validation) | 45 pasos, mismos contenidos |
| Exclusiones históricas (fortress/asedio/F0/oleadas; chartStamp; drillTick/hazardBurn/mineOre) | **Intactos** (los `require(...not in...)` permanecen en cada checker) | estático 24/24 |
| Puerta 1×1, licencia 146/13 MIDI/SF3, oracle hash | Intactos | `LICENSE240_FOCUSED_PASS`, `check-manifests` |

## 6. Resultados medidos

- **Baseline (pre-ronda, HEAD d17e093)**: 23/23 checkers PASS (zlib en `/tmp/zlib-fresh`).
- **Post-ronda local, árbol modificado (sin commit)**:
  - `python3 tools/check-all.py --self-test` ⇒ `SELFTEST_PASS`
  - `python3 tools/check-all.py --static` ⇒ **24/24 PASS** (24 checkers, ~3 s)
  - `python3 tools/check-all.py` (completo) ⇒ **25/25 PASS** (`travel238` native = 457 s; resto ~4 s; total ≈ 7 min 40 s, árbol modificado)
  - `bash tools/setup-local-env.sh` ⇒ exit 0, zlib local fijada reutilizada
  - `python3 tools/check-wired.py` ⇒ `WIRED_PASS` (142+4, manifiestos coherentes)
  - `python3 tools/check-manifests.py` ⇒ `MANIFESTS_PASS`
- **CI (ronda-265)**: pendiente de ejecución tras el push de esta ronda; **este informe no declara CI verde sin haberlo visto**. Verificación: `gh pr checks 24` / `gh run list --branch arena/901cef20-voyager-native`. Los IDs de run y su desenlace se informan en el PR y en el cierre de la ronda, no aquí.

## 7. Limitaciones

1. **SDL/GL y audio en tiempo real**: sólo CI. Local falla compilando `journey_audio.hpp` (SDL2 ausente) — conocido e intencional.
2. `eva_gl_tests`: sigue sin ejecutarse (fixtures `reference/eva-1.6.7/*` no versionados). ~~Ningún cambio~~.
3. Suites CPU legadas: **sólo CI** (no se migraron al orquestador para no ampliar el riesgo de falsos positivos locales sin zlib/toolchain idéntico).
4. `fast-contracts` no ejecuta `travel238` (es compilación CPU: 8 min) — es `full-validation` quien lo ejecuta; `--static` local tampoco lo incluye.
5. `--scope` (allowlist por ronda) es consultivo: el control de ámbito real sigue siendo el pre-commit/review humano + `git status` antes de empaquetar.
6. `check-manifests.py` no valida el contenido completo del oráculo (sólo identidad/baseline/manifiestos) — el hash del árbol 1.8.2 lo custodia `rounds/000252`/docs/license239, no esta ronda.
7. Métricas (`rounds/METRICS.jsonl`, P2) no creadas: sin política de obligatoriedad y sin valores retroactivos inventables.
8. `tools/new-round.py` (P1 generador) no creado: se hace en ronda posterior a CI estable de esta; un generador ahora sería plantilla sin contraste en CI.
9. `active-version.json` sigue siendo docs-first: ahora está chequeado mecánicamente en identidad, pero nadie lo consume para tomar decisiones de build (y no debe).
10. **(Añadido en ronda-267, 2026-12-21)** El contrato «el bloque ronda-259 del workflow sin mina/asedio/fortaleza/F0/oleadas» de `tools/check-ci259.py` fue **vacuo desde la ronda-259**: el oráculo localizó el bloque con `wf.find('# Ronda-259')`, un literal que nunca existió en el workflow (el comentario era «# ronda-259», en minúscula); el `slice wf[start:end]` quedaba vacío (`''`) y los seis `require(bad not in '')` eran tautologías que pasaron sin verificar nada en toda la historia del fichero, incluidas las entregas fusionadas. No hubo evidencia de «bloque sin asedio» en CI desde ronda-259 hasta ronda-266 inclusive. Corregido en **ronda-267**: ancla autolocalizada sobre el marcador estable `Run legacy CPU sweep` (más corta que cualquier comentario), slice = paso del barrido (no comentarios), y tres guardas duras —ausencia de ancla ⇒ FALLO, orden invertido ⇒ FALLO, slicce vacío ⇒ FALLO—; control negativo verificado (ancla rota ⇒ CI259_STATIC_FAIL×5; repo real ⇒ CI259_STATIC_PASS). Lo que el contrato cubre ahora —el paso del barrido en sí—, no más y no menos; la ausencia de las palabras prohibidas en los **comentarios** del workflow NO está ni estaba verificada.

## 8. Riesgos residuales y notas de fallo (§6.1/§6.3)

- El paso de `push`-arena/** a sólo-main/tags **reduce el número de runs por push de rama**: una rama sin PR abierto ya no dispara CI (usar PR o `workflow_dispatch`). Trade-off deliberado de §5.1; ampliamente documentado aquí y en README.
- `full-validation` ya no re-ejecuta los contratos estáticos: si `fast-contracts` falla, el log apunta al checker (misma anotación `::error file=…` que antes) pero los CPU suites no corren hasta arreglar el contrato. Es el diseño pedido (§5.3/§5.4).
- `check-travel238.py` ya no aborta por árbol sucio: los fallos ahora significan «regresión técnica real», no «files nuevos de otra ronda». Quien quiera el viejo comportamiento usa `--scope`.
- Migración de `SANCTIONED_*` → `WC.wired_ids()` amplía sancionados a *cualquier* cue wired (p.ej. `cavePlink` vía `sound::near`): detectado sin pérdida (esos ids nunca casaron con el patrón preciso) y verificado verde 24/24 + fixtures negativos.
- Históricos `000241.pending==31` / `000243.pending==25` siguen pineados intactos (histórico sagrado).
- Manifiestos históricos: **ningún byte modificado** en `rounds/0002*.json`.
- **(Añadido en ronda-267, 2026-12-21)** El defecto ci259 anterior (slice vacuo) quedó fusionado en main durante rondas 259–266 bajo un PASS aparente; la inspección que lo cazó fue la revisión post-266, no CI. Lección operativa: todo `find(...)==-1 → bloque vacío → require(...)` es un patrón prohibido; los slices de auditoría deben autolocalizarse con marcadores estables y fallar duro si no aparecen (ronda-267 fija este patrón en check-ci259; check-ci266 ya nacía libre de él).

## 9. Estado Git y entrega

- Ficheros modificados: workflow, 19 checkers heredados (import compartido), travel238/license239 (split `--scope`), README, `INFORME-PROCESO-RONDAS.md` (nota), `reference/active-version.json` (current_priority), `.gitignore` (nuevo).
- Ficheros nuevos: `tools/check-all.py`, `tools/check-wired.py`, `tools/wired_core.py`, `tools/wired-cues.json`, `tools/check-manifests.py`, `tools/setup-local-env.sh`, `INFORME-OPTIMIZACION-PROCESO-265.md` (este informe).
- Identidad: **0.246.0 / VY_BASE_VERSION 1.8.2 — sin bump**. Oráculo intacto. Sin tag/release/merge. `.local/` no entra en Git.
- Este informe y el commit de la ronda-265 viajan en **un solo push** a `arena/901cef20-voyager-native` (política «un push por entrega»); PR #24 seguirá abierto hasta orden expresa.

## 10. Próximo paso recomendado (uno)

**Dejar que CI valide esta ronda en PR #24 (`fast-contracts` → `full-validation`) y confirmar el resultado antes de cualquier acción adicional**; si `fast-contracts` falla, el log nombrará el checker exacto; si `full-validation` falla, será reproducible localmente con `python3 tools/check-all.py --cpu` (o el paso concreto) — y sólo entonces, con CI verde verificado, «mergea todo como estimes conveniente» podrá ejecutarse como decisión independiente (esta ronda no lo hace).
