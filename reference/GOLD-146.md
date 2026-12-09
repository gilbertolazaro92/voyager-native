# ORBE1750 — oro y canje por lotes, ronda146

## Frontera autorizada

Original1.7.50 introduce sólo `gold:1` en `EXCHANGE_COST` y descripciones bilingües del oro. Se integra sin copiar módulos mixtos de fortalezas. Tabla: chatarra1, hierro1, **oro1**, cobre2, iolita3, termoxita4 y vesperita4 unidades libres por crédito. Gold mantiene su ID nativo histórico14; los otros IDs y precios no cambian. El índice de material no equivale al índice de tile.

Fuente completa reconstruible con `tools/restore-base1750.py DEST` desde el original137 conservado y delta145. `gold1750-146/provenance.json` fija SHA256 de Inventory, supply_logic, yard_plan y package originales; se comprueban contra el inventario755 de145. El generador `tools/oracle-gold146.cjs` ejecuta en VM aislada Inventory real, SHOP y funciones extraídas **sin modificar**. No ejecuta el juegoWeb completo ni ofrece un runtimeJS en el nativo. Corpus1821: siete materiales/dirt/IDs heredadosJS inválidos; 0–64 unidades, favoritos/pilas separadas/otro material, UNO/TODOS/lote inválido, saldos0/MAX−1/MAX/−1/MAX+1, diez bloqueos y orden histórico sin argumentos. La mochila y bodega son independientes. La regeneración debe ser byteexacta; no se retocan los corpus137/69 para aceptar oro.

## Economía y presentación

- Sólo en ORBE A-01/drum, modalrecycle y contexto habilitado. Pausa, mochila abierta, cabina, viaje, mapa, ubicación incorrecta y espera rechazan el pago. La UI no concede autoridad: el comando valida de nuevo sobre el estado vivo.
- Cotización: coste, unidades libres, lotes completos, resto; favoritos excluidos. Bodega32 nunca participa. Pago por orden ascendente de slot, no el orden de pilas pequeñas del reactor/molino. Preparación en candidato privado antes de publicar stock y créditos.
- `one`: un lote completo; `all`: todos los lotes, **no se limita parcialmente para llenar el saldo**. Sólo saldo entero seguro0..9007199254740991. Un ALL que sobrepasa el tope no consume; ONE puede caber y llegar exactamente al tope. Oro tiene resto0; los materiales2/3/4 retienen sus restos.
- Selector nativo UNO/TODOS en el panel, con TODOS por defecto histórico. Es estado efímero de Scene, no dueño económico ni formato de guardado. Se reinicia al cerrar el canje o recargar; la orden existente recibe el lote mostrado. Cambiarlo aplica fences/revisión de UI: una estampilla anterior no puede ejecutar el ALL viejo. No emite serial económico ni cambia los bytes de la partida.
- La fila Oro deja de caer en Vesperita. La cotización de habilitación usa el lote seleccionado y el saldo real. `L` significa libres, `R` resto; el selector explica cuánto se venderá. No compra automática, curación, relleno o alteración de equipo.
- `inventory_data.hpp` mantiene las dos descripciones textuales exactas1750. El libro de campo las consume por el catálogo normal. El cuadernoEVA conserva `guide()` y `journey_gear_text143.hpp` del original137, idénticos también en1750, y añade al contenido **mostrado** una sección nativa1750 separada: oro1:1, lotes, favoritos/bodega y límite. Esto no modifica el oráculo de traducciones histórico ni el descubrimiento/lectura de páginas del dueño.
- No cambia ningún codec, partida, repositorio, Journey, Session ni modelo de inventario. Se reutiliza su publicación transaccional para conservar el saldo ganado y el stock actual a través de guardado/recarga/Return y viaje natural pacífico.

## Validación reproducible y límites

`python3 tools/round_close.py completa --plan rounds/000146-gold.json` ejecuta la matriz declarada en scratch exclusivo fuera del proyecto. El cierre único y logs acreditan el resultado, no esta especificación.

CPU: corpus1750 completo, tabla y descripciones verbatim, quotes inmutables, saldo seguro y lotes; inyección exhaustiva de fallos de asignación en pago directo y muestreo en dueñoJourney; guardado real y tres fallosIO, roundtrip canónico, retorno real y siguiente mundo. Regresión `local120(true)` dentro del mismo arnés; `supply69_tests` y `services142_tests` sin editar en nativo/i686/sanitizadores; `gear143_tests` sin relajar sus comparaciones históricas en nativo. i686 usa SSE2/Atom y se comprueba pointerBits32; ASan/UBSan sin omitir mismatches, con LSanCPU. SDL normal y ASan/UBSan sobre Xvfb/MesaGL1.4: vuelo/atraco/caminarORBE reales, oro libre frente a favoritos/bodega, teclado/ratón/mando virtual, UNO/TODOS, inputstale/foco/resize, F5, recargaUI, salida física y nuevoHost. RegresiónSDLlocal120 intacta en ambos. LSanSDL desactivado por bibliotecas del sistema, no se afirma ausencia de fugas del driver. Humo frío reutiliza binarioSDL normal sólo si todos los hashes de entrada coinciden y abre un perfil nuevo.

No se genera jugable distribuido, ZIP ni subidaDrive. No se prueba hardwareAtom/GMA950, FPS, sonido/mando físicos, partidasWeb ni paridadglobal1750. Fortalezas/oleadas/F0 permanecen aplazadas; Expediciones no se retira. Perfiles/campaña interestelar siguen pendientes y no se mezclan con esta transacción.
