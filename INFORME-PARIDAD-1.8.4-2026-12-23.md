# Informe de progreso del port frente a la versión 1.8.4 de la XDC

**Fecha:** 2026-12-23 (ronda-279) · **Base de referencia:** VOYAGER XDC **1.8.4** (tag público
`v1.8.4`, commit `77324049b9b20b6ffefd0fa1eff5d886070adad3`) · **Port:** `VY_PORT_VERSION 0.247.1`
(`VY_BASE_VERSION 1.8.4`) · **Carácter:** referencia **1.8.4 PARCIAL** — usable es «base 1.8.4» en
todas las afirmaciones siguientes; «parcial» significa que **no** hay paridad funcional global
declarada ni demostrada, sino verificación 1×1 por subsistema (ver §4).

Este informe sustituye, como foto de estado, a `INFORME-ESTADO-Y-PROGRESO-2026-12-22.md` e
`INFORME-PARIDAD-1X1-1.8.2-2026-12-22.md`, que se conservan como historia fechada. La fuente de
verdad operativa sigue siendo `reference/active-version.json` (identidad, alcance, diferidos) y
los manifiestos de `rounds/` (qué se hizo y cómo se verificó, ronda a ronda). Desde esta ronda,
cada ronda deja la documentación al día en el mismo commit (regla en el README, «Reglas al
continuar»); este informe se actualiza cuando cambia el estado macro, no en cada ronda menor.

## 1. Resumen ejecutivo

- **La base es la 1.8.4 desde la ronda-273** (2026-12-23): el espejo del tag público v1.8.4 se
  verificó byte a byte contra un clon `--depth 1` del mismo tag (`diff -rq` vacío; tarball
  sha256 `82ddf80c…5413a09e` en la ronda-278) y quedó fijado en `reference/BASE-184-DELTA-273.json`
  (802 entradas: 751 iguales / 34 cambiadas / 6 nuevas / 11 eliminadas frente a 1.8.2).
- **Método de verificación:** oráculos **ejecutados desde el JS real** (node) con vectores
  deterministas y control negativo (mutar un vector ⇒ FAIL), más contratos estáticos por ronda
  (`tools/check-ciNNN.py`, registrados en `tools/check-all.py`: **41 entradas** tras la 279) y un
  barrido CPU en CI de **77 suites** (`tools/run-cpu-sweep.py`, rondas 259–278). Las suites SDL/GL
  solo se verifican en CI (xvfb); el sandbox de desarrollo no tiene SDL2 y nunca se afirma un
  PASS SDL/GL local.
- **Oráculos 1.8.2 reutilizados solo donde son válidos:** las suites 261 (Continuar), 262
  (edición), 266 (inventario) y 268 (flora) se generaron contra el tag v1.8.2; la ronda-273
  verificó que los módulos implicados son **byte-idénticos en el árbol 1.8.4**, así que esos
  oráculos siguen siendo evidencia 1.8.4. Todo lo nuevo desde la 273 se verifica contra el JS
  1.8.4 real (274–278).
- **Audio cerrado:** 146 cues cableados, **pending = 0** (la ronda-276 cerró los 4 últimos;
  inventario central en `tools/wired-cues.json`, verificado por `tools/check-wired.py`).
- **Fortaleza:** autorizada por orden expresa (ronda-277) con decisión de **paquete completo**
  (planetaria + F0 + asedio orbital + oleadas + «Nueva F0» del Banco) implementado por
  sub-bloques. El sub-bloque 1 (ronda-278) portó y verificó 1×1 las **capas puras** (interior,
  bloqueo orbital, cuotas de superficie; 1820 casos de oráculo). La fortaleza **sigue sin ser
  visitable**: quedan los sub-bloques de visitabilidad planetaria, runtime de interior/F0,
  asedio en flujo y la entrada del Banco.
- **Sin bump en las rondas 271–279** más allá del autorizado 0.247.1 (publicado para 271–276);
  merge/tag/release solo con orden expresa y CI verde observado.

## 2. Estado por subsistema

Leyenda: **1×1** = verificado contra oráculo ejecutado desde el JS real (o equivalencia
bit-a-bit demostrada); **portado** = implementado y ejercitado por suites existentes;
**adaptado** = comportamiento equivalente por otra vía, declarado como tal en su manifiesto;
**pendiente** = no implementado o no verificable todavía.

