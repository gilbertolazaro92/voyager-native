# Ronda049 — galaxia y horizontes, núcleo nativo de datos

## Contrato y frontera

Se portan `galaxy.js` y `surface_extent.js` originales1.6.7, apoyados en el catálogo048. Es un bloque preparatorio completo de datos: **no activa navegación, mapaUI, viaje, consumo de combustible, ranuras multisistema ni encuentros de pradera en App**. No adopta una partida local anterior como planeta orbital. No hay cambios de main, controles, guardado24, recursos ni bucle de juego.

Desde esta ronda el usuario aprobó trabajo rápido: compilación/pruebas enfocadas de lo afectado, normalmente una arquitectura. Los dos ejecutables locales siguen siendo los verificados **0.48.0**, no binarios049. El respaldo049 es **de fuentes**, sin binarios del juego ni promesa de regresión global, GL o rendimiento de hardware. Se reserva una versión de control completa para varias rondas/un sistema importante, adelantando pruebas críticas si el cambio las requiere. El informe de hardware positivo aportado por el usuario sigue aplicando a0.46, sin métricas inventadas.

## Galaxia

`src/galaxy.hpp` implementa:

- `makeGalaxy(seed,sectorCount)`: semilla uint32,4–12sectores (mínimo4; máximo12; fracción/NaN/Inf vuelven a4),8estrellas por sector,32–96estrellas. Barajado original de nombres, celdas con jitter, caso especial del vecinoG01 y un puerto por sector. PRNG independiente por índice y por selección de puerto: añadir sectores no altera una estrella anterior. El tipo C++ del contador es numérico, no se ofrece coerción de cadenas/objetosJS.
- Espectros K/G/A, semillas con multiplicación uint32 y coordenadas discretas. `find` recorre valores propios sin claves heredadas ni punteros guardados que queden colgantes al copiar o mover el atlas.
- `fare`: distancia al cuadrado y tres bandas inclusivas de18/36/54unidades,20/40/60cargas; cero para coordenadas coincidentes y ausencia de valor para destinos fuera de alcance o punteros nulos. Es una **cotización**, no un salto ni un débito de reactor. Usa productos double para no desbordar enteros con coordenadas extremas.
- `systemFor`: inicio de casa preserva el tipo solicitado; sistemas exteriores usan normal y el nombre/color/puerto estelares. En estrellasK cuya semilla es múltiplo de3, inner=0 como en el original. Se corrigió únicamente la guarda de048 de `inner<=0` a `inner<0`: el caso0 válido no podía pasar antes. Perfiles negativos y órdenes inválidos siguen rechazados. No modifica el generador de órbitas ni las opciones CLI048 existentes.
- `bearing`: identificadorV1 con semilla en base36 mayúscula e id estelar.
- `restoreChart`: lectura pura desde JSON ya recibido, versión estrictamente numérica1, sistema actual sólo si es id propio; fallbackG00. `away` conserva únicamente objetos de sistemas inactivos conocidos, sin arrays, null, extras o duplicar el activo. `chartState` produce una copia por valor con marca o null, sin escribir archivos ni actualizar el formato de partida. El contratoC++ pide `distant` objeto, no entradas JS arbitrarias/coerciones.

## Resolución de superficies

`src/surface_extent.hpp` mantiene un catálogo048 por valor junto a sus bases, sin alterar el modelo crudo ni añadir campos de persistencia local:

