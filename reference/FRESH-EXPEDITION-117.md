# 117 — Nueva expedición desde un origen real del catálogo

Guía **1.6.14**, sin adopción de1.7.12. Fuentes0.117.0. Unidad: creación nueva→dueño completo→primera publicación→gestor/host→checkpoint/reanudación. No es navegación entre dos mundos ni cierre de campaña.

## Consumidor y controles

En el gestor, **F8 / RB / NUEVA EXPEDICION** elige la ranura vacía seleccionada, o la primera vacía si la selección está ocupada/fuera de las seis ranuras. Nunca ocupa una ranura válida, inválida o enlazada existente. No se puede abrir la creación mientras hay un host activo; entonces el host recibe sus propios controles.

1. Configuración de semilla con cancelar predeterminado. En la fila SEMILLA se escribe con dígitos normales/keypad y se borra con Backspace; el primer dígito sustituye12345. Izquierda/derecha o Enter permiten -1/+1 (Enter +1); los extremos uint32 recorren circularmente. Semilla vacía, más de10dígitos o fuera de0..4294967295 no se transforma silenciosamente en otra. La entrada mantenida exige liberar antes de otra acción; no hay repetición de teclado.
2. Elegir planeta o luna natural del sistema. Primera opción: inicio recomendado, receta histórica1 segura. Resto: selección explícita receta2. S0, sol y cuerpos inexistentes no son orígenes naturales. La lista se pagina con la proyección/hit-test existente (8filas) y conserva identidad/orden/riesgo del catálogo. Volver es predeterminado. El tamaño de pantalla no decide el índice de acción.
3. Resumen de sistema/cuerpo/nombre/tipo/riesgo y confirmación, con volver predeterminado. **No se genera terreno ni se escribe una partida sólo por previsualizar.** Confirmar prepara la superficie completa y la registra. Se vuelve al gestor; una segunda acción liberada abre el host. No se inicia gameplay por mantener confirmación.

Foco, minimizado, resize y cambio de dispositivo revocan entrada. Ratón usa el mismo letterbox que dibujo. El asistente de creación no crea carpetas de partidas Native/configuración ni modifica preferencias del inicio habitual. La semilla inicial es12345, no una lectura con creación lateral de userDir.

## Receta única, no dos generadores

`surface_new_game.hpp::prepareFresh(Config)` mueve el cuerpo de generación de `App::newGame`116 sin modificar sus tokens salvo espacios. `App::newGame` ahora consume su resultado y sigue instalando/renderizando como antes. `freshNative` usa el mismo resultado con Habitat/Systems/State completos y el capturador Native existente; no inventa un serializador de terreno nuevo ni llama a la App desde el gestor.

`FreshOrigin` construye una configuración explícita con origen de catálogo e iolita/guardia de pradera/sondas activadas sólo donde sus contratos existentes las permiten. La geología Vesperita se instala desde el inicio en recetas explícitas que admiten iolita. El inicio recomendado conserva su receta histórica sin atribuirle iolita/Vesperita que no generaba. Esa diferencia se muestra en la selección; no se actualiza silenciosamente un origen de receta1.

Se materializan stock base, libro, acceso/frame, terreno, vegetación, fauna/ecología, líquidos/hielo/lava, térmica, combate/patrullas, rescate y variantes de pradera/sondas existentes. No se concede material de fixtures, mejoras, sesión de astillero u órbita desde un panel. La generación nativa es la receta ya integrada: **no se anuncia paridad de todo `fieldLayout` original**, interiores, fortalezas visitables o historia de campaña.

Los efectos transitorios conservan el contrato de reinicio Native previo. `freshNative` usa timestamp1 reproducible, no identidad de rama ni credencial de recursos; linaje/época de runtime se siguen creando por los dueños existentes. La cámara de la App se centra con su viewport; el host usa su proyección física actual. Las comparaciones App/CPU normalizan sólo la cámara y thumbnail/timestamp observacionales.

