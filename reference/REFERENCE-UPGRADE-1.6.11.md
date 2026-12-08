# Cambio de referencia1.6.7 →1.6.11

## Qué se ha cambiado

Se incorpora el código original1.6.11 en carpeta separada, documentación, hashes y referencia activa; plan/README/workspace remiten a ella. No se reescriben fuentes1.6.7, ejecutables, activos nativos, tests históricos ni cierres. No cambia la versión del port0.64.0. La nueva referencia es autoridad para trabajos siguientes, no una afirmación de paridad ya alcanzada.

ZIP de entrada: `voyager-1.6.11-proyecto.zip`, Drive `1xnLPdEpGi5eExwNAuLm2nCmiOpQiloWG`, SHA256 `38c98a55a0bda791fa827dddd962fca55626d3eda1a9005090d8a84e51004785` y MD5 `e241cbee56d72c013833172f33033909`. Se verifica CRC y rutas/tipos seguros antes de extraer. Paquete interno declara1.6.11.

Las notas técnicas y el ficheroSHA se conservan sin modificar. El SHA del ZIP coincide. El segundo hash publicado corresponde a `CAMBIOS-1.6.11.md`: no se afirma que sea el hash de las notas `PORT-LINUX-CAMBIOS-1.6.7-a-1.6.11.md`, que son otro archivo.

## Diferencias reales de código respecto de los originales1.6.7 conservados

9archivos modificados: `art.py`; `src/game/{scene_game,live_motion,panel_ink,faction_port,drill_run,assets,faction_log,mining}.js`. `src/core/external-link.js` deja de estar en la ruta activa; las notas documentan el archivo histórico de restos. Diff íntegro y hashes en `qa/reference-1.6.7-to-1.6.11.patch` / `qa/reference-1.6.11-comparison.json`. Es comparación de la selección1.6.7 retenida, no de un proyecto1.6.7 completo que no está extraído.

### Pendiente de integrar en C++ (prioridad siguiente)

Minería: máximo2filas hacia abajo incluso en diagonales; radio circular3.35tiles; pasillo superior3alturas desde la cabeza y diagonal de hasta2tiles hacia donde mira EVA, orientación compartida, cambio de orientación al apuntar minando, cursor de mando hasta−80. Revisar todas las llamadas compartidas, selección sin puntero, facetas/vegetación y continuación/snap; no limitarse a cambiar una constante ni trasladar rangos incompatibles a históricos sin pruebas. Pruebas nuevas deben usar el original1.6.11, no los golden1.6.7.

### Fuera del alcance acordado

Tope de facciones7miembros y campos `limited`/`limitAt`: multijugador, excluido. Icono deSaturno táctil: controles táctiles excluidos. Las notas mencionan contenedor DOM/Canvas y Webxdc; son contexto del original, NO cambio de arquitectura: el port sigue C++/SDL2/GL y sin navegador/JSruntime.

La retirada del atlas/tileCanvas heredados no implica que el atlas nativo pueda borrarse: sigue teniendo consumidores en el port. Mantener recursos nativos y oráculos existentes hasta auditar/exportar reemplazos.

## Conservación y reproducción

La copia fuente nueva conserva archivos de código, scripts, docs y tests exactamente como en el ZIP. No conserva los derivados redundantes `index.html` ni `voyager.xdc`; reconstruir con `python3 make.py`, que produce el bundle necesario para `node test/smoke.js`. `node scripts/check.js` comprueba sintaxis. Son QA del original web; no sustituyen pruebas C++/SDL ni QA visual/hardware. La verificación de esta transición registra los resultados reales por separado.

El cambio de guía no modifica terreno, guardados ni gameplay nativo; no necesita migración de partidas. Los ejecutables antiguos siguen conteniendo base1.6.7 y eso no se retoca en sus etiquetas históricas. Futuras rondas registrarán las correcciones nuevas efectivamente implementadas.

## Limpieza

Tras respaldo de la transición verificado: eliminar ZIP descargado, staging, cachés Python y extracción local duplicada del jugable058 sólo si cada archivo coincide con su ZIP verificado. Conservar ZIPjugable058, binarios048, fuentes/referencias en uso, documentación, recibos e historialQA. No borrar partidas ni modificar/eliminar archivos deDrive. Manifiesto de limpieza: `qa/reference-1.6.11-cleanup.json`.

## Resultado de esta revisión

Sintaxis del original: PASS. `python3 make.py` y después `node test/smoke.js`: PASS,609comprobacionesOK. El primer intento de smoke sin compilar no encontró `build/assets.json`; queda registrado como prerrequisito resuelto, no se oculta como si hubiera pasado. C++/SDL no se recompila en este cambio de referencia: hashes de814archivos previos (src/tests/tools/assets/referencias/bin) idénticos, salvo el nuevo verificador añadido.680archivos de la referencia nueva coinciden byte a byte con elZIP.

Limpieza ampliada solicitada:412logs históricos verbosos (7.801.404bytes) archivados antes de retirarlos localmente. Se conservan logs actuales064, logs de esta transición, manifiestos/recibos, código de tests y corpus todavía presentes. Recuperación selectiva desde el ZIP de transición con rutas `voyager-native/qa/`; no se borra nada deDrive. Se elimina además la extracción duplicada058 (136archivos idénticos alZIP), no elZIP ni sus binarios principales048.
