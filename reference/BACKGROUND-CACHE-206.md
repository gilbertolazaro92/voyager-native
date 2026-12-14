# Contextos de fondo206 — adaptación nativa parcial del bloque52

## Producto
`JourneyBackground` usa `JourneyBiomeContext`: elimina el Strata temporal y las asignaciones del mezclador. Misma ventana circular radio8, recorrido inclusivo, acumulación en orden de primera aparición, ordenación estable y peso final que205. Diez acumuladores locales; validación completa de IDs en consultas estáticas y contenido nuevo. `JourneyEnvironment::climate` recibe el mismo mezclador estático sin cambiar su dueño ni su campo meteorológico.

La entrada privada retiene hasta2048 valores de bioma, ancho y foco envuelto. Comparación completa por bytes de los enums enteros, no hash ni dirección: detecta cambios in-place del mismo tamaño, reemplazo de colección y reutilización del asignador. Se valida antes de indexar y se publica después de calcular. Exactitud de foco, sin cuantización. El coste de comprobar contenido sigue siendo O(columnas); no se afirma búsqueda O(1). El contenido idéntico ya validado no necesita otro barrido de IDs.

`JourneySkyRows` retiene112 coloresRGBA, uno por fila lógica de4px del viewport674×445. Clave exacta de dos biomas, peso, luz diurna y fundido espacial. Conserva la última fila de altura4, interpolación y redondeo originales y no guarda estrellas, cámara, reloj ni geometríaGL. Las estrellas siguen en su paso original. Se generan todos los colores antes de invocar el sink; una excepción al emitir no publica filas parciales.

Memoria adicional de objetos CPU64:8248+504=8752bytes por fondo, sin heap en caminos válidos del mezclador ni de filas, incluso fríos. Bandas/frames/panorama/cuerpos celestes anteriores se reutilizan sin duplicar. Stats añadidos sólo lectura. No cambios de modelo, State/Strata/App, simulación, calidad, resoluciones, formatos, entradas ni contenido guardado.

## Verificación reproducible
`tools/check-cache206.py focused DESTINO_NUEVO` genera la clase de fondo205 directamente desde Git fijado4de17bb765c8492602fd73c6516ce670070b408e, renombrando únicamente el símbolo. No reescribe sus algoritmos. CPU64/O2, i686/Atom/SSE2 y ASan+UBSan+LSan comparan mezclas, mutaciones/relocaciones/anchos/límites, rechazo sin envenenar estado, fallos del sink, asignador bloqueado, filas y secuencias completas de comandos.

La comparación SDL usa el Host literal205 con nombres de clase sustituidos para consumir el compositor literal205. Mismo contextoGL1.4/Mesa, fases reales, tres resoluciones aprobadas, pausa y frío/caliente; igualdad de todos los bytesRGBA, ausencia de erroresGL y conservación de modelo/disco. La regresión203 de humo incluye F5/AUTO/ranuras legacy/Selene y dispositivos virtuales. El runner verifica que QA no cambie fuentes ni referencias y conserva procedencia del oráculo.

Benchmarks:30000 consultas por modo, cinco muestras alternando orden; CPU muestra mezcla205, nueva estática, caliente y foco móvil. Framecompleto:cinco pares alternos de30frames con glFinish. Los valores oficiales quedan en logs, no se infiere FPS físico ni mejora global de una medición aislada. Desarrollo inicial encontró un desajuste del interceptor del asignador del test con new(nothrow) de stable_sort en el oráculo: se completaron los overloads del arnés, sin desactivar ASan ni cambiar producto/oráculo.

## Límites
Adaptación específica de contextos auxiliares, no port completo52 ni copia literalCanvas. Filas geométricas orbitales/perfilWeb todavía no implementadas. Índices53/55, opciones51 y perfilador54 pendientes; corrección56 requiere auditoría independiente. No hardwareEM250/GMA950, audio/mando físicos, SDL32/sanitizado ni campañaWeb. Sin paquete jugable ni subidaDrive por rutina. Resultados finales y estado de cierre: `cierres/RONDA-206.md`; evidencia persistida en `/home/user/qa206` después del cierre.