## Una sola publicación segura

`JourneySlots::create(index, FreshOrigin)` prepara `Journey::openInitialSurface` antes de publicar. Su primera escritura durable ya es Journey5 con dueño de suelo activo; no existe una ventana con registro de sólo frame al que luego se añade suelo en RAM.

Importación y creación comparten el mismo método privado de publicación117, extraído del bloque085/116: lock cooperativo, revalidación de ausencia, directorio temporal exclusivo, repositorio completo con CRC/roundtrip, comprobación de bytes, `renameat2(RENAME_NOREPLACE)` y fsync. La copia de Journey importada continúa exigiendo bytes exactos. La validación de fuente/token entero de las importaciones permanece igual. La preparación del candidato sucede antes del lock; tras adquirirlo se comprueba la ranura otra vez.

Todos los recursos y el mensaje de éxito se preparan antes del rename. Los fallos anteriores retiran sólo el staging propio. Tras publicación con fsync incierto, la ranura completa permanece ocupada y el mensaje prohíbe repetir como si estuviese vacía. No hay transacción entre ramas independientes ni reemplazo de partidas por coincidencia de semilla.

## Aceptación y evidencias

- `tools/oracle-fresh117.cjs`: ejecución sólo de pruebas del original1.6.14 sin editar; cuatro sistemas/extremos uint32, **41orígenes naturales** y orden/identidad/nombre/semilla/tipo/kind/anchura/riesgo. Corpus nuevo `reference/fresh-117/`; originales/corpus históricos inmutables. Sin JavaScript en runtime nativo.
- `tools/check-fresh117.py`: prueba lexical de extracción del cuerpo completo desde `qa/before117/src/main.cpp`, SHA del oracle y todos sus módulos originales; compilación y ejecución serial por matrices.
- CPU: siete recetas locales/horizontes, selección natural variada, recomendado frente a explícito, geología y variantes válidas, exactitud/canon de guardado, negativas, ningún stock histórico, fallos de publicación, fsync incierto, symlink/ocupadas, dos creadores/único ganador, OOM real muestreado en principal. Recorrido físico desde una creación fresca, caminar→embarcar→ignición→órbita→astillero→guardar/reabrir, sin frame setter/teletransporte. Regresión116 de importación Native24–30, bancos, copias Journey1–5 y consumidores actuales.
- SDL: F8, edición numérica/overflow/vacía, confirmación/cancelación/default, held/foco, RB virtual, ratón/resize/letterbox, todas las ranuras ocupadas, creación lunar en segunda ranura, entrada al host real, movimiento, F5 y retorno explícito al gestor sin reescribir el checkpoint.
- App real: once configuraciones frescas, equivalencia de TODOS los campos Native persistentes entre `newGame` y CPU/gestor, restore/capture, render y rechazo sin mutación. Regresión115App de tres ecologías, minería natural4 y ausencia geológica en cargas antiguas.

Resultados de esa ejecución en `qa/evidence117/` y `qa/validation-records117.json`; no confundir fuentes/tests escritos con resultados. Sanitizadores/i686 por cruce de ownership/persistencia; SDL ASan/UBSan sin LSan sólo por teardown externo Mesa/DBus, CPU LSan habilitado. Sin afirmaciones de hardware físico/FPS, audio físico o campaña completa.

## Límite y siguiente dependencia

Crear en otra semilla/origen abre **otra expedición independiente**, no mueve al piloto entre superficies ni conserva una campaña compartida. La navegación multisuperficie todavía debe conservar estados visitados y recursos actuales durante la salida/llegada; no se simula mediante este creador. Se mantiene pendiente también el banco de portada completo. Este bloque permite acceder de forma normal a contenido ya preparado, sin exigir crear archivos Native fuera del gestor.

Últimos paquetes ejecutables siguen x86_640.115.0 e i6860.108.0. Esta ronda no los reemplaza ni modifica la guía activa1.6.14.
