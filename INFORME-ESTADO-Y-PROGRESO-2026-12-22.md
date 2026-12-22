# Voyager Native — Informe de estado y progreso (2026-12-22)

> Identidad: **0.247.0 / VY_BASE_VERSION 1.8.2** · `main` = `bfbd9cf` · Release **Latest**: `v0.247.0` (2026-12-22) · Rama de trabajo: `arena/901cef20-voyager-native` · Pending heredado: **4** (cues sin call-site)
> Leyenda: `█` = completo · `░` = fracción · `○` = no iniciado/no aprobado · `—` = excluido por orden (no falta, decisión) · **(est.)** = estimación, no métrica automatizada

## 1. Resumen ejecutivo

Lo que el proyecto **es hoy**: un port jugable (i686/x86_64) de *Voyager* sobre la base del tag público **v1.8.2**, con identidad semántica propia, build/release por GitHub Actions (Debian 13, glibc ≤ 2.41) y un **oráculo de paridad** 1×1 contra el código real de 1.8.2 sólo en dos subsistemas (inventario y ecología) demostrados con vectores volcados del JS original.

Lo que **no es todavía**: una verificación 1×1 del juego completo contra 1.8.2. No hay suite de paridad para GL, UI, física, clima, encuentros ni guardas de exclusión; no hay medición en hardware real (EM250/GMA950/i686 físico). La etiqueta del build sigue siendo honesta: `Voyager Native 0.247.0 - base 1.8.2 (migracion parcial)`.

## 2. Barras por bloque (observado, no estimado, salvo indicación)

### 2.1 Proceso, herramientas y CI — **100%** (de lo aprobado)
`████████████████████████████████████████`
- 33 verificaciones en `check-all.py` (`--static` 30/30 · `--full` 31/31 obligatorios).
- 29 pasos «contratos» en `fast-contracts` (+ self-test + inventario central) en `sdl-tests.yml`, y `full-validation` (SDL/GL + CPU, Xvfb+Mesa).
- Slices vacuos cerrados: ronda-267 reparó ci259; ronda-271 barrió los 25 localizadores `.find()` (5 vulnerables reparados). `tools/check-ci271.py` fija la regresión.

### 2.2 Conmutación de base 1.8.2 — **100%**
`████████████████████████████████████████`
- Árbol del tag público `v1.8.2` verificado byte a byte vs el zip de Drive (md5/sha256, 796/796).
- Snapshot curado `reference/base182-source252/` + manifiesto `reference/BASE-182-DELTA-252.json` (782 idénticos / 11 cambiados / 3 nuevos / 0 eliminados; `texts.js` verbatim).
- `VY_BASE_VERSION` = 1.8.2; sin la base nunca se fusionó.

### 2.3 Identidad, build y release — **100%** (bajo la orden vigente)
`████████████████████████████████████████`
- v0.247.0 publicada (run 50945816213, release Latest 2026-12-22 01:38:35Z: i686 5.406.512 B · x86_64 5.192.118 B · SHA256SUMS.txt).
- Bump aplicado end-to-end: `build_identity.hpp`, `portal243`, `active-version.json`, checkers, `build-release.yml` por defecto `v0.247.0`, notas de la release.
- `build-release.yml` sólo publica ante tag `v*` — vía CI doble.

### 2.4 Port de contenido 1.8.x: audio — **97%** (por cues)
`███████████████████████████████████░░░░░`  142/146 cues con call-site real
- Quedan **4 pendientes** (siempre por orden, no por omisión): **chartStamp** (sin gemelo nativo), **drillTick** y **hazardBurn** (0 matches en el src de 1.8.2), **mineOre** (nunca despachada).
- 146 recursos verificados byte a byte (sha256) + 13 MIDI + `voyager-gm.sf3`; 1 CC-BY (windPass), resto CC0/MIT. Un único asset pendiente jamás se cablea sin orden expresa tuya.

### 2.5 Fase B — oráculos 1×1 contra 1.8.2 — **2 sistemas cerrados; resto abierto**
- Inventario (Fase B(1), ronda-266): `██` **100%** — 2147 vectores deterministas · **0 divergencias** (4123 checks; −O1 y −O2) contra `inventory.js` real.
- Ecología/flora (Fase B(2), ronda-268): `██` **100%** — 1040 vectores · **0 divergencias** (3120 checks) contra `scene_game.js`/`vegetation.js`/`mining.js` reales.
- Comparador de ediciones de guardado (ronda-262): `██` **100%** (suite determinista; ningún save se reescribe).
- **Lo que no ha pasado por oráculo de 1.8.2 todavía**: particulas/clima/cielo, encuentros/robots, portal/iris, minería (explícitamente excluido mineOre), UI/menús clásico, herramientas del App clásico, ahorro/reloj de sesión (verificación parcial), GL/render, audio engine.  <!-- scope honesto -->

