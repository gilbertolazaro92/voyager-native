#095 — Nave articulada en Journey: vuelo y muelle D0

## Autoridad y alcance

Referencia activa: `original-1.6.11/src/game/alondra_model.js`, `ship.js`, `eva_model.js`. La física073/094 ya produce los estados; esta ronda los consume para presentación. No introduce otra simulación, dueño de recursos, formato, permisos de viaje, servicios ni controles.

`ship_flight_art.hpp` porta bay/leg/nozzle/exhaust y la corrección lateral del dibujo original. Reutiliza casco/cabina/rampa nativos; se verifica que las funciones generadoras del casco y cabina coinciden con las de1.6.11 en librea predeterminada, excluyendo sólo las propiedades de librea multijugador que no se proporcionan.

## Integración

- Tren con umbral original0.085, plegado suavizado, rodillas/pistones/patines y tapas de bahía variables.
- Compresión y vibración del casco ligadas al estado físico, sin reloj visual independiente.
- Toberas con apertura y color según potencia izquierda/derecha reales; indicadores de motor originales.
- Gases originales estratificados, deriva por velocidad horizontal, oscilación por reloj de simulación y límite por altura; impacto semitransparente cuando procede.
- RCS lateral con signo/umbral originales y actitud alrededor del pivote local(0,-53).
- Apoyos/anclajes y rampa relativa a la superficie restaurada; escala y luces de tren desde la pose original.
- `JourneyVisual::flightImage` es el consumidor real para vuelo inicial y regreso. Sustituye casco rígido y dos llamas rectangulares de082/083. Caché de raster/spans por pose derivada, sin publicar recursos.
- El mismo renderer sustituye el rectángulo del muelle D0 en berth/exit/walk/board, con la pose de la Visit real y escala de nave0.7. No se usa un Planet ficticio. Captura/hold/release exteriores y el resto de la estación siguen siendo presentación técnica: no se afirma port completo de yard_scene.

`CabinCompositor::get` admite omitir sus tapas fijas para que el renderer las dibuje con el tren actual. El valor predeterminado conserva las tapas y comportamiento de los consumidores antiguos; el indicador de caché distingue ambos modos.

## Renderizado nativo

Software raster de320x320 con muestreo inverso nearest para inclinación; salida a spans/rectángulos OpenGL1.4 ya existentes. Sin texturas nuevasGPU, shaders, FBO ni JavaScript en ejecución. El canvas del original se usa exclusivamente al generar el oráculo de desarrollo.

Repetir el dibujo no avanza reloj/fuel/modelo, no modifica terreno/inventarios y no marca dirty. Se verifican simulación suspendida por pausa/foco, tamaños320x180/1024x768/1280x540/960x540 y continuidad de recursos pagados tras aterrizaje de regreso. No se infieren FPS del hardware objetivo a partir de Mesa.

## Oráculo y aceptación

`tools/export_flight_art95.cjs` genera exclusivamente `reference/flight-art-095/` y se niega a sobrescribirlo. Lee fuentes activas originales, nunca resultados nativos. NaveAlondra.draw completo sin modificaciones para89imágenes; exports sólo en memoria para186imágenes de etapas y bloque RCS literal. Stub de librea lanza error si se usa; Canvas de desarrollo suministra el DOM mínimo. SHA256 de fuentes/archivos y equivalencia de dependencias en manifest.json; no se regeneran corpus históricos.

275imágenes cubren umbrales de tren/potencia/RCS, lados, clipping de gases, compresión, rampas, cabina y42inclinaciones. Criterios fijados en el test: error compuesto sobre negro/blanco <=3 en etapas y <=12 sin inclinación; inclinadas media <=1/255 y diferencia de cobertura <=2% del canvas. No se llama exacta a la rotación entre rasterizadores distintos. Resultados medidos: máximo compuesto1 en etapas,3 sin inclinación; máxima media0.39613 y cobertura0.0419922% en inclinadas.

## QA enfocada

- CPU64/i686 y ASan/UBSan/LSan64:275imágenes/650comprobaciones cada uno.
- SDL/OpenGL1.4 real64:207comprobaciones; teclado/ratón/mando virtual, embarque/despegue/tren/deriva/pausa/foco/resize/regreso/compresión y muelle/rampa D0;7capturas inspeccionadas.
- CPU de la copia fuente extraída, mismo oráculo. No recompilación de App ni paquete jugable.
- No repetir economía/copia/gestor/IO/formatos: sus fuentes y las fronteras de estado no cambian. No SDL32, sanSDL ni32san por rutina. El sanitizador compacto cubre los buffers nuevos, i686 la arquitectura objetivo. Corpus viejo de cabina1.6.7 no está suelto: sus tests históricos son NOT_RUN, no un PASS ni se regeneran como sustituto.

## Límites

Faltan partículas/ActorFX estocásticos, polvo, sombras, libreas fuera de alcance, resto del escenario/arte de estación y paridad audiovisual global. EVA completa Journey sigue pendiente de dueño conjunto para movimiento/minería/líquidos/daños/ecología y anclaje/guardado de terreno actual; no se habilita sólo caminar. Native1–29 y Journey1/2/3, física, economía, IO y controles intactos. Últimos jugables:64=093, i686=086; ninguno incluye094/095. Timeouts codecIO32san090/091 siguen incompletos e independientes de esta QA.
