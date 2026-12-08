# Pecio Nácar — fuentes057

Autoridad: `original-1.6.7/src/game/orbital_wreck.js` completo y rama orbital de `vestige_chest.js` (boxAt/openBox/chestView/moveBox). Código `src/orbital_wreck.hpp`, namespace `vy::wreck`.

## Alcance

Núcleo C++17 CPU: selección de anfitrión, identidad/botín/custodios y restauración, señal conocida por cuerpo, alcance de radio/escucha/receptor, atraque/restauración a bordo, amarre/desamarre, puertas/registro/cofre orbital y rescate. Plano original collar/loom/spool y MOOR_TIME1.6. Todo estado/eventos como datos.

**No vuelo ni visitas jugables nuevas en App.** No navegación/física de nave nueva, consumo, integración de slots/progreso de expedición, renderer/arte/HUD/panel de receptor/cinta, reproducción de audio, muestreo SDL, controles táctiles o multijugador. Las llamadas táctiles del original se excluyen sin dejar una interfaz pendiente. No es una nueva estación en el catálogo: Nácar es un lugar asociado a la órbita de un cuerpo existente.

State es un modelo CPU explícito, no reemplaza App ni sus formatos. Ship.canNavigate y los máximos del traje provienen del dueño; no se implementa aquí el cálculo de navegabilidad/upgrades. clearField se devuelve como señal para que el dueño aplique field.clear; no se ejecuta limpieza de escena. ConsoleHeld, rect de herramienta y estados drill/mining/ray sí se actualizan en el modelo, y Tool054/Memory055 se interrumpen/limpian en el orden mecánico original.

## Emplazamiento y persistencia

- PRNG propio con seed^0x6e61634c; G00 garantiza intento de anfitrión, otras estrellas requieren sorteo<.38. Preferencia luna/planeta, fallback a naturales, sin estaciones y respetando orden de catálogo; ausencia si no hay candidato. No avanza RNG del mundo.
- Identidad `star:systemSeed:bodyId:R09`, serialR-100..999 y cinta0..2, con cuerpo.seed/system.seed/imul(widthTiles,7919). Recibe las dimensiones efectivas del cuerpo que entregue el dueño; no inventa extensión ni viaje.
- Cofre8: chatarra3..6, hierro o cobre2..5, cristal o iolita1..2. Registro restaurable sólo con v numérico1 e id exacto. Los remanentes se limitan al botín determinista generado; no se restauran favoritos del cofre, recursos extra ni cantidades excedentes. Registro inválido equivale al estado fresco original, no a un error nuevo.
- Custodios loom/spool por newWatch053: HP/poses/respuestas/restos con los mismos límites y ausencia de pago retroactivo. Wreck deriva del contenedor `gate::Wreck`056: el resolver puede tomar prestados sus guardias sin copiarlos. Cambiar un guardia desde el diálogo cambia al dueño real.
- wreckRecord sólo emite cuando heard=true; devuelve bag, hp, answers, poses y drops opcionales por valor. No serializa modal, Runtime, amarre abierto fuera de boardRecord, controles ni estado de App. Se conservan los recortes heredados de pose/restos de WATCH-1.6.7.md: no se promete roundtrip global sin pérdidas.

## Señal y radio

knownSignal excluye estaciones/null. Para el cuerpo actual consulta exclusivamente el pecio vivo; para otro, el registro de progreso de ese cuerpo. No usa el registro histórico como fallback del cuerpo actual. Debe heard y coincidir tanto anfitrión como id calculado; devuelve serial/logged. Esta consulta no exige v1: se conserva la distinción original respecto a makeWreck. No escribe progreso.

radioRange exige pecio, fuera de yard/interior, ship.canNavigate y sin pausa/inventario/viaje/mapa. No inventa distancia física, health, worldVisible ni otherModal como filtros adicionales. hear marca heard una vez y emite siteFound. tune además exige ausencia de modal, escucha si faltaba y abre receiver/focus1 con panel. No cambia el estado térmico de la herramienta al escuchar/sintonizar.

## Atraque, restauración y tránsito

