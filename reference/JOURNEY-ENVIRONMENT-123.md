# Ambiente123 — presentación del dueño actual

Base1.6.14. Unidad integrada: tinte globaldía/noche, clima ya existente, luz de casco y focos de Alondra en la vista Journey inicial y Return. El código mecánico de App/Strata/State/guardados/economía NO cambia.

## Fronteras

- `JourneyEnvironment` convierte el reloj actual con la misma fórmula12+clock/60 y usa `cycle`. Se tiñe sólo el rectángulo mundo674×445; el HUD no queda oscuro. El tinte se desvanece con `spaceBlend`.
- El clima procede de `GroundSurfaceView::weather()` existente. Una copia acotada160partículas permite ajustar el viewport sin alterar la simulación; NO llama `reset`/`step`, ni RNG, ni crea un segundo dueño persistente. Paleta/techo son los nativos, se toman biomas y superficie actual excavada; la calidad sólo limita partículas disponibles. Se proyectan partículas existentes, no se inventan otras para llenar el viewport. Sólo mientras hay superficie activa y con desvanecimiento al espacio.
- `JourneyLightingGL` adapta literalmente `lighting::Renderer` existente: máscaras nativas y malla de oclusión contra los tiles actuales, sin shaders/FBO. Casco/halo de botas sólo en noche o cueva con EVA visible; focos y soportes sólo noche, nave apoyada y tren desplegado. La caché del renderizador compara tiles cercanos actuales; no se conserva un World*/State* entre llamadas.
- Las texturas pertenecen al host/contexto. Se liberan antes del contextoSDL. La transformación usa la escala/letterbox del panel y un scissor de mundo en píxeles del framebuffer. Un scopeGL restaura matrices/mezcla/texturas/scissor: la mezcla screen de luces no afecta a la interfaz.

## Control de luz

Preferencia privada del host, inicialmente encendida: **L**, **LB** del mando o botón «LUZ» sobre el mundo. «AUTO» significa que sólo se ilumina cuando el contexto lo exige, no un recurso gratuito añadido al inventario. No se guarda este ajuste en el archivo del juego ni se cobra combustible. No se modifica la posición de actores ni stock.

Cambiar de foco/modal/dispositivo o redimensionar exige soltar antes de una nueva pulsación. Tecla mantenida no repite. El gesto de ratón se consume y no puede taladrar a través del botón. Pausa, diálogos, panel de recursos y libro bloquean cambios. La entrada mecánica existente sigue siendo autoridad de movimiento/minería/guardado; LB no suplanta otro comando.

## Pruebas proporcionales

Cambios de presentación privados del host; no se modifica dueño compartido. Plan `rounds/000123-ambiente.json`, ejecutado por el script único `tools/round_close.py enfocada`:

- CPU: comparación exacta de comandos del adaptador con las llamadas nativas de clima, diezbiomas×seiscalidades; field/RNG/tiles inmutables; tintes por reloj/espacio y fences de preferencia.
- SDL/OpenGL1.4: casco/botas/focos reales, uploads y caché repetida, edición de geometría y oclusión, HUD/barra fuera del clip intactos y estadoGL restaurado; destructor de texturas antes del contexto. Host inicial real de noche, L/ratón/mando virtual, foco/held, episodio de clima alcanzado por la simulación actual, resize/letterbox, Return pagado y conservación del archivo en draw.
- Humo separado con el mismo arnés compilado de fuentes123: crear registro completo en perfil nuevo, arrancar/reanudar host, F5 y carga exacta en otro host.

El archivo de cierre breve enumera lo realmente ejecutado y los límites; los logs quedan en caché. No matriz completa por rutina, ZIP/subidaDrive, recibos adicionales ni jugable nuevo.

## No probado / límites

No paridad visual completa con el original, matrizi686/sanitizadores, aplicaciónApp completa/título, oráculos históricos ausentes de iluminación/clima1.6.7, hardwareAtom/GMA950/FPS/audio/mando físico. Las comparaciones nuevas acreditan la adaptación de los núcleos nativos conservados, NO son un oráculo original nuevo. Mesa/Xvfb y mando virtual no acreditan hardware.

No animación/sonido de despliegue de focos todavía: posición de focos derivada del estado actual, sin un segundo relojRig. El orden global de capas se integra en Journey; no se proclama composición original píxel exacta. Luz de estación, lava/partículas completas/relieve avanzado, meteorología en vuelo sin superficie activa, persistencia de preferencia de linterna y restos de interfaz visual siguen pendientes. No mecánicas/clima duplicados ni cambios de codecsNative/Journey.

Próxima unidad: completar efectos de superficie/luces de cueva y capas de estación, con el mismo dueño. Encuentros/bloqueos/campaña continúan separados; no se habilitan hostiles/interstellar por añadir arte.
