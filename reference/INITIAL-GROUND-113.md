#113 — suelo inicial completo y primer viaje real

## Activación y frontera

SurfaceFlight conserva el modo anterior de frame+historia para los recorridos/importaciones heredados. Desde suelo con acceso válido y nave no inmovilizada, el comando «Activar EVA inicial completa» materializa una sola vez el State COMPLETO ya restaurado. No reejecuta fieldLayout sobre el terreno editado, no importa otro stock ni inventa presencia orbital. La activación se ofrece por el panel real Tab/Back y revoca la generación de entrada antes de realizarla. No hay desactivación/reinicialización que recupere el stock original.

El nuevo State privado conserva mundo/original, vegetación/biomas/botánica, rastro, fauna/ecología, clima/RNG, mochila/bodega/libro, líquidos/contactos, daños/recuperación/ledger, combate/herramientas, geología existente y relojes/cámara. En suelo se ejecuta `surface::advance`105 completo con capacidades BASE; las mejoras pagadas sólo existen al entrar en la Session real posterior. No se dota de máximos120 a un Native base ni de créditos/equipo gratuitos.

Cada acción prepara una copia profunda, un frame y todo el trabajo potencialmente lanzable. Vitales, shield/tool, bolsas/épocas y par recuperación/vital/carga se validan antes de los swaps no lanzables. No hay callback externo, mutable State getter ni setter de recursos/pose. Contexto/primaria, cambio de herramienta, bolsa y recogida también usan candidatos. Los checkpoints/reset de sólo frame ya no pueden restaurarse después de activar el State: un frame viejo no puede deshacer recursos o entorno.

Durante vuelo no terrestre sigue el controlador físico existente; se concilia su pose/fuel con el State pero no se ejecuta un segundo tick ambiental en vuelo. El tiempo ambiental se adelanta con el tick de suelo, no se afirma un reloj de campaña global exacto. Las rutas de vuelo anteriores sin activar conservan su semántica.

## Journey5: completo dentro del contrato persistente existente

Sólo para fases **flight/transit/arrival iniciales activas**. `nativeSurface` contiene TODO el entorno persistente que el Native actual sabe guardar: excavación/original, presencia/ausencia, vegetación/ledger/líquidos/hazards/libro/etc., con sus bolsas y traje BASE ACTUALES. A diferencia de Return4, aquí no existe Session todavía y NO se usa stock sentinela vacío: ese Native es la única fuente inicial de recursos. `frame` conserva la nave y pasajero físicos reales por separado, incluso en órbita.

Para no forzar fases de vuelo en el Native terrestre, su acceso/pasajero son un sustituto inocuo en el ancla original; conserva el combustible de traje actual y recursos reales. Al cargar, se valida Native completo, frame acotado, identidad interna Native, combustible concordante y coherencia de recuperación; después se instala la pose real. No se aceptan un Journey5-return ni una cabecera/versiones discordantes. Tampoco se añade Native30, ni patches parciales de tiles/ecología.

Se mantiene el mismo **contrato de reinicio de transitorios Native/110**: clima en curso, proyectiles/partículas, input/aim/drill parcial, efectos/feedback y ciertas cachés derivadas se reconstruyen o reinician según ese contrato. No es un snapshot exacto de cada campo runtime. `world.original` y terreno excavado siguen separados, el ancla original no se desplaza al aterrizar. Journey1–4 sin activar se leen/escriben como antes; un binario antiguo no conoce Journey5: conservar copias y no abrirlo con él.

## Primer tránsito y Session: sin stock histórico gastable

Sólo la órbita observada de la nave actual concede salida. En `YardTransit::depart`, antes de consumir el dueño se prepara un snapshot Native completo ACTUAL, una copia privada del runtime para cancelar y una Session derivada de esos recursos actuales. Se termina toda asignación/serialización/validación antes de publicar. Un fallo no consume la superficie ni deja Session utilizable junto a ella.

Cancelar antes de llegada devuelve el dueño privado completo, sin conceder mercancía o servicio de la Session aún inaccesible. Guardar/cargar el tránsito usa el mismo contrato5 y reconstruye/contrasta la Session derivada; no guarda una segunda mochila gastable. La aceptación legítima del astillero conserva esa historia actual congelada. Tras gastar o mejorar en los servicios reales, el regreso toma sólo recursos actuales de Session y el entorno excavado de esa historia. No retorna al stock de la importación original.

## Consumidores PC y QA

La misma vista prestada `GroundSurfaceView` (alias compatible con `ReturnFlight::SurfaceView`) alimenta cámara/terreno/vegetación/actor/herramienta/HUD/puntería y Foley. El controller y la escena comparten sus controles111: E/X contexto, Espacio/A salto o primaria de nave, C/RB/clic herramienta, Q/B modo, WASD/stick, Tab/Back panel, F5/Y guarda. Las bolsas/ledger112 se enrutan al dueño actual; no se añade táctil ni se convierte la UI en permiso geométrico.

QA por riesgo: CPU principal/i686/ASanUBSanLSan, candidato/OOM muestreado, Native24–29, presencia/ausencia, corrupción/IO, referencia independiente que ejecuta el tick105 completo, caída/rescate/recogida, minería→vuelo real→cancelación/carga del primer tránsito→Session/servicio real→regreso sobre la excavación. Regresiones de consumidores y canónicos anteriores; SDLGL1.4 real para teclado/ratón/mando virtual, modal/foco/herramientas/minería/guardado, más recorridos111/112. En SDL ASanUBSan se desactiva sólo LSan de teardown externo Mesa/DBus; CPU LSan activado. Sin claim de hardware Atom/GMA950/FPS, paridad completa o nueva distribución.