- dock exige radioRange, receiver y heard. Cierra modal; interrumpe Tool, limpia Memory de mira y contexto de herramienta/extracción; señala field.clear sólo si hay field. Crea collar/x40/dir+1/phase0/walk0/flash.27, amarre+1/t0 y mooredWreck=true; gearDown.
- boardRecord devuelve id/room/x/dir y moor opcional si el interior tiene orbital no vacío, sin imponer nuevamente coincidencia de id.
- restoreBoard exige pecio oído/id exacto, navegación, sala propia de ROOMS y x numérico finito. Rechaza sin mutar el estado válido. Limita x a14..width−14; dir sólo−1 numérico mantiene izquierda, cualquier otro→+1. Restaura moor sólo en collar, dir numérico±1 y t finito limitado0..1.6. Crea cabina fresca (sin Runtime heredado) e interrumpe herramienta; no cierra un modal por su cuenta ni ejecuta field.clear/audio que el original no ejecuta.
- moorStep retorna false sin amarre antes de validar. Si hay amarre, dominio dt finito[0,1]; rechazo antes de mutar. Avanza incluso con dt0 y completa cuando t+1e−6≥1.6. Entrada: quita amarre/flash.25/dock. Salida: interior null, moored=false, velocidades0, targetY=y actual y gearUp. Interrumpe al completar, no a mitad. El dueño decide si llamar durante pausa; no se inventa filtro local.
- Puerta: id de pecio, moored, sin amarre y distancia inclusiva25 al item real de la sala. Undock inicia amarre−1 y hatchSeal; record marca logged y abre tape/fromdeck; sala destino exige puerta de vuelta y crea cabina nueva en ella, dirección según mitad del ancho. box0 no se convierte en puerta. No exige abatir al custodio ni cierra un modal existente en un cambio de sala si el original no lo hace. El dueño administra el dispatch modal/interior.
- Reemplazar la cabina reinicia también su Runtime. Ningún puntero a cofre/guardia/cabina puede sobrevivir a sustitución de dueño/registro/contendor.

## Cofre y rescate

wreckBox exige pecio/inside orbital coincidentes, moored, spool, sin amarre, keybox0 y |x−279|≤25. La rama boxAt añade pausa/inventario/yard; no exige ship.free para orbital. openBox crea selección del primer slot ocupado; chestView sólo retira (side bag prohibido). moveBox valida índice/cantidad enteros seguros, respeta favoritos/capacidad y límite64 de transferencia, revalida acceso por llamada y conserva todo lo que no cabe. No materializa créditos, depósito orbital ni botín de fortaleza/munición. Caller Inventory se pasa explícitamente.

rescueBoard exige interior del mismo pecio. Recoloca en collar/x40 y repone health/shield/jet a los máximos dados, delay de escudo0; interrumpe contexto. No reanima custodios, no rellena cofre, no cambia combustible/nave ni exige daño letal. **No instala el disparador de muerte/retorno en App**: ésa sigue siendo una responsabilidad de integración pendiente.

## Entradas y límites

Catálogo confiable con uint32seed, ids UTF8 válidos, dimensiones enteras normales del juego y orden de cuerpos intacto. State/Tool/Memory/Player/cabina son snapshots válidos del dueño, no estructuras arbitrarias deserializadas. Los límites de restauración raw y cantidades sí se prueban explícitamente. Context toma referencias; queries que devuelven Inventory* sólo prestan acceso durante la operación. No hay nueva garantía ABI/migración ni persistencia de expedición completa.

## QA reproducible

`npm ci --ignore-scripts; node --experimental-vm-modules tools/export_wreck.cjs` ejecuta módulos originales intactos, sin exports privados ni reimplementación JS. Node/canvas son sólo desarrollo. `sh tools/check-wreck.sh` compila únicamente wreck-testsCPU64; sanitizadores `sh tools/check-wreck-sanitizers.sh`.

Seis corpus057 propios:1.440selecciones de anfitrión (catálogos originales y casos sintéticos vacíos/de una familia identificados),6.912construcciones/restauraciones,2.048señales,3.072restauraciones de cabina,512combinaciones de radio y64secuencias/3.712acciones. Snapshot completo de pecio/cabina/modal/herramienta/mira/traje/nave/cofre/inventario y eventos, límites exactos25/1.6/epsilon, rechazos y conservación de recursos. Composición nativa adicional: pecio generado→diálogo056 acertado/fallido por referencia→wreckRecord→makeWreck, sin instalar un puente de escenas en App.

Resultado exacto en qa/focused57.log; doble exportación byteidéntica, ASan/UBSan, CRC/miembros ZIP, compilación/test desde extracción y recuperación6corpus→retest→repoda. El exportador copia el objeto moor en cada snapshot para evitar alias entre pasos de referencia.

No juego/i686/GL/hardware/regresión histórica nuevos esta ronda. Binarios048/save24, fuentes anteriores/originales/activos intactos. Validación positiva del usuario en hardware sólo corresponde a0.46. Fuente0.57.0, no un nuevo paquete jugable; no se actualiza avance global contando módulos/tests.
