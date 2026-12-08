# Ronda051 — reserva, emplazamiento y restauración geométrica de vestigios

## Frontera

Núcleo nativo de `vestige_sites.js` y `field_layout.homeHosts`, apoyado en el ensamblado050. `src/vestige_sites.hpp` **no se instala en App**, no lee/escribe ranuras, no migra partidas ni activa ruinas visitables, interiores, cofres, botín, guardias o navegación. Las restauraciones aquí son pruebas de los anclajes recibidos en memoria, no continuación jugable de expediciones. Fuentes051; ambos ejecutables siguen048 sin recompilar.

No cambia ningún fuente nativo anterior, main, recursos activos u original1.6.7. Guardado24 intacto. Se conserva la cadencia rápida aprobada: pruebas CPU64 enfocadas y sanitizadores del bloque; sin regresión histórica, App/GL,32bits o hardware051. El informe positivo del usuario sigue aplicando sólo a0.46, sin métricas inventadas.

## Datos y orden

`vestiges::Context` toma referencias prestadas a un catálogo efectivo049 y una superficie preparada050; son de uso inmediato, no se almacenan globalmente. Los resultados `Site` y `Hosts` poseen sus valores. El llamante debe mantener vivos contexto/planeta durante la llamada. `ruinNear` devuelve una referencia prestada a un elemento del vector (no retenerla al modificar/mover ese vector).

- **sponsors:** preferencia histórica de Sol; laboratorio en luna distinta de Selene cuando existe, cúpula en planeta. Ranking con PRNGpropio por familia y ancho **base**, sin gastar azar orbital/terreno. No significa que el relieve admita esa huella.
- **candidateKinds:** ids patrocinados o tirada independiente por cuerpo/familia, lab.27/dome.32; estaciones excluidas. El modo `home=true` deJS se expresa llamando explícitamente `sponsors` y pasando ese mapa; sin coerción de objetos/booleanos arbitrarios.
- **labShape:** apoyo sobre suelo real, diferencias de relieve/puerta/patas, sin inventar plataforma o cortar terreno; puerta envuelta y cuatro apoyos originales.
- **domeShape:** cornisa natural, techo enterrado y cara abierta a cueva; sólo puede retirar hasta6tiles no bedrock/mineral. No se crea una cámara rectangular aislada en roca maciza. Coordenadas de pista/cable/pozo conservadas.
- **findSite:** permutaciónFisherYates por semilla/familia; bandas de12tiles respecto a objetivo, con ordenación **estable** dentro de cada banda. Primera huella superficial válida; en cavidad se prioriza una sin corte y después el menor corte, conservando el primer empate.
- **boundaries/allowed:** exclusiones por spawn, atraque calculado, posiciones antiguas de nave/jugador/hábitat, Selene y su cristal, puesto, grupos de pradera, bases de actores según zona, vegetación, iolita/termoxita, columnas editadas±4 y separación275entre vestigios. No ignora una ocupación sólo por no dibujarla.
- **oldColumns:** lectura de excavado/plantados históricos con prefijo decimalparseInt, signos, espaciosJS, negativos y envuelta. Se admite su representaciónJSON/string/array/número como el String(...) original. Se exige ancho positivo; no ejecuta texto. Son exclusiones antes de restaurar las excavaciones/flora, no excavación ejecutada por esta función.

## Patrocinio efectivo de Sol

`homeHosts(sys,id,live)` ensaya lab y luego dome, preferido primero y después el orden del catálogo. `canHost(dome)` reserva provisionalmente un laboratorio candidato antes de buscar la cúpula. Se usa terreno **base** para probar cuerpos ampliados, incluido el activo: no se desplaza una reserva histórica a causa del horizonte nuevo.

El resultado no depende del orden de visita en el dominio de superficies frescas probado. El núcleo original usaWeakMap por objetoSystem; el port devuelve un mapa por valor, con caché temporal de superficies durante una llamada, **sin caché global** ni punteros a un vector movido. El dueño futuro de la expedición podrá conservar ese mapa. Llamarlo sobre un terreno activo ya excavado sin conservar la decisión no se presenta como política de carga válida.

Los32sistemas naturales del corpus admiten sus preferidos: **0sustituciones naturales observadas**. La rama de sustitución se contrasta aparte con4fixtures explícitamente sintéticos que bloquean de vegetación todas las columnas del cuerpo preferido activo. No se cuentan como mundos naturalmente obstruidos. El mapa coincide con el original y el sondeo no altera los tiles vivos.

## Registro guardado

`placeVestiges` recibe old/legacy y el mapaHome por valor de datos, y modifica únicamente los tiles de corte explícitos del planeta de Context:

