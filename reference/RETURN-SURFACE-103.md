# 103 — State consumido por el regreso con recursos vigentes y publicación conjunta

## Objetivo y frontera

`ReturnFlight` adopta una `surface::State` privada construida desde la superficie Native retenida. Sobre ella instala **mochila, bodega, salud, escudo/demora, jet y herramienta vigentes** del recibo tipado de la expedición ya liquidada. El perfil se deriva de los rangos actuales del mismo recibo. No toma los recursos históricos Native como stock gastable ni ejecuta una compra de nuevo al cargar.

Es el primer consumidor del dueño102 dentro del regreso real, no otro modelo sin llamadas. `Journey::evaStock/holdStock`, las cotizaciones del regreso y su panel leen la proyección actual de State. La escena de regreso dibuja terreno, vegetación y líquidos desde esa State. Física/cabina mantienen la pose y el pasajero sincronizados. La estación sigue siendo autoridad de cuenta, equipo, reactor, almacenes/progreso y recibo: no se publica un segundo dueño económico independiente.

**No es aún el dueño de EVA libre completo.** El entorno se retiene sin simular flora, fauna, líquidos, amenazas o daño durante el vuelo. No se exponen el State mutable, `body()`, un callback genérico, un exportador Native del estado mejorado ni APIs que permitan caminar/minar sólo parcialmente. Las rutas originales de App siguen usando su State102 sin cambios.

## Invariantes

1. Mochila16/bodega32 de la proyección coinciden con el recibo actual. La historia puede contener otros objetos y cantidades y permanece congelada.
2. Salud/escudo/jet y herramienta provienen del equipo actual, con validación bajo sus capacidades. La conversión de `screw::Unit` a `combat::Unit` copia modo, bloqueo de entrada, calor, lock, delay, ángulo y flash; no llama a un constructor normalizador ni rellena munición/energía.
3. El perfil no se serializa como máximos arbitrarios: continúa derivado de los rangos existentes.
4. Anclaje procedural, corteza virgen, excavaciones, flora y medios se reconstruyen con el restaurador compartido ya validado. No se ejecuta un `fieldLayout` nuevo sobre terreno excavado ni se desplaza el anclaje al aterrizar en otra longitud.
5. `SurfaceView` es una vista prestada de sólo lectura. No debe retenerse a través de una operación que pueda publicar otro State o destruir el dueño.
6. El cuaderno es una proyección derivada de su registro histórico y las bolsas actuales; no simula páginas/eventos nuevos ni introduce una autoridad de diario no guardada.

## Publicación de recursos

La instalación/recarga RI-01 y las operaciones de mochila/bodega conservan la autoridad de la **cabina física viva**, los modales y las operaciones tipadas existentes.

La ruta nueva prepara:

1. Una copia independiente de la estación liquidada mediante su codec completo existente.
2. La operación sobre ese candidato, que ya publica conjuntamente Session, origen de recursos y recibo.
3. Una copia profunda del State actual y la aplicación/validación de los nuevos recursos.
4. Sólo después, dos intercambios de punteros sin asignación publican estación y State.

Si falla la copia, validación o una asignación durante cualquiera de esos pasos, el dueño vivo anterior sigue completo. No se modifica primero la Session viva y se intenta construir la superficie después. Los rechazos previos de permisos no clonan ni gastan nada.

La clonación está acotada por el codec de estación ya existente y revoca los estados efímeros que ese codec ya revocaba; no se promete preservar estados no archivables de una sesión activa mediante esta ruta de estación **liquidada**. Las operaciones de recursos son discretas, no una copia completa del mundo en cada frame de vuelo.

## Publicación física

El regreso prepara un Frame físico candidato, avanza el modelo Ship existente y lo valida. Copia la parte Access, incluida su cadena de fase, **antes** de publicar. Después intercambia el Frame y asigna por movimiento/copia sin lanzamiento el acceso/pasajero de State.

El jet del pasajero cautivo debe seguir coincidiendo con el recibo actual: la física no recibe permiso para reponer o consumir los recursos EVA desde una historia base. Los límites de tick/ejes y las guardas de tránsito/modal se conservan. El tránsito local sólo avanza su temporizador; no simula el entorno.

La carga de Journey instala primero el Frame final validado en la trayectoria y sincroniza la proyección física del State. No deja la pose orbital de reconstrucción como si fuera la cabina aterrizada que describe el archivo.

## Persistencia y consumidores