- `proposedWidth`: sólo planetas medianos/grandes/enormes se amplían96/192/320tiles, umbrales.34/.66/.82, tope1024 y sal propia0x58ac7d93 con multiplicación del sistema0x85ebca6b. No consume RNG orbital ni genera terreno al resolver.
- `resolveSurfaces`: la **presencia propia** del id en los registros —incluso null— fija terreno histórico. Un sello válido exige v1 numérico, semilla exacta y ancho exactamente igual al máximo permitido, sin coerción. Sin sello válido se mantiene base. Una llegada comprometida sólo toma `loading.entry` si entry.v===1 y es el cuerpo activo; un registro presente prevalece sobre entry. Los registros deben estar ya separados por estrella: P0 de otra estrella **no es evidencia de visita**. La API exige un objeto de registros por estrella y lo rechaza si no lo es.
- Si no hay registro ni llegada activa, se propone ampliación. Las lunas no se amplían. Resolver otra vez conserva base y resultado; catálogo, entrada y registros del llamante no se modifican.
- `addedSpan`, `fieldBudget` (hasta3), `vestigeBudget` (las lunas reservan al menos1), `scaledQuota` y `surfaceStamp` v1. Son presupuestos/datos de planificación, **no instalan campos o mazmorras**.
- `chartedSystem` resuelve el id activo con el fallback original, incluidoS0; no convierte una estación en terreno. `makeSurface` sólo acepta un cuerpo natural y transmite **width y baseWidth distintos** a Planet; conserva nombre/semilla/tipo. Se contrasta terreno ampliado real, no sólo metadatos.

Quedan fuera la instalación fieldLayout, reservas físicas/edificios, identidad de visita persistente, roster/entrada comprometida en App, pantallas de viaje, vuelo/combustible/aterrizaje y economía/servicios de estación. Tener una estructuraRestored no equivale a tener continuación multisistema jugable. Environment/env_gear continúa pasivo sin dañoHP inventado ni suministro gratuito.

## QA enfocado

```sh
npm ci --ignore-scripts
node --experimental-vm-modules tools/export_galaxy.cjs
sh tools/check-galaxy.sh
```

Node y canvas son sólo herramientas de desarrollo para ejecutar los módulos originales sin cambios. Sin JS de ejecución. El oráculo consta de5gzipJSONL y manifest en `reference/galaxy-1.6.7/`; una segunda ejecución aislada con `GALAXY_ORACLE_DIR` produce archivos idénticos. Las pruebas no alimentan resultados nativos al generador de expectativas.

Cobertura:

-512atlas sobre64semillas (incluidos bordesuint32) y8valores de cuenta;27.136instancias de estrellas y1.806.336pares de tarifas, comparadas también por simetría. Todos los prefijos frente al atlas de12sectores, un puerto por sector, identificadores y referencias copiables.
-256sistemas crudos y efectivos completos, comparando todas las claves del catálogo/planos con el original; políticaKinner0 incluida.
-5.120casos de horizonte (20variantes por sistema): registros ausentes/null/vacíos/arrays/sellos válidos y corruptos, v/seed/ancho de tipo incorrecto, llegada activa/versión inválida/idfallback y prevalencia de registros.6.283ocurrencias ampliadas en estos escenarios, **no6.283planetas distintos**.21.617presencias de registro.
-1.024restauraciones, estado serializado y roundtrip; id inválido/prototipo/fuera de atlas, versiones, null, arrays y contenido anidado; entradas inmutables.
-24superficies ampliadas:3.781.440tiles, alturas/suelo/biomas, nombres/semillas/tipos/spawn/mar, width y baseWidth originales, sin mutar catálogo.
-CPU64:29.150.752comprobaciones, error máximo observado0 en el corpus; comparador numérico tolerancia2e-8 y campos discretos exactos. No se afirma identidad flotante universal o verificación global del port.
-SanitizadoresASan/UBSan limitados al nuevo núcleo. No GL/App, regresión034–048, reconstrucción del juego ni QAi686 en esta ronda. Ver resultados efectivos en qa/focused49.log y qa/sanitizer49.log.

Respaldo `voyager-native-0.49.0-source.zip`: fuentes, originales, recursos, corpus049 y evidencia enfocada; **sin binarios del juego ni corpus históricos previamente podados**. Sus manifiestos históricos apuntan a respaldos anteriores intactos enDrive. La prueba desde extracción sólo reconstruye galaxy-tests64. Recuperación selectiva del corpus propio y cierre/poda sólo tras cotejar el respaldo remoto. No se utiliza release48/finish48 ni se repite su cierre.
