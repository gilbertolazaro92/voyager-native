# Informe de progreso del port frente a la versión 1.8.4 de la XDC

**Fecha:** 2026-12-23 (ronda-279; actualizada tras las rondas 280–281) · **Base de referencia:** VOYAGER XDC **1.8.4** (tag público
`v1.8.4`, commit `77324049b9b20b6ffefd0fa1eff5d886070adad3`) · **Port:** `VY_PORT_VERSION 0.247.1`
(`VY_BASE_VERSION 1.8.4`) · **Carácter:** referencia **1.8.4 PARCIAL** — usable es «base 1.8.4» en
todas las afirmaciones siguientes; «parcial» significa que **no** hay paridad funcional global
declarada ni demostrada, sino verificación 1×1 por subsistema (ver §4).

Este informe sustituye, como foto de estado, a `INFORME-ESTADO-Y-PROGRESO-2026-12-22.md` e
`INFORME-PARIDAD-1X1-1.8.2-2026-12-22.md`, que se conservan como historia fechada. La fuente de
verdad operativa sigue siendo `reference/active-version.json` (identidad, alcance, diferidos) y
los manifiestos de `rounds/` (qué se hizo y cómo se verificó, ronda a ronda). Desde esta ronda,
cada ronda deja la documentación al día en el mismo commit (regla en el README, «Reglas al
continuar»); este informe se actualiza cuando cambia el estado macro, y su foto resumida «Por partes» (§2 bis) se refresca en cada cierre de ronda.

## 1. Resumen ejecutivo

- **La base es la 1.8.4 desde la ronda-273** (2026-12-23): el espejo del tag público v1.8.4 se
  verificó byte a byte contra un clon `--depth 1` del mismo tag (`diff -rq` vacío; tarball
  sha256 `82ddf80c…5413a09e` en la ronda-278) y quedó fijado en `reference/BASE-184-DELTA-273.json`
  (802 entradas: 751 iguales / 34 cambiadas / 6 nuevas / 11 eliminadas frente a 1.8.2).
