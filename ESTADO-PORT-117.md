# Ronda117 — Creación completa de expediciones desde el gestor

**Fuentes0.117.0 · guía1.6.14 mantenida.** No se adoptó1.7.12. Unidad implementada y cinco matrices de QA aprobadas; respaldo y cierre se acreditan por `qa/backup117.json` y `qa/closure117.json` cuando estén presentes. Últimos ejecutables distribuidos:115x86_64/108i686, **no incluyen117**.

## Qué se puede hacer ahora

- Abrir **NUEVA EXPEDICION** con clic, F8 o RB desde el gestor, sin fabricar un archivo Native fuera del juego.
- Editar semilla uint32, elegir un planeta/luna real del catálogo y revisar nombre, tipo, riesgo e identidad. Cancelar/volver son predeterminados; previsualizar no genera ni escribe terreno.
- Confirmar y crear una expedición independiente con todo el estado terrestre persistente ya activo desde su primera publicación Journey5.
- Entrar al host real, moverse, guardar con F5 y reanudar el checkpoint. Crear una segunda expedición no cambia terreno ni recursos de la primera.

Se mantiene la diferencia entre inicio recomendado de receta1 histórica y cuerpos explícitos de receta2 con geología y variantes actuales donde son válidas. No se concede stock histórico, mejoras pagadas ni presencia orbital por elegir un origen.

## Integración y seguridad

La receta completa anterior de `App::newGame` se extrajo a un único generador compartido. Tanto la App habitual como la creación del gestor consumen ese resultado; no hay un segundo generador de superficies para el panel. La equivalencia se comprobó por extracción léxica y, además, ejecutando la App real con once configuraciones y comparando **todos sus campos Native persistentes**, normalizando sólo cámara/thumbnail/timestamp observacionales.

Importación y creación comparten publicación privada: candidato completo antes del lock, revalidación de ranura vacía, staging exclusivo, repositorio/CRC/canon, publicación no-replace y fsync. Se rechazan ranuras existentes válidas, rotas o enlazadas. Un fallo anterior no deja una ranura parcial; si el rename ya publicó pero el fsync final es incierto, la partida completa sigue ocupada y se prohíbe repetir como si estuviese vacía. Las copias Journey1–5 importadas continúan siendo exactas.

## Verificación ejecutada

| Matriz | Resultado | Tiempo compilación+ejecución |
|---|---|---:|
| CPU principal64 | **452comprobaciones PASS**, regresión de importaciones116 incluida | 103,630s |
| CPU i686/Atom | **415PASS**, puntero32bits | 125,248s |
| CPU ASan/UBSan/LSan64 | **415PASS**, sin diagnósticos | 252,673s |
| SDL/OpenGL1.4 real | Gestor117 **206**, importación116 **138**, App117 **37**, App115 **31**, PASS/GL0 | 157,335s |
| SDL/App con ASan/UBSan | Los mismos **206+138+37+31**, PASS/GL0 | 391,481s |

Las cinco matrices tienen los mismos inputs SHA256 `996c8c7d09bbf12f9ba2dc25af153755d827209bca9fde272848c273a3068bdf`. Tiempo total de matrices: **1030,367s**. Compilación serial por memoria; ningún fullgamebuild rutinario. CPU LSan activado; SDL LSan desactivado sólo por teardown externo de Mesa/DBus, no por un fallo del dueño de expedición.

Cobertura relevante:

- Cuatro sistemas del **original1.6.14 sin editar**, **41orígenes naturales** contrastados en orden/identidad/nombre/semilla/tipo/clase/anchura/riesgo. Oracle nuevo, ningún corpus histórico regenerado.
- Siete recetas locales y once casos de catálogo variados; inicio recomendado, planetas/lunas, climas y variantes válidas. Canon de guardado, negativas y ausencia de recursos heredados.
- Cuatro fallos anteriores a publicación, fsync incierto, no-replace con dos creadores concurrentes, ranuras corruptas/symlinks y **18fallos reales de asignación muestreados, todos rechazados limpiamente**, sobre21787sitios observados. No es exploración exhaustiva de OOM.
- Recorrido físico de una expedición recién generada: caminar→embarcar→ignición→órbita→tránsito→astillero ordinario→guardar/reabrir, **sin fijar pose ni teletransportar el frame**.
- SDL con teclado, ratón, RB de mando virtual mapeado, foco/entrada mantenida, resize/letterbox, semillas vacías/fuera de rango, cancelación, gestor lleno, creación lunar en otra ranura, host/F5/cierre explícito. La regresión116 vuelve a comprobar importación, minería real y checkpoint.
- App117 ejecuta once `newGame` reales y sus restores/renders; App115 conserva las tres ecologías, faceta/minería4 y ausencia en partidas antiguas.
- Sintaxis final de `main.cpp` PASS; herramienta común de cierre probada en árbol falso,37checks acumulados. Los errores de preparación de pruebas quedaron en `development/`; corregidos antes de las matrices definitivas.

## Preservación y alcance

**3956archivos de baseline:3945intactos y11modificados con copia previa exacta.** Diecinueve artefactos actuales protegidos y1840referencias históricas cotejados. Fuentes originales, partidas/terrenos, ejecutables y corpus necesarios permanecen conservados. Se respetó el archivo histórico autorizado previamente, sin reponer ausencias intencionadas, repetir cierres antiguos ni borrar Drive. Capturas BMP propias compactadas con lectura completa/SHA; PNG finales directos.

**No se declara** viaje entre dos mundos, retención de superficies visitadas, campaña multisuperficie, banco de portada completo, interiores/fortalezas completos ni paridad total de `fieldLayout`. Tampoco QA física Atom/GMA950/FPS, mando/audio físico, SDL32/San32 o nuevo jugable. No hay JS de ejecución nativa ni cambio de esquema.

Se llegó al límite prudente de esta ronda: **generación compartida→origen físico→primer dueño durable→escena/guardado**. La navegación que conserve estados visitados y recursos actuales requiere su propia frontera transaccional; crear otra rama no la sustituye.

Contrato: [FRESH-EXPEDITION-117](reference/FRESH-EXPEDITION-117.md). Evidencias: `qa/evidence117/`, `qa/validation-records117.json`, `qa/preservation117.json`. Paquete fuente, verificación desde extracción y cotejo remoto: recibos117 de empaquetado/respaldo/cierre.