### 2.6 Verificación CPU en CI (barrido compilado) — **100%** de las admisibles
`████████████████████████████████████████`
- 69 suites obligatorias compilan+ejecutan en CI (`tools/run-cpu-sweep.py`); todas verificadas local y/o CI en verde antes de cablearse.
- Censo auditable del corpus (ronda-260, `rounds/000260-cpu-map.json`): 225 fallos visibles con razón · 9 admitidas · 2 flaky · 3 silent-fail — todo documentado.

### 2.7 Exclusiones constitucionales (decisión tuya, 2026-12-21) — **0% a propósito**
`░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░`
- Fortalezas/asedio orbital/F0/oleadas: `○` **no iniciado por orden** (puerta de paridad 1×1). Hasta paridad verificada, ni selector ni renderer ni juego.
- El port **nunca inventa** assets, sonidos ni call-sites para cumplir "completitud".

### 2.8 Lo que falta (0%)
- `○` **Fase C (gráficos)** — aplazada sin método (2026-12-21). Requiere tu diseño: ¿raster software 1×1 vs GL ES 1.4 vs nada?
- `○` **METRICS.jsonl** — opcional (spec §8); sin aprobación. Mediría duración CI local/remota, regresión de batería, consumo de tokens.
- `○` **Fase B restante** (2.5) — ~2 subsistemas con oráculo; el juego completo está sin verificar. **(est.)** <10% de la superficie de 1.8.2 verificada byte a byte.
- `○` **Hardware real** — EM250/GMA950, FPS, GPU, i686 físico: nunca verificado. Toda la evidencia es CI (ubuntu-latest, Xvfb-Mesa) + builds Debug/Release.
- `○` **Revisión humana de juego** — nadie ha revisado en pantalla lo que ve el jugador byte a byte contra 1.8.2.
- `○` **Criterio «terminado»** — spec archivada §7.3 pide: oráculo 1×1 del juego completo + 0 exclusiones sin razón escrita. El primer port no lo cumple; esta serie de rondas es el camino, no el destino.

