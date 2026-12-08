#119 — Partida normal con dueño completo y Alondra

Base original1.6.14. Integración de entrada/carga, no otra física ni formato de campaña. Antes de119, «Jugar → Nueva partida» entraba en App/superficie con cabina terrestre; sólo el gestor creaba el dueño completo Journey.119 conecta la opción normal al dueño completo ya probado.

## Recorrido y frontera

- Jugar → Nueva partida → una de seis ranuras VACIAS → confirmación con CANCELAR predeterminado → creación completa y durable → desmontaje de App → host completo desde ese registro. No pasa por el gestor, no copia una demo, no importa una partida antigua ni transfiere inventarios entre dueños.
- El selector muestra el origen real antes de publicar. La pantalla Origen del título configura semilla/cuerpo del sistema. Configuraciones locales antiguas/CLI se interpretan para una NUEVA partida normal como inicio recomendado de esa semilla, explícitamente anunciado en la confirmación; no se falsifica identidad de catálogo sobre terreno ya generado. El laboratorio local `--game` conserva su comportamiento anterior.
- Se materializa `surface::freshNative(config)` completo con los flags elegidos y `Journey::openInitialSurface`, luego el mismo staging/lock/fsync/renameat2NOREPLACE de JourneySlots. No se genera nada al elegir/previsualizar.
- El path de destino está preparado antes de publicar. Después de publicación durable sólo se intercambia la solicitud de texto y se termina App; no se retiene otro mundo vivo durante el siguiente host. El launcher de producción destruye audio, arte, ventana/contexto y SDL antes de abrir el host; vuelve al título con barrera neutral al salir.
- Un fallo previo a publicación no ofrece una partida parcial. Si fsync del directorio es incierto, la ranura completa queda ocupada y se muestra la advertencia: no se entra automáticamente ni se reintenta como vacía. Puede abrirse desde Cargar tras recuperación.

## Reanudación y compatibilidad

- Continuar busca la fecha mtime/nanosegundos más reciente entre registros completos válidos de las seis ranuras compartidas con el gestor; empate por orden de ranura. No introduce un sidecar «última partida» ni otro guardado/autosave paralelo. Una apertura sin cambios no altera mtime.
- Cargar muestra esas seis ranuras, valida una vista previa completa y vuelve a comprobar sus bytes antes de pedir el cambio de host. Cambios/corrupción posteriores a la vista previa no se reparan ni se sustituyen por una superficie nueva. El host vuelve a validar el registro al abrirlo; no hay transacción entre procesos ni bloqueo permanente desde el menú.
- «Antiguas / sólo superficie» da acceso al selector Native previo, con sus bancos/importación/exportación existentes. Continuar sólo usa el fallback Native cuando no encuentra ningún registro completo válido; no migra/reemplaza automáticamente partidas antiguas.
- El gestor avanzado sigue abriendo las mismas seis ranuras y sus funciones de copia. Válidas, corruptas, directorios vacíos, archivos y symlinks ocupan su nombre: Nueva no reemplaza nada. No hay borrado automático si se llenan las seis.
- No cambia Native1–30 ni Journey1–6. Los viajes locales conservan los límites118 (órbita física inicial/equipo base, extremos pacíficos del mismo sistema); no se habilitan desde Return/equipo comprado, combates orbitales, fortalezas o saltos estelares por cambiar el acceso del menú.

## Aceptación

CPU: generación configurada exacta, flags/cuerpo, creación exclusiva, IO antes de publicación, fsync incierto, carreras, OOM muestreado, rechazo de enlaces/ocupados, mismo registro después de órbita/viaje/revisita/carga y recursos únicos. Reutiliza oráculos originales117/118 cotejados, sin regenerar corpus ni alegar una nueva paridad visual de portada.

App/SDL real: título→Jugar→Nueva→cancelar/confirmar, teclado/ratón/mando virtual, foco/held/device/resize, ningún mundo parcial previo, E/Espacio/W hasta órbita desde el registro publicado, F5 en el mismo registro, Continuar directo y Cargar/Native antiguo, vista previa obsoleta. Sanitizadores y CPUi686 por cruce de ownership/persistencia; regresión gestores117 y viaje118.

Fuentes119; el jugable118 distribuido anteriormente NO incorpora esta integración del menú. No se recompila/distribuye otro jugable de forma rutinaria en esta ronda.
