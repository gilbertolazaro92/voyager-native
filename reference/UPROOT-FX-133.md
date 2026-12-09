# Socavado133 — efectos desde retiradas reales1.7.37

Plan `rounds/000133-uproot.json` previo a producto. Unidad: completar la caída de árboles y los flyers de madera/fibra/cristal cuando una excavación quita su propia celda de apoyo. La tala manual y recolección129–130 siguen separadas: tala manual NO obtiene un flyer nuevo. El bloque minado mantiene sus fragmentos y su flyer normal.

## Frontera de estado

`JourneyUprootFeedback` es un ayudante privado del Controller, NO un dueño mecánico. Sólo cuando la herramienta puede actuar captura los bitscut existentes de árboles/plantas ANTES de stepSurface. Vectores reutilizables, máximo1millón por tipo según límitesflora existentes; ≤2MB de bits en bytes, sin RNG, recursos, World* ni archivo. CosteO(árboles+plantas) únicamente mientras se sostiene herramienta elegible. En tamaños estables no asigna. Si una ampliación falla, sucede antes de avanzar la simulación: snapshotinvalidado, dirty conservador permitido, no recursos nuevos.

Después del tick sólo un `out.tool.excavated` confirmado habilita el lote. Se compara transición0→cut de objetos que ya existían y cuya celda de apoyo coincide EXACTAMENTE con tilex envuelto y tiley minado. No se infieren retiradas desde ganancias, terreno visual o historia de cortes. Galería profunda/columna vecina/antiguo corte/acción bloqueada no emiten. BatchFIFO24 fijo sin asignaciones posteriores a la excavación; ante exceso se pierden sólo visuales antiguos, nunca ediciones/premios. Objetos nuevos en el mismo tick sin snapshot previo no se atribuyen a socavado.

No se modifica ecology::undermine, mineToInventory, kernelcompartido, App, Journey, Native/Station, economía, semillas o formatos. Madera2/árbol y1/planta continúan saliendo del kernel previo; si la mina usa el último hueco, se retira flora sin premio adicional, y el original137 AUN dibuja flyer. Una bolsa que impide romper el soporte no retira nada ni emite. Planta sin drop se retira sin flyer. Las funciones nativas existentes y recursos completos siguen siendo la autoridad.

## Consumidores reales

GroundFeedback conserva sólo hechos efímeros indexados con token generación/secuencia existente. JourneyHarvestFX añade el árbol actual ya cortado a su cola24 y reutiliza raster/raíces/transformaciónGL en dos secciones129/.48s. JourneyMaterialFX emite una pieza por objeto con drop desde(tx,ty−1), además del flyer del bloque, vida.42s/arco130. Sus límites/dedup/pausa/fences/carga se preservan. No scan de historia en draw ni reproducción de cortes al abrir partida. Campo de feedback no se serializa. Código idéntico sirve a superficie inicial y Returnpagado con stock actual.

## Oráculo y pruebas

`tools/oracle-uproot133.cjs` extrae derribarSinSuelo VERBATIM del SceneGame137 original y lo ejecuta con Planet::treesInColumn y beginTreeBreak originales. Inventory capacity e itemColor/flyer son sinks controlados, no reemplazos de la simulación completa. Subset `reference/uproot137-source133` conserva14archivos originales sin modificar; fuentes/métodoSHA en provenance y SHAoriginal126 cotejado. Corpus120casos/54flyers: bordes envueltos, filas profundas, precortados, dropvacío, dos direcciones y capacidad0/1/suficiente. Kernelundermine nativo y feedback se comparan contra cortes, botín y comandos de ese método. Geometría/curvas ya mantienen oráculos129/130 originales, no se reescriben expectativas históricas.

CPU: colas/overflow, confirmaciónexcavated, zeroalloc estable, OOMpreparatorio y pares de escenas con/sin observarFX: fullarchive/RNG/soil/stock/disco idénticos. Herramienta real en flora generada (árbol/planta; bolsa normal, último hueco y bloqueada). Viaje físico a estación, seis mejoras realmente pagadas, regreso/desembarco y marcha real hasta árbol para repetir socavado en Return, sin teletransporte ni reemplazar recursos actuales.

SDL: C y puntero físicos de la colaSDL, caída/flyers reales en Host, sin premioflora al llenar último hueco, bloqueo total sinFX, Returnpagado, pausa/redraw/resize/F5/UIreload/nuevoHost. Regresiones de climas/cielo/herramientas/lámparas/controles y viaje118. Única edición de132SDL es guardaopt-in NO_MAIN, aserciones intactas. Primer arnés Return falló al intentar embarcar desde un árbol lejano: se corrigió selección de árbol próximo al anclaje y marcha con salto real, no el producto ni la aserción.

Cierreúnico especifica ejecución final y No probado. No Appcompleto/i686/sanitizadores/GMA950/FPS/audio/mando físicos ni paridadglobal137. Canopydinámico y audioflyer siguen pendientes. Fortalezas/oleadas/F0 aplazados; no flight_rig de caza. Sin ZIP/Drive/jugable nuevo. Evidenciascompactas conservadas bajo capacidad128MB.
