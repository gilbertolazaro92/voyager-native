# 0.14.0 — identidad procedural y persistencia de un planeta

## Alcance

Infraestructura nativa propia sobre la generación de Planet 1.6.7 ya trasladada. No es el formato de guardado web ni el selector de galaxia original. Se habilitan distintas semillas para **nuevas partidas de prueba**, siempre de tipo normal y tamaño 256×234 en la interfaz. Cada ranura conserva un planeta independiente: no existe todavía una expedición con colección de planetas ni viaje entre ellos.

El usuario retiró expresamente el requisito de compatibilidad con partidas de versiones anteriores durante el desarrollo temprano. No hay migraciones nuevas ni garantía de continuidad entre hitos. Los lectores v1/v2 existentes no se amplían ni constituyen una promesa de compatibilidad.

## Interfaz

El botón de semilla del título abre un panel SDL ES/EN rotulado «PLANETA DE PRUEBA» / «SINGLE-PLANET TEST». Muestra semilla y nombre derivado, advierte que no es la galaxia original y que sólo afecta a Nueva partida. Otra semilla produce un uint32 uniforme entre 0 y 999999999; el intervalo sigue la acción de prueba del original, no su algoritmo aleatorio concreto. Usar y volver publica la preferencia; Predeterminada prepara 12345; Cancelar/Esc/B descarta el borrador. Se puede navegar con ratón, teclado y direccionales/A/B SDL; QA automatizada cubre teclado, no mando físico. No hay edición numérica en este panel. `--planet-seed UINT32` permite diagnóstico reproducible con el intervalo uint32 completo y no escribe por sí solo la preferencia.

Cambiar semilla no toca las ranuras ni modifica una partida en marcha. Nueva partida regenera terreno, campos geológicos, árboles, plantas, horizonte y atmósfera; cargar ignora la preferencia y reconstruye la identidad de la ranura. Las etiquetas locales/importadas/auto usan el nombre derivado de su propia semilla.

## Datos y formato

- Preferencias compartidas: `$XDG_CONFIG_HOME/voyager-native-prototype/settings.txt`, clave decimal `planetSeed`, predeterminada 12345.
- Partidas de esta etapa: `$XDG_DATA_HOME/voyager-native-dev-0.14/` (equivalentes bajo HOME si XDG no está definido). El directorio anterior `voyager-native-prototype` **no se borra ni se migra**. Esta separación evita que el auto de prueba reemplace los datos del hito anterior.
- Escritura de juego: `VOYAGER-NATIVE-PROTOTYPE 3`. Conserva semilla, columnas/filas, posición/fuel EVA, cinco contadores de bolsa y lista de tiles minados.
- `PLANET3 <revision> <baseWidth> <air> <ground> <type> <terrainFingerprint>` precede a META2/THUMB/checksum. Revision actual 1. Los límites admitidos del backend y los siete tipos están en `validateIdentity`; no implican selectores públicos de tipo/tamaño.
- `META2` conserva fecha, tiempo visual/jugado y cámara; miniatura RGB 53×30 opcional. La suma FNV-1a64 cubre todos los bytes anteriores a CHECKSUM. La huella procedural usa la firma de generación de referencia. Son detección de corrupción/base diferente, **no autenticación criptográfica**.
- El banco/importación/exportación nativo puede contener recetas distintas. Cada registro entrante se regenera y valida contra su propia base, nunca contra el planeta que esté abierto. El contenedor de banco/intercambio sigue en versión1; no se modifica el archivo de origen.

Se rechazan revisión/tipo/límites desconocidos, checksum/fingerprint distintos, metadata inválida, cambios no representables como minería, ediciones duplicadas/fuera de dominio y EVA dentro del terreno. Se mantienen escritura exclusiva temporal/fsync/rename, bloqueos y confirmaciones contra cambios concurrentes.

## Publicación de estado

La carga decodifica, regenera y restaura en memoria temporal. Después se preparan campos y recursos GL nuevos en otro SceneArt antes de intercambiar el mundo activo. Si falla esa preparación, se destruye sólo el candidato. Al publicar se vuelve a enlazar Strata al World definitivo, se limpia el arte viejo, se restaura cámara/tiempo/bolsa y se invalidan partículas/minería transitorias. Se recalcula el horizonte inicial: esto conserva las capturas congeladas de referencia.

Por ahora se prioriza validar la base sobre optimizar el tiempo de guardado/carga: algunas rutas regeneran más de una vez. No hay medida de esa latencia en Atom N270. La etapa de preparación mantiene temporalmente ambos juegos de recursos; no se afirma una cifra de RAM total para el EM250.

## Pruebas

- `planet_save_tests.cpp`: **682 checks por arquitectura**, 44 recetas, 3.052.148 tiles de base/terreno minado y sesiones de ida/vuelta; semillas 0 y uint32 máximo, siete tipos, tamaños/regiones variables del corpus, cámara/tiempos/bolsa/EVA/miniatura, fingerprint, revisión, tipo/dimensiones inválidos, checksum y carga fallida sin mutación.
- Banco mixto, slots locales/importados/auto, exportación, fecha v3 independiente y preferencia/parseo estricto uint32. Son pruebas del contrato nativo; no equivalencia con SaveSystem web.
- `planet_interactive.py`: SDL real i686, contexto solicitado OpenGL1.4, borrador/cancelación/aplicar/predeterminada, Nueva partida, carga entre semillas distintas y archivo inválido sin sustituir el planeta activo ni modificar el origen. Captura `qa/native-planet-014.png`.
- **846 checks de SceneArt/App**: conserva los 842 anteriores y añade fallo de instalación preparado sin alterar mundo/EVA/texturas, cambio y retorno de identidad con punteros correctos.
- Suites 32/64, sanitizadores ASan/UBSan64 del contrato de planeta y regresiones de arranque, minería, entorno, slots, intercambio, ajustes, ventana/F11 y atmósfera. 322 huellas de arranque por arquitectura y 18 nocturnas nativo0.12 mantienen sus criterios; no se reemplazaron los oráculos para hacer pasar cambios.

La QA corre en Xvfb/Mesa llvmpipe. **No emula GMA950 ni mide FPS físicos.** El último reporte del usuario sigue siendo sobre0.11. Avance orientativo global permanece10–15% del juego individual.

## Siguiente bloque

Continuar EVA y sus reglas originales según PLAN-1x1-1.6.7.md: el jugador actual es un subconjunto. La identidad actual es una base, no el cierre de generación/persistencia de expedición completa. Galaxia/órbita, viaje/nave pilotable, estados completos, clima, ecología, construcción, IA y conversión jugable de JSON web siguen pendientes. Sin multijugador.