- Un registro es autoritativo sólo si vestiges.v es número1, seed es exactamente la semilla del sistema, body es el id actual y sites es un array. **Una lista válida vacía registra ausencia**: no se regenera un premio por cambiar versión.
- Se limita el prefijo de entradas antes de validar: presupuesto histórico más bono de luna/horizonte/fortaleza. Se conservan orden de talla, checks enteros/rangos, familias conocidas, exclusión de columna duplicada y forma física válida en el suelo actual.
- Cada entrada aceptada conserva `stored` íntegro por valor, incluidos campos opacos. No interpreta ni repone cofres/guardias/botín. Un tx/ty guardado no permite tallar bedrock o más de6tiles.
- Registro inválido: reparto nuevo con límites históricos/posiciones antiguas. Primero candidatos ordinarios, después bonos de luna/horizonte y fortaleza con objetivos alternados y fallback de familia. Lo no colocable no se fuerza.
- Los cortes ponenAIR sin actualizar heightMap/surfaceY, como setTile original. No se confunden con mineríaEVA, recursos entregados o excavaciones de la ranura.

## Consultas geométricas

`ruinNear`, `cableNear`, `reservedSurface` y `fixedFoot` reproducen límites, envuelta y exclusiones de bases/patas/puertas/cúpula/pista. Se conserva la diferencia entre comparaciones estrictas e inclusivas. Son consultas, no integración del bloqueo en la herramienta o navegación de la partida.

La contribución de **baliza** a reservedSurface/fixedFoot se recibe explícitamente como booleano del dueño: esta ronda no genera, instala ni simula ice_beacon. No se afirma port completo de ese subsistema. Tampoco se incluyen metadatos artísticos/mesas de botín de VESTIGES, renderizado, interiores ni acciones de cofres.

## Autoridad y QA

`tools/export_vestiges.cjs` ejecuta funciones originales sin reescribirlas ni sustituirlas por expectativas nativas. Usa copias del buffer mutable de tiles/receptorShip para separar variantes de una misma superficie fresca, compartiendo geometría inmutable. Exporta tresJSONLgzip (systems/sites/fallbacks) y manifest; segunda ejecución aislada con VESTIGE_ORACLE_DIR byteidéntica.

-32sistemas,299instancias de cuerpos,3.289casos (11variantes por cuerpo).
-4.756ocurrencias de sitios en esos escenarios, **no4.756ruinas distintas visitadas**;678ediciones de cavidad contrastadas, cada delta y tile previo/nuevo comparados.
-1.495casos con formato de registro válido,299ausencias guardadas, duplicados/entradas inválidas/topes/semillas y cuerpo incorrectos; columnas editadas que bloquean toda la superficie, datos antiguos de nave/jugador/hábitat y formatos de texto.
-96sondeos de anfitrión desde tres cuerpos distintos por sistema;27sobre cuerpos ampliados.4sustituciones controladas adicionales.
-256.824consultas de proximidad/reserva/apoyo, con bordes y costura, y guardas de interacción. La baliza explícita se comprueba como contribución, no como baliza generada.
-Comparación de todas las claves del dominio exportado, enteros/cadenas/bools exactos; reales tolerancia2e-8, error observado0 en este corpus. Cuenta efectiva en qa/focused51.log.
-CanHost/homeHosts sin editar el terreno, catálogo/old/legacy inmutables, copias independientes, sóloAIRen cortes. Sin reescritura de altura/bioma.
-ASan/UBSan del núcleo, reconstrucción y prueba enfocada desde extracción del ZIP de fuentes, recuperación real de los3corpus y repoda tras cotejo remoto. Resultados efectivos en qa/focused51.log, qa/sanitizer51.log, qa/source-package51.json, qa/closure51.json.

```sh
npm ci --ignore-scripts
node --experimental-vm-modules tools/export_vestiges.cjs
sh tools/check-vestiges.sh
sh tools/check-vestiges-sanitizers.sh
```

Sin SDL/App en estas compilaciones. Node/canvas son sólo herramientas de desarrollo. Respaldo propio `voyager-native-0.51.0-source.zip`: fuentes/originales/recursos/tests y corpus051, **sin ejecutables ni corpus históricos ya podados**. Éstos siguen en sus propios respaldosDrive preservados. Recuperación con tools/restore-pruned.py y qa/pruned51.json. No ejecutar cierres050/049/048 para esta ronda.

ObjetivoLinuxi686/SDL2/OpenGL1.4 AtomN270/2GB/GMA950. Sólo ratón/teclado/mando; sin navegador/JSruntime/shaders/FBO/táctil/multijugador. Environment/env_gear pasivo, sin dañoHP ambiental inventado ni taller/combustible gratuitos. Sin nueva garantía de migración o ABI; no se reestima avance global por cantidad de pruebas.
