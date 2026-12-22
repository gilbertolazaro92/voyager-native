# Qué falta para que el port sea 1×1 en 1.8.2 — funciones y gráficos

> Corte 2026-12-22 · Árbol: `main`=`bfbd9cf` (v0.247.0 / `VY_BASE_VERSION` 1.8.2) · Tag de referencia del juego: **v1.8.2** (commit `2ddc7192…`, árbol idéntico al zip de Drive, 796/796 sha256 — verificado ronda-252).
> Método: censo (metrico) del árbol 1.8.2 (228 fuentes JS: 10 `core` + 217 `game`, 136 familias-núcleo de nombre) × evidencia del árbol nativo (331 `.hpp`, manifiestos y README). Los conteos son **de archivo/nombre**; la equivalencia comportamental sólo la tienen los 4 oráculos 1×1 (inventario, flora, save-order261, edición262). Nada de lo no verificado se afirma como 1×1.

## 1. Respuesta corta

**Nada de gráficos.** La paridad visual frente a 1.8.2 es **0 %** verificada (no existe ni un solo píxel comparado; Fase C aplazada sin método). La paridad funcional es **parcial y no medida en su conjunto**: 4 núcleos con evidencia oráculo (cero divergencias), la mayoría de áreas **implementadas sin verificar contra 1.8.2**, una capa completa **fuera por arquitectura** (expedition-compartida Webxdc) y el bloque fortalezas **excluido por tu orden**. «1×1» de 1.8.2 hoy no es una afirmación defendible para el juego completo.

## 2. Matriz funcional por área (1.8.2 → port)

