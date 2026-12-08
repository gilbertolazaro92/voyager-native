# Regreso terrestre110: dueño, tick y archivo conjunto

## Frontera integrada

`Journey::surfaceContext`, `stepSurface` y `toggleSurfaceTool` son operaciones acotadas del modelo, no setters ni importadores de State. El dueño del regreso conserva un State privado completo. Sólo la cabina realmente aterrizada, cerrada y sin modal puede iniciar el primer desembarco. Después se usan las mismas fases de acceso, suelo y aproximación de Ship/Access. Un ciclo de recuperación o tránsito impide el contexto. Los controles antiguos `Journey::context()` siguen rechazando EVA de regreso.

Cada tick terrestre:

1. Valida el input resuelto y las fronteras de fase/modal.
2. Copia profundamente TODO el State, incluyendo vegetación, terreno, colas de líquidos, clima, herramientas y encuentros. No comparte contenedores mutables ni líquidos prestados.
3. Ejecuta `surface::advance`105, el mismo tick completo usado por App: servicio, herramienta, movimiento, temperatura, combate, vitales, cámara, flora, clima y fauna, o la rama completa de recuperación. Las capacidades proceden del equipo ACTUAL del dueño. El clima mezcla los biomas restaurados con el algoritmo existente de Strata, sin generar arte/terreno/fieldLayout.
4. Prepara el frame físico y el candidato Session con sus dos bases y recibo. Sólo se reconcilian mochila/bodega y sus épocas, salud, jet, escudo/demora y herramienta actual. No se importan créditos, equipo, núcleo ni almacenes desde State.
5. Tras la primera publicación sólo quedan intercambios noexcept. Una excepción anterior descarta TODOS los candidatos. El resultado del tick se devuelve por movimiento sin asignaciones.

No se llama además al tick físico de Flight sobre ese mismo tick de suelo. Al despegar se retoma la física de vuelo106 con su servicio cautivo; el entorno queda suspendido durante el vuelo/tránsito espacial. `ready` después de reembarcar cuenta como cabina cerrada real, sujeto a las mismas condiciones de altitud, motores, tren y escotillas; no se inventa una fase `landed` para satisfacer la interfaz.

## Journey4 y contrato persistente

Journey1–3 siguen admitidos y conservan sus bytes cuando no se activa suelo. Journey4 se utiliza únicamente para un dueño Return que haya activado suelo. Mantiene `departure`, `frame`, `elapsed` y un `environment` completo; en tránsito/recalada repetidos añade `outboundElapsed`. Un regreso4 requiere el viaje de vuelta ya completado. No se modifican los lectores Native1–29 ni se crea Native30. Los ejecutables anteriores no leen Journey4; conservar copias y no usarlo para sobrescribir partidas con esos ejecutables. Esta ronda no migra los slots normales.

El bloque `environment` utiliza TODO el contrato ambiental **persistente** del Native existente: terreno excavado y hielo, receta/origen y ancla geológica original, flora/RNG/jardín, huellas, fauna terrestre y velarias, libro, campos de calor/iolita/pradera/sondas cuando existen, agua/lava y escarcha, contacto térmico y marcas, recuperación con cargas selladas, actores/loot de combate y relojes/cámara. Conserva presencia/ausencia de los sistemas; no genera campos nuevos sobre excavaciones.

Ese Native interno NO es una segunda partida con recursos gastables:

- Mochila y bodega obligatoriamente vacías.
- Traje/herramienta base sentinela. La salud sentinela sólo representa la fase de recuperación del Native.
- Acceso inocuo exterior en el ancla geológica original, sin mover el State real.
- Pose ACTUAL y combustible físico exclusivamente en `frame`; equipo, bolsas, vitales extendidos y herramienta exclusivamente en la Session/recibo actual de `departure`.

La carga valida el Native completo, compara mundo original/identidad/ancla y presencia de sistemas, rechaza stock sentinela inyectado, instala el frame y proyecta la Session actual. También valida el par recuperación/salud/mochila con las capacidades actuales. Esto permite guardar fuera de la nave, durante la rampa o con traje mejorado, sin forzar esos datos por los límites de un Native base.

**No es un checkpoint bit a bit del runtime sin interrupción.** Rige la misma frontera de guardado/carga Native: reinician clima/partículas, proyectiles/feedback transitorios, apuntado/input y progreso parcial de herramienta, notificaciones del libro y caches derivados. La Session mantiene sus reglas existentes de interrupción de herramienta al cargar. Las huellas conservan la cuantización Native. Los registros persistentes no se sustituyen por snapshots parciales de tiles ni se omiten según el caso de prueba. No se promete reproducir el mismo próximo frame que una ejecución nunca interrumpida.

Límites: ambiente4MiB, Station8MiB y Journey conjunto12MiB, además de límites y validaciones de sus codecs. Un rechazo de formato/tamaño no sustituye al dueño válido. El repositorio mantiene CRC/canonicalización, token de bytes exactos, exclusión y publicación atómica del único registro; no se promete atomicidad entre ficheros distintos.

## Segundo viaje

Sólo al iniciar un tránsito legítimo desde órbita real se congela el entorno evolucionado como nueva historia. Su stock sentinela vacío no sustituye los recursos actuales. La revisita privada coteja cuerpo, semilla, dimensiones, mundo original y ancla; acepta esa historia evolucionada exclusivamente desde la cadena del dueño, no desde una API pública de importación. La nueva visita y el segundo regreso conservan las excavaciones. Los frames históricos de una revisita con jet mejorado se validan con el máximo ACTUAL, no100.

## Límite jugable

Esta ronda integra modelo/persistencia y lo prueba mediante viaje, dueño y repositorio reales. **No activa aún controles EVA de regreso en Scene/App.** El controller rechaza frames de gameplay de un Return4 activo antes de marcar dirty o consumir física; un archivo4 importado no puede colar ejes de vuelo como controles EVA parciales. Guardado, recuperación de almacenamiento y lectura siguen disponibles. El consumidor SDL se usa para comprobar esa barrera y regresiones, no como prueba de EVA jugable.

Pendiente inmediato: adaptar escena, input PC, feedback y presentación del suelo a estas operaciones; retirar la barrera sólo tras su QA real de teclado/ratón/mando, foco, modales y guardado. Revisar además coste de las copias profundas en el hardware objetivo antes de prometer rendimiento. No hay medición Atom/GMA950, nuevo jugable ni paridad global por este contrato.