Se conservan **Native1–29 y Journey1–3** sin campos, versiones ni migraciones nuevos. Se respeta además la amplitud del contrato Session1: demora de escudo hasta99 y calor de herramienta acotado aunque no cumpla la forma más estricta de un Native. La revisión detectó que aplicar aquí validadores Native restringía archivos Session antes válidos; se reprodujo con fixtures de compatibilidad, se corrigió sin truncar/normalizar valores y se añadió una matriz final específica. Esos fixtures acreditan compatibilidad del codec, no una cronología de juego. Los validadores Native no se amplían ni se exporta este State mejorado como Native. La proyección actual de State se deriva del registro de regreso que ya contiene superficie histórica, recursos actuales completos y Frame físico. No se añade un segundo inventario serializado ni un Native30/Journey4 incompleto.

Esto es correcto mientras el entorno no pueda mutar en regreso. **Antes de habilitar EVA** habrá que representar sus cambios mecánicos completos y resolver su archivo/publicación con los recursos actuales; la proyección derivada de103 no autoriza a descartar esas diferencias ni a guardarlas en un archivo separado sin protocolo conjunto.

El panel de regreso usa los vitales/pasajero del mismo State adoptado. El renderer comparte una rutina de hábitat: en vuelo inicial consume el entorno histórico permitido; en regreso consume State mediante `SurfaceView`. Cachés gráficas derivadas no son autoridad de recursos. No cambia la representación artística ni se simula durante draw.

## QA y reproducción

`python3 -B tools/check-return-surface103.py native|i686|sanitizers|extracted`, o targets de Makefile. Compiladores pesados secuenciales con parámetros GC para limitar RAM.

- Nuevos recorridos CPU desde Native25–29 mediante embarque, órbita, estación real, salida y regreso. Estado/pose/carga/terreno y recarga comprobados conjuntamente.
- Traje mejorado mediante compras reales y fixture de recursos gastados: State actual con7 termoxitas frente a67 históricas. Tras gastar las7 actuales y reanudar no reaparecen las60 antiguas.
- Instalación, recarga, transferencia y favoritos con fallos reales de asignación muestreados al comienzo, interior y final del camino de preparación. Las inyecciones están sólo en tests mediante `operator new`, no en la API de producción. No se afirma explorar cada posible fallo de memoria del programa.
- Regresión inmediata096 completa en la arquitectura principal, incluida IO, bloqueo, corrupción, input fencing y reentrada. Modos acotados en i686/sanitizadores; no se convierte CPU32 en juego SDL32.
- Regresión CPU State102 una vez por dependencias; no se modifica su implementación.
- Recorrido SDL096 real con teclado, ratón y mando virtual, ahora comprobando además consumidores State/panel/render y pureza de draw.
- Mismo recorrido SDL con headers previos modificados por103 y dependencias comunes sin cambios: comparación estricta de imágenes y archivo final. Es una referencia de integración C++ previa, **no** un nuevo oráculo JavaScript.

La primera ejecución ASan detectó una incompatibilidad **del arnés** entre su `operator delete` de prueba y el `nothrow new` interceptado para buffers temporales de libstdc++. Se añadieron las parejas nothrow correspondientes sólo en la rama ASan del test; no se desactivó el detector de mismatch ni se cambió producción. Las unidades de traducción preprocesadas64/i686 normales son idénticas antes/después de esa corrección, para no repetir sus recorridos por un cambio que no compilan. Diagnóstico y comprobación en `qa/failures103.json` y `qa/allocator103-normal-equivalence.json`.

La matriz final usa también `--current-only`: ejecuta la regresión096 acotada y el nuevo arnés de compatibilidad sobre la corrección final, en64/i686/ASanUBSanLSan y SDL64/sanitizadores, repitiendo la comparación gráfica previa. La fase inicial conserva la matriz de fallos de asignación y State102, con su hash de código previo a esa corrección de validación; no se presenta como ejecución del header final. Producción sólo cambió después para preservar los límites Session ya aceptados: la publicación de recursos/física y el dibujo siguen siendo los de la primera fase.

Resultados finales en `ESTADO-PORT-103.md` y `qa/validation-records103.json`. No se regeneran corpus originales ausentes. Los algoritmos de minería, física, combate, capacidades y codecs no cambian: se reutilizan las pruebas de referencia conservadas y se prueba aquí su nueva unión, sin proclamar paridad global.

## Fuera de alcance y siguiente dependencia

Sin nuevo paquete jugable: último64=0.102.0 y último i686=0.86.0, protegidos. No se repite ni recalcula el informe comparativo único solicitado. No hay nuevos controles táctiles/multijugador, salto, FPS/hardware físico, SDL32 o certificación de todos los periféricos.

La siguiente dependencia es convertir esta adopción ya consumida en **dueño de simulación EVA completo con recursos extendidos y archivo de sus diferencias ambientales**, preservando ancla/terreno, publicación y continuidad. No habilitar sólo caminar/minar, no volver a gastar inventarios históricos y no seguir con nuevas capas de menú/extracción que eludan ese límite.
