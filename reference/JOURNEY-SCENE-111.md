#111 — escena PC sobre el suelo actual del regreso

## Frontera de estado

El único JourneyController conserva Journey y su revisión del repositorio. No hay State/inventario simulado en la escena. ReturnFlight110 sigue siendo el único dueño de entorno, Session viva/origen, recibo actual y frame físico. No se cambian codecs, reglas de minería, rendimiento de materiales, historial ni formatos Native/Journey. Los reinicios de transitorios al cargar son los documentados en JOURNEY-GROUND-110.md.

Contexto (E/X/clic derecho), modo (Q/B) y primaria de nave son fronteras de entrada: se revoca la generación ANTES de intentar la operación y el frame termina sin otro tick. Aun una negativa obliga a soltar para rearmar. El tick siguiente ejecuta el tick105 completo sobre el candidato110; su resultado devuelve sólo hechos escalares de feedback al host. No se promete que varias acciones aceptadas en frames distintos sean una transacción única. Los errores dejan estado completo válido y dirty conservador, nunca un stock paralelo.

## Controles

| Control | Acción |
|---|---|
| A-D / flechas / stick izquierdo | caminar; deriva en vuelo |
| Espacio / A mando | salto libre; primaria de nave dentro |
| W / arriba stick izquierdo | jet en suelo; empuje en vuelo |
| S / abajo stick izquierdo | dirección de natación |
| E / X mando / clic derecho en mundo | salir de cabina aterrizada o embarcar físicamente cerca |
| C / RB / clic izquierdo en mundo | herramienta sostenida: taladro o arma según modo |
| Q / B mando | alternar modo (una vez y liberación obligatoria) |
| Ratón / stick derecho | puntería de arma; ratón selecciona objetivo de minería |
| Tab / Back, Esc / Start, F5 / Y | panel, pausa, checkpoint conjuntos existentes |

Los índices de mando son W3C de pc::Snapshot; NO ordinales SDL. Un mando conectado no anula el ratón: RB o stick derecho activo seleccionan aim de mando; de otro modo se admite el puntero del mundo. Sin puntero/stick, el taladro conserva su selección cercana compartida y el arma apunta en el sentido del actor.

El mundo lógico es674×445 dentro de960×540; carta lateral, franja inferior y letterboxing no disparan herramienta. El panel/modal intercepta antes que el mundo. Drag desde UI, foco perdido/recuperado, pausa, hotplug, resize, guardado/recarga y cambios de generación exigen neutralidad de teclas nuevas, botones y AMBOS sticks. Un frame con sello/revisión viejo se rechaza. Guardar no reactiva el mundo ni el input sostenido.

## Lectura y feedback

GroundView es una función derivada del actor/acceso actuales (wrap + lookahead limitado), compartida por cámara y conversión screen→world. No reemplaza el mundo ni persiste una segunda cámara. La cámara original de vuelo se conserva al salir de fases de acceso; el State y frame de110 ya publican el mismo acceso/actor.

El host usa terreno actual, flora/líquidos actuales, pose/EVA/taladro/arma, fauna y encuentros originales, HUD de salud/jet/modo/recuperación. El caché de actor incluye todos los campos de Pose. No se copia el inventario histórico de la trayectoria. Render no avanza relojes/RNG/recursos.

Pasos, salto, aterrizaje audible y extracción usan banco Foley existente, hechos de ticks aceptados, mixer de voces fijas y callback SDL. Se corta/reset al perder contexto; no se reproducen extracciones guardadas ni se mantiene jet artificial. No se anuncia paridad de paisaje sonoro/avisos, sombras/iluminación/marcas, libro de campo interactivo ni todo el HUD de App. Herramienta/combate pueden avanzar con sus reglas completas aunque la presentación siga siendo técnica/parcial.

## Aceptación y límites

Pruebas del consumidor con viaje/compra/retorno legítimos como fixture, luego sólo controles de escena: rampas, movimiento, minería sostenida real, stock actual, retorno a cabina, F5/recarga, sellos inválidos y barreras. Matrices principal/i686/sanitizadores por cruce con persistencia; SDL real/GL1.4 con ratón, teclado y mando virtual más regresiones de audio/input anteriores. La regresión110 mantiene corrupción/OOM/recuperación y segundo viaje completo en su dueño. Los canónicos pre109 siguen protegidos.

No cambia la EVA inicial de Journey::Flight, que mantiene su contrato anterior. No añade destinos/campaña ni geodas114. No se entrega un jugable nuevo por defecto. Mesa/Xvfb/audio dummy/mando virtual no acreditan FPS, GMA950, altavoces ni mando físicos. La copia profunda por tick sigue siendo un coste relevante pendiente de medir en AtomN270.