| # | Área de 1.8.2 (módulos fuente) | Port nativo | 1×1 verificado |
|---|---|---|---|
| A1 | **Inventario y botín atómico** (`inventory.js`, `cargo`, botes de la 1.8.2) | `src/inventory.hpp` + `*_253` (orden del usuario 253) | ✅ **B(1)** — 2147 vectores, 4123 checks, 0 divergencias (ronda-266) |
| A2 | **Ecología/suelo** (`scene_game.js`, `vegetation.js`, `mining.js`) | `src/ecology.hpp`, `flora_*`, `meadow/prairie` | ✅ **B(2)** — 1040 vectores, 3120 checks, 0 divergencias (ronda-268) |
| A3 | **Guardado «Continuar» y oráculo de selección** (`saves.js`) | `save_repository.hpp`, `journey_autosave.hpp`, Δ save-261 (order), Δ edición262 | ✅ **B(3) parcial** — 1500 vec / 6150 vec, 0 divergencias |
| A4 | **Ediciones de guardado y edad** (`edition.js`, `save_file.js`) | `src/edition.hpp` (nuevo kernel) | ✅ B(3) parcial (ronda-262) |
| F1 | **Exploración y mundo**: semilla, 10 biomas, relieve, clima día/noche, cuevas/agua/hielo/lava, fauna/flora, vestigios, puestos, refugios (`world`, `environment`, `weather`, `land_*`, `grotto_field`, `vestige_*`, `prairie_*`, `meadow_*`) | Amplia superficie portada (`world_generation`, `journey_scene`, `galaxy`, `grotto_field`, `vestige_*`, …) | ❌ sin oráculo; superifice de semillas/generación no demostrada 1×1 |
| F2 | **EVA y supervivencia**: movimiento/salto/jetpack, teclado/mando, minería, mochila/favoritos/bodega, salud/escudo, traje EVA + upgrades, combustible EVA/nave, herramientas, comercio, hábitats, señales/registros/mapas (`player`, `foot_aim`, `tool`, `mining`, `liquid_suit`, `eva_upgrades`, `gear_*`, `workshop_panel`, `habitat`) | Superficie amplia (`eva_*`, `drill`, `inventory*`, `workshop`, `equipment?`, `trade`, `habitat_*`) | ❌ sin oráculo (salvo inventario y ecología) |
| F3 | **Nave y vuelo**: rampa, despegue/aterrizaje, Alondra, Alcaudón/AC-01 interceptor, combate orbital/terrestre (`ship`, `flight_*`, `alcaudon_model`, `foe_siege` no) | Superficie amplia (`ship_*`, `flight_*`, `alcaudon_model`, `sortie_*`, AC-01 rondas 245–251) | ❌ sin oráculo (AC-01: orden CPU propia, no volcado de JS) |
| F4 | **Astillero orbital y abordaje**: visita, yardo, cubierta (`yard_*`, `boarding_ledger`) | Superficie amplia (`yard_*`) | ❌ sin oráculo |
| F5 | **Vestigios e interiores/refugios/hábitat/colonias** (`vestige_*`, `habitat`, `interior`) | Superficie amplia (`vestige_*`, `habitat_*`, `vestige_*`) | ❌ sin oráculo |
| F6 | **Generación de la película/intro y título** (`scene_intro`, `intro_*`, `scene_title`, `title_*`) | Implementada (ronda-254: intro MIDI + procedural; CI) | ❌ sin oráculo; localmente no verificado (SDL/GL, CI-only) |
| F7 | **Interfaz clásica y Journey**: paneles, pausa, catálogos, atlas, libro de cuentas, cartas, gustos (`hud`, `*_ink`, `*_panel`, `*_ui`, `atlas_chart`, `deck_radio`, …) | Extensa superficie clásica portada (rondas 168–215) + Journey | ❌ sin oráculo; paridad visual y dimensional no comprobada |
| F8 | **Audio**: 146 cues (5 camas, 120 efectos, 21 tonos) + 13 MIDI/SF3 | 142/146 cableados (4 pending **por orden**: chartStamp/drillTick/hazardBurn/mineOre); mixer/SF3 en árbol; hashes verificados | ⚠️ inventario/hashes ✅; paridad audible NO probada (escucha física imposible aquí) |
| F9 | **Menú «NOVEDADES 1.8.x» y Créditos** | Implementada (ronda-244, bloques verbatim) | ⚠️ presencia, no paridad visual |
| F10 | **Expedición compartida Webxdc + capa social** (presencia, chat, colonias, amistades/rivales/facciones/flota, relevo entre aparatos, tarjetas privadas, libros de relaciones) — ≈35/227 módulos sobre el adjunto DC: `chat_desk`, `chat_log`, `channels_desk`, `comms_rail`, `deck_radio`, `crew_*`, `faction_*`, `fleet_*`, `foe_log/port`, `friend_*`, `relation_log`, `private_*`, `place_card`, `pilot_*`, `active_desk`, `hand_*`, `handoff*`, `expedition_log`, `course_log`, `dig_port`, `port_counter`, `cargo` DC-sync… | **Sin equivalente** (por arquitectura: port nativo PC single-player) | 🚫 fuera por arquitectura / decisión del usuario pendiente (declarar exclusión formal como asedio) |
| F20 | **Menú de pruebas del desarrollador** (`banco.js` — acceso secreto 5 toques, interruptores EVA/filtros/AC/munición/créditos; persistencia `voyager.banco.v1`) | `src/dev_banco.hpp` + panel «Banco» oculto en `frontend.hpp` (sólo título, 5 toques de puntero ≤3 s); concesión en memoria por propietario (`Journey::devBenchGrant` … `YardTransit::depart(semilla)` … `supply::devBenchGrantState`); semilla consumida al aceptar la llegada al taller; marcas **consumidas al entrar** (sólo próxima expedición) | ❌ sin oráculo (la web no lo tiene); suite CPU `tests/banco272_tests.cpp` (BANCO272_CPU_PASS checks=69) cableada en el barrido (70 suites); contrato CI272 verde; runtime SDL/GL no ejercitable en este entorno (sin SDL2/GL): **harness `tests/banco272_sdl_tests.cpp` cableado en full-validation (Xvfb+Mesa); evidencia OBSERVADA VERDE** (run 51112849219, 78bd8d7: paso «Run banco272_sdl_tests» SUCCESS; b12dee4: run 51082528203 VERDE); BANCO272_CPU_PASS checks=69 re-verificado sobre el árbol combinado; `-fsyntax-only` del harness con headers reales (exit 0); «Nueva F0» no portado por orden |
| F11 | **Fortalezas planetarias, guarnición y F0** (`fortress`, `fort_*`, `foe_siege`, `blockade`) | Presente en el árbol (`fortress_inside.hpp`, …) pero **congelada por orden** | 🚫 exclusión del usuario (2026-12-21); no se toca ni se verifica |
| F12 | **Textos i18n es/en + fuentes** (`texts.js`, 1223 líneas, es/en) | Textos 1.8.2 filtrados/verbatim en árbol (p.ej. `changelog_data.hpp`); i18n dinámica PC no auditada | ⚠️ presencia parcial; cobertura es/en no auditada |
| F13 | **Input táctil/Webxdc** (tacto, mandos genéricos del host) | Teclado + SDL pad (`pc_controls`, `sdl_pad`); **tacto no existe** | Parcialmente fuera por plataforma (decisión) |
| F14 | **Empaquetado Webxdc** (`voyager.xdc` ≈ 2,76 MiB, `make.py`, XDC manifest) | **N/A por diseño** (binarios Linux i686/x86_64, `build-release.yml`) | 🚫 fuera por plataforma |
| F15 | **Motor/TD2D + Canvas 2D** (`engine/render/renderer/viewport/input/effects` del JS) | Reescrito: C++17 + SDL2 + **GL 1.4** fijo; no es port del TD2D | 🚫/❌ paridad de motor NO aplica; paridad de salida NO verificada (§3) |
| F16 | **Diagnóstico y utilidades** (`diagnostics`, `util`, `effects`, `i18n`, `audio` núcleo) | Equivalentes parciales repartidos (`journey_diagnostics`, `gl_frame_check`, …) | ❌ sin oráculo |

