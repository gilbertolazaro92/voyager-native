# Contrato099 — restauración Native compartida y hábitat retenido

## Frontera de estado

`surface_restore.hpp` reúne planetForRecord → mundo natural → applyPrototype sobre copia → hábitat restaurado. Reutiliza los lectores y validadores Native existentes; no define un formato, no migra a Native30 ni instala fieldLayout. `Restored` contiene receta natural, mundo excavado, jugador, contadores derivados y metadatos completos —incluidos líquidos/hielo, salud/combate, fauna, inventarios y demás continuaciones ya soportadas—, además de vegetación materializada.

Los dos mundos tienen funciones distintas: la receta natural sigue identificando el mapa/anclajes; el mundo editado conserva excavaciones, mineral instalado y hielo. `Habitat::build` rechaza seed/dimensiones/baseoriginal distintos, usa árboles/plantas naturales, instala índices de cortes y luego siembra contra el suelo ACTUAL. Mantiene fase/tiempo de crecimiento, máscaras de bosque, biomas, esterilidad, RNG y corteza NATURAL. No reaparece un árbol talado ni se rellena un agujero para plantar.

`anchorX` deriva del surfaceShipX persistido. Sólo para registros antiguos sin ese campo se conserva el fallback anterior de App. No se reemplaza por la posición de la nave al aterrizar. La posición física actual pertenece al Frame; el anclaje de validación geológica sigue en la superficie retenida.

## Consumidores reales

- App usa el constructor compartido para restaurar registros y el mismo constructor de hábitat al iniciar un planeta. La siembra/cortes se preparan en CPU ANTES de crear y publicar recursosGL. No cambia el contrato de App ante un fallo de asignación posterior a la publicación ya iniciada.
- SurfaceFlight construye su superficie con esa restauración y conserva el hábitat junto al mismo mundo/metadatos/raw inmutables. `habitat()` sólo expone const. Cargo copia esa misma superficie preparada: no regenera el campo ni recurre a la posición actual de aterrizaje.
- JourneyHost dibuja ese estado en vuelo inicial y retorno. Vegetación usa las bibliotecas/rasterizadores nativos ya existentes, no assets exportados nuevos. Raíces consultan el mundo excavado actual; cortes no se dibujan. Agua/lava muestran niveles de celda guardados; hielo muestra celdas bloqueadas. Esa capa de líquidos es una presentación simplificada, sin ondas/brillo/paridad audiovisual completa.

En ReturnFlight, los inventarios y recursos de esa superficie siguen siendo **historia**, nunca stock gastable. Resources/departure y el perfil098 continúan siendo la autoridad actual. Dibujar no avanza crecimiento, agua, fauna, combate, clima ni RNG.

## Cachés y proyección

Caché LRU de64sprites compartida para árboles/plantas; sin punteros a mundos ni claves por índice que puedan reutilizarse tras cargar otra partida. Claves incluyen todos los datos que determinan cada raster; plantas incluyen x porque interviene en su RNG artístico. La biblioteca botánica mantiene su espacio finito de claves original. La caché sólo posee presentaciónCPU.

Proyección envuelta enumera todas las copias visibles, incluso cuando el viewport supera la circunferencia del mundo. Culling y clips del host acotan dibujo; no se inventa una autoridad de terreno a partir de la cámara.

## Compatibilidad y validación

Native1–29/Journey1–3, repositorios, transacciones de recursos y bytes de archivos no cambian. Ausencias históricas de líquidos/fauna/mineral/combate siguen ausentes: no se generan durante la carga. SurfaceFlight conserva su límite de entrada24–29.

Pruebas099 comparan con el loader/install anterior y con rasterizadores C++ existentes. **No son un oráculoJS nuevo.** La regresiónApp ejecuta minería, ecología, cultivo, agua/hielo/lava/quemaduras/recuperación y continuidad24–29. Journey prueba dibujoSDL, foco/pausa/input/F5, perfil pagado, relanzamiento/aterrizaje en otra longitud, exactitud de archivo y fallosIO/recuperación corrupta. CPUi686 y ASan/UBSan/LSan64; SDL/Mesa con LSan desactivado únicamente allí.

Comando reproducible: `python3 -B tools/check-restore99.py native|i686|sanitizers|extracted`. Son arnesesQA, no ejecutable de distribución. i686/sanitizadores prueban el recorridoIO reducido; relanzamiento/aterrizaje completo en nativo.

## Límite deliberado

Esto restaura y presenta el entorno completo YA persistido por Native; **no es todavía el dueño EVA mutable de Journey** con recursos ampliados y publicación conjunta. No se habilita caminar/minar/daño en Journey parcialmente ni se promete que el entorno retenido avance fuera de la simulaciónApp. Falta conectar ese dueño completo, con el núcleo097, perfil098 y anclaje/restauración099, a su commit y archivo adecuados.
