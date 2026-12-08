# B-03 · contrato de núcleo052

Autoridad: `original-1.6.7/src/game/ice_beacon.js` intacto. Port `src/ice_beacon.hpp`, namespace `vy::beacon`. Sólo núcleo de datos/consultas/eventos. No integra App ni partidas ni dibujo/sonido. Los binarios siguen048 y guardado24 no cambia.

## Entrada y orden

`Snapshot` toma referencias prestadas a planeta, cuerpo efectivo, campo, ruinas, perfil **virgen** crustY y columnas mojadas; identidad de estrella, posición real de nave y su doorFoot, habitación opcional. El dueño debe mantenerlos vivos durante la consulta; no guardar Snapshot más allá de su dueño ni enlazarlo a temporales. Los Beacon devueltos son valores propios.

- `placeBeacon` espera instantánea posterior a ruinas/progreso/líquidos/placa/amarre según el orden de la visita original; no reconstruye ese proceso. El perfil virgen debe conservarse desde la construcción de planeta, no deducirse de una superficie excavada. Se rechazan ancho/seed/type/baseWidth o tamaños de perfiles incompatibles y crustY no finito/no múltiplo de16/fuera del mundo.
- Columna mojada = claves de `water.cells` y `lava.cells` módulo ancho. El adaptador de visita futuro debe construir esa unión de los líquidos **reales**, no simularla. Los tests tienen superficie fresca sin construcción completa de líquidos/placa y fixtures mojados explícitos; no acreditan carga de una visita real.
- Campo/ruinas deben provenir de los productores nativos validados y conservar sus coordenadas finitas. `fit` es un helper de dominio: tx dentro del perfil, lead entero±5..8, escenario validado. No es un parser público de datos arbitrarios. Access/posiciones/clima operativo se esperan finitos, como en el bucle original.

## Núcleo

Sólo planeta frozen ampliado. Nuevo: RNG original seed^0x538cc27b, selección60%, dirección/longitud5..8, búsqueda alternada, pendiente global≤3 y contigua≤1, dos capas nieve/hielo y soporte sólido menor que bedrock; biomaICE_WASTE. Exclusiones de spawn/nave/puerta/Selene/habitación/puesto/ruinas/robots/minerales/vegetación y columnas mojadas. Con más de12robots hay tres pasadas de despeje1/0.5/0; nunca se relajan bioma, agua, pendiente o soporte. No edita tiles ni reserva inventario.

Carga: `known` explícito o por defecto `own!=null`. Sello v1/star/seed/body/w, tx/lead/stage/y/row y bioma final estrictos. Ausencia/registro inválido conocido **no se regenera**. `loading` exige permiso original entry(v1,firstSurface=true,iceSurvey1). Un estado conocido válido no vuelve a rechazar su anclaje porque ahora esté mojado/excavado u ocupado; respeta el registro original, no aplica política de nuevo emplazamiento.

Reserva horizontal circular inclusiva, pies del mástil y soporte del sensor sólo mientras está en campo, destape de las dos celdas reales, accesos con nave libre/fuera de interiores y astillero, límites verticales y estados field→carried→online. `useBeacon` devuelve un Event con clave de toast/color/duración y tono/metadatos originales; no llama HUD/audio ni ejecuta minería. Laboratorio más próximo con desempate tx, rumboE/O para la sala correcta (LOG_X212).

`beaconRecord` produce JSON por valor; online conserva sky. `resumeBeaconSky` restaura at/next/light finitos y acotados y bools estrictos, at<next; cambios atómicos, fuerza nieve y reinicia latch si ya está nevando. `snowNotice` avisa a20s o menos, una vez por calma, sólo mundo visible y spaceBlend<0.5. No simula clima nuevo ni garantiza restauración completa del RNG/partículas (igual que este registro original).

## QA y límites

`sh tools/check-beacon.sh`: CPU64, sin juego/SDL; `sh tools/check-beacon-sanitizers.sh`: ASan/UBSan. Corpus4gzip, generados por VM del JS original; doble exportación byteidéntica. Seeds uint32 de borde y muestra determinista, planetas frozen ampliados,32modos de colocación/registro/permiso/líquidos/obstrucción, reservas/pies/cercanía con bordes y costura, secuencias de recuperación/instalación/lectura, pistas y clima. El ensamblado del corpus no fuerza anfitriones de Sol (home={} explícito); no se declara nueva QA de homeHosts051. Modos18/30/31 son **crowds sintéticos**, con dos densidades y un caso totalmente mojado; no se cuentan como poblaciones naturales. Helpers adicionales prueban desempate de laboratorio y no finitos.

No arte ice_beacon_art, indicadores/HUD, audio en ejecución, controles nuevos, mapa, interiores, botín, ranuras/visitas/IO, integración de herramienta/reserva en App o migraciones. Sin nueva compilación de juego, cadena histórica, GL, i686 o hardware052; diferidos al control de integración. Node/canvas sólo desarrollo. Objetivo PC Linuxi686 SDL2/OpenGL1.4, sin navegador/JSruntime/shaders/FBO/multijugador ni táctil.

Reproducir corpus: `npm ci --ignore-scripts; node --experimental-vm-modules tools/export_beacon.cjs`. Después de la poda autorizada, recuperar sólo estos4gzip desde ZIP052 y `qa/pruned52.json`; los históricos permanecen en sus propios respaldos. Evidencia final en qa/focused52.log, sanitizer52.log, oracle52.json, source-package52.json y closure52.json después del cierre real.
