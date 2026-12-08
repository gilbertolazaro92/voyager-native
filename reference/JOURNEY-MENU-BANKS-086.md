#086 — Menú habitual, ciclo de sesión y bancos nativos

## Unidad integrada

El título habitual incorpora una séptima fila **EXPEDICIONES / EXP.** (inglés EXPEDITIONS). Reutiliza su input de teclado, ratón y mando, con hit-test y contador actualizados a siete filas. Los seis comandos anteriores conservan orden/semántica; intro, assets originales y Navigation histórica no se regeneran. El gestor085 sigue disponible por CLI/lanzador separado.

Al solicitar la salida desde el título, Frontend ejecuta su autosave normal si hay sesión activa. Si falla, mantiene sesión, ventana y control: NO lanza gestor ni trata el guardado como satisfactorio. Si termina, revoca sesión activa y solicita cierre ordenado. El tick sale antes de simulación posterior; el bucle principal deja de procesar frames. El teardown existente libera audio, mando, render, App, GL/ventana y SDL antes de devolver el código privado de transición86.

`sessionLoop` consume ese código y llama después al gestor. No llama recursivamente a main, no deja App suspendida en la pila, no comparte un inventario vivo ni conserva un mundo actualizable detrás del gestor. Al salir de éste crea una App nueva, fuerza título en vez de reanudar flags de arranque Game y exige neutralidad antes de aceptar teclado/ratón/mando. Un error de App o gestor devuelve error; no se finge una vuelta satisfactoria. El autosave previo permanece recuperable. El modo CLI directo --journey-* continúa siendo una ejecución separada que termina al salir.

Esto integra acceso desde el menú habitual, NO mezcla los formatos ni convierte las ranuras habituales en Journey. La entrada/salida a expedición sigue siendo una copia/ramificación explícita desde un Native publicado, no una transferencia transaccional entre dos archivos de distintas partidas.

## Bancos en el gestor

Lectura acotada con O_NOFOLLOW, archivo regular y un solo enlace; tope16MiB para banco privado y8MiB para intercambio, hasta3entradas de4MiB según el codec existente. Se aceptan:

- Native crudo `.vyn`/`.native`, con el mismo preflight24–29 de085.
- `VOYAGER-NATIVE-EXCHANGE 1` exportado (`.vnbank`): selección explícita de una entrada.
- `VOYAGER-NATIVE-BANK 1` privado de tres ranuras: conserva índices y muestra entradas vacías/incompatibles, sin compactarlas ni elegir otra silenciosamente.

Los límites, metadatos, checksum y rechazo de trailing bytes provienen de `save_exchange.hpp` sin editarlo. Un contenedor corrupto se rechaza entero. Las entradas estructuralmente válidas pero no admitidas por Journey se marcan NO COMPATIBLE, con motivo. El catálogo/origen/permisos/recursos vienen del Native elegido y del dueño existente; timestamp/played del contenedor NO otorgan permisos de viaje ni inventarios adicionales. No webJSON, Native30, conversión a medias ni reinterpretación de Journey como Native.

Flujo: seleccionar archivo → lista de entradas (VOLVER predeterminado) → elegir una fila compatible → confirmación (CANCELAR predeterminado) → publicar una ranura VACÍA con staging/no-replace/fsync085. Arrastrar archivo y --journey-import abren lista/preview, nunca confirman. Cada cambio exige liberación; mantener Enter/A no atraviesa selección, confirmación y reanudación.

La lista conserva un token inmutable compartido de TODOS los bytes del contenedor, no una ruta flotante ni sólo el registro escogido. Al confirmar se lee/valida de nuevo, se compara el contenedor completo y la entrada exacta por índice. Cambiar incluso una fila no seleccionada invalida la previsualización. El registro de Journey conserva exclusivamente el Native seleccionado; no guarda el banco como segundo dueño de recursos. No altera ni mueve el archivo original; copiar abre otra rama deliberada de la partida.

No se modifica el commit de slots085, el repositorioJourney, sus codecs/recuperación ni la física/recursos/modelos. Publicación incierta sigue visible/no repetible como vacía. No borrado ni sobrescritura de slots existentes. Restos de crash no se podan automáticamente.

## QA enfocada

- CPU: índices/entradas, private/exchange/raw, vacío/incompatible, checksums/trailing/web, cambio del contenedor completo, fallos antes/después de publicación y no mutación. Ciclo de sesión repetido/error sin recursión.
- SDLGL: consumidor082, lista/confirmación/elección Native26 real, teclado/ratón/drop/mando virtual y hold fence. Regresión085 sin editar en nativo.
- Arnés App REAL: botón título con teclado/ratón/mando, render, bloqueo ante fallo del autosave, publicación antes de salida y frame sin avance posterior. Invoca entradas reales App→gestor→App, ventanas/eventos SDL, verificando SDL_WasInit==0 entre ellas; no sustituye este control por callbacks fingidos.
- i686 y ASan/UBSan64/32 seriales; App harness O0 para limitar RAM del compilador. CPU LSanON aparte; SDL/Mesa LSanOFF externo. No hardware físico/AtomGMA950/FPS certificado.

La única normalización de procedencia de main elimina exactamente siete bloques086 marcados, revierte la firma de entrada y retira las tres líneas085 ya conocidas antes de cotejar el hash histórico072. El patch de auditoría conserva todos los cambios; no se afirma que el main actual entero siga byte-idéntico. Sólo se modifican en App los enlaces de ciclo de vida/guardia, no la simulación normal.

## Límites

Audio/arte parciales. Sin EVA libre/mineríaJourney con daños/líquidos/recursos conjuntos, retorno estación→planeta, nuevas rutas, Native30 ni autosave de Journey. No reimportación automática de una sesión App sin publicarla antes, ni retorno automático de recursosJourney al Native antiguo. No certificación exhaustiva de crashpowercut/allocator/ABIobjetivo. Corpus históricos ausentes conservan NOT_RUN.
