# Ronda050 — ensamblado de superficie de catálogo (núcleo de datos)

## Alcance

`src/expedition_field.hpp` ensambla una superficie natural original del catálogo efectivo049. Es el puente de planificación y generación que faltaba entre el catálogo y los núcleos de geología/patrulla/pradera. **No se conecta a App**, no abre archivos, no adopta partidas locales como cuerpos orbitales y no habilita viajes, visitas, estaciones o encuentros jugables nuevos. Los ejecutables siguen048. Guardado24, main, todos los fuentes nativos previos, originales y recursos activos intactos.

Se mantiene la cadencia rápida aprobada: una compilación CPU64 del bloque y pruebas enfocadas, no reconstrucción del juego ni regresión completa por ronda. La versión050 es de fuentes. Las pruebas32bits, App/GL, integración completa y hardware quedan para un control posterior; no se acreditan implícitamente.

## Orden y propiedad de datos

`field::prepare(horizons::System,id)` crea un Planet fresco conservando semilla/tipo/nombre/width/baseWidth. Devuelve planeta y Layout por valor, sin punteros al sistema/partida. El id debe corresponder exactamente a un cuerpo natural; desconocidos yS0 se rechazan. No se usa el fallback de navegación para transformar por accidente una consulta de estación en un planeta.

`fieldLayout(sys,id,p)` es el nivel bajo que modifica los tiles del planeta recibido; exige coincidencia de semilla/tipo/ancho/base. Es **ensamblado fresco antes de excavaciones**, no restauración. No se debe ejecutar sobre un terreno cargado para intentar reponer lo extraído. El nivel alto `prepare` evita esa confusión al poseer su nuevo terreno.

Se reproduce el orden de `field_layout.fieldLayout`:

1. Si id===seleneId: búsqueda geométrica Selene y cristal inicial. La búsqueda evalúa terreno/patines/pasarela, árboles/plantas, zona habitable oeste y preferencia por semilla; escoge una columna de cristal libre de vegetación cuando existe. No talla terreno ni instala una UI/consola/interacciones. Se conservan x/habX/terminalX/ore y seen/online inicialmente false. El resto de Selene (misión, activación, renderizado, guardado) no se porta en este bloque.
2. Nave original recién construida en spawnX+6tiles, todavía **sin trasladarla al atraque calculado**. Se calcula birth=berth(ship.x) después de Selene; ramp es birth más el desplazamiento envuelto de la puerta. No se confunden puerta actual, inicio de la nave y pasarela del atraque: el roster no seco usa la puerta actual, el seco usa ramp; la vigilancia de pradera usa birth/ramp.
3. Puesto sólo en planetas scorched/frozen. Se reutiliza la prospección original nativa; sleeping se conserva separadamente como dato según danger!==2, sin cambiar la mecánica de los puestos locales antiguos.
4. Roster antes de minerales: drones de galería/superficie, luego ruedas con exclusiones de los drones de su zona. En fortaleza el cupo por **familia y zona** se multiplica×5, tope15; no es un tope15 para todo el planeta. No se modifica createRoster anterior ni el comportamiento de partidas locales. Ids/orden/construcción de los actores son los existentes. Se exponen además cupos de emplazamientos fortaleza, sin instalar esos emplazamientos.
5. Iolita: richWorld, oreGrade, amountOfVein, veinQuota y seedVeins. Las lunas reciben2/3afloramientos base según riqueza; los planetas secos calculan reserva comercial según el catálogo; el resto3+seed%3. Se escala por ancho/base mediante049. Se barajan columnas con PRNGpropio y pasos4/2/0, excluyendo desembarco/spawn/puesto, columnas ya usadas y separaciones. Las raíces y suelo no rico desplazan la matriz una fila; no se sobrescriben aire/bedrock/mineral previo. Tiles14, sin consumo/venta/recurso entregado a inventario.
6. Termoxita sólo en planeta zonehot+scorched, conservando las columnas de iolita. Se reutiliza heat::survey con oldColumns/baseWidth y PRNG independiente: afloramientos y capa enterrada, tiles15 con prior. Esto no cambia la receta de termoxita local038 ni habilita termoxita en cuerpos no elegibles.
7. Planetas garden: grupos/rebaños primarios de prairie::Life y luego watchPlan sobre ese suelo ya editado. Si existe plan se agrega **una sola vez** al vector nuevo de actores. No se instala pocket, agua, calor jugable, IA en App o roster persistente. El núcleo de pradera actual **no incluye las aves** en Life; se conservan sus consumos de RNG anteriores para los relojes del grupo. No se afirma port completo de fauna/field_layout.js.

