# Herramienta local de cierre: uso vigente

Una ronda nueva utiliza un plan nuevo en `rounds/NNNNNN-descripcion.json`, preparado antes de editar el producto. No repetir planes/cierres/etiquetas terminados.

```sh
python3 tools/round_close.py enfocada --plan rounds/NNNNNN-descripcion.json
# Alternativas según riesgo: completa o hito
```

El nombre es ilustrativo: sustituirlo por un plan realmente creado. La petición actual sólo depura documentación y no ejecuta una ronda217.

## Niveles y plan

- Enfocada: pruebas específicas y humo de alcance real.
- Completa: enfocadas, normal, i686, sanitizadores, SDL/GL y humo. Los cambios de dueños compartidos requieren declarar `shared_owners: true`; los patrones de rutas añaden una barrera, no un análisisC++ completo.
- Hito: grupos completos y archivo opcional de fuentes según plan, no un jugable automático.

Campos del plan: `id`, `tag`, `closure`, `changes`, `changed`, `not_tested`, `risks`, `next`, `tests`. `changes` enumera sólo novedades/cambios de la ronda y el propio plan; la herramienta no admite eliminaciones ni historialQA como archivos de producto. Cada ruta debe ser relativa, existir y no ser enlace ni contener `..`.

Grupos de tests: `enfocadas`, `normal`, `i686`, `sanitizadores`, `sdl_gl`, `humo`. Cada test indica `name`, `argv`, `expect`, timeout opcional y stderr permitido sólo si está justificado. Placeholders: `{python}`, `{root}`, `{scratch}`. No relajar marcadores o tolerancias para ocultar fallos.

## Evidencia y seguridad

Pruebas en scratch/perfiles nuevos; no escribir en partidas, originales, fuentes o QA histórica. Comprobar hashes/protegidos. Distinguir un test de herramientas con repositorios falsos de una prueba del juego; distinguir código compilado de hardware físico.

El cierre tiene máximo15líneas y usa `CIERRE-PLANTILLA.md`; resultado real, no probado, riesgos y siguiente paso obligatorios. Commit y etiqueta nuevos; nunca amend/retag/reset/clean ni importación masiva de archivos ajenos. El script rechaza un cierre o etiqueta existentes y no publica un segundo cierre tras un fallo.

La limpieza documental solicitada se conserva como mantenimiento posterior216, no se fuerza mediante un plan de ronda que no admite borrados. Los cierres históricos permanecen íntegros.

No producir jugable/ZIP/Drive por rutina. Un respaldo local no equivale a remoto. Si una petición expresa requiere subir un artefacto, verificarlo localmente y después hacer una única consulta remota de tamaño/MD5; no afirmar descarga remota si no la hubo. El script no incluye credenciales ni hace por sí mismo llamadas al conector.