Censo de nombres: de los 227 módulos fuente, **28** tienen homónimo nativo directo, **80** una familia con la misma raíz (p.ej. `flight_*`↔`flight_*`), y **119** no comparten nombre de fichero (la mayoría existe bajo otros nombres: `hud`→`journey_hud/classic_hud`, `audio`→`journey_audio*`; **≈35** sin ningún rastro literal en `src/` — lista pendiente de triaje manual; mezcla de renombrados legítimos y huecos genuinos). Los nombres que faltan por completo del port, por contenido, incluyen toda la capa F10, `foot_aim`, `tool.js`, `dig_port`, `mill`, `live_motion/live_watch`, `place_card`, `wreck_art`, etc. → el triaje debe hacerse fichero a fichero antes de declarar un número de paridad.

## 3. Qué falta para «1×1 en gráficos»: todo

- **0 comparaciones píxel/GL contra 1.8.2** existen en el repo. El oráculo hoy es CPU y datos (bolsas, ordén de guardado), nunca imagen.
- La pila divergente (`Canvas 2D + TD2D` vs `SDL2 + GL 1.4 fijo`) implica que «mismo píxel» es imposible en sentido estricto; un 1×1 gráfico de 1.8.2 exigiría **reescribir el renderer** al de TD2D — o aceptar paridad **perceptiva/estructural** (mismos elementos, composición, timing, paletas).
- **Fase C está bloqueada por decisión tuya** («aplazada sin método», 2026-12-21). Sin método no hay barra que rellenar: las opciones son (a) raster software CPU + diff de salidas contra `test/shots` de 1.8.2 para N escenas-ancla; (b) criterio de aceptación «mismos assets/animación/orden de dibujo» verificado por inspección de datos + capturas; (c) declarar el 1×1 gráfico **fuera de alcance** y mantener identidad «base 1.8.2 (migración parcial)».
- Presets: el preset superior «Original» y los seis modos de presentación de 1.8.2 **no** tienen equivalente validado (presencia de `render_quality.hpp`/`quality.hpp` ≠ equivalencia).
- Audio no es gráfico pero va en el mismo ledger: 142/146 cableados, 4 pending por orden; la escucha física nunca se ha hecho (CI no oye).
- Hardware real (EM250/GMA950, i686 físico): **nunca medido**. Toda la evidencia es GitHub Actions (ubuntu-latest, Xvfb+Mesa).

