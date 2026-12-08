# Navegación natural con recursos extendidos —120 / base1.6.14

## Unidad y aceptación

Órbita física de Return llegado, cabina sellada, sin servicio ni rescate ni tránsito → confirmaciónPC cancelable → candidato completo → tránsito1,7s → aceptación explícita → Return con suelo completo activo en el destino. Ambos extremos naturales riesgo0/sinfortaleza, mismo sistema. No token/atlas como presencia, combustible gratis ni conversión de equipo a Native base.

El tramo prepara destino, frame, entorno actual y una Session/recibo privada completa antes de publicar. `StationArchive::stageNaturalHeld` sólo permite geometría orbital natural validada del mismo sistema y conserva Session y contador. No es visita ni cobro. `stageRevisit` permanece estricto y valida la nueva historia cuando más tarde se llega al astillero. Esa frontera congela el entorno/libro ACTUAL antes de enlazarlo, incluso con suelo todavía inactivo, para que un núcleo consumido no desaparezca de la biblioteca en la siguiente salida. Desde allí se regresa al cuerpo actual. No setter público ni loader de stock externo.

## Persistencia y recursos

- Mochila/bodega/favoritos/épocas, salud/escudo/jet, seis mejoras, herramienta, RI-01, créditos/procesado y almacenamiento proceden de Session vigente; frame conserva combustible de nave. Libro portátil del entorno actual, no del destino estacionado.
- Cada mundo estacionado usa todo el contrato Native persistente con stock/libro vacíos y traje/herramienta sentinela. Se conserva ausencia/presencia de geología/ecología/líquidos/recuperación; no fieldLayout fresco sobre excavaciones ni cambio del ancla.
- Journey7 amplía la forma6 a `{base,worlds,leg,book}` y sólo se admite con base Return1–5. El libro canónico BOOK15 conserva también descubrimientos de objetos comprados y consumidos antes de activar suelo (núcleo instalado); Session no posee libro. Puede tener tramo nulo únicamente si existe esa diferencia no reconstruible en un Return inactivo. En tramo activo el candidato se deriva después de restaurar el libro. Sus recursos se derivan de origen/mapa/Session únicos. No segunda JSON de recursos. Journey6 conserva el contrato118: tramo sólo inicial. En llegada el nuevo Return4 envuelto6 ya expresa todo el estado; no cambia Native ni Station1.
- Lector1–6 conservado; archivo antiguo no migra al cargar. Escritor antiguo no puede cargar7 y por ello no descarta el tramo extendido inadvertidamente. Tamaño12MiB, límites24mundos y validaciones de CRC/canonicalidad/identidad vigentes.
- Cancelar antes de1,7s elimina sólo candidato; el origen permanece exacto. Llegada prepara todo y publica con swaps/destrucción no lanzables. Durante el tramo se bloquean también llamadas directas de vuelo, suelo, cargo, sistemas, RI-01 y libro, no sólo botones.
- Guardado/repositorio conserva staging/token/fsync/rollback/resultado de durabilidad incierta, sin un segundo fichero propietario. Continúa el contrato de reinicio de transitorios Native (no snapshot exacto de partículas/entradas).

## Consumidores y controles

Mismo BodyPlan/confirmación con cancelar predeterminado, sin panel paralelo. HostPC teclado/ratón/mando y barreras de foco/dispositivo/modales; F5 guarda la partida conjunta, no decide una confirmación pendiente. El gestor/copias obtiene la versión del payload validado. Ayuda orbital ya no llama «origen» a cualquier cuerpo después de navegar.

## QA y límites

Pruebas dirigidas principales/i686/ASan+UBSan+LSan y hostSDLGL1.4 normal/sanitizado; errores/fixtures de desarrollo separados. Oráculo original118 de gates/duración/no refill y117 de orígenes inmutables. Se verifica compra real de seis mejoras, ida/cancelación/reanudación/aterrizaje/EVA/minería/revisita/segundo astillero, rechazo de corrupción con CRC válido, IO/concurrencia/OOM y consumidores118/119. Consultar resultados reales en `qa/evidence120/` y acta; no confundir pruebas no ejecutadas conPASS.

No encuentros/bloqueos/fortalezas, saltos interestelares, campaña completa, banco de portada completo, SDL32/sanitizadores32, medición físicaAtom/GMA950 ni paquete jugable nuevo.
