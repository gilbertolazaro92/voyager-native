# Cierre ligero de rondas

Orden vigente del usuario: pruebas proporcionales, un cierre de **máximo15líneas**, commit+etiqueta, sin ZIP/subidas ordinarias ni nuevos jugables por rutina. Los cierres históricos no se convierten ni se reescriben. Esta preparación de herramientas no cambia la versión122 ni implementa la ronda123.

## Uso

```sh
python3 tools/round_close.py enfocada
python3 tools/round_close.py completa
python3 tools/round_close.py hito
```

El usuario sólo elige nivel. El asistente prepara un plan **nuevo** `rounds/NNNNNN-descripcion.json` antes de cerrar; por defecto se usa el último por nombre. También acepta `--plan rounds/NNNNNN-descripcion.json`. El plan es entrada de automatización, no otro informe de cierre. No usa shell para ejecutar sus argumentos.

- **enfocada:** pruebas sobre lo tocado + humo arranque/carga/guardado. No invoca los otros grupos por costumbre.
- **completa:** enfocadas + normal/i686/sanitizadores/SDL-GL + humo. Se eleva automáticamente a completa si el plan declara `shared_owners: true` o la lista de archivos toca patrones de Strata, App, guardado o economía/dueños compartidos.
- **hito:** exige los mismos grupos completos; puede producir un ZIP de fuentes si el plan define `milestone_archive`. Nunca compila un jugable por sí mismo.

La detección por nombres es una barrera adicional, **no un analizador de dependenciasC++**. Si un cambio indirecto toca un dueño compartido, el asistente debe marcarlo en el plan. Si falta una prueba requerida, se bloquea: no se rellena el hueco con un PASS ni se usa silenciosamente una matriz de otra ronda. El humo debe corresponder a las fuentes cambiadas cuando cambie el juego; si sólo cambia infraestructura, se puede usar un ejecutable anterior identificado explícitamente, sin atribuirle el código nuevo.

## Plan declarativo

Campos obligatorios: `id`, `tag`, `closure`, `changes`, `changed`, `not_tested`, `risks`, `next`, `tests`. Las cuatro frases descriptivas son de una línea. `changes` enumera todos los archivos nuevos/modificados a versionar e incluye el propio plan; no admite eliminaciones ni evidencia histórica en `qa`, `bin`, `cierres` u originales. Cada ruta debe existir, ser relativa y sin enlaces ni `..`.

`tests` contiene listas por grupo: `enfocadas`, `normal`, `i686`, `sanitizadores`, `sdl_gl`, `humo`. Cada caso especifica `name`, `argv`, `expect` y opcionalmente `timeout` (segundos; defecto300). Se sustituye `{python}`, `{root}` y `{scratch}` dentro de cada argumento. Un retorno0 sin el marcador exacto no basta; stderr se rechaza salvo `allow_stderr` explícito y justificado por el plan. **No cambiar marcadores/tolerancias para hacer pasar fallos reales.**

Los tests no deben escribir en fuentes, históricos, partidas ni entregas. Deben usar `{scratch}` / `ROUND_SCRATCH`, directorio nuevo en caché, con perfilesXDG nuevos para el juego. Se calculan hashes antes/después de las pruebas de todos los archivos del proyecto salvo metadatosGit/caché/dependencias regenerables. Cualquier cambio bloquea el cierre y NO se deshace automáticamente. `protect_files` y `protect_manifests` permiten cotejar adicionales y entregas externas. No reutilizar un manifiesto congelado completo como barrera de una ronda que modifica legítimamente sus fuentes: seleccionar protegidos intactos y conservar la versión anterior enGit.

El plan inicial de esta herramienta sirve de ejemplo real. Su humo extrae a caché, sin compilar, el jugable122 ya entregado y ejecuta literalmente el arnésX11 anterior de Nueva/cancelar/F5/Continuar/Cargar/descarte, con hashes fijados del ZIP y arnés. **No acredita fuentes123, hardware ni un kernel32bits.** Las pruebas del script usan repositorios falsos separados; sus matrices simuladas se identifican como tales, no cuentan como pruebas del juego.

## Git, hashes y seguridad

El proyecto no tenía repositorioGit al empezar. El plan inicial permite `bootstrap_git: true`: crea **sólo si faltaGit** un baseline del código vigente (`src`, `assets`, `tests`, `tools`, documentos de raíz y documentos directos de `reference`). Excluye la lista de novedades de esta preparación; éstas entran en el commit de cierre. No importa binarios, ZIP, históricosQA ni corpusOriginal al historialGit: **siguen intactos localmente y en el respaldo122 previo**. Los cambios futuros en nuevos corpus/referencias se deben listar explícitamente en el plan y se versionarán. No se puede reconstruir todo el archivo histórico usando sólo esteGit; la recuperación completa parte del respaldo fuente122 verificado más los commits posteriores.

No se crea `.gitignore`, no se cambia configuraciónGit global, no se ejecutan hooks ni se incluyen secretos ocultos de raíz por defecto. Si ya existeGit debe estar en la raíz exacta, con HEAD en rama e índice sin cambios preparados ajenos. Rechaza cambios rastreados no declarados y archivos nuevos no declarados en áreas gestionadas. Históricos de otras áreas deliberadamente no rastreadas no se añaden automáticamente. No usa `add -A`, `reset`, `checkout`, `clean`, `amend`, etiquetas forzadas ni push.

Cada cierre registra un SHA256 agregado canónico de `hash + dos espacios + ruta + salto de línea`, ordenado por ruta. Los SHA256 individuales están en el mensaje del commit, incluido el del cierre. Se comprueban también los bytes preparados en el índice. No genera otro archivoSHA/acta/verificación/backup/completion. El cierre no puede contener el hash de su propio commit: identifica la etiqueta que apunta a ese commit.

Un cierre o etiqueta existentes bloquean la repetición; el script nunca los reemplaza. Si una prueba falla, conserva logs en caché y no crea cierre/commit de ronda/etiqueta; un bootstrap inicial ya terminado puede conservarse. Si se interrumpe entre crear el cierre, commit y etiqueta, detenerse e inspeccionarGit: NO borrar/reintentar forzadamente ni declarar éxito. Si la recuperación exige cambiar un archivo existente, consultar al usuario. Un fallo tardío puede dejar el índice preparado: tampoco se resetea automáticamente.

## Hitos y Drive

En rondas normales no se comprime, no se sube ni se consultaDrive. No hace falta ni parche/bundle si se conserva el commit+etiqueta local; si se pide copia incremental, prepararla desdeGit sin arrastrar todo el histórico. Un commit local **no es una copia externa**.

En un hito, `milestone_archive` puede señalar una ruta absoluta NUEVA fuera del proyecto. El ZIP excluye `.git`, cachés/dependencias regenerables y `bin/`; incluye fuentes/assets/referencias/QA presentes antes del cierre. Nunca crea un paquete jugable, nunca sobrescribeZIP anterior; calcula CRC/SHA256/MD5. Como se genera antes del nuevo cierre, éste queda enGit, no dentro del ZIP; así no hay hashes circulares. Si falla un hito tras crear un ZIP, conservarlo e inspeccionarlo, no borrarlo/repetir a ciegas.

El script es local y **no contiene credenciales ni llama al conectorDrive**. Si el hito requiere subida, el asistente usa el conector: un único artefacto y **una consulta posterior de tamaño yMD5**. No subir cuatro sidecars ni afirmar verificación remota antes de recibirla. El cierre local dice expresamente que el script no hizo esa subida. No ejecuta limpieza automática.