## 4. Qué haría falta (alcance mínimo del 1×1 total)

1. **Decidir el ámbito del «1×1»** con dos exclusiones explícitas y escritas: (i) F10 capa Webxdc/DC (recomendación: excluir formalmente, como asedio; alternativa: documentar el relevo-entre-aparatos local exportar/importar como «parcial»), (ii) F13 landas/mandos. Sin esto no es un criterio, es una impresión.
2. **Triaje manual de los ≈35 módulos sin rastro literal** (un turno de auditoría, como ronda-271) y lista de puertos genuinamente inexistentes.
3. **Cerrar la capa verificación CPU/1×1** (Fase B ampliable) para, al menos: generación de mundo/semillas (F1), movimiento/minería/combate (F2–F3), astillero (F4), vestigios (F5), intro/título (F6). Misma receta que flora268: volcado verbatim del JS v1.8.2 a vectores + suite `tests/*.cpp` + cableado en `run-cpu-sweep.py`.
4. **Auditoría de cobertura de textos i18n** es/en (prioridad baja; verificable mecánicamente).
5. **Método gráfico (Fase C) o exclusión formal** — decisión tuya; sin ella «1×1 gráficos» queda en 0 % documentado.
6. **Asistencia a 1.8.2 real**: validación en Webxdc/Delta Chat real **no existe tampoco para 1.8.2** (los propios documentos de 1.8.2 declaran pendientes escucha física y dispositivos) — es decir, el 1×1 absoluto tampoco puede usar «1.8.2 en dispositivo» como oráculo hoy.
7. **Reincorporar asedio/fortalezas sólo como decisión explícita tuya** con una nueva oración de ámbito (hoy: intangibles).

## 5. Lo que hoy sí es seguro

- Base 1.8.2 verificada byte a byte (796/796, tag público independiente del zip de Drive).
- Inventario y ecología con oráculo 1×1 y cero divergencias; guardado «Continuar» y ediciones de guardado con oráculo dedicado.
- Identidad honesta del binario («migracion parcial»), exclusiones intactas, BULL/bump disciplinados, release v0.247.0.
- 33 comprobaciones en `check-all` (30/30 static, 31/31 full) + 29 contratos CI + full-validation SDL/GL+CPU verde.

**Diagnóstico en una línea: el port es un juego grande y bastante maduro, construido sobre la base correcta y con disciplina de proceso excelente, pero hoy sólo ≈2 sistemas (inventario, ecología) más 2 núcleos de guardado están demostrados 1×1; el resto es «implementado a ojo del autor del port, sin cotejo», la capa multijugador es inexistente por arquitectura y los gráficos son un lienzo en blanco pendiente de tu decisión de método.**

## 6. Referencias

- Tag v1.8.2: commit `2ddc71929c8f1a81d9c3ec7465a0da4721002e5c` (api.github.com/tarball; idéntico al zip de Drive 796/796 sha256 — `BASE-182-DELTA-252.json`).
- 1.8.2 oficial: `docs/IMPLEMENTACION.md`, `docs/ESTADO-DEL-PROYECTO.md`, `docs/ROADMAP.md` (árbol v1.8.2 extraído a `/tmp/v182/…`, no commiteado).
- Port: `README.md` (270 rondas; ronda-271 slices), `reference/BASE-182-DELTA-252.json`, `rounds/000253…000271`, `INFORME-ESTADO-Y-PROGRESO-2026-12-22.md`.
