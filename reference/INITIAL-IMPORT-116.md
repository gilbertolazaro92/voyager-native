# 116 — Importación Native con superficie inicial completa

## Unidad integrada y dependencia cerrada

Las rondas 110–115 ya proporcionan dueño ambiental completo, tick compartido, recursos actuales, Journey5 inicial y Native30 completo. El importador del gestor aún conservaba una barrera de085: EVA libre debía estar junto a la nave porque el host original no permitía caminar/minar. Además creaba un registro de sólo frame y obligaba a activar después la superficie completa por un panel.

116 consume explícitamente el dueño113 al importar un **Native24–30** nuevo al gestor. Desde la primera publicación en disco ya existe una Journey5 con la superficie completa activa, sin un paso posterior que deje el cambio sólo en memoria. Es integración de restauración, simulación, archivo y consumidor; no otro modelo de EVA ni un panel sin efectos.

## Frontera de creación y publicación

`Journey::openInitialSurface` construye un candidato mediante el restaurador existente y activa el State completo antes de devolverlo. Una negativa no expone un dueño parcial. La API `Journey::open` histórica, el controlador de creación técnica y el decoder de Journey conservan sus políticas anteriores; no se activa silenciosamente una expedición vieja al reanudarla.

El preflight del gestor usa esa misma operación para comprobar que la entrada seleccionada realmente puede convertirse. Ya no usa `canBoard` como sustituto de capacidad de simulación. El archivo Native debe seguir cumpliendo todos los validadores de posición/acceso/identidad/ecología/recursos. No se mueve el jugador a la nave, no se reconstruye la geología sobre un terreno excavado y no se concede vínculo de catálogo a Native24.

Al confirmar: se relee el contenedor completo, se verifica el token exacto y la fila → lock de slots → staging exclusivo → candidato completo → codec completo → repositorio con fsync y token vacío → comprobación de bytes de staging → publicación de directorio sin reemplazo → fsync de raíz. Los mensajes se preparan antes de publicar. Los fallos anteriores eliminan sólo staging propio. Publicación con fsync de raíz incierto sigue visible, ocupada y no repetible como ranura vacía.

Para una fuente Journey1–5 se conserva una copia **byte-exacta** del registro completo. No se trata como Native, no se reactivan recursos de la historia y no cambia su versión por pasar por el gestor. La vista previa obtiene la versión del payload validado; ya no etiqueta las versiones4/5 como1. Native crudo y bancos nativos conservan su selección por índice, incluidas entradas vacías o incompatibles. Un cambio en cualquier fila invalida la confirmación del contenedor entero.

## Acceso a las partidas locales

Desde ranuras o explorador/lista de entradas: **F7, LB del mando o botón PARTIDAS LOCALES**. Busca únicamente `${XDG_DATA_HOME}/voyager-native-dev-0.20` o `${HOME}/.local/share/voyager-native-dev-0.20`, la ubicación normal ya utilizada por el port.

El acceso no crea la carpeta de Native si falta, no escribe sus bancos y no selecciona ni importa automáticamente un archivo. Conserva como destino la ranura elegida si está vacía; en otro caso busca una vacía, y si no hay ninguna no sustituye nada. Navegar, elegir entrada y confirmar son acciones separadas con liberación neutral. Cancelar sigue siendo predeterminado. La misma geometría de letterbox sirve al render y al hit-test; foco/hotplug/resize no convierten una tecla mantenida en una confirmación.

La copia abre una **rama independiente**, no una transferencia atómica de recursos entre la partida Native y Journey. El original permanece intacto. La copia de una vieja Journey conserva su política de activación previa; su panel existente permite activar el suelo si procede.

## Contrato de persistencia y límites

No cambia ningún codec: Native1–30/Journey1–5, los máximos pagados del regreso y la ausencia geológica histórica conservan sus contratos. El Native interno puede normalizar la pose de archivo de acuerdo con113; el frame físico separado guarda la posición real. La comparación de pose se hace con los campos completos de ese frame y la de entorno/recursos con el State restaurado, no con una afirmación falsa de que el Native interno entero debe ser idéntico al texto fuente.

Se mantienen los reinicios de transitorios documentados en110/113: no es un snapshot exacto de todos los temporizadores de runtime. No se añade viaje a nuevos cuerpos, campaña, banco de mejoras de portada, controles táctiles, autosave de Journey, ni un nuevo jugable. Las pruebas por softwareGL no acreditan FPS, Atom/GMA950 o periféricos físicos.

## Verificación

`python3 -B tools/check-initial-import116.py native|i686|sanitizers|sdl|sdl-san|extracted`.

- Importación de cada Native24–30: State completo activo en el primer registro, frame sin teletransporte, terreno natural/editado, inventarios, presencia/ausencia de geodas y modalidad ecológica. Native30 de cueva realmente fuera de alcance de embarque: minería natural4 y reanudación sin reponer mineral.
- Copia exacta de Journey1–5, versiones de preview, banco privado/índices, fila vacía y cambio de una fila no seleccionada. Corrupción de contenedor, token obsoleto, fuentes enlazadas, rechazo de sobrescritura, fallos de staging, durabilidad incierta y carrera de dos procesos con un solo ganador.
- Muestras de fallos reales de asignación al preparar el dueño en CPU principal; i686 y ASan/UBSan/LSan para la misma frontera de recursos/IO.
- Gestor/host SDL/OpenGL1.4 reales: F7, clic, LB de mando virtual, foco y teclas mantenidas, bancos/drop/confirmación con cancelar predeterminado, reanudación ya activa, minería por ratón, F5 y salida explícita al gestor, diferentes tamaños/letterbox y directorio local ausente sin crearlo.
- Regresión085 con copia de test que cambia sólo la aserción obsoleta de rechazar EVA distante; original de test intacto. Regresión115 CPU y SDL sin cambios. El oráculo115 existente sigue contrastando los128casos y12streams de arte del original; no se regenera ningún corpus.

Los logs y recibos finales de `qa/evidence116/` y el acta116 son autoridad de qué matrices terminaron satisfactoriamente. La equivalencia nueva de UI/importación es propia del port nativo, no una afirmación de paridad con una interfaz web inexistente.
