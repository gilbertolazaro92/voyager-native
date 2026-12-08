# 048 — catálogo nativo de sistemas, planos y consulta de sólo lectura

## Bloque implementado

Port completo de los datos generados por `starsystem.makeSystem` en su ámbito de **catálogo crudo**, antes de `galaxy.resolveSurfaces`: planetas/lunas en orden, nombres y semillas uint32, tamaños/anchos, órbitas, banda térmica y temperatura/tipo, tintes y anillos, luna de reserva cuando el generador histórico no produce ninguna, selección de Selene, inicio, riesgo047 y clasificación de fortalezas. Perfiles estelares exteriores K/G/A y parámetros válidos de banda estrecha; puerto opcional y ausencia de Selene en sistemas exteriores.

También se porta `yard_plan.makeYard` completo: identidad orbital del astillero, casco, serie, muelle/hub/alas/salas, puertas recíprocas, anclajes y los dos anexos posteriores a las tiradas históricas. `makeFortress` utiliza la sal propia y preserva identidad/parentesco/paleta del plano. Se reproducen las consultas de sala del reciclador y nombre de servicio; **no se activa ningún servicio comercial ni estación jugable**.

La geometría de `layout`, `mapRadii` (incorporada en position) y `posEnMapa` incluye órbitas lunares relativas al padre, centro/márgenes y achatamiento de carta, no física de navegación. `visitables` y resolución de ids conservan orden/fallback sin aceptar propiedades heredadas como cuerpos. Los modelos poseen sus datos; no guardan punteros a un vector que pueda moverse ni mantienen un catálogo global mutable.

`makeSurface(system,id)` crea una superficie de consulta con la semilla, tipo, ancho y nombre del cuerpo original. `baseWidth=width`, como `new Planet(body)` para estos cuerpos sin ampliación. Un nombre orbital de P1 no se sustituye por el nombre derivado de su semilla de terreno. No admite S0 ni convierte la consulta en una visita: no modifica App, no instala fauna/agua/roster, ni emite una identidad de expedición guardable.

## Uso disponible en los ejecutables32/64

```sh
./bin/voyager-native-i686 --catalog-seed 4
./bin/voyager-native-i686 --catalog-seed 4 --catalog-profile K
./bin/voyager-native-i686 --catalog-seed 4 --catalog-profile A --catalog-port --catalog-body S0
```

Imprime JSON con `mode=catalogue-read-only`, `localSaveBound=false`, el sistema completo, ids consultables, selección resuelta y posiciones de carta a480×270/t0. No inicializa SDL ni abre ventana, assets, configuración o partidas; las bibliotecas compartidas habituales del ejecutable siguen siendo necesarias. Funciona sin DISPLAY y con vídeoSDL inválido. No precisa Node ni JavaScript al ejecutar. No se mezcla con `--game`, `--planet-seed`, `--frames` u otras opciones de la partida. Duplicados, semillas fuera de uint32, perfiles desconocidos y parámetros incompletos fallan antes de emitir JSON parcial o crear archivos.

El id inexistente usa el inicio original, igual que `cuerpoInicial`. `S0` sólo existe si el sistema tiene astillero. La fortaleza F0 no se agrega como cuerpo natural del sistema: es un plano derivado de un cuerpo, como en el original.

## Frontera deliberada

**No hay nueva navegación, mapa gráfico jugable, órbita, aterrizaje ni estación visitable en048.** Tampoco se reidentifican partidas locales anteriores como un cuerpo de este catálogo. Las recetas locales existentes y el guardado24 se mantienen. La consulta está antes de SDL y no entra en el bucle de App.

El catálogo crudo no equivale al catálogo final de una expedición: queda fuera `resolveSurfaces`/reservas de expansión, estado de visitas y persistencia multisuperficie. Esta frontera impide activar prematuramente las patrullas de pradera047 por confundir una semilla local con un planeta garden peligro1. El puente se contrasta en238superficies originales y19planes reales de vigilancia, **sólo en pruebas**, sin insertarlos en la partida local.

No se portó `celestial.build/discFor/drawBody`: sí sus descriptores de datos que influyen en catálogo/Selene, no las miniaturas raster ni una caché gráfica. Los planos no implementan NPC, taller, comercio, guardias o suministro gratuito. Environment/env_gear sigue siendo telemetría pasiva, no dañoHP.

## Autoridad y evidencia

Original1.6.7 conservado: `starsystem.js`, `orbital_climate.js`, `celestial.describeSystem`, `fortress.js`, `patrol.assignRisk`, `yard_plan.js`, `world.Planet`, `meadow_watch.js`. `tools/export_catalog.cjs` ejecuta estos módulos sin modificaciones mediante VMNode de desarrollo. No produce valores esperados ejecutando el C++.

`reference/catalog-1.6.7/manifest.json` contiene cantidades y SHA256 de los cuatro corpus gzip. `CATALOG_ORACLE_DIR` permite una segunda exportación aislada; se cotejan todos los bytes. Perfiles de entrada tomados de STELLAR original y un perfil estrecho explícito para forzar el ajuste de banda a una órbita viable.

-4096sistemas (512semillas con8perfiles/modos, no4096semillas distintas),37888instancias de cuerpos y2048astilleros.
-40ocurrencias del fallback lunar real del generador, no una luna inventada en un fixture; se repiten por perfil.
-634planos de estación fortaleza derivados de cuerpos reales, con todos sus campos y consultas de servicios.
-7800proyecciones en240×135/320×180/480×270/481×271/960×540, tiempos0, .016,123.456,1000000 y−12.5. No son recorridos físicos.
-238superficies originales:17.312.256tiles, perfil de suelo/alturas/biomas, spawn, mar y nombres;19planes de vigilancia real compatibles con047. No se cuenta esto como viajes efectuados.
-Comparación JSON recursiva por todas las claves/campos/arrays; enteros/cadenas/booleanos exactos y tolerancia absoluta2e-8 para reales. Error observado y número efectivo de comprobaciones quedan en `qa/final48.log`.
-Grafos de estación conexos, puertas bidireccionales dentro de límites, anclajes únicos, referencias de salas/servicios; modelos copiables sin punteros colgantes.
-Frontera App: consultas home/K/G/A durante una partida local, captura exacta antes/después, avance y carga sin inyección; GL real deQA.
-Consulta externa en ambos binarios, sin DISPLAY/recursos/JS, parámetros válidos e inválidos, archivos de configuración/partida centinela intactos. Resultados en `qa/catalog-cli48.json`.

```sh
npm ci --ignore-scripts
node --experimental-vm-modules tools/export_catalog.cjs
sh tools/check-catalog.sh
sh tools/check-catalog-sanitizers.sh
```

Batería enfocada048→047..034, compilaciones seriales `make -j1`, C++17,32/64, `-ffp-contract=off`, sin fast-math ni instrucciones propias del host. Sanitizadores de núcleo/App, paquete independiente, CRC/todos los miembros, reconstruccióni686 y pruebas desde extracción antes del respaldo propio. Los corpus se retiran sólo después del cotejo remoto; las fuentes/exportadores/tests permanecen.

## Hardware

El usuario comunicó al iniciar048 que probó el rendimiento de0.46 en el hardware objetivo y «todo va perfecto». Se acepta como **validación práctica positiva reportada por el usuario para0.46**. No se inventan FPS, RAM o tiempos de cuadro ni se traslada automáticamente esa prueba a0.48. Datos en `qa/hardware-user48.json`. Sin nuevas garantías de ABI o migraciones. SóloPCratón/teclado/mando; táctil/multijugador excluidos. Avance global no reestimado contando pruebas.
