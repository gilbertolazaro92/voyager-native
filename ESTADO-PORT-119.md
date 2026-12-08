# Ronda119 — Nueva partida normal con Alondra completa

**Fuentes0.119.0 · base original1.6.14 · port parcial experimental.**

## Cambio funcional

Se cierra la separación que apareció al probar el jugable118: **Jugar → Nueva partida** del menú normal ya no crea la antigua sesión de superficie sin vuelo. Ahora permite elegir una ranura vacía, muestra el origen real, pide confirmación con cancelar predeterminado y publica una partida completa antes de entrar directamente al host de la Alondra. No requiere gestor ni demos.

Se integra también **Continuar**, que reanuda el registro completo guardado más reciente, y **Cargar**, con las seis ranuras compartidas con el gestor avanzado. Desde ese selector, **Antiguas / sólo superficie** conserva el acceso a Native y bancos anteriores. No hay migración ni sobrescritura automática.

La pantalla Origen configura semilla/cuerpo del sistema. Una configuración local antigua se traduce sólo para una NUEVA partida al inicio recomendado de esa semilla, mostrado antes de crear; nunca se atribuye identidad orbital a terreno ya jugado. El laboratorio local CLI `--game` sigue separado.

## Conservación y frontera de publicación

El mismo generador prepara todos los sistemas persistentes, el dueño inicial completo y el registro Journey. Se reutilizan lock/staging/validación/fsync/rename sin reemplazo de las ranuras existentes. Seleccionar/cancelar no genera mundos. Ni una ranura corrupta, un directorio vacío, un archivo ni un enlace se consideran destino reemplazable.

Antes de publicar se prepara el path de lanzamiento. Sólo después de confirmar durabilidad se intercambia la solicitud y termina App; el launcher desmonta sus recursos/SDL antes del host. No se mantienen dos simulaciones con mochila/bodega gastables ni un segundo autoguardado de superficie. Si la sincronización final es incierta, se conserva la ranura ocupada y se avisa sin iniciar ni repetir creación.

Cargar vuelve a comprobar la vista previa; si el archivo cambió o se corrompió no lo repara ni genera un reemplazo. El host valida otra vez al abrir. No se promete bloqueo entre procesos desde el menú ni atomicidad entre ficheros distintos.

## Verificación

| Matriz | Resultado |
|---|---|
| CPU64 | **150** comprobaciones119 + **415** regresión117 |
| CPUi686 | **126 +415** |
| ASan/UBSan/LSan64 | **126 +415** |
| App/SDL/OpenGL1.4 | **876** App119 + **110** viaje118 + **206** gestor117 |
| App/SDL con ASan/UBSan64 | **876 +110 +206**, erroresGL0 |

El conjunto suma1123,289s de matrices finales (168,471/194,370/394,623/103,805/262,020s), sin contar los intentos de desarrollo ni empaquetado. Se muestrearon12fallos de asignación reales de21682puntos observados, todos rechazados sin publicación parcial; no es OOM exhaustivo. Se verificaron publicación exclusiva, IO previo al commit, directorio incierto, carreras, enlaces/corruptos, vista previa obsoleta y conservación del mismo registro durante vuelo/viaje/revisita. La edición profunda del test CPU es una fixture explícita, no minería ganada.

App/SDL recorre Nueva desde el título, cancelación/confirmación PC, E/Espacio/W hasta órbita física, F5 en el mismo archivo y Continuar/Cargar. Son arneses reales App/host con destrucción secuencial del dueño; no una certificación del hardware ni una nueva distribución optimizada. CPU mantiene LSanON; SDL desactiva LSan únicamente por teardown externo Mesa/DBus. OpenGL por software/audio dummy; sin claim de FPS/sonido/mando físicos.

Todas las matrices usan el mismo producto SHA`bc4acb82852ae60caf973cea92f0ae7f0751f3a6b0025bf942c77be084a09cbe`. Los manifiestos completos CPU se conservan tal como se ejecutaron: después cambió únicamente el testSDL para drenar movimiento de ratón pendiente antes del mando. No se reescribieron recibos para fingir un único hash global de pruebas; `qa/test-harness-correction119.json` documenta esa diferencia y el producto/CPU intactos. También se corrigieron dos supuestos del harness (historia congelada≠dueño actual y esquema de procedencia multioriginal); no hubo correcciones de producto durante QA.

Oráculos originales117/118 cotejados, sin regenerar corpus. Herramienta común de cierre37comprobaciones en árbol falso PASS. Preservación: **4474baseline / 4462intactos / 12modificados con copia previa exacta / 25entregables protegidos / 1846referencias cotejadas**. Capturas raw compactadas byteexact y PNG visibles conservados. Recibos `qa/validation-records119.json` y `qa/preservation119.json`; contrato `reference/TITLE-GAME-119.md`.

## Límites y entregables

No se cambian Native1–30/Journey1–6, física de vuelo ni economía. Los viajes naturales mantienen los límites118: dueño inicial/equipo base, órbita física y extremos pacíficos del mismo sistema. No se habilitan combate orbital/fortalezas, saltos interestelares, campaña completa ni navegación natural desde Return/equipo comprado. El gestor avanzado sigue disponible; las seis ranuras no se borran automáticamente al llenarse.

**Esta ronda entrega fuentes119, no un nuevo jugable compilado.** El paquete64 entregado sigue siendo0.118.0 y no adquiere esta integración del menú. El último32 sigue siendo0.108.0. Para usar los cambios hay que compilar las fuentes actuales; no se sustituyó ninguno de esos paquetes.

Próxima dependencia de mecánica: permitir navegación con el dueño/equipo actual del regreso sin duplicar recursos/recibos ni modificar anclas geológicas. Después quedan encuentros/bloqueos/campaña y otros elementos pendientes de presentación. No se inicia automáticamente otra ronda.