| Subsistema | Estado | Evidencia principal | Pendiente conocido |
|---|---|---|---|
| Catálogo y generación (sistemas, planetas, asignación de fortaleza) | 1×1 (parcial por piezas) | `assignFortress` ≡ `fortress.js` (tabla *assign*, ronda-278); suites de catálogo en el barrido (`catalog_console_tests`…) | — |
| Viaje orbital, aterrizaje y salto (journey) | Portado | Suites `journey81_*`, `portal243` (GL, solo CI); cues 263/264 cableados con call-sites reales | Destinos fortaleza: compuerta vigente (sub-bloque 2) |
| Superficie y expedición (mundo, cueva, robots, vetas, sitios) | Portado + 1×1 por piezas | Flora/ecología 1×1 (268, 1040 vectores) + flora reciente e índice espacial (276); cuotas de superficie fortaleza 1×1 (278) | Suite `flora209` stale excluida (no cableada); el comportamiento actual lo cubre 268/276 |
| Flora reciente y gesto tap sin puntero | 1×1 | `plantInReach`/`treeInReach` (276) contra `vegetation.js`/`world.js` 1.8.4, con fallback lineal exacto | — |
| Haz de herramienta en expedición (`drawToolAim`) | Portado | Completo en journey (276); clásico desde 274 | Verificación visual solo vía CI xvfb |
| Relieve de cueva | Portado | Mismo `Field`/atlas que el clásico, en expedición (274 sesión, 276 expedición) | Idem anterior |
| Interior de nave y muelle D0 | Portado | Suites `deck139`, `station138`… en el barrido | Entrada F0 («Nueva F0») pendiente (ver fortaleza) |
| Inventario y carga | 1×1 | Oráculo `inventory.js` (266; byte-idéntico en 1.8.4, verificado en 273): 2147 vectores, rechazo atómico | — |
| Guardados: «Continuar» y edición | 1×1 | Oráculos `saves.js`/`save_file.js` (261: 1500 vectores/ORDER2; 262: edición); formato `.vyn` propio documentado | Sin versión de edición embebida en el sobre (diferencia declarada en 261) |
| Audio (146 cues + MIDI) | Cableado completo | Inventario central 146 wired / 0 pending (`check-wired.py`); motor probado en CI/headless, no en hardware | Nada en inventario; la escucha en hardware no se certifica |
| UI, título y menús | Portado (+ 1×1 por piezas) | UX 275 (borrado/sobreescritura explícitos, menús); cues de apertura 264 **adaptados** (analog mapping declarado, no 1:1) | Cartas/atlas de fortaleza con rótulo «APLAZADA» hasta su sub-bloque |
| Banco de pruebas DEV (`voyager.banco.v1`) | Portado | 272: 13 interruptores ≡ `banco.js`, persistencia y consumo al entrar | Entrada «Nueva F0» (`startFortress`) pendiente |
| **Fortaleza (paquete completo)** | **Capas puras 1×1 (278); jugable pendiente** | Interior puro (`fort_inside.js`: salas dinámicas, cofres de materiales, botín/HP/resto persistidos), bloqueo orbital (`blockade.js`), cuotas (`fort_ground.js`): 1820 casos de oráculo JS 1.8.4 real | Visitabilidad planetaria; runtime F0 completo (`fort_watch`, fuerzaco­fres); asedio en flujo; oleadas |
| Rendimiento | Proceso, sin cifras atribuidas | Medición antes que optimización (ronda-265); índice espacial de flora con fallback (276) | No se publican FPS de hardware no observado |

## 3. Cobertura de pruebas y CI (qué se ejecuta realmente)

- **Barrido CPU legado:** 77 suites compiladas y ejecutadas en cada push (`tools/run-cpu-sweep.py`,
  paso «Run legacy CPU sweep (77 suites, rondas 259-278)»), más un paso dedicado por ronda
  reciente (p. ej. `fort278`, `flora276`, `space274`…).
- **Contratos estáticos:** `tools/check-all.py` (41 entradas tras la 279; `--static` observado en
  verde local: 37 PASS sin fallos obligatorios, el resto son chequeos no-estáticos o de CI).
