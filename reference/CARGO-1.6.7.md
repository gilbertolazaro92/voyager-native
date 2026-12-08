# Carga1.6.7 — alcance de0.18.0

## Procedencia y separación de contratos

`src/cargo.hpp` traslada `cargoLink`, `cargoReason` y `executeCargo` de `original-1.6.7/src/game/cargo.js`. `Inventory` nativo sigue contrastado con el original, no una segunda implementación de pilas. Catálogo/paletas/iconos originales de0.17 sin cambios. No imágenesIA ni JavaScript al jugar. `CARGO6` es formato nativo propio, no formato web original.

`tools/export_cargo.cjs` ejecuta cargo.js/inventory.js/util.js **sin editar** en vm.SourceTextModule; sustituye únicamente la dependencia mundo por exportación `TILE=16`. Estados de jugador/nave son entradas sintéticas explícitas, sin fingir que el simulador de nave esté portado. `reference/cargo-1.6.7/report.json` registra hashesSHA256 de cinco fuentes y del corpus;24000casos independientes. Las54000operaciones secuenciales de inventario siguen en el corpus anterior.

## Permisos exactos

1. Interior: lejos, sin depósito/retirada.
2. A bordo, salvo fase opening/closing: cabina, depósito/retirada.
3. Nave no libre: rampa, sin acceso.
4. Patio distintoD0: lejos.
5. Exterior libre: distancia `hypot(dx,dy)/16`, dx circular salvo patio; depósito si `<=10+1e-11`; **nunca retirada exterior**. Sin depender de cámara/zoom/canBoard.

`reason` valida op,permiso,index seguro,slot,favorito,espacio con protección. `execute` revalida; qty entero seguro positivo, pedido mínimo(slot,qty,64). Match congela el catálogo de destino antes de transferir, omite favoritos de origen y respeta favoritos del destino. Resultados n/why/asked contrastados junto con los48slots completos antes/después; conservación global comprobada.

## Integración deliberadamente parcial

- Bodega32slots enApp, mochila16; contadorHUD sólo proyección de mochila.
- Exterior usa fórmula de pie de rampa−96×MODEL_SCALE(.8), envuelta, y mínimo superficial±8px. **Ancla: posición del dibujo preexistente, world.spawnX**, no la posición/amarre original. Esta distinción impide atribuir equivalencia completa aShip.
- No se implementan berth/reservas/estructuras, spawn+6*TILE original ajustado, rampa/deck caminables, boarding/disembark/closing/opening, pilotaje ni persistencia cinemática de nave.
- Dos páginas de16celdas para consultar toda la bodega; tecladoTab/PageUp/PageDown y botones. Vista exterior sólo lectura; mover/retirar/fav/ordenar bloqueados también vía comandos, no sólo botón gris.
- Aviso persistente previo a depositar: aún no puede retirarse por faltar cabina. No se añade acceso remoto ficticio. Próxima dependencia: nave en superficie y embarque.
- Los estados de cabina/transición/patio/interior son cobertura del contrato de política, **no sistemas jugables**. LaGL también incluye una entrada de cabina sintética para no perder cobertura al futuro; no existe disparador de cabina enApp.
- Panel parcial conserva geometría/paleta/iconos/fuente del original dentro de la adaptación480×270; no certifica todos los estados/entradas/animaciones/audio deinv_ui/pack_ops.

## Guardado y seguridad

v6 exige CARGO6con32triples después dePACK5; vacíos exactos−1,0,0;IDs0..17;cantidad1..64;fav0/1. Rechaza tamaño,datos extras/faltantes,overflow/NaN/fracciones/corrupción aun con checksum recalculado. Writer valida tamaños/inventarios antes de escribir archivo; preparación de ambos contenedores y CPU/GL antes de commitApp. Nuevo juego reinicia ambos, cargar cierra modal y restaura los32huecos.

Pruebas de18IDs en hueco31 y manual/auto/banco nativo exacto. Mantiene lectores tempranos existentes sin ampliar migraciones ni prometer continuidad; datos de etapa nuevos `voyager-native-dev-0.18`.

## Evidencia reproducible

```sh
node --experimental-vm-modules tools/export_cargo.cjs
make bin/cargo-tests bin/cargo-gl-tests
./bin/cargo-tests
make ARCH=i686 bin/cargo-tests-i686 bin/cargo-gl-tests-i686
./bin/cargo-tests-i686
MESA_GL_VERSION_OVERRIDE=1.4 xvfb-run -a ./bin/cargo-gl-tests
MESA_GL_VERSION_OVERRIDE=1.4 xvfb-run -a ./bin/cargo-gl-tests-i686
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/cargo_interactive.py
./tools/validate.sh
```

- CPU **230990checks/arquitectura32/64**;24000casos originales. Razones/resultados/permisos/slots exactos; distancia tolerancia relativa1e−11 por libm, decisiones de acceso exactas en corpus. Bordes adicionales de10bloques±delta, sin redondear el permiso.
- GL **79checks/arquitectura**,24estadosES/EN: **2116032píxelesRGB exactos contraCPU nativo**, no contraUI originalcompleta. También eventos, desactivación, validación de cargo sin mutaciónApp/GL y restauraciónv6.
- SDLi686 real: mitad/aceptación real, coincidencias, favoritos protegidos, página2/slot31, denegación de acciones de cabina por teclado, reinicio, lejos/lleno sin pérdida. Capturas `qa/native-cargo-{deposit,page2}-018.png`.
- ASan/UBSan64 de cargo e inventario sin incidencias; `qa/cargo-sanitizer18.log`, `qa/inventory-sanitizer18.log`.
- `qa/validation18.log`: regresiones completas32/64, SDL/GL anteriores,322huellas de arranque/arquitectura y18fotogramas nocturnos nativos0.12, entre otras. No cambia los oráculos previos para ocultar diferencias.
- Rebuild extraído: `qa/package-build18.log`; empaquetado excluye tests ejecutables/sanitizadores/partidas deQA/caches. Sólo dos binarios de juego.

Pruebas enMesa/Xvfb no emulanAtomN270/GMA950 ni pruebanFPS. El usuario confirmó presentación0.16fluida, sin métricas nuevas de0.18.

## Integración vigente0.19

El documento anterior describe la ronda0.18; sus capturas están archivadas en ese hito.0.19sustituye el ancla provisionalspawnX por amarre/posición reales del mundo seco básico disponible y comparte `ship::foot/footY` con el renderer. `SHIP7` conserva x. Depósito/consulta y política original de carga sin cambios; embarque/cabina/retirada siguen pendientes. Ver `SHIP-SURFACE-1.6.7.md`.
