#112 — carga y recuperación en el regreso terrestre actual

## Frontera y autoridad

No hay nuevo dueño ni formato. ReturnFlight mantiene su State completo privado, frame físico, Session y recibo; la escena sólo proyecta datos y emite comandos acotados. Antes de publicar un cambio terrestre se copian el candidato completo y el frame, se valida identidad/presencia, se prepara Session/origen/recibo y se realizan los intercambios no lanzables de110. No se modifica ni gasta el Native retenido histórico. El libro muestrea las bolsas actuales dentro del candidato antes del commit.

`cargoPanelReady()` es un permiso de presentación, NO de transferencia: permite bolsa en EVA libre estable y en cabina, nunca durante rampa, rescate, tránsito o tarjeta de sistemas. `cargo::ground` obtiene distancia toroidal desde el pie físico de la nave y su fase real. Depósito y coincidencias requieren diez tiles o menos; retiro y favoritas de bodega sólo cabina estable. Las favoritas de mochila funcionan en EVA libre aunque esté lejos. Los límites de cantidad 1/10/64,16/32ranuras y protección no cambian. Match usa `items::COUNT` para todos los19IDs, evitando acceder fuera del array con vesperita18.

## Recuperación

Se reutilizan `recovery::Context`, `reachable`, `plan` y `collect` existentes. El Context usa mundo/líquidos/crust actuales, pie de la nave, altura real del jugador y lava actual. Sólo se recogen filas de la selección vigente, en suelo libre y fuera de rescate/modal/tránsito. El ID de la proyección viaja en el comando y se revalida contra la selección; una proyección obsoleta no recoge otra fila accidentalmente. No se importa un ledger, inventario o pose desde la UI.

Al recoger se conserva el plan original: prioridad de pilas, favoritos y orden exacto de la carga si la mochila está vacía. Si faltan ranuras se informa `capacity:N` y no se mueve nada. Se actualizan mochila/época, eco y ledger en el candidato, se concilian los recursos con Session/recibo y sólo después se publica. Repetir el ID ya eliminado no duplica objetos. Navegar selección es otra operación atómica y persistente; no se afirma que navegar y recoger en comandos distintos sean una transacción única.

El panel ofrece «Seguir otra carga» y «Recoger carga #ID», orientación, distancia horizontal en tiles, profundidad histórica y tipo; el motivo indica falta de alcance/espacio/estado. El mundo dibuja el arte original en los anclajes actuales visibles, con marca para el seleccionado. Se reproduce `returnLatch` original sólo tras una recogida aceptada. Esta presentación técnica no es paridad completa del panel original. Tab/Back, flechas/D-pad, Enter/A y ratón son los controles existentes; no se añade táctil ni se pisa C (herramienta).

## Persistencia y fallos

Mismo Journey4 y contrato Native persistente110: filas/selección y entorno con stock sentinela vacío, bolsas actuales sólo desde Session. Sin Journey5/Native30. Durante IO fallida antes del rename permanece el archivo anterior completo (fila sellada), con el vivo nuevo completo (fila retirada y mochila recuperada); se bloquea juego hasta reintento/recuperación explícita. No se promete atomicidad disco+memoria frente a corte eléctrico ni snapshot exacto de transitorios, clima o proyectiles. No hay stock gratis ni importación desde historia.

## QA elegida y límites

CPU principal/i686/ASanUBSanLSan por ownership/persistencia. Pruebas de caída y rescate reales, depósito geométrico/favoritas/retirada prohibida, conservación de los19IDs, recogida única, réplicas/ID obsoleto, IO y OOM muestreado. Las fixtures sintéticas válidas de segunda fila llena sirven sólo para rechazo/capacidad/selección, no se presentan como recursos adquiridos. Regresión110/111, oráculos de cargo087 y recuperación167. Los cinco módulos originales cargo/return core son byte idénticos entre1.6.7/1.6.11/1.6.14 (`qa/original-contract112.json`), sin regenerar corpus.

SDL/OpenGL1.4 real con ratón, teclado y mando virtual, modal de bolsa, foco, render de balizas/HUD, sonido y F5/recarga. CPU LSan activado; en SDL ASanUBSan se desactiva sólo LSan de teardown externo Mesa/DBus, sin afirmar limpieza LSanSDL. Sin fullgamebuild ni nueva distribución. No valida hardware Atom/GMA950/FPS. EVA inicial, geodas, navegación/campaña y coste de copia profunda en equipo real siguen fuera de este bloque.