- **SDL/GL:** solo CI (build SDL/GL + batería xvfb). En local, los headers SDL no compilan en el
  sandbox; este informe no afirma ningún PASS de esa clase sin observación en CI.
- **Excluidas con razón** (cabecera de `tools/run-cpu-sweep.py`): suites que requieren SDL/GL;
  oráculos/corpus ausentes (`reference/*-1.6.7/*.jsonl.gz` no están en el repo — solo manifiestos;
  `field_tests` y la retirada `fort_tests` son casos de esta clase); referencias a headers
  ausentes; suites pesadas/sin verificar en verde (`flora209` stale, entre otras). Excluida ≠
  rota en silencio: cada exclusión está documentada en la cabecera del barrido o en su manifiesto.
- **Controles negativos:** las suites con oráculo ejecutan al menos un control de mutación
  (vector alterado ⇒ FAIL), verificado al añadir cada una (p. ej. 266, 268, 278).

## 4. Qué significa «PARCIAL» (límites de esta foto)

- No es una auditoría módulo a módulo del árbol 1.8.4 (791 ficheros JS): es el estado **por
  subsistemas** sostenido por manifiestos, suites y checkers ejecutados. Un censo exhaustivo
  JS↔C++ sería un trabajo mayor y no se afirma aquí.
- «Portado» no implica paridad 1×1 donde el manifiesto declara adaptación (p. ej. cues 264,
  runtime de interior 278): cada manifiesto dice qué es port directo y qué es adaptación.
- Las menciones a 1.6.7/1.8.2 que quedan en `rounds/`, `reference/` y los informes fechados son
  **historia exacta** (qué oráculo se usó y cuándo) y se conservan a propósito: son la evidencia
  de la verificación. La documentación *vigente* (este informe, README, `active-version.json`,
  `reference/README.md`, instrucciones de proceso) habla solo de la base 1.8.4 desde la ronda-279.
- Rendimiento: no se atribuyen FPS ni hardware probado (no se inventan PASS, FPS ni hardware
  verificado). El audio/MIDI se ha probado en CI y headless, no en hardware físico.

## 5. Pendientes priorizados

1. **Paquete fortaleza, sub-bloques siguientes** (autorizado 277, decidido paquete completo):
   visitabilidad planetaria (levantar compuertas de origen/destino solo en su ronda, adaptando
   checkers por convivencia justificada) → runtime de interior/F0 cableado (`fort_watch`,
   guardias por sala con `guardHp`, Screw-It-All, oleadas) → asedio orbital en flujo →
   «Nueva F0» del Banco. Las capas puras ya están verificadas (278) y actúan de oráculo interno.
2. **Recuperación opcional de corpus ausentes** (`reference/*-1.6.7/*.jsonl.gz`): solo si se
   decide regenerarlos desde su fuente, para resucitar suites excluidas como `field_tests`.
   No es bloqueante: su ausencia está documentada y esas suites no están cableadas.
3. **Observación de CI por entrega:** cada push se reporta con su evidencia real
   (LOCAL OBSERVADO vs PENDIENTE_EVIDENCIA); merge/tag/release exigen orden expresa + CI verde
   observado.

## 6. Referencias cruzadas

- Identidad y alcance vigentes: [`reference/active-version.json`](reference/active-version.json)
  (base 1.8.4, paquete fortaleza autorizado, diferidos actuales).
- Qué se hizo en cada ronda: [`rounds/`](rounds/) (manifiestos 000238–000278; el 279 es esta
  entrega documental).
- Cómo se verifica: [`tools/check-all.py`](tools/check-all.py) (registro de chequeos),
  [`tools/run-cpu-sweep.py`](tools/run-cpu-sweep.py) (barrido CPU), workflows en
  [`.github/workflows/`](.github/workflows/).
- Historia fechada (no reescribir): `INFORME-ESTADO-Y-PROGRESO-2026-12-22.md`,
  `INFORME-PARIDAD-1X1-1.8.2-2026-12-22.md`, `INFORME-PROCESO-RONDAS.md`,
  `INFORME-OPTIMIZACION-PROCESO-265.md`.