La función `homeHosts` del mismo móduloJS, reservas de vestigios/edificios, instalación física de éstos, carga de registros/excavaciones, restauración de actores y política de visitas siguen fuera. Un roster inicial coincidente no equivale a continuación entre visitas. Las fortalezas originales regeneran guarnición al aterrizar; no se añade ahora una persistencia que las contradiga.

## Facetas

`veinFacet` y `heatFacet` son consultas puras sobre el tile actual y los registros generados. Devuelven tx/ty/tile/item/wx/wy según límites originales de altura/distancia y costura. La iolita usa [top−14,top+4) y exige que el suelo no quede por encima del afloramiento; termoxita exige superficie exactamente en su fila y usa [y−17,y+4]. Ambas requieren que el mineral siga presente. No minan, no entregan botín y no introducen extracción remota. No se portan comercio, intercambio, kits ni servicios gratuitos.

## Evidencia enfocada

Oráculo: `tools/export_field.cjs` ejecuta módulos originales1.6.7 **sin modificaciones ni stubs**; compara resultado de fieldLayout, datos iniciales de actores, grupos/rebaños soportados, ediciones, todos los tiles finales y facetas. La proyección del oráculo sólo omite explícitamente funciones/referencias/ciclos y fauna no soportada, no reimplementa la planificación. Dos ejecuciones aisladas con FIELD_ORACLE_DIR producen gzip y manifest idénticos; no se alimentan valores nativos a las expectativas.

-24semillas con bordesuint32,48sistemas casa/exterior,456instancias de cuerpos naturales;33.576.192tiles finales exactos.
-24Selene,176puestos (43dormidos),65cuerposfortaleza,2.962actores iniciales incluyendo15vigilancias reales de pradera. No son encuentros jugables efectuados ni fortalezas visitadas.
-4.488vetas de iolita,2.438de termoxita; no solapamiento de columnas y matrices previas válidas.
-57grupos/rebaños de pradera y95cuerpos ampliados. No se cuentan aves como portadas.
-10.820consultas de faceta con umbrales dentro/fuera, mineral retirado y x±ancho; sin editar el inventario.
-Comparación de todas las claves del dominio serializado, campos discretos exactos, reales con tolerancia2e-8.34.361.819comprobacionesCPU64; error máximo observado9,09495e-13. No equivale a garantía universal de coma flotante.
-Catálogo del llamante inmutable, geometría/base/biomas sin reescritura, ids de actor únicos y cupos ordinarios preservados. Regeneración fresca de fortalezas/Selene determinista; se rechazan estación/id desconocido/planeta incompatible.
-ASan/UBSan sólo del núcleo nuevo, compilación y ejecución enfocadas desde extracción del respaldo y recuperación real del corpus antes de repoda. Resultados efectivos: qa/focused50.log, qa/sanitizer50.log, qa/source-package50.json, qa/closure50.json.

```sh
npm ci --ignore-scripts
node --experimental-vm-modules tools/export_field.cjs
sh tools/check-field.sh
```

Sin SDL/App en estas pruebas; Node/canvas sólo para desarrollo. El respaldo `voyager-native-0.50.0-source.zip` incluye fuentes/originales/recursos/tests/corpus050, no ejecutables ni corpus históricos ya podados. Los respaldos históricos se conservan enDrive; manifiestos correspondientes apuntan a ellos. Poda propia sólo tras cotejo remoto y prueba de recuperación. Nunca repetir source_round49/release48/finish48 para cerrar050.

## Restricciones conservadas

Linuxi686/SDL2/OpenGL1.4, AtomN270/2GB/GMA950 objetivo; ratón/teclado/mando. Sin navegador/JSruntime/shaders/FBO/táctil/multijugador. Sin dañoHP ambiental inventado ni combustible/taller gratis; environment/env_gear pasivo. Hardware positivamente probado por el usuario para0.46 solamente, sin FPS/RAM inventados ni traslado automático a050. Sin nueva garantía de migración/ABI, sin reestimar avance global por número de pruebas.