### 2.9 Banco de pruebas («Banco», port de `banco.js` 1.8.2) — **ronda-272 entregada en PR #33 (commit `b12dee4`); harness SDL/GL cableado en CI (evidencia PENDIENTE)**
`████████████████████████░░░░░░░░░░░░░░` ~75% (código + suite CPU cableada + contrato CI272 verde en local; **harness SDL/GL cableado en CI — evidencia pendiente del PR #33**; «Nueva F0» fuera por orden)
- Port de los **13 interruptores** de 1.8.2 (`src/dev_banco.hpp`): ramas EVA health…charger + mine, 3 filtros (frío/calor/radiación), AC-01, munición+combustible, 5000 CR de taller. Contenido y forma del archivo verbatim de `voyager.banco.v1` (JSON, `{"eva:health":true,…}`), cargador tolerante (JSON ilegible ⇒ nada marcado), escritura atómica (patrón `atomicWrite`).
- **Semántica de las marcas**: se aplican **al crear o cargar la expedición** (nunca a una en marcha) y se **consumen al entrar** — «la marca se apaga sola cuando la expedición ya lo tiene aplicado» (comentario del autor en `banco.js`), es decir **sólo valen para la próxima expedición**. Nota: en 1.8.2 el código no llega a apagarlas de verdad (sólo lo documenta); aquí el apagado es real y único por entrada, que es lo que pediste.
- Panel «Banco» oculto: sólo título (raíz), **5 toques de puntero sobre la nave en ≤3 s** (como «mantén pulsado el logo» de la web); interruptores + «TODAS»/«BORRAR»/«VOLVER» (el «Nueva F0» de la web **no** se porta: requiere el muelle D0/fortaleza, exclusión vigente).
- Cadena de concesión en memoria: `Journey::devBenchGrant` → propietario de la fase actual (`SurfaceFlight` · síntesis del primer taller vía `YardTransit::depart(…, semilla)` · `YardSession` · `StationExpedition` · `ReturnFlight`); la **semilla muere en acceptArrival** (cancelación de tránsito la conserva); créditos/niveles/filtros/AC al máximo (`supply::devBenchGrantState`); herramienta Alcaudón recargada y sin bloqueo; **sin serializar campos nuevos** (v34 portátil sigue siendo el único camino de créditos en disco).
- Cableado de la ronda: suite CPU `tests/banco272_tests.cpp` (**BANCO272_CPU_PASS checks=69**; observada en local con `-O2` y vía `run-cpu-sweep.py --ci` con `SWEEP_ONLY=banco272_tests`) registrada en el barrido (`SUITES`, **70 suites**); `tools/check-ci272.py` (**CI272_STATIC_PASS**, registrado en `check-all` — **34 entradas** — y en fast-contracts, **30 contratos**, paso «Run CI272 static contracts»); manifiesto `rounds/000272-banco.json`; README y contadores 238–272; `active-version.json` actualizado. Lint de la entrada `main.cpp`: compila limpio (`-Wall -Wextra -Wpedantic`, exit 0).
- **Regresión CPU observada en la misma sesión** (antes de cablear): yard68 · transit74 · station75/76/77 · journey79/80/81 · fresh117 · alcaudon245 · purchases147 (con `VY147_SCRATCH`) · return_service106 · sortie246 · edition262 · suit98 — verdes; journey78 colgado (>300 s) NO usado; vestige sin datos. **`check-all --static`**: 30/31 PASS; el único FALLO es `license239` (HEAD de esta rama no desciende de `origin/main` — estructura de la rama en el sandbox, no del banco; `git merge-base --is-ancestor origin/main HEAD` falla siempre aquí). El runtime SDL/GL no puede ejercitarse en este sandbox (sin SDL2/GL); por eso la ronda cablea `tests/banco272_sdl_tests.cpp` en full-validation (Xvfb+Mesa; gesto 5 toques, interruptores, TODAS/BORRAR/VOLVER, persistencia, frames GL limpios) y la evidencia se observó en CI del PR #33: **run 51112849219 (2026-12-22, 78bd8d7) — fast-contracts SUCCESS y full-validation SUCCESS; paso «Run banco272_sdl_tests» SUCCESS bajo Xvfb+Mesa**; el commit de la ronda (`b12dee4`) también observó VERDE (run 51082528203). Observado en esta misma entrega: **BANCO272_CPU_PASS checks=69 re-verificado localmente sobre el árbol combinado post-cherry-pick** (antes sólo verificado en el árbol previo); compilación `-fsyntax-only` del harness SDL con headers reales SDL2 2.30.10 + zlib (exit 0); `check-all --static` sigue 30/31 (único FALLO: `license239`, decisión heredada del usuario: documentar, no relajar). El nombre del paso del barrido pasó a «70 suites, rondas 259-272». Sin bump de versión, sin tag; commit `b12dee4` en PR #33 (merge sólo con orden).

## 3. Últimas entregas (evidencia observada)

| Ronda | Entrega | Verificación | Run/PR |
|---|---|---|---|
| 266 | Inventario 1.8.2 oráculo | INVENTORY266_CPU_PASS · CI268-style PASS | PR #24/… |
| 268 | Ecología oráculo | FLORA268_CPU_PASS vectors=1040 | PR #27 (bdecf37) |
| 269 | Generador P1 (spec §7.3) | CI269_STATIC_PASS · SELFTEST 11/11 | PR #28 (10941d7→ccc1397) |
| 270 | Bump 0.247.0 + release | CI270_STATIC_PASS | PR #30 (d6a6972) run 50940730020 |
| 270 | Registro evidencia observada | — | PR #31 (f7f2fc8→dd25fc6) run 50946577541 |
| 271 | Auditoría slices vacuos | CI271_STATIC_PASS · static 30/30 · full 31/31 | PR #32 (e615e6c→bfbd9cf) run 50993490421 |
| 272 | **Banco de pruebas** (port de `banco.js` 1.8.2) | **BANCO272_CPU_PASS checks=69** (suite cableada; 70 suites) · **CI272_STATIC_PASS** (check-all 34 entradas) · regresión CPU verde · `check-all --static` 30/31 (único FALLO: `license239`) · main.cpp compila · **harness SDL/GL cableado en CI (evidencia PENDIENTE_EVIDENCIA)** | PR #33 abierto (`b12dee4`); merge sólo con tu orden tras CI |

## 4. Pendientes y decisiones tuyas

1. **Fase C (gráficos)** — ¿emprender? ¿con qué método? Sin método no empieza.
2. **METRICS.jsonl** — ¿aprobar? Daría trazabilidad (coste/tiempo por ronda) pero es opcional.
3. **Fase B(3+)** — ¿qué subsistema del oráculo quieres cerrar después? Candidatos: edición/guardado «Continuar» (ya parcialmente), clima/partículas del App clásico, herramientas del viaje pagado AC-01, o nada más por ahora.
4. **i686 físico / EM250** — fuera de alcance del proceso actual; si quieres un build de prueba en tu hardware, es una entrega aparte.
5. **Criterio de release** — ¿quieres definir conmigo qué significaría para ti «1.8.2 portada» (paridad total, diferencias listadas y aprobadas, o sólo verificación incremental)?

## 5. Fuentes

- `rounds/000252..000271-*.json` — manifiestos por ronda (evidencia, no narrativa inventada).
- `INFORME-OPTIMIZACION-PROCESO-265.md` y `docs/instrucciones-ia-optimizacion-proceso-voyager.md` — contexto/spec archivada VERBATIM.
- `tools/wired-cues.json`, `tools/check-all.py` (registro v1, 33 entradas), `sdl-tests.yml` (2 niveles).
- Release `v0.247.0` publicada (runs 50940730020 · 50945816213 · 50946577541 · 50993490421).

*Este informe describe el estado observado el 2026-12-22. Ninguna cifra aquí es inventada; las estimaciones llevan (est.) y los flujos sin medir constan como «no definido».*
