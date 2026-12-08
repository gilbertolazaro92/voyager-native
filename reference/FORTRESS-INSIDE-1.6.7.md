# Interiores de fortaleza — contrato de fuentes058

## Autoridad y alcance

Originales intactos `fort_inside.js`, `fort_watch.js` y rama `takeFort`/`moveBox` de `vestige_chest.js`, en original-1.6.7/src/game. Implementación CPU `src/fortress_inside.hpp` (namespace vy::fort). Usa Station/Node/Anchor del generador de planos nativo ya existente y Tool/Suit/Events de watch_runtime054; Inventory de053. Node/canvas/JS sólo generan el oráculo en desarrollo, nunca son dependencias del juego nativo. Sólo PC, sin port táctil ni multijugador. El stub táctil del exportador sólo permite ejecutar el original histórico; no implementa controles.

No es YardVisit ni un nuevo interior jugable: no tránsito por puertas, dispatch, sampler SDL, UI/arte/panel/audio real, IO de ranuras/visitas, vuelo ni App nuevos. Visit y Runtime son modelos CPU del dueño, no un esquema de save/ABI. El dueño mantiene válidos y vivos def/room/body, usa el nodo actual del plano como cell y da el mismo cuerpo actual a takeFort. No maneja nodos arbitrarios inconsistentes con el plano.

## Generación y registro

- Sal3f86b21d, guardCount por danger truncado/coerción Number y widthTiles numérico finito>512. Una o dos unidades, hp=n×24/max24 en B-01/M-01/M-02 existentes, rollRNG independiente.
- Cofres elegidos M-02/M-01/B-01 y salas únicas existentes, hasta4; x del fixture-01 o centro redondeado. RNG por índice; láser6..12 o misiles1..2 más crystal/alloy/gold1..3. No mezclado con el RNG del relieve/pecio.
- fortOf como elegibilidad booleana; canBoardFort recibe flags normalizados del dueño (plan/canLand/ship/space y exclusiones). No inventa plan, órbita limpia ni permiso.
- cleanedRooms filtra ids A-00/duplicados y nodos reales opcionales; openedBoxes enteros en [0,count), ordenados. markInside copia por valor y preserva campos opacos/spread originales; v inicial1 puede ser sobrescrito por inside previo, y el patch acepta enteros negativos/fuera de64 que openedBoxes posteriormente filtra: no endurecer silenciosamente el original.
- fortCleared/fortLine ES/EN mantienen la diferencia de fortaleza sin salas guardadas. No nueva migración o promesa de roundtrip universal de objetos arbitrarios.

## Combate real, no atajo de pruebas

guardSlot fixture±74 hacia suelo libre y clamp26..width−26; proximidad guardia≤46/cofre≤26 con prioridad de guardia. Reloj por sala, scan→wind.62→rest.78, alcance78×1.1, marca inicial, pulso420, impacto si distancia a marca≤22, HIT16 a través de strikeSuit original. Fuego sin apuntar a distancia>0 y≤96, daño3 y cargador/calor/retardo existentes. Eventos de audio/toast como datos, sin reproducirlos. No implementa fortAutoClear (atajo de prueba original).

Límite nativo dt finito[0,1] para fortalezas; inválido se rechaza antes de tocar estado. Puntería/herramienta/traje se comparten por referencia con el dueño; no paso extra fuera de lo que hacía el original.

### Peculiaridades originales conservadas y probadas

1. `guardHere` NO consulta cleanedRooms: sólo hp efímero de la visita, y usa spec.hp cuando falta HP finito. No prometer que una reentrada no recrea guarnición por consultar el registro solamente.
2. Al matar se escribe el mapa progress, pero `progresoRecord` pasa a ser la ficha de ese cuerpo, mientras cleanedRooms/openedBoxes siguen esperando el mapa completo. YardVisit también inicia con una ficha en el original. El núcleo no oculta/arregla esa inconsistencia; la integración futura debe decidir explícitamente una corrección separada.
3. Tras matar, el mismo paso puede seguir ejecutando aviso/pulso enemigo. `waitRelease=true` cuenta como tiro y evita Tool.step ese paso, tal cual el original, aunque el comentario diga otra cosa. Se preservan ambas cosas.
4. `openFortBox` verifica fortaleza/cofre/walk/sala, NO guardia, distancia ni registro de abierto. Reabrir crea lista fresca. `takeFort` usa modal/live y no revalida proximidad; no atribuirle las reglas más estrictas del cofre orbital057.
5. La lista parcial vive en OpenBox, no se serializa como parte de markInside. Sólo vaciar marca el índice en progress; no actualiza progresoRecord. No prometer persistencia de sobrantes entre visitas, antirregeneración o seguridad transaccional global inexistentes en este ámbito.

## Transferencias

Lista de dos entradas (AC/material), índice de panel y cantidades enteras seguras positivas. Munición al Alcaudón instalado con topes90/12, no al saco; no instalado/lleno conserva sobrante. Material a Inventory.add con favoritos/capacidad. Retirada parcial, eliminación de entradas agotadas, clamp del índice y marcado al vaciar, sin depósitos, créditos ni ventas.

## Pruebas y límites de evidencia

Exportación original doble byteidéntica de5corpus:4096políticas,512planos originales con mutaciones explícitas de fixtures/rooms,4096registros,96secuencias/15360pasos y96cofres/1728retiradas. Snapshots por valor de progreso/visita/HP/herramienta/traje/audio/toast/listas/capacidad; pruebas negativas dt y conservación de recursos. No instantáneas tomadas del C++ ni stub de combate original. Resultados en qa/focused58.log y manifiesto fort-1.6.7/manifest.json.

Control periódico separado: compilación completa de main64, consulta de catálogo y App SDL/OpenGL1.4 mediante Xvfb/Mesa; fort058 y wreck057 ejecutados en CPU64 y CPU32 con -march=i686/-mtune=atom/SSE2; ASan/UBSan058. El control de main64 NO incluye ni activa este header desconectado: su evidencia propia es el binario de pruebas compilado. No juego completo32, batería histórica completa, prueba física ni estimación FPS/RAM. La confirmación del usuario sobre0.46 no se extrapola a058. Se retienen ambos binarios048 exactos, save24 sin cambios.

`sh tools/check-fort.sh`; sanitizadores `sh tools/check-fort-sanitizers.sh`; exportador `npm ci --ignore-scripts; node --experimental-vm-modules tools/export_fort.cjs`. Tras poda recuperar los5corpus desde el ZIP058 con tools/restore-pruned.py/qa/pruned58.json o regenerarlos. Respaldo propio cotejado antes de podar, recuperación real→retest→repoda; históricos remotos y partidas intactos.
