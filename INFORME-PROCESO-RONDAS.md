# Informe — Cómo ejecuto cada ronda de implementaciones

> ⚠️ **SUPERSEDIDO EN PARTE (ronda-287):** la verificación «siempre, antes del push» de §2.1 queda
> sustituida por la **REGLA PRIORITARIA de verificación mínima** del README (sección «REGLA
> PRIORITARIA», de primera importancia): en local solo se corre lo imprescindible de cada cambio y
> el barrido completo lo ejecuta la CI del PR. Este informe se conserva como diagnóstico histórico
> fechado (2026-12-21).

**Alcance pedido por el usuario**: el proceso de cada ronda y las comprobaciones de rutina (no el
porte en sí del juego), para detectar dónde se pierde tiempo y cómo mejorarlo.

**Fecha**: 2026-12-21 · **Autor**: agente de la sesión · **Rama**: `arena/901cef20-voyager-native` (PR #24 abierto, sin merge)
**Estado de este fichero**: borrador de trabajo en la raíz del repo, SIN commit.

---

## 0. Resumen ejecutivo (TL;DR)

El proceso funciona — cada ronda entregada (261→264, más dos entregas de arreglo) terminó con CI verde
— pero escala mal. Los tres fallos concretos de esta sesión fueron:

1. **CI rojo evitable** en las rondas 262/263: los checkers estáticos *heredados* (audio241–243,
   sortie246–251, combat257, morph256) duplican el mismo predicado "pending sin call-site" y cada
   uno endurece su propia copia; ronda-263 solo sancionó sus checkers nuevos y la red quedó roja.
2. **Duración de CI de 30–40 min por entrega, y dos runs por entrega** (evento `push` y `pull_request`
   al mismo commit). El rojo se detectó a los ~7 minutos (paso 1.5 de ~70), pero una batería que
   falla exige saberlo *antes*, no 7 min después.
3. **Fricción de verificación local**: sin SDL/zlib de desarrollo local (`/tmp/zlib-fresh` creado a
   mano); `journey_audio.hpp` no se puede ni siquiera `-fsyntax-only` en local (277k+ líneas; el
   único árbitro es CI). El checker de allowlist (`check-travel238.py`, `check-license239.py`)
   exige árbol limpio antes de verificar, y obliga a commit → verificar → descubrir el fallo →
   enmendar.

**Propuesta de cambio mínimo con máximo retorno (P0)**:

- **Checkers con tabla compartida**: una única fuente viva de "qué cues están cableados y con qué
  ronda" (p. ej. `tools/wired-cues.json` generado/consumido por todos) y un solo checker genérico
  que deriva `pending` leyendo esa tabla. Eliminaría el ~85 % de las ediciones repetitivas por ronda.
- **`tools/check-all.sh`**: un comando que ejecute los ~21 checkers estáticos + los runners CPU
  afectados, y que *yo corra siempre antes del push*. Habría cazado el rojo de audio241 **en local**.
- **Workflow en 2 trabajos paralelos**: (a) *fast contracts* (estáticos; falla en <2 min) y
  (b) *CPU+SDL/GL* (el largo). Además `concurrency: cancel-in-progress` por rama para no pagar dos
  jobs de 32 min por entrega.
- **Script de bootstrap local** (`tools/setup-local-env.sh`): vende `zlib` controlado a `/tmp` y
  genera stubs `-fsyntax-only` de SDL (parse-only, claramente marcados) para compilar
  `journey_audio.hpp` en local.

Estimación: P0 elimina por completo la clase de fallo "rojo por checker heredado" y recorta a la
mitad el tiempo de diagnóstico; cuesta ~1 ronda de trabajo ligero y no toca el juego ni el oráculo.

---

## 1. Cómo ejecuto una ronda — el ciclo completo

### Fase 0 · Reanudación / contexto (5–15 min)

Al retomar, leo el estado real antes de nada: `git log/status`, `README.md` (sección «Estado actual»),
`reference/active-version.json`, el manifest de la última ronda en `rounds/`, `git ls-remote` (HEAD ==
remoto). En esta sesión hubo además cortes por compactación del contexto; el `/tmp` está disponible
pero **no persistente garantizado** (`/tmp/zlib-fresh` se reconstruye a mano cada vez).

*Riesgo*: arrastrar supuestos de una sesión anterior sin validar HEAD/CI.
*Práctica*: confío en `git log`/`gh run list` como fuente de verdad, no en la memoria del agente.

### Fase 1 · Delimitación del alcance (anuncio previo)

Cada ronda arranca anunciando el alcance y sus exclusiones (p. ej. «chartStamp NO SE WIREA»,
«fortress/asedio/F0/oleadas excluidos», «sin bump 0.246.0 / 1.8.2», «merge solo con orden expresa»).
Las restricciones del usuario **nunca se negocian en la ronda**: se heredan tal cual. Cuando el
alcance lo fija el usuario me lo dice; cuando lo fija la evidencia (estado del oráculo), lo
anuncio antes de ejecutar (regla propia: *el estrechamiento de alcance exige anuncio*).

### Fase 2 · Evidencia del oráculo (fuente de la verdad)

La referencia 1.8.2 vive en `/tmp/voyager-182/1.8.2` (SOLO lectura; árbol verificado por sha256 del
tag v1.8.2, 796 archivos, mismo método en todas las rondas). Todo hallazgo se sustenta en
`path:line` verificadas (p. ej. `scene_game.js:808`, `ice_beacon.js:253`). **Jamás** se porta de
memoria ni se inventa un trigger; si un call-site no existe en el oráculo, el cue no se cablea
(drillTick/hazardBurn/mineOre, documentados como hueco).

### Fase 3 · Localización del análogo nativo

Se busca el punto del port equivalente al call-site del JS (grep sistemático: `CargoOpen`,
`OrbitOpen`, `playMenu`, `perform()`, `Outcome`). Regla:

- edición **solo aditiva** en el juego (nuevos tags/Stats, líneas sueltas; nunca reestructurar
  simulación/textos/guardado),
- **sustitución** del emisor por el asset (no layering: el asset *sustituye* al oscilador, regla
  establecida en 240/242/252/263),
- amp de bound(ganancia_JS/0.28) documentado en el manifest.

### Fase 4 · Implementación mínima + documentación simultánea

Cada ronda entrega: código (aditivo), **manifest** `rounds/000NNN-*.json` con procedencia, método,
riesgo residual y checks, **README** (encabezado «Estado actual (ronda-NNN)» + contadores 238–XXX +
nuevas líneas de atribución), **`tools/check-ciNNN.py`** nuevo, paso nuevo en el workflow CI,
**y el retro-ajuste de checkers antiguos** que escanean el mismo predicado.

*Esta última parte es la que consume y la que ha fallado.* Ver F2 abajo.

### Fase 5 · Verificación local (la parte crítica)

Se ejecuta en este orden efectivo:

1. `git status --short` — esperamos que **solo** estén los ficheros previstos de la ronda
   (checkers estrictos rechazan "cambios locales no previstos"; es una guarda deseada).
2. Rebuild + run de las CPU suites afectadas (`journey80`/`81`, `travel223`/`229`, `autosave91`,
   `ground_cargo112`, `initial_ground113`) con g++ `-O2` y zlib vendido en `/tmp/zlib-fresh`.
   Se verifica el contador exacto de checks (p. ej. `JOURNEY80_CPU_PASS tours=6 checks=1350`).
3. Batería estática de checkers (`check-ci258..264`, `check-audio24x`, `check-sortie*`, …).
4. Todo lo que requiera SDL/GL **no se verifica localmente** — se delega en CI (árbitro final).

### Fase 6 · Entrega: commit + push

Un solo commit por entrega, log en español (evidencias, consecuencias, exclusiones), trailer
`Co-authored-by: arena-ai-coding-agent[bot]`, **un push por entrega** (orden del usuario), PR
invariablemente sin merge salvo orden expresa. Sin bump (0.246.0 / VY_BASE_VERSION 1.8.2).

### Fase 7 · Cierre y reporte

Espero CI (32–40 min típicos), confirmo pasos en verde (`gh run view --json jobs`), reporto al
usuario entregable, verde y siguiente paso. Si algo rojo: diagnostico (bisect con worktree,
snapshots anteriores), arreglo mínimo, **nueva entrega** (sin forzar el historial).

---

## 2. Comprobaciones de rutina — mapa exhaustivo

### 2.1 Locales (siempre, antes del push)

| # | Comprobación | Qué certifica | Estado en la práctica |
|---|---|---|---|
| L1 | `git status --porcelain` vacío salvo ficheros de la ronda | Allowlist estricto | Funcionó; obligó a commit temprano (amended dc2607ba por enmienda de doc) |
| L2 | CPU suites afectadas recompiladas y verdes (contadores) | No-regresión del modelo | ✅ 10 suites verificadas esta sesión |
| L3 | `check-ciNNN.py` de la ronda | Contrato de la ronda | ✅ |
| L4 | Batería de checkers estáticos anteriores | Convivencia | ⚠️ Faltó audio241 en 263 (el rojo) |
| L5 | `-fsyntax-only` de cabeceras tocadas | Compilabilidad | ⚠️ Imposible sin SDL (`journey_audio.hpp`) |
| L6 | `check-travel238.py` / `check-license239.py` (árbol limpio) | Baseline 238 y licencia | ✅ pero exige commit previo |
| L7 | `g++` UBSan/ASan puntual | Rastrear UB | ⚠️ OOM-killed `cc1plus` (memoria); el diagnóstico 262 vino de una UBSan previa |

### 2.2 En CI (árbitro final; solo vía Xvfb+Mesa)

Trabajo único `SDL/GL checks (Xvfb + Mesa, software GL 1.4)` en `sdl-tests.yml`, ~70 pasos:
build SDL/GL · `travel238` (CPU) · contratos estáticos 240–264 · CPU contracts (journey79/80,
travel221/223/229, flames222, panorama*, save, inventory253…) · **legacy CPU sweep** (~65 suites, 4 hilos) ·
`portal243_sdl_tests` · `suit125_sdl_tests` · `EVA220` + compile-check de `journey_host.hpp`.

Coste observado de una corrida verde: **30–33 min**; roja típica: **3–8 min** (falla rápido en el
paso correspondiente). Eventos por entrega: **2** (`push` + `pull_request`) → **~60–66 min de compute
por entrega**. Un run `push` quedó atascado 39 min con `updatedAt` congelado y terminó en éxito
(instancia de GitHub, fuera de nuestro control, pero sin caché ni cancel-in-progress).

### 2.3 Guardias de árbol y de identidad (todas las rondas)

Identidad `0.246.0` / `VY_BASE_VERSION 1.8.2` · sin bump · identidad reproducible por checkers ·
"un push por entrega" · merge/tag/release **solo con orden expresa** · exclusiones
fortress/asedio/F0/oleadas · técnica "asset sustituye oscilador, no layering" · slots de 146 cues
contables en manifiestos.

---

## 3. Evidencia medida de esta sesión (últimas 24 h)

| Entrega | SHA | Churn (ficheros) | Resultado | Lección |
|---|---|---|---|---|
| Ronda-262 | 62982b6 | 15 | CI rojo (UB `return m;` → travel223 SEGV en travel238) | Falta de verificación UB local; nació de una extensión aditiva de capture() que eliminó el `return m;` |
| Ronda-262 (fix) | dc2607ba | 2 | CI rojo en paso **audio241** (push y PR) | La convivencia de checkers heredados es el punto frágil (descubierto tarde) |
| Ronda-263 | 4ebae23 | 14 | CI rojo en paso **travel238** (push y PR) | El UB sobrevivió a la ronda siguiente; localmente las suites solo se habían recompilado en -O2 sin UBSan |
| Ronda-263 (fix) | 566f4e3 | 11 | Verde (push 39m39s / PR 32m15s) | El patrón quedó claro, pero es mantenimiento reactivo |
| Ronda-264 | e612a49 | 23 (incl. ~15 checkers) | Verde (push 30m9s / PR 32m32s) | Pude anticiparlo: apliqué "retro-sanción" completa, verde a la primera |

**Observación**: ronda = 14–23 ficheros, de los que **11–15 son checkers estáticos**, no el juego.
La parte "portar" es 2–4 ficheros; el resto es burocracia de contratos.

Notas de higiene de proceso detectadas hoy:
- `dc2607ba` fue **enmendado dos veces** (log por reword) — commit antes que auditoría completa.
- `/tmp/zlib-fresh` hecho a mano cada vez; no persiste garantizado entre entornos.
- Un run duplicado por entrega (push + PR al mismo SHA).
- Los rojos de 261/262/263 se detectaron vía CI con retraso (hasta 4 días de latencia: el UB nació en 62982b6 y su diagnóstico local llegó con 262fix), no en local.

---

## 4. Mapa de fricciones y diagnóstico

**F1 · Duplicación estructural de checkers estáticos (causa raíz de ~80 % del dolor).**
Cada ronda aparece N checkers que escanean "pending sin call-site" con sus propias copias de
`WIRED_251/256/263/264` y aserciones `pending == K`. Añadir un cue ⇒ tocar ~15 ficheros a mano
(incluida la prosa de los mensajes). Es O(coste por ronda) × O(rondas), y ya falló dos veces.

**F2 · Retro-sanción reactiva y tardía.**
263→fix tuvo que re-sancionar a posteriori lo que la ronda ya sabía. El propio Fix-commit lo
documenta ("CI en ronda-263 no extendió los checkers heredados 241–251/256"). Se detecta solo en CI
y una entrega después.

**F3 · Contador de rondas "238–264" repartido en ≥ 8 checkers + README + workflow.**
Bug clásico de "bump del número mágico". La ronda-261 necesitó un fix específico de contador (62f6c05) por lo mismo.

**F4 · Runs duplicados push+PR y sin cancelación.**
2 × 32 min por entrega, más un zombie run observado. Compute desperdiciado y ruido de estado en la PR.

**F5 · Feedback loop largo (≥ 32 min) y lineal (un job con ~70 pasos).**
Un error de estático cuesta 7 min de espera aunque sea trivial. Retraso real diagnosticable mejorado.

**F6 · Verificación local imposible para capas audio/SDL.**
Sin SDL local; zlib manual; no hay `-fsyntax-only` real para `journey_audio.hpp`. El gate real es CI
y solo CI. Cualquier typo de tipo/nombre en ese fichero se detecta 30 min después.

**F7 · Dependencia de `/tmp` hecho a mano y de memoria del contexto.**
`/tmp/zlib-fresh`, `/tmp/voyager-182/1.8.2` (oráculo), suites recompiladas ad hoc — nada está
scriptado ni es reproducible bajo órdenes del usuario en otra máquina.

**F8 · Commit → verificar → enmendar.**
Las guardas estrictas ("árbol limpio") fuerzan este ciclo y producen enmiendas (dc2607ba ×2).

**F9 · Manifiestos con riesgo de drift (README ↔ rounds/ ↔ checkers ↔ workflow).**
La misma lista "4 de los 146 cues restantes" vive en 4 sitios; solo los checkers la verifican, y tarde.

**F10 · Sin telemetría de proceso propia.**
Nada registra coste por ronda (CI wall time, churn, rework). Se desconoce el factor de éxito real por
etiqueta de ronda; las propuestas de mejora no pueden apuntarse a coste medido.

---

## 5. Propuestas de mejora (priorizadas)

### P0.1 — Tabla compartida de cues cableados (elimina F1/F2/F3/F9)

Un único fichero vivo `tools/wired-cues.json`, actualizado **solo en la ronda que cablea**, con:
```json
{ "251": ["acRay","..."], "256": ["morphWings","..."], "263": ["beaconPing","jumpCharge","uiTick","uiCancel","uiConfirm"], "264": ["uiOpen"] }
```
Un `tools/check-wired.py` que: (a) verifique que **cada** pending de `rounds/000243-*.json` sigue
sin call-site salvo que esté en la tabla; (b) verifique que todo id en la tabla tiene ≥ 1 call-site;
(c) verifique identidad 0.246.0/1.8.2. Los antiguos `check-audio241..243/sortie*/combat257/morph256`
quedan como stubs que invocan el compartido (o se retiran) — con el conjunto comprobado registrado en git.

*Efecto*: próxima ronda toca 1 checker, no 15. *Esfuerzo*: 1 ronda ligera. *Riesgo*: medio (churn
inicial grande pero mecánico y verificable por CI).

### P0.2 — `tools/check-all.sh` (puerta local previa al push)

Un solo comando: `python3 tools/check-all.py` que descubra **todos** `tools/check-*.py` con un
sniffer de allowlist (o por lista curada), los ejecute en orden determinista, reporte PASS/FAIL con
código de salida y elapsed por checker. Es el pre-push que hoy no existe — habría cazado el rojo de
audio241 en local. *Efecto*: 0 regresiones de checker escapadas por memoria. *Esfuerzo*: < 1 ronda-parte.

### P0.3 — Workflow CI en dos jobs paralelos + cancel-in-progress (elimina F4/F5)

- `fast-contracts` (ubuntu limpio, ~1–2 min): todos los checkers estáticos + `check-wired` (tras P0.1).
- `cpu-sdl-gl` (Xvfb/Mesa, el de siempre): build SDL/GL + CPU suites + sweep + sdl_tests.
- `concurrency: { group: "sdl-tests-${{ github.ref }}", cancel-in-progress: true }` (o solo por PR).

*Efecto*: rojo de contratos en <2 min; CI duplicado evitado. *Coste/beneficio*: alto y inmediato.

### P1.1 — Fuente única del contador de rondas

`reference/active-version.json` ya existe; añadir allí `round_floor: 238, round_cap: 264` y que los
checkers y el README lo consuman (regex única sobre ese JSON o variable de entorno inyectada por el
workflow). Cada ronda actualiza **un número en un fichero**.

### P1.2 — Bootstrap local reproducible `tools/setup-local-env.sh`

Construye/cachea `/tmp/zlib-fresh` (idempotente), descarga el oráculo a `/tmp` **solo si el usuario
lo autoriza**, y genera stubs SDL2 (`-fsyntax-only`) documentados como "parse-only, nunca para
juegar". Objetivo: que cualquier `journey_audio.hpp` se pre-compile en local antes del push.

### P1.3 — Consistencia de manifiestos (ataca F9)

`tools/check-manifests.py`: comprueba que `README` (N de 146 sin cablear), `rounds/000243`,
`rounds/000264` y la tabla P0.1 cuentan lo mismo. Falla el árbol cuando cualquiera de los tres se
desfasa. Elimina la clase "doc optimista vs evidencia".

### P2.1 — Telemetría de proceso

`rounds/METRICS.jsonl` (append-only): ronda, SHA, churn, minutos CI, nº de enmiendas, fallos
detectados (local/CI), para poder afinar (p. ej. detectar rondas con churn>20% checkers como
síntoma de F1). Coste: minutos.

### P2.2 — Checklist de cierre pre-commit

Lista corta pegada en el log de la ronda: diff auditado por líneas no relacionadas; ningún claim sin
fichero; sin amend; tree limpio; `check-all.py` verde. Formaliza lo que 262/263 me hicieron aprender.

### P2.3 — Plantilla de ronda (cookie-cutter)

`tools/new-round.sh NNN "título"` genera manifiesto + check-ciNNN.py + paso workflow + entrada
README desde esqueleto validado, eliminando copias/errores de manifiesto y docstring.

---

## 6. Lo que NO cambiaría (gates de proceso que hay que conservar)

- **Merge/tag/release solo con orden expresa** y **un push por entrega** (higiene de PR + revisión humana).
- **Regla "1×1 parity gate"**: ningún cambio de contenido batiendo contra la referencia sin verificación explícita 1×1 (aunque por ahora el 1.8.2 quede en contadores fijos).
- **Regla técnica "asset sustituye oscilador, nunca layering"** (identidad sonora y presupuesto "0 cues duplicados por frame").
- **Portar sin inventar triggers** (evidencia del oráculo o nada; los 4 huecos restantes lo confirman).
- **El oráculo es solo lectura y verificado por sha256** (796/796) — es la base de todo el método.
- **Manifest por ronda + README + checkers por ronda** (auditabilidad), aunque P0.1/P0.2 cambien cómo se expresan.
- **Sin bump** automático de identidad (los checkers fijan la 0.246.0 / 1.8.2; es deliberado).
- **Allowlist estricto** ("cambios locales no previstos") como guarda de scope — con P0.2 queda cómodo de usar.

---

## 7. Riesgos de las propias propuestas

- **P0.1** rompe la estructura actual de checkers: el retrofit tiene que correr verde el mismo día de
  su retirada (CI lo valida); conviene hacerlo en dos pasos (check-all antes, tabla después) para
  no perder la señal histórica. **No** se deben relajar los allowlists existentes ni la baseline 238.
- **P0.3**: separar trabajos puede enmascarar dependencias ocultas (p. ej. si `travel238` necesita
  algo del build SDL). Hay que mover pasos conservando orden de fallas. `cancel-in-progress` para PR
  puede cancelar evidencia útil en entregas encadenadas — acotarlo a `pull_request` y no a `main`.
- **P1.2** (stubs SDL): si alguien los deja entrar en un build real, jamás debe pasar el CI; dejar
  con nombre y ruta obvios (`vendor/sdl-stubs/README`).
- **P1.1**: README generado automáticamente puede destruir prosa útil; mejor `require()` con regex
  sobre un número único que el humano escribe.
- **P2.3**: plantilla que no incorpora Excepciones por ronda → riesgo de burocracia; mantener
  overrides explícitos.

---

## 8. Métricas de éxito si adoptamos P0

- "Rojo por convivencia de checkers" = **0** en las siguientes 3 rondas.
- Una entrega típica toca **≤ 5 ficheros "de juego" + ≤ 2 ficheros de proceso** (sin las ~15
  ediciones de checker) → diff de revisión humana mucho más corto.
- El primer rojo (si lo hay) aparece en **< 2 min** en CI y normalmente en local.
- El tiempo de espera de CI verificado por entrega baja de ~65 min (push+PR) a ~30–35 min con jobs paralelos.

---

## 9. Preguntas para el usuario

1. ¿Autorizas que implemente el paquete **P0.1 + P0.2 + P0.3** como una entrega nueva (p. ej.
   "ronda-265·proceso", sin bump), o prefieres solo los cambios de proceso sin entrar a Main?
2. ¿Mantener el oráculo `v1.8.2` como fuente canónica en `/tmp` o conviene un clon permanente
   versionado fuera del repo (p. ej. disco externo/Drive) con sha256 fijo — fuera de Git?
3. ¿Quieres que el contador de rondas 238–264 viva en un único JSON consumido por README/checkers
   (P1.1), o aceptas duplicarlo como hoy?
4. ¿Interesa además un informe por ronda en `rounds/` (formato METRICS, P2.1), o basta con el log
   del commit + CI?
5. ¿El merge de PR #24 al pasar CI + tu validación en hardware es la orden de cierre, o todavía no?
---

**Actualización (ronda-265, 2026-12-21):** este informe describía el proceso tal como era hasta la ronda-264. A partir de la ronda-265 el proceso cambia según `INSTRUCCIONES-IA-OPTIMIZACION-PROCESO-VOYAGER.md`: `tools/check-all.py` como entrada única local, inventario central `tools/wired-cues.json` + `check-wired.py` (los checkers heredados ya importan de `wired_core.py`, sin perder cobertura), CI en dos niveles (`fast-contracts` → `full-validation`), `setup-local-env.sh` y `check-manifests.py`. Detalle completo y evidencia en `INFORME-OPTIMIZACION-PROCESO-265.md`.
