# Voyager Native0.108.0 — prueba i686

Guía original **1.6.14**, port parcial. Paquete para **Linux x86 de32bits con SSE2**, orientado a AtomN270/2GB/GMA950; compilado en Debian13 con SDL2/OpenGL1.4 y optimizaciónO1. No es un binario Windows, Android o web. No necesita navegador ni Node.

## Jugar

Extrae el ZIP completo, conservando `bin/`, `assets/` y los scripts juntos:

```sh
chmod +x bin/voyager-native-i686 *.sh
./jugar.sh
```

El lanzador de este paquete ejecuta **expresamente i686**, incluso desde Linux64. No selecciona el ejecutable antiguo de otra arquitectura. En un sistema64 necesitas las bibliotecas de ejecucióni386. Para diagnosticar un fallo de arranque:

```sh
ldd bin/voyager-native-i686
```

En Debian13 de32bits se necesitan SDL2, libGL, zlib, libstdc++ y sus dependencias del sistema. En Debian64, sus variantesi386; no basta instalar las bibliotecas64. No instales paquetes de otra distribución/release. Si el controlador gráfico no ofrece GL1.4 de escritorio, este paquete no lo solventa con un navegador o shaders. El sandbox de preparación usa Mesa por software; **el resultado en GMA950 se tiene que medir allí**.

**F1** abre la ayudaPC de la escena; **Esc** pausa y permite volver al título. Sólo ratón, teclado y mando. No hay controles táctiles.

## Prueba automática aislada del equipo

Desde el escritorio gráfico real, sin sudo:

```sh
bash probar-hardware.sh "$HOME/prueba-voyager108" 4
```

La carpeta debe ser **nueva**, con padre existente. El script no reutiliza ni borra una carpeta anterior y rechaza enlaces. Tarda alrededor de un minuto más la carga de las escenas, según el equipo. Puedes usar2..60segundos por escena;8es mejor que4para una muestra algo más larga. No interactúes durante la sonda si quieres comparaciones consistentes.

Se ejecutan13casos: portada, siete tipos de superficie a calidad1, comparación normal a calidad3, gestor, vuelo, estación y regreso. Las superficies son mundos de ensayo recién creados. Las demos de Journey se copian a carpetas separadas y **no avanzan la simulación ni se guardan** durante estas sondas de render. No se interpretan como FPS de toda la campaña.

- `RESULTADOS.txt`: ejecuciones correctas/fallidas/no ejecutadas.
- `*.json`: GL real, SDL, arquitectura, tamaños de ventana/drawable, calidad, memoriaRSS máxima del proceso, tiempos y muestras.
- `*.log` y `*-stderr.log`: salida y diagnósticos, también cuando no pudo crearse un JSON.
- `profile/`: HOME y XDG separados; tus partidas/preferencias reales no se abren. No hace falta compartir esta carpeta.

El script **no fuerza** llvmpipe, una versiónGL ni audio dummy. Hereda el entorno que tú tengas configurado. No descarga ni sube nada. Un código de salida0 significa que el proceso terminó y produjo su informe, no que la velocidad sea suficiente ni que todos los sistemas del juego estén completos. Las demos ausentes se marcanNO_EJECUTADO, nuncaPASS.

Puedes compartir `RESULTADOS.txt`, los JSON y los logs. El JSON no incluye nombre de usuario, rutas, hostname, partidas ni identificadores de mando. Revisa cualquier log antes de compartirlo; los mensajes de error del sistema pueden contener rutas.

## Qué significan los tiempos

El informe descarta el primer segundo de calentamiento. Usa histogramas de tamaño fijo: `p50_upper_ms`, `p95_upper_ms` y `p99_upper_ms` son **límites superiores de intervalo**, no percentiles exactos. Si no hay muestras después del calentamiento, no inventa FPS. `null` también representa un percentil fuera del rango del histograma; `overflow_samples` lo cuenta.

- `frame_interval`: incluye esperas, eventos y límite de presentación.
- `update_cpu`: trabajoCPU de actualización/eventos; no todo él es simulación.
- `draw_cpu_submission`: preparación/envíoCPU; **no es un temporizadorGPU**.
- `swap_wait`: espera de intercambio, que puede incluir vsync/controlador.
- `process_peak_rss_kib`: pico del procesoLinux, no memoria dedicada deGPU ni un presupuesto exclusivo del mundo.

No se añade `glFinish` para falsear el coste habitual ni se usan shaders/FBO. La instrumentación sólo se activa si se pide un informe.

También puedes medir una sesión interactiva normal hasta cerrarla:

```sh
./jugar.sh --hardware-report "$HOME/sesion108-nueva.json"
```

Esto **no aísla tu perfil**: es el juego normal y conserva su comportamiento habitual de guardado. El informe exige un archivo nuevo; nunca reemplaza un archivo existente. Para ensayos sin tocar partidas usa el script de arriba.

Las sondas acotadas `--probe-seconds` requieren informe nuevo. En App sólo se admiten un mundo fresco `--game` o la portada `--start-page title`, sin `--frames`; se suspenden autosave/preferencias. En Journey se exige resume, sin create; en gestor no se permite importación. `--frames` es un presupuesto determinista deQA y deja `measured_fps` ennull.

## Expedición experimental y demos

```sh
./gestor-expediciones.sh
bash probar-expedicion.sh "$HOME/ensayo-expedicion108" estacion
# También: journey o regreso. La carpeta debe ser nueva.
```

Las demos son **fixtures explícitas de laboratorio**, no partidas personales ni progreso ganado. La estación y el regreso contienen Vesperita nominal conservada mediante los dueños reales; no demuestran minería de geodas. El gestor también se alcanza desde el título. No mezcles un registro Journey con inventarios de otro archivo.

El paquete incorpora los cambios de fuentes posteriores a la antigua entregai6860.86.0: recursos actuales del regreso, reactor/servicios, presentación y audio experimentales, tick de superficie compartido, y catálogo/libro/ORBE de Vesperita. **Sigue sin EVA libre completa al regresar, geodas de Vesperita ni campaña multisuperficie completa.** Actualizar la guía no equivale a portar todo el original1.6.14.

## Partidas y recompilación

Conserva copias antes de usar un binario anterior. El nuevo catálogo contiene Vesperita y su ficha; un lector antiguo puede rechazarlas. No borres una partida rechazada ni resemilles su terreno. Los formatos conservan su forma; no hay Native30/Journey4parciales.

Se incluyen fuentes y scripts para Debian13:

```sh
bash recompilar.sh --deps
bash recompilar.sh --plan --i686
OPT_LEVEL=1 bash recompilar.sh --i686
```

Los scripts duales siguen disponibles, pero **esta entrega sólo se compiló parai686**. La últimax86_64distribuida sigue siendo0.102.0. No se recalculó el informe comparativo global.
