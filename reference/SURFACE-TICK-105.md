# Ciclo CPU completo de superficie — 105

## Contrato implementado

`surface::advance(State&, TickInput, ClimateAt, Capabilities)` reúne el orden mecánico completo que antes coordinaba `App::stepGame`: reloj, servicio de acceso/combate, huellas, herramientas de terreno y vegetación, movimiento/acceso/agua/hielo, contacto térmico, encuentro y disparo, vitales/sellado, seguimiento de cámara, crecimiento, clima, fauna y cierre del taladro. La rama de recuperación conserva sus fases y no ejecuta además un tick vivo.

La App real lo consume; no es una biblioteca huérfana. SDL sigue resolviendo teclado/ratón/mando y las fronteras de pausa, modal, visibilidad y bloqueo. La salida tipada devuelve resultados para sonido, mensajes, partículas e invalidación de cachés; conserva una copia pequeña del pasajero inmediatamente después del movimiento para no dibujar eventos desde una pose posterior al rescate. El clima recibe únicamente una consulta de bioma por coordenada, con el mapeo vigente de la App. No se introducen SDL, GL, disco, audio ni punteros entre dueños en el nuevo header CPU.

Los validadores de entrada se ejecutan antes del primer reloj o edición. Se rechazan dt, ejes, coordenadas, viewport y presupuesto meteorológico inválidos sin mutación. Las capacidades llegan del contexto del dueño, no de máximos arbitrarios del archivo. Las operaciones CPU existentes, sus formatos, geología e inventarios no se modifican.

## Frontera de publicación y límite importante

Este tick mantiene el contrato **in-place de la superficie Native de la App**. No promete rollback ante una excepción de asignación ocurrida a mitad de la simulación; eso tampoco lo proporcionaba el bucle previo. La validación de entrada sí precede a la mutación.

No se conecta todavía a ReturnFlight/Journey. Para hacerlo con seguridad, el dueño debe ejecutar **todo** el ciclo sobre su candidato privado completo, validar recursos vigentes y diferencias ambientales, y publicar/archivar ambos conjuntamente. No basta con usar este header desde un botón ni guardar sólo las bolsas. Journey conserva su cabina cerrada. Native1–29, Session1, Station1 y Journey1–3 no se amplían; no hay Native30 ni Journey4 parcial.

Este bloque reúne un consumidor real ya existente y elimina la necesidad de duplicar el orden de simulación al incorporar Journey. **No constituye por sí mismo el dueño EVA completo ni su persistencia ambiental**, que siguen pendientes. No se recalcula el informe comparativo global ni se distribuye un ejecutable nuevo.

## Aceptación y oráculos

- Comparación CPU con una lista independiente de llamadas copiada del orden de la App anterior, sobre Native24–29, 1220 ticks, movimiento, herramienta, modo de disparo, clima activo y recuperación fatal.
- 170 comprobaciones por ejecución; arquitectura principal, i686 y ASan/UBSan/LSan CPU. Caso con capacidades extendidas sin reset implícito de salud/escudo/jet a100.
- La misma batería App existente de minería, ecología, cultivo, agua, hielo, lava, quemaduras, recuperación, superficie, materialización, combate y ecología dinámica se ejecuta con la App actual y la anterior inmediata.
- Comparador de57 artefactos: 49 exactos, incluidos15 BMP y21 snapshots Native24–29;8 fixtures con diferencia exclusivamente en timestamp `META2` y checksum FNV64. Antes de excluir esos dos campos se valida el checksum original de ambos archivos. No se normalizan terrenos, inventarios, RNG, cámara, acciones o imágenes.
- El corpus previo no es un oráculo JS nuevo. Se conservan los originales y las evidencias históricas. No se afirma paridad global, FPS/hardware ni juego completo32.
- Sanitizadores: CPU con detección de fugas; App SDL/GL enfocada (80checks superficie97+20ecología102) con ASan/UBSan y `detect_leaks=0`, igual que el arnés previo por teardown de bibliotecas externas. No se presenta como LSan SDL, SDL32 ni san32.

## Reproducción

`python3 -B tools/check-surface-tick105.py native|i686|sanitizers`

`tools/compare-surface-tick105.py` compara salidas sin modificarlas. La rama `resume-native` sólo completa el recibo de una comparación previa cuando ambas ejecuciones ya terminaron; no compila ni vuelve a ejecutar pruebas. `extracted` compila y ejecuta el test CPU desde el ZIP y verifica por compilación la identidad0.105.0. Las recetas temporales no se publican como herramientas de producto.

El primer intento detectó una omisión del comparador (timestamps de fixtures antiguos); se corrigió sólo el arnés y se reutilizaron las dos ejecuciones exitosas. Un segundo ajuste corrigió la cuenta esperada56→57 al incluir todos los sufijos `.vyn.*`. Logs de ambos preservados en `qa/failures105.json`. No hubo cambio de producto para hacer pasar la comparación.

La compilación agregada O1 sanitizada de toda la batería App se detuvo por presión de memoria del entorno (1.47GB RSS dentro de2GB, sin diagnóstico de fallo del producto). No se repiten la CPU ni la batería normal: se conserva la CPU ya aprobada y se compila el consumidor App enfocado aO0. La batería histórica completa pasó una vez en normal y en su comparación previa; no se afirma que también terminara bajo sanitizadores.