- **Método de verificación:** oráculos **ejecutados desde el JS real** (node) con vectores
  deterministas y control negativo (mutar un vector ⇒ FAIL), más contratos estáticos por ronda
  (`tools/check-ciNNN.py`, registrados en `tools/check-all.py`: **43 entradas** tras la 281) y un
  barrido CPU en CI de **78 suites** (`tools/run-cpu-sweep.py`, rondas 259–280). Las suites SDL/GL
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
  bloqueo orbital, cuotas de superficie; 1820 casos de oráculo). La fortaleza **ya es visitable en órbita** desde la ronda-280
  (sub-bloque 2: destino planetario natural, asedio `ships→sats→guns` en flujo y descenso
  `stationLanding`); el paquete quedó completo en las rondas 285 (interior F0 en flujo +
  «Nueva F0») y 286 (oleadas encadenadas).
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
| Viaje orbital, aterrizaje y salto (journey) | Portado | Suites `journey81_*`, `portal243` (GL, solo CI); cues 263/264 cableados con call-sites reales | Planetas fortaleza: destino natural desde la 280; la F0 de astillero sigue diferida |
| Superficie y expedición (mundo, cueva, robots, vetas, sitios) | Portado + 1×1 por piezas | Flora/ecología 1×1 (268, 1040 vectores) + flora reciente e índice espacial (276); cuotas de superficie fortaleza 1×1 (278) | Suite `flora209` stale excluida (no cableada); el comportamiento actual lo cubre 268/276 |
| Flora reciente y gesto tap sin puntero | 1×1 | `plantInReach`/`treeInReach` (276) contra `vegetation.js`/`world.js` 1.8.4, con fallback lineal exacto | — |
| Haz de herramienta en expedición (`drawToolAim`) | Portado | Completo en journey (276); clásico desde 274 | Verificación visual solo vía CI xvfb |
| Relieve de cueva | Portado | Mismo `Field`/atlas que el clásico, en expedición (274 sesión, 276 expedición) | Idem anterior |
| Interior de nave y muelle D0 | Portado | Suites `deck139`, `station138`… en el barrido | Entrada F0 («Nueva F0») cableada en la 285 (ver fortaleza) |
| Inventario y carga | 1×1 | Oráculo `inventory.js` (266; byte-idéntico en 1.8.4, verificado en 273): 2147 vectores, rechazo atómico | — |
| Guardados: «Continuar» y edición | 1×1 | Oráculos `saves.js`/`save_file.js` (261: 1500 vectores/ORDER2; 262: edición); formato `.vyn` propio documentado | Sin versión de edición embebida en el sobre (diferencia declarada en 261) |
| Audio (146 cues + MIDI) | Cableado completo | Inventario central 146 wired / 0 pending (`check-wired.py`); motor probado en CI/headless, no en hardware | Nada en inventario; la escucha en hardware no se certifica |
| UI, título y menús | Portado (+ 1×1 por piezas) | UX 275 (borrado/sobreescritura explícitos, menús); cues de apertura 264 **adaptados** (analog mapping declarado, no 1:1) | sin rótulos «aplazada»: la F0 se aborda tras el asedio desde la 285 (antes: solo para la F0 de astillero) |
| Banco de pruebas DEV (`voyager.banco.v1`) | Portado | 272: 13 interruptores ≡ `banco.js`, persistencia y consumo al entrar | Entrada «Nueva F0» cableada (285): botón del pie del Banco, marca `fortressTest` persistida y aviso «F0 · PRUEBA» |
| **Fortaleza (paquete completo)** | **Capas puras 1×1 (278); asedio orbital y oleadas encadenadas (280/286); interior F0 jugable + «Nueva F0» (285)** | Interior puro (`fort_inside.js`: salas dinámicas, cofres de materiales, botín/HP/resto persistidos), bloqueo orbital (`blockade.js`), cuotas (`fort_ground.js`): 1820 casos de oráculo JS 1.8.4 real; runtime F0 en flujo verificado por `fort285_tests` (149 checks); oleadas encadenadas verificadas por `fort286_tests` (101 checks) | Nada del paquete: capas (278), asedio (280), interior F0 y Banco (285), oleadas (286) |
| Rendimiento | Proceso, sin cifras atribuidas | Medición antes que optimización (ronda-265); índice espacial de flora con fallback (276) | No se publican FPS de hardware no observado |

## 2 bis. Estado por partes (foto resumida para el usuario, tras la ronda-286)

> Foto entregada por el usuario el 2026-12-23 («Por partes»), actualizada solo donde las rondas
> 278/280/285/286 cambiaron el estado demostrable (Fortalezas, Mapas y viajes y Estación); el resto de cifras y
> situaciones se conserva tal cual. Los porcentajes son **estimaciones (est.)**, no una métrica
> automatizada, y esta tabla se refresca en cada cierre de ronda (regla de la ronda-279).

