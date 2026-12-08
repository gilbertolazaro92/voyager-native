# Patrullas móviles terrestres — ronda045

Autoridad: `patrol.js`, `robot_response.js`, `field_combat.js`, `salvage.js`, `wheel_art.js`, `foot_aim.js` originales1.6.7 intactos. Sólo PC Linuxi686/SDL2/OpenGL1.4 fijo; no JavaScript de ejecución, shaders/FBO, red ni táctil.

## Encuentro jugable

Se amplía el combate044 existente con drones móviles y monociclos R-1 en superficie y galerías naturales. No se excava ni se crea un terreno para colocarlos. El sondeo conserva barajado/semillas/cupos/separaciones originales: terreno sólido con dos cajas de despeje; exclusiones de rampa18tiles, nacimiento12tiles, puesto17tiles en superficie y otros robots. Separaciones progresivas15/7/2tiles, selección por zona y fase propia. Un cuerpo peligro2 admite hasta tres drones por zona y un R-1 por zona; si falta apoyo/despeje no se fuerza una unidad. Las nuevas recetas locales scorched/frozen conservan la decisión explícita de peligro2 de044; otras recetas no reciben patrullas. La rama peligro1 y peligro0 se contrastan en el oráculo, pero no se añade un selector de riesgo ni un catálogo orbital ficticio. No se porta `assignRisk` de la galaxia ni el multiplicador de fortaleza.

Drones: oscilación y adaptación al relieve de superficie; vuelo limitado en galerías; cajas de colisión reales; reacción de persecución cinco segundos sólo tras un impacto confirmado, no por proximidad. R-1: rueda28px/s, giro de retorno ante muro/borde/límite109px; pierde apoyo cuando se mina debajo y cae sin atravesar el primer sólido; persecución49px/s con apoyo real y protección de rampa. El render no avanza movimiento, giro ni cronómetros.

Ambos conservan casco30 y daño3 de la herramienta. Alcance204px dron/224px R-1 y restricción de profundidad de la zona de cueva. Un emisor fuera de la vista no inicia ni completa un aviso: se comprueba el centro real del dron o la óptica redondeada del R-1, no una estela o segmento lejano. Aviso1s hacia el punto EVA comprometido; pausa entre tiros1,65s. El dron lanza pulso116px/s/vida1,8s. R-1 hace barrido instantáneo228px: pared gana empates, cuerpo elíptico real, daño18 primero al escudo y excedente a salud. Rayo visible0,16s, puntería fija durante aviso. Una esquiva después de comprometido el punto puede evitar el impacto. No mina ni daña fauna.

La rampa de Alondra es refugio real en la banda original145×115px. Cabina/refugio cancela avisos y rayos; mantiene la pausa ganada por un tiro real, descontando dt, sin resetearla para disparar enseguida. No se anuncia hábitat/refugio de estructuras no portadas. Las balas hostiles conservan índice estable de su propio emisor: se retiran si queda inutilizado, EVA sale de su alcance o entra en refugio/cabina. Los tiros amistosos eligen el impacto más cercano entre puesto y roster; no atraviesan al primer robot.

Muerte conectada al retorno041/044 real y mochila sellada. Botín original determinista por semilla/oleada0/ID estable (`D/cave/0`, `R/surface/0`, etc.); chatarra1–3, corazón25%, hierro/cobre1. La mochila llena conserva las piezas; colección, caída, curación y favoritos siguen044. No hay reactivación/repetición de oleadas de las patrullas en045. La reactivación contextual del puesto044 permanece sin pago duplicado. Cada baja del roster conserva `paid` para rechazar estado incoherente, no para generar una economía nueva.

## Entrada, arte y sonido

Mismos controlesPC044 de broca/fuego/escudo y barreras de soltar. La ayuda de stick derecho escoge el mejor objetivo de toda la lista por error angular y distancia con tolerancias originales, visibilidad, pared y refugio. Incluye objetivo exactamente centrado: no se lo descarta para desviar la mira hacia otro. No añade bloqueo duro ni auto-disparo.

Dron: tres sprites originales ya trasladados044, reflejo de orientación, aviso y casco. R-1: rueda/radios/horquilla/casco/óptica articulada/barra de casco procedurales; rejilla de aviso, línea cortada en pared y rayo. Las primitivas originales se trasladan a raster entero CPU y tramos de fila; no se añaden texturasGPU ni atlas aproximado por ángulos. Se contrastan360fotogramas RGBA completos64×64 con ambos sentidos, giros, direcciones ópticas y bandas de daño. No acredita RGBA global de escena ni rendimiento en GMA950 físico. El aviso se calcula sobre una copia para no mutar la simulación al dibujar.

Tonos de aviso690Hz, pulso dron266Hz y R-1394Hz con duraciones/ganancias conectadas al evento; síntesis/mezcla nativas, no equivalencia WebAudio. Impacto/estallido/recogida conserva la adaptación044. Sin audio ficticio de sistemas no implementados.

## Continuidad23 y seguridad

`PATROL23` agrega habilitación explícita, roster completo con sitio inmutable/ID/zona/clase, posición y estados de aviso/persecución/giro/rayo; `PATROL_LOOT23` conserva piezas por propietario y tipo después del bloque044. Los cuatro metales/piezas por unidad permanecen identificables aunque coincida el tipo entre unidades. Los bloques COMBAT22/PROBE22/SALVAGE22 mantienen su sintaxis para el puesto. Las balas/chispas/estallidos/entradas retenidas siguen siendo transitorios.

Antes de comprometer mundo/inventario/GL se validan límites, valores finitos, IDs únicos, estados y propietarios pagados; se regenera además el roster sobre el planeta inicial sin minería y se cotejan cantidad/orden/ID/sitios/fases/clase/zona/altura inicial. La carga no vuelve a sondear el terreno modificado para inventar reemplazos. Carga22 conserva su puesto sin introducir patrullas y se reescribe23 con ausencia explícita; cargas21 o anteriores mantienen también las ausencias anteriores. No es una garantía general de migraciones ni añade compatibilidad futura. No se tocan partidas personales.

## Pruebas y límites

`tools/export_patrol.cjs`: VM original sólo de construcción, sin editar originales;40mundos de roster,12.800pasos de encuentro dron/R-1/superficie/cueva,2.400punterías multiobjetivo y360fotogramas originales. `tests/patrol_tests.cpp` compara mecánica, balas, salud/escudo, botín/inventario, roster y RGBA, y prueba serialización/límites. `tests/patrol_game_tests.cpp` prueba integraciónGL/retorno/cabina/continuación/corrupción; `tools/check-patrol-interactive.py` usa cuatro procesos SDL/i686 reales para pausa, marcha, reinicio y fuego de teclado sin minería.

`tools/check-patrol.sh` agrega32/64 y encadena044..034; sanitizadores separados en `tools/check-patrol-sanitizers.sh`. La autoridad de resultados es `qa/final45.log`; el contrato no sustituye una ejecución. Reexportación independiente en scratch y hashes protegidos en `qa/oracle45.json`. Cierre, ZIP y recibos se emiten después en los registros propios045.

Fuera del bloque: fortalezas/cupos ampliados, guardianes, oleadas/reactivación del roster, interior/órbita/naves, taller/comercio/estaciones/catálogo y viaje. Los pendientes de044 sobre roster quedan sustituidos sólo por estas patrullas normales locales, no por el resto. Sin medición AtomN270/GMA950/EM250 físico ni garantía ABI Void. Sólo mouse/teclado/mando; táctil y multijugador excluidos.
