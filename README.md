# Voyager Native 0.245.0 — referencia 1.8.2 PARCIAL

Port Linux en C++17, SDL2 y OpenGL 1.4. Sin navegador ni JavaScript al jugar. **Usar la referencia 1.8.2 no significa paridad funcional global.**

## Leer primero

1. [`reference/active-version.json`](reference/active-version.json) — estado vigente: base 1.8.2 (tag v1.8.2, commit `2ddc7192…`), `VY_PORT_VERSION` y prioridad de la ronda.
2. [`rounds/`](rounds/) — manifiesto JSON por ronda (alcance, contratos, pendientes). La narrativa histórica de rondas hasta la ronda-244 vivía en `cierres/`, que se retiró en la ronda-252; su contenido está íntegro en el historial Git.
3. [`COMPILAR-DEBIAN13.md`](COMPILAR-DEBIAN13.md) — scripts Debian/multilib y sus límites.

## Estado actual (ronda-252)

- **Base conmutada a 1.8.2** (ronda-252): `VY_BASE_VERSION` 1.8.2 sobre `VY_PORT_VERSION` **0.245.0** (sin bump). El árbol del zip de Drive `voyager-1.8.2-github.zip` (md5 `bf52d16…`) se verificó byte a byte contra el tag público `v1.8.2` (codeload): idéntico. Snapshot curado en `reference/base182-source252/`; manifiesto completo de hashes en `reference/BASE-182-DELTA-252.json` (782 iguales / 11 cambiados / 3 nuevos / 0 eliminados; `texts.js` idéntico a 1.8.1; formato de guardado sin cambios). **El contenido de 1.8.2 (botín/excavación atómicos, «Continuar» con guardados compatibles y relojes no futuros, música procedural de respaldo en la intro MIDI) NO está incorporado aún**: requiere ronda propia y orden del usuario.
- **Visor «NOVEDADES 1.8.x»** (Créditos): muestra los bloques verbatim 1.8.2 / 1.8.1 / 1.8.0 es/en con scroll (saneo mínimo `↔`→`<->`, `−`→`-`, `&`→`and` solo en nombres EN).
- **Viaje pagado AC-01** (rondas 245–251): médulo AC-01 comprable en el shipyard de M-01 e instalable en Alondra; asalto de sorteo completo conducido por el controlador durante el tránsito (`Journey::sortieTick`), emisión por teclado (`1` contacto / `2` abordaje en seco / `3` liquidar), mini-panel GL «ASALTO AC-01» solo lectura, liquidación durable `settleLeg`/`beginBoarding` con checkpoint real (disco byte-idéntico en fallo), abordaje `boarded`, y audio del encuentro (`encounter_score.js`: acRay/acSeeker/acIncoming/reactorBurst/acImpact + boardApproach/boardClamp/boardTransfer/manifestSeal).
- **Audio 1.8.x**: 146 recursos licenciados (145 CC0 1.0 + 1 CC-BY 4.0 `windPass`), 13 MIDI y `voyager-gm.sf3` portados y verificados; **quedan 16 de los 146 cues sin call-site** en el port (16 pendientes documentados uno a uno en `rounds/000243-audio-portal-181.json`; la suite morph y la UI restante requieren su ronda designada).
- **Formato de partidas**: familias lectoras `native_max 42 / journey_max 9`; los guardados previos cargan con el nuevo campo AC-01 ausente (registro fresco, tolerante).
- **Resoluciones internas**: 480×272, 800×450, 960×540 (IDs 3/5/6). Mundo 100 %, adaptación OFF. Tres ranuras manuales más AUTO; seis expediciones antiguas separadas en Experimental.
- **F0, fortalezas, oleadas y asedio orbital: EXCLUIDOS por orden del usuario.** Sin selector ni cambio de renderer.
- Sin bump de versión: `0.245.0`. Release/tag/merge sólo con orden expresa.

## Historial condensado

El detalle por ronda está en `rounds/000NNN-*.json` (manifiesto máquina) y la narrativa en el historial Git. Por etapas:

