# Ronda060 — origen explícito del catálogo en App

## Integración real

En el menú Semilla/Nueva partida se añade **Origen: LOCAL / CATÁLOGO**, operable con teclado, ratón y mandoPC. LOCAL sigue siendo el valor predeterminado y conserva tipo/horizonte de prueba. CATÁLOGO interpreta la semilla como semilla de sistema SOL, toma `makeSystem(seed).start` y genera su planeta con semilla, tipo, anchura base y nombre exactos del catálogo048. En este modo se ignoran expresamente tipo y horizonte locales, conservándolos como preferencias para volver a LOCAL. Aplicar la preferencia no cambia la partida en curso; sólo Nueva partida la utiliza.

La App conserva por valor la procedencia `{systemSeed, body}` junto a la identidad procedural local, sin reemplazarla. Se prepara/verifica antes del commit del planeta/recursos. Nombre/ID figuran en HUD; M/Y/ratón abren la consola059 con la **semilla del sistema**, no la semilla del terreno. Selección inicial en el cuerpo actual, marca `>` en la lista y rótulo AQUÍ/HERE; navegar no cambia la superficie. Carga/nueva partida invalidan la caché transitoria. Una partida local nunca se vincula por inferencia, coincidencia de semilla ni preferencia actual.

El inicio del catálogo tiene peligro0 y no fortaleza. El ensamblado de combate inicial/restaurado respeta esa ausencia de puesto/patrulla, en lugar de deducir peligro2 del tipo helado/abrasado como hacen las partidas locales. El resto de simulación de superficie es el ya integrado (biomas/relieve/ecología/agua/hielo/lava/inventario/nave terrestre/recuperación); **no es el ensamblado completo `expedition_field::fieldLayout`**. Se usa la anchura CRUDA del catálogo, no `resolveSurfaces` ni ampliación automática de horizontes.

## Persistencia y compatibilidad

- LOCAL sigue serializando native24; bytes y recarga de un registro24 se comprobaron idénticos. Se admiten formatos históricos1–24 según sus reglas previas; no se aplican migraciones retroactivas.
- Sólo origen explícito nuevo utiliza native25, continuación completa24 más `CATALOG25 1 <uint32 systemSeed> <bodyId>` antes de META2, cubierta por checksum.
- El lector exige versión de sello, uint32 decimal, ID del inicio REAL del sistema, planeta seguro sin fortaleza y coincidencia de semilla/tipo/anchura/base/aire/suelo con PLANET3. La huella del terreno se verifica con la regeneración normal y las reglas de apply. No se usa el fallback permisivo de resolve para validar IDs.
- apply25 exige consumidor consciente con SaveMeta; origen ausente, origen en otra versión o procedencia incoherente se rechazan antes de alterar el mundo activo. El escritor rechaza origen sin continuación completa de combate24. Datos truncados/extra y checksum siguen sujetos al lector previo.
- Guardado manual, intercambio nativo, importación/exportación del repositorio y recarga real preservan el sello. El nombre se deriva del catálogo validado al regenerar, no de texto guardado arbitrario. La configuración de Nueva partida no puede reinterpretar una carga.
- Los ejecutables antiguos no leen native25: no intentar abrir nuevas partidas vinculadas con el paquete058. Esto no transforma archivos locales existentes.

## Límites deliberados

Un planeta inicial vinculado de SOL, no estado de galaxia/expedición multisistema. Sin viaje, consumo de combustible orbital, despegue, elección arbitraria de destino, adopción de partidas locales, interiores visitables, servicios ni integración de vestigios/pecios/cofres049–058. El panel sigue siendo un esquema de consulta, no el renderer1×1 final original. SóloPC; nada táctil/multijugador/JS en runtime. No se estima avance global por número de módulos.

## Evidencia reproducible

`sh tools/check-origin60.sh`: CPU512semillas /14954checks, tres tipos y ocho anchuras, codec y procedencias inválidas, geometría/identidad regenerada, consola vinculada/local y configuración estricta. App64 SDL/OpenGL1.4: **102checks /15frames /GL0**, menú real por teclado/ratón y mando virtual muestreado; nueva partida real,13semillas de sistema con extremos uint32, roster seguro, terreno excavado/inventario, native25 exacto,24pasos a30/60Hz con continuación idéntica, guardado manual e intercambio/import/export nativos, rechazo de corrupción con checksum recalculado, carga fallida sin alterar sesión, carga24 exacta y90pasos de consola sin mutación.

`sh tools/check-origin60-sanitizers.sh`: CPU ASan/UBSan PASS. `sh tools/origin-regression60.sh`: consola previa CPU1024semillas/5326869checks, App65checks/7frames/GL0; controlesPC127checks/6frames/GL0; guardado/acceso1243checks/64instantáneas. Builds finales sin warnings. Capturas reales `qa/catalog-origin60-{menu,linked}.png`. ZIP: CRC/todos los miembros idénticos y recompilación/ejecución CPU+App desde extracción antes de entrega.

Ronda de **fuentes integradas**, no paquete ejecutable nuevo. No compilación completa32, batería histórica global, prueba física ni métricasFPS/RAM. Xvfb/Mesa no prueba rendimiento/ABI del AtomN270/GMA950. La validación física del usuario de0.46 no se extrapola. Binarios048 y paquete058 preservados; limpieza sólo de temporales propios tras cotejo remoto de cuatro archivos por GET independiente de metadatos. Cierre definitivo en qa/closure60.json.
