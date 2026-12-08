# Termoxita — bloque038, alcance deliberadamente parcial

## Implementación jugable

`src/thermoxite.hpp` porta `heatSurvey`, `heatFacet` y `heatArt` de `game/thermoxite.js`1.6.7: PRNG independiente seed XOR0x78b4c251, barajado, cuotas12+12 con escalado por extensión, exclusiones de desembarco/spawn/columnas previas, distancias4/2/0, profundidades1–3, material anterior y tres variantes. Facetas sólo si el depósito sigue sólido y coincide con la superficie real; límites±9 y[-17,+4]. Dibujo procedural con polígonos/píxel/líneas originales, sin atlas ni texturas nuevas. Misma broca, tiempo1.46s (más0.5s en cadena), cinco unidades, capacidad comprobada antes de tocar terreno/inventario. Los rendimientos/tiempos ya existentes no se cambian.

Adaptador de mundo inicial **local**: únicamente las nuevas partidas con receta «Abrasado/scorched» activan esta muestra roja. No se crea ni se declara una estrella, cuerpo galáctico, zona orbital o mundo rico. Es un subconjunto explícito de desarrollo, no una reproducción de `fieldLayout` ni una afirmación de que tipo abrasado implique zona hot en el catálogo completo original. El oráculo sí proporciona kind/zone reales de fixture a `hotPlanet`; el runtime no falsifica un catálogo. Al integrar galaxia habrá que pasar las condiciones reales.

**Dependencia pendiente expresamente visible:** iolita/outpost/fieldLayout no están portados. La función de prospección admite columnas anteriores y éstas se contrastan con el original, pero este adaptador local no tiene iolita ni puesto y pasa lista vacía. NO se marca completo el reparto geológico galáctico, ni se inventa su catálogo o rendimiento rico. No se portan reactor, uso industrial, comercio, vuelo, líquidos, daño ni combate. PC: sólo mouse/teclado/mando; táctil excluido, no pendiente.

## Selección y dibujo

Ratón/puntero de mando: la casilla sólida bajo el puntero conserva prioridad frente a una faceta de otra casilla; una faceta sobre aire selecciona su propio depósito. Teclado: primero faceta frente al explorador, luego bajo su mano, después selección de bloques habitual. La broca conserva interrupción, alcance, encadenado y capacidad. Las facetas no añaden colisión en el aire; la casilla mineral sigue siendo sólida. El dibujo respeta cámara/costura/exposición y desaparece al excavar. Render en la capa de mundo después de fauna, antes del actor y sus marcas. Sin carga de recursos nuevos ni JavaScript de ejecución.

## Guardado16

La identidad de terreno rev1 y su huella NO cambian. `HEAT16` es una capa adicional explícita después de `BOOK15`, antes de `META2`: activación y lista ordenada(tx,ty,top,prior,variant). Se valida contra una prospección canónica del mundo base y su ancla de desembarco. Las roturas del guardado se aplican **después** de instalar la capa. Al escribir se compara el terreno con base+capa; sólo se admiten roturas a aire, no reemplazos arbitrarios. Depósitos minados permanecen en la lista y en la lista de roturas, por lo que no reaparecen.

Formatos1–15 mantienen la ausencia: cargar un v15 abrasado NO siembra depósitos; su siguiente guardado16 lleva capa desactivada. v16 sin capa, metadatos incoherentes o coordenadas/materiales/orden alterados se rechazan antes de comprometer mundo/inventario. No se garantiza migración futura ni lectura16 en versiones anteriores. Banco/ranuras mantienen los bytes nativos y su verificación habitual.

## Evidencia

- `tools/export_thermoxite.cjs`: módulos originales sin modificaciones; único stub ajeno `pilot_livery.paintBand`, no usado por los cristales. Primitivas originales de `SpriteEVA` ejecutadas para la tinta.
-96mundos de referencia, semillas0/1/27/12345/2^31/2^32−1, anchos64/256/320/704, bases64/256/320, receta activa/inactiva y columnas previas presentes/ausentes.1.584depósitos,41.184consultas de facetas antes/después de extracción,189rectángulos transformados originales en3variantes. **44.749checksCPU por arquitectura**, no44.742escenarios.
- App SDL/OpenGL1.4 en32/64: extracción real por puntero de la faceta; interrupción; mochila llena; cinco unidades a1.46s; exposición de enterrados; selección teclado/mando asistido; guardado/carga repetidos sin resiembra; rechazo atómico incluso con checksum reparado, banco nativo; ausencia15→16; siete recetas;10frames sin errorGL. Esta prueba usa el selector asistido de mando, no certifica mandos físicos. La regresión037 sí usa mandoSDLvirtual para la navegación PC existente.
- `sh tools/check-thermoxite.sh`:038 + batería enfocada037. Los arneses que guardan con la aplicación esperan ahora cabecera16; fixtures históricos omiten también la nueva capa. Cambios registrados en `qa/harness-adaptation38.json`, sin debilitar assertions de estado.
- Resultados definitivos, sanitizadores, reconstrucción de paquete y cierre se registran en `qa/internal-notes38.json`, `qa/package-final38.json`, `qa/closure38.json` tras ejecutarse. No todo `validate.sh` histórico, ni medición de rendimiento en EM250/GMA950.