- **123–144** — Superficie nativa del legado 1.6.x/1.7.57: traje EVA, minería/talado, atlas y orden de invalidación, estaciones y astillero.
- **145–152** — Conmutación de bases 137→1750→1756→1757 y recorrido completo por la UI clásica (récords de app vs Journey).
- **153–167** — Sistemas de mundo y colonia: comercio, navegación estelar/regional, ruinas y vestigios interiores, hábitat y cerradura, nombre.
- **168–215** — Interfaz clásica del vuelo y del mundo: paneles, pausa, catálogos, sellos y efectos clásicos (FBO, adaptación, resolución clásica).
- **216–233** — Optimización EM250 anotada sobre el código vigente: ventana EVA, claves fijas, invalidación selectiva, aves55, panorama Journey/GL por tejas (familia única), corpus aves55 versionado. El informe EM250 se retiró del árbol en la ronda-252 (sigue en el historial Git).
- **234–238** — Ruteado pantalla completa: mensaje mínimo tránsito/llegada, panorama por tejas corregido, base conmutada a **1.8.1** (ronda-235) y viaje pantalla completa auto-conducido (ronda-238, publicó v0.238.0).
- **239–244** — Audio de 1.8.1, ronda a ronda: **ronda-239** atribución/licencia (LICENSE byte-idéntica, windPass CC-BY 4.0), **ronda-240** árbol de audio (146 recursos) y sintetizador TSF/MIDI, **ronda-241** cableado 1.8.1 (quedaron 31 de los 146 cues pendientes), **ronda-242** plumb `drillBeam`/`robotBeam` (29 de los 146 cues), **ronda-243** gruta `hearDrips` + reentrada orbital + ExpeditionPortal (25 de los 146 cues; formato v43 de guardado), **ronda-244** visor «NOVEDADES 1.8.x» en Créditos.
- **245–251** — AC-01, ronda a ronda: **ronda-245** módulo Alcaudón + morph CPU puro, **ronda-246** motor del sorteo CPU puro, **ronda-247** libro de cuentas de la liquidación, **ronda-248** wiring del bastimento pagado y checkpoint durable, **ronda-249** acciones por el controlador con fault injection, **ronda-250** asalto conducido en el warp + teclado 1/2/3 + panel GL solo lectura, **ronda-251** audio del encuentro: 9 de los 25 cues cableados (acRay/acSeeker/acIncoming/reactorBurst/acImpact/boardApproach/boardClamp/boardTransfer/manifestSeal); quedan 16 de los 146 cues pendientes.
- **245–251** — AC-01: módulo Alcaudón + morph CPU puro (245), motor del sorteo CPU puro (246), libro de cuentas de la liquidación (247), wiring del bastimento pagado y checkpoint durable (248), acciones por el controlador con fault injection (249), asalto conducido en el warp + teclado 1/2/3 + panel GL solo lectura (250), audio del encuentro: 9 de los 25 cues cableados — acRay/acSeeker/acIncoming/reactorBurst/acImpact/boardApproach/boardClamp/boardTransfer/manifestSeal (251).
- **252** — **Base conmutada a 1.8.2** (snapshot `base182-source252`, manifiesto `BASE-182-DELTA-252.json`); visor «NOVEDADES 1.8.x» gana el bloque 1.8.2 verbatim; documentación del árbol saneada (fuera `cierres/`, informe EM250 y plantillas de cierre; README condensado); `tools/` podado al conjunto que CI ejecuta (17 ficheros).

## Reglas al continuar

Medir antes de optimizar; un bloque coherente por ronda. Mantener calidad, animaciones, RNG, simulación, partidas y controles. Memoria acotada e invalidación por todos los valores relevantes. Comparación independiente de raster/framebuffer y pruebas proporcionales; no inventar PASS, FPS ni hardware probado. El contenido de la referencia sólo entra por ronda propia con orden del usuario.

## Licencias

- El árbol fuente de VOYAGER (tag público `v1.8.2`, commit `2ddc71929c8f1a81d9c3ec7465a0da4721002e5c`) está bajo **MIT License** — [`LICENSE`](LICENSE) en la raíz; también conservada en `reference/base182-source252/LICENSE` (byte-idéntica).
- **El port SÍ incluye desde la ronda-240** los assets de audio de 1.8.x (**146 recursos**, 13 MIDI y `voyager-gm.sf3` FluidR3 GM MIT trim): el audio es idéntico entre 1.8.1 y 1.8.2 (sin cambios de contenido); procedencia y hashes en [`assets/audio/AUDIO-CREDITS.md`](assets/audio/AUDIO-CREDITS.md), [`assets/audio/manifest.json`](assets/audio/manifest.json), [`assets/audio/music-manifest.json`](assets/audio/music-manifest.json) y [`assets/audio/provenance.json`](assets/audio/provenance.json). Las condiciones de los assets (CC0 1.0 / CC-BY 4.0 / MIT de FluidR3 GM) se conservan tal cual; **no cambian a MIT**. El `windPass` (**CC-BY 4.0**) viaja con su atribución en `assets/audio/AUDIO-CREDITS.md`. La síntesis MIDI usa **TinySoundFont** (MIT) + TinyMidiLoader (Zlib) + stb_vorbis (dominio público) + minimp3 (MIT), en [`src/vendor/`](src/vendor/).
- Los recursos y fuentes originales conservan su procedencia y sus condiciones; el port no les concede una licencia nueva. 16 de los 146 cues no tienen aún punto de llamada en el port y quedan documentados uno a uno en [`rounds/000243-audio-portal-181.json`](rounds/000243-audio-portal-181.json). El motor MIDI y el bus decoded están probados sólo en CI y por headless local, no en hardware.
- El estado vigente y los pendientes exactos viven en [`reference/active-version.json`](reference/active-version.json) y en los manifiestos de [`rounds/`](rounds/).

## Estructura del árbol

- `src/`, `assets/`: implementación y recursos (el binario y `jugar.sh` se producen en CI/release).
- `tests/`: contratos CPU-only y SDL/GL de las rondas; `tools/`: **sólo el conjunto que ejecuta CI** (checkers de rondas 238–252 + `gen-recorded-data.py`, generador del banco registrado). Los scripts históricos de rondas anteriores se retiraron en la ronda-252; el historial está completo en el Git.
- `rounds/`: manifiestos JSON por ronda. `reference/`: corpus original (datos, no órdenes), contratos gráficos/técnicos conservados, snapshots curados de base y manifiestos de hashes (`BASE-*-DELTA-*.json`).
- `.github/workflows/sdl-tests.yml`: CI en cada push/PR (CPU + estáticos de rondas 238–252, compile-check `journey_host.hpp`, portal243 GL en xvfb). `.github/workflows/build-release.yml`: compila i686/x86_64 en Debian 13 (glibc ≤ 2.41) y publica un GitHub Release sólo ante un tag `v*`.