| Parte del juego | Portado | Situación |
|---|---|---|
| Sonido y música | 100 % | Los 146 sonidos y las 13 melodías (pending = 0 desde la 276) |
| Astronauta, herramientas y supervivencia | 100 % | Minar, trajes, mejoras y daños |
| Mochila y partidas guardadas | 98 % | Guardar, cargar, borrar e importar partidas |
| Estación, tiendas y mejoras | 95 % | Falta pagar por reparar o recargar la nave de combate; la F0 de astillero ya se aborda tras el asedio (285) |
| Nave: despegue, vuelo y aterrizaje | 94 % | La entrada a la atmósfera suena, pero no se ve |
| Mundos y naturaleza | 91 % | Faltan los dibujos de las formaciones de las grutas |
| Menús, portada e intro | 88 % | El modo expedición parece estar solo en español; no hay control táctil |
| Combate a pie | 88 % | Funciona, pero en una partida normal casi no hay enemigos en la superficie (en fortalezas danger-0 el roster ya sale a paridad, 280) |
| Mapas y viajes | 85 % (est.) | Hay mapas y saltos entre estrellas; los planetas fortaleza ya son destino natural (280) y la F0 se aborda tras el asedio orbital (285) |
| Ruinas, refugios y base propia | 67 % | Exteriores simplificados; la estación abandonada no está conectada al juego |
| Combate espacial | 39 % | Funciona, pero se ve como un panel pequeño con cuadritos (el asedio de la 280 juega sobre él, sin cambio visual) |
| Fortalezas | 92 % escrito (est.), jugable completo | Capas puras 1×1 (278), asedio orbital y descenso (280), interior F0 jugable tras stationLanding + «Nueva F0» del Banco (285) y oleadas encadenadas en el mismo trayecto (286) |
| Multijugador (chat, grupos, flotas) | 0 % | También excluido; es una cuarta parte del original |

## 3. Cobertura de pruebas y CI (qué se ejecuta realmente)

- **Barrido CPU legado:** 80 suites compiladas y ejecutadas en cada push (`tools/run-cpu-sweep.py`;
  78 suites hasta la 280, 79 desde la 285, paso «Run legacy CPU sweep (80 suites, rondas 259-286)»), más un paso dedicado por ronda
  reciente (p. ej. `fort278`, `flora276`, `space274`…).
- **Contratos estáticos:** `tools/check-all.py` (48 entradas tras la 286; `--static` observado en
  verde local: sin fallos obligatorios; el resto de entradas son chequeos no-estáticos o de CI).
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

1. **Paquete fortaleza completo** (autorizado 277; sub-bloques 278/280/285/286): capas puras
   1×1, visitabilidad y asedio orbital con oleadas encadenadas, interior F0 jugable tras el
   descenso y «Nueva F0» del Banco, sin rótulos «aplazada» pendientes.
2. **Recuperación opcional de corpus ausentes** (`reference/*-1.6.7/*.jsonl.gz`): solo si se
   decide regenerarlos desde su fuente, para resucitar suites excluidas como `field_tests`.
   No es bloqueante: su ausencia está documentada y esas suites no están cableadas.
3. **Observación de CI por entrega y verificación mínima (REGLA PRIORITARIA, ronda-287):**
   cada push se reporta con su evidencia real (LOCAL OBSERVADO vs PENDIENTE_EVIDENCIA);
   merge/tag/release exigen orden expresa + CI verde observado. En local solo se corre lo
   imprescindible del cambio (suite de la ronda + afectadas/vecinas; en rondas solo-documentales,
   ningún binario); el barrido completo de 80 suites es trabajo de la CI del PR, no de cada
   iteración local. Texto normativo completo: sección «REGLA PRIORITARIA» del README (primera
   importancia, prevalece sobre el proceso anterior).

## 6. Referencias cruzadas

- Identidad y alcance vigentes: [`reference/active-version.json`](reference/active-version.json)
  (base 1.8.4, paquete fortaleza autorizado, diferidos actuales).
- Qué se hizo en cada ronda: [`rounds/`](rounds/) (manifiestos 000238–000281; el 281 es esta
  entrega documental).
- Cómo se verifica: [`tools/check-all.py`](tools/check-all.py) (registro de chequeos),
  [`tools/run-cpu-sweep.py`](tools/run-cpu-sweep.py) (barrido CPU), workflows en
  [`.github/workflows/`](.github/workflows/).
- Historia fechada (no reescribir): `INFORME-ESTADO-Y-PROGRESO-2026-12-22.md`,
  `INFORME-PARIDAD-1X1-1.8.2-2026-12-22.md`, `INFORME-PROCESO-RONDAS.md`,
  `INFORME-OPTIMIZACION-PROCESO-265.md`.
