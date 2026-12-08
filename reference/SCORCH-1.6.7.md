# Presentación térmica EVA — contrato043 / Native0.43.0

## Bloque coherente

Se trasladan las memorias visuales por placa de `scorch.js`, los14anclajes materiales de `eva_model.js`, y hollín/juntas/llamas de `scorch_art.js`. Se conectan al contacto térmico042, la pose real de EVA, la silueta alfa propia y el retorno041. **No se añade ningún daño nuevo**: el tizne sólo es imagen, no una quemadura persistente ni un efecto sobre escudos/inventario/terreno/caudal.

Autoridad: fuentes originales1.6.7 intactas. JavaScript/Canvas sólo se usan en construcción para exportar el oráculo y la pequeña estampa RGBA. El juego sigue siendo C++17/SDL2/OpenGL1.4 fijo, sin navegador/intérpreteJS/shaders/FBO ni texturas de pantalla nuevas.

## Anclas y memoria

-14placas: botas, espinillas, rodillas, pelvis, tórax, mochila, hombro, manos, collar y carcasa del casco. Se derivan de los mismos eslabones/IK que EVA, incluido nado, herramienta, dirección y escala; no se reemplazan por cajas estáticas.
- Se consulta sólo el rectángulo local del traje y los volúmenes reales de lava, incluso películas y costura cilíndrica. Intersección por placa; si una tangencia física no alcanza una placa rasterizada, se usa la placa más próxima al cuerpo como en el original.
- Cada placa tocada conserva2.4s de tizne; las demás se enfrían con `dt`, con el umbral original1e−8. Juntas incandescentes duran1.15s dentro de esa memoria. Pausa y modales congelan el estado; estar a bordo lo limpia. El retorno y una nueva expedición no heredan tizne.
- El paso se ejecuta después del movimiento/caudal y de heatStep, con la pose de herramienta actual. El dibujo no actualiza relojes, salud ni líquidos.

## Pintura y llamas

La estampa original de cuatro variantes19×19 se exporta una sola vez a `src/scorch_data.hpp` (76×19RGBA,5,776bytes). No hay una nueva dependencia ni un archivo externo necesario al ejecutar.

El tinte de líquido042 precede a hollín y juntas. La composición nativa se limita a la imagen propia de EVA y conserva su canal alfa; nunca tiñe el framebuffer ni carboniza la herramienta. Las manos, collar y carcasa conservan sus anclas originales; no se pone tizne indiscriminado sobre toda la cara.

Las dos bocas de llama se calculan en intervalos ocupados de la intersección traje/superficie, no en el vacío entre botas. Una EVA completamente sumergida no genera fuego sobre la cabeza. Se rechazan bocas bajo techo, agua o lava, y cada fila visible de llama se vuelve a cortar por aire real: no basta comprobar un único punto. Se dibujan detrás de la herramienta, sin partículas ni propagación inventadas.

**Frontera visual:** se comparan geometría, colores, alfa escalar, recortes y orden de operaciones originales, más la estampa RGBA exacta. El blend/estirado nearest y el EVA rotado son rasterizaciones nativas; no se declara igualdadRGBA de toda la escena frente aCanvas. No se añade una preferencia del sistema de movimiento reducido ni se proclama portado ese ajuste global.

## Continuación21

`SCORCH21` contiene exactamente14temporizadores finitos entre0 y2.4, además de todos los bloques20 existentes. Ausencia/NaN/infinitos/negativos/excesos o memoria incoherente a bordo se rechazan antes de cambiar estado activo. Un registro20 válido carece de esta imagen: si el contacto previo sigue dentro de lava, se reconstruye sólo la imagen a `dt0`, sin cobrar entrada, aplicar daño, avanzar caudal ni mover el reloj. Se comprueban rechazo con checksum reparado y rechazo de un registro ya decodificado corrupto.

No se promete una nueva política de migraciones ni se modifica la partida original. Memorias vacías son explícitas; salir a seco puede conservar sólo el tizne visual, nunca daño residual. Una memoria positiva con volumen vacío es válida durante enfriamiento.

## Evidencia y repetición

- `tools/export_scorch.cjs`: VM de construcción que invoca directamente los módulos originales, sin editar sus archivos.7,200pasos,403,200escalares del rig,4,172bocas y694,350operaciones de pintura; estampa1,444píxeles.
- `tools/check-scorch.sh`: oráculo CPU y App04332/64, cadena042..034 y recorrido real de teclado/guardado/reinicio SDL i686. No equivale a todo `validate.sh` histórico.
- `tools/check-scorch-sanitizers.sh`: ASan/UBSan64 CPU/App; fugasCPU activadas, fugas del controladorGL excluidas.
- `tools/verify-package43.py`: CRC/miembros, reconstruccióni686 desde extracción limpia y pruebasCPU/App/arranques32/64.

Resultados efectivos en `qa/final43.log`, `qa/internal-notes43.json`, acta y cierre43. La documentación no sustituye un resultado de prueba. Sin medición física AtomN270/GMA950/EM250 ni promesaABI deVoid desde binariosDebian. Sólo mouse/teclado/mandoPC; táctil y multijugador excluidos permanentemente. Fuera: daño ambiental de catálogo, combate, escudos/mejoras, vuelo, lava de interiores/catálogo y reacciones inventadas.
