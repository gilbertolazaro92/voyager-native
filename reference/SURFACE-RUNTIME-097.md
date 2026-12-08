# 097 — Núcleo de superficie compartido, consumido por App

## Objetivo y consumidor

`src/surface_runtime.hpp` extrae mecánicas que estaban incrustadas en `App` y **App las usa realmente** en `src/main.cpp`. No es un simulador paralelo. Desbloquea la reutilización por un futuro dueño EVA completo de Journey; no habilita esa EVA ni le atribuye recursos, equipo o terreno que todavía no gobierna.

No hay SDL, IO, inventario duplicado, privilegio de restauración ni propiedad nueva en el núcleo. Sí usa las bibliotecas CPU existentes de botánica/raster y placas EVA; no se afirma que sea independiente de toda representación gráfica.

## Frontera y orden

- `Body` y `ToolView` son referencias prestadas al mundo, pasajero, acceso, mochila, ecología, líquidos, hielo, contacto térmico, marcas, combate y recuperación que ya posee App. Válidas durante una llamada síncrona; no publican otro dueño.
- `service`: servicio del escudo y gracia. `move`: acceso terrestre o `Player::step`, incluido callback de rotura de hielo; conserva relojes y servicio de combustible del acceso. No sustituye `Flight` ni permite caminar desde una cabina cerrada.
- `tool`: prioridad termoxita → iolita → vegetación/taladro; mochila real y receta de rendimiento del dueño; misma selección/enclavamiento/release, cosecha, RNG, excavación, apertura de líquidos, actualización de hielo y socavado. Devuelve hechos para mensajes/audio/invalidación/cosmética, no stock adicional.
- `thermal`: paso conjunto de líquidos, hielo y sincronización; contacto con lava y daño; memoria visual de quemaduras.
- App conserva en su posición los relojes de clima/ecología, encuentros/AI/disparo, audio, eventos, cámara y render. `finishVitals` se llama **después** del combate, aplica caída y sellado de la mochila al morir y mantiene la recuperación.
- `rescue` conserva fases del traje base: umbral1,3s de reposición segura, otros0,8s de sincronización, salud/combustible100 y gracia3s; no devuelve la carga sellada. App aplica cámara/sonido/barrera de input.

El callback de hielo captura punteros prestados por valor, no una referencia a una variable local extinguida. Su dueño debe seguir vivo al ejecutarlo. Ni las vistas ni el callback están diseñados para retenerse en un archivo o pasar a otro hilo.

### Reordenación derivada comprobada

Ahora `art.edit` ocurre después de `ecology::undermine`, en lugar de inmediatamente antes. La primera sólo consulta mundo/estratos e invalida cachés de terreno; la segunda recibe `const World&` y modifica plantas/árboles/mochila, sin tocar aquellos datos. Por ello esas operaciones no dependen de su orden bajo las implementaciones actuales. La comparación App antes/después incluye capturas idénticas y guardados de excavación. Los sonidos se encolan en el mismo tick y orden relativo de cues; no se afirma equivalencia PCM del hilo de audio de minería.

## Validación y límites de atomicidad

En las funciones públicas, encuadre inválido se rechaza antes de mutar:

- Tiempo finito, `0 < dt <= 1`; `tool` admite0 para release legítimo.
- Ejes finitos en[-1,1], aim finito con valor absoluto≤1e9, swing en[0,1].
- `rescue` sólo acepta fases activas1/2.

Las vistas presuponen dueños coherentes y referencias vivas; no son un importador de datos no fiables ni vuelven a validar todo un mundo en cada frame. No hay promesa de rollback del frame ante fallo de asignación después de iniciadas sus operaciones. Las fronteras transaccionales de codecs/repositorios existentes no cambian.

## Pruebas y reproducción

`python3 -B tools/check-surface97.py native|i686|sanitizers|extracted`, o targets `check-surface97*` de Makefile. Ejecutar modos secuencialmente con RAM limitada. `extracted` sólo compila/ejecuta el CPU compacto.

El modo nativo comprueba el corpus independiente de minería **original1.6.11 sin regenerarlo**, los corpus retenidos de agua/recuperación1.6.7, y reúne en una sola compilación App los consumidores de minería/agua/hielo/lava/quemaduras/recuperación. Los tests históricos se adaptan sólo en scratch097 para renombrar entrypoints, compartir include y redirigir imágenes; sus fuentes y salidas históricas no se reescriben.

El mismo arnés se compila contra `qa/app-before97.cpp` (main previo, SHA cotejado con `qa/baseline97.json`) y contra el main actual, con dependencias comunes e identidad actual. **Es referencia antes/después de integración, no un segundo oráculo JS.** Compara35 guardados, una traza y11BMP:39 archivos exactos,8 sólo distintos en timestamp de creación META2 y su checksum dependiente. Se valida FNV64 de ambos guardados antes de normalizar exclusivamente ese campo; las simulaciones, relojes, thumbnails, orden y datos restantes siguen siendo significativos. No se reescriben los guardados para hacerlos coincidir.

`--reuse-existing` sólo recolecta ejecuciones ya correctas cuando coinciden el fingerprint de entradas CXX y cada comando/returncode/stderr registrados. No recompila ni simula otra ejecución. Se usó para corregir únicamente la comparación de fechas de fixtures heredadas, manteniendo diagnóstico inicial.

Los corpus originales de hielo/lava/quemaduras1.6.7 fueron podados en rondas históricas: **NOT_RUN** sus tests CPU diferenciales completos. Sus suites App reales sí se ejecutan; no las llaman paridad original. GL por Mesa/Xvfb no mide GMA950/FPS. LSan activo en CPU, desactivado sólo en proceso SDL/Mesa; no claim de ausencia de fugas SDL.

## Formatos y deuda que sigue abierta

Native1–29, Journey1–3, codecs y repositorios sin cambios. La continuidad Native24–29 preserva excavaciones, mochila y anclaje procedural. No se aplica `fieldLayout` nuevo sobre terreno restaurado. No hay Native30 parcial, dueño EVA Journey nuevo, resurrección de inventario histórico, nuevos saltos ni guardado conjunto de EVA mejorada.

Para habilitar EVA en Journey queda integrar un dueño completo con recursos y capacidades actuales, terreno excavado, ecología/líquidos/daños y su anclaje/archivo/publicación conjunta. Este núcleo elimina una duplicación necesaria para ese trabajo, pero no sustituye dicho contrato.
