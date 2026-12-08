# Ronda121 — Fondos nativos en la expedición

Fuentes**0.121.0**, referencia**1.6.14**. Esta actualización no genera un nuevo jugable: siguen119x86_64 y108i686. No cambia el formato de partidas ni habilita otra campaña.

## Implementado

- Cielo diurno/nocturno por bioma y mezcla local, estrellas, sol/luna y nubes desde el compositor nativo compartido con App.
- Horizonte de las familias nativas con capas de paralaje, mezcla de biomas y calidad gráfica guardada. El perfil se consulta al abrir el host, sin escribir otra configuración.
- Journey usa semilla, biomas, reloj y cámara del entorno actual, tanto inicial como Return con equipo comprado. No otra simulación o copia gastable del inventario histórico.
- Cachés de arte acotadas: seis bandas, dos frames de horizonte y salida compuesta; se invalidan por valores, no por direcciones de World/State. Dibujar no actualiza reloj, biomas ni terreno.
- App conserva los cuerpos exactos de sus métodos previos de cielo/sol/nubes mediante funciones compartidas. Strata sólo cambia su puntero a World const.

Contrato: `reference/JOURNEY-BACKGROUND-121.md`.

## Resultado de QA antes del empaquetado

**PASS:** CPU1388comprobaciones por cada modo principal/i686/ASan+UBSan+LSan64; SDL411acumuladas por cada modo normal/sanitizado, incluidas162de navegación120 (no411adicionales), App seis calidades/tres horas y cero erroresGL. Prueba literal de extracción y conservación aprobadas. Pendiente aparte la extracción del ZIP y el cotejo remoto para cerrar.

## Verificación dirigida y criterios

Los resultados efectivos deben cotejarse con `qa/validation-records121.json` y los recibos de cada modo. El cierre y respaldo no se infieren del número de versión: sólo están completos cuando existen `qa/completion121.json`, `qa/closure121.json` y `qa/backup121.json` aprobados.

La matriz elegida cubre CPU principal, i686 y ASan/UBSan/LSan; SDL/OpenGL1.4 normal y sanitizado, con App real y host Journey; extracción del ZIP de fuentes y recompilación enfocada. Compara900combinaciones con los comandos congelados del port anterior. Es una prueba de extracción, **no paridad independiente con el juego original completo**. Se mantienen sin alterar paisaje, atmósfera, navegación, archivo y originales; corpus históricos de atmósfera ausentes no cuentan como ejecutados.

Se comprueban archivos completos sin cambios por draw/repetición/recarga, regreso pagado y destino real, caché acotada y recuperación después de fallos de asignación muestreados. La prueba SDL incorpora sin cambiar sus aserciones la regresión de viaje120: teclado, ratón, mando virtual, foco, confirmación/cancelación, tránsito/llegada, F5 y reanudación; añade suelo inicial/pagado, calidad, framebuffer repetido idéntico, doce redimensiones por perfil y App en seis calidades/tres horas. CapturasPNG conservadas, BMP exactos compactados con cotejoSHA y píxeles.

El primer intentoCPU exigía equivocadamente que todo el fondo tuviera el período del terreno. La aceptación final exige la periodicidad exacta del horizonte; sol y nubes conservan sus propios períodos nativos. No cambió producto para forzar el test. Un primer wrapperSDL chocó con macros main históricas: se congeló el main120 exacto, renombrado en un include de prueba y con prueba textual, sin relajar controles. Resultado nativo reutilizado después de ese cambio exclusivamenteSDL con dependencias de compilador exactas (`qa/native-reuse121.json`); no se afirma un único hash global de tests en todos los binarios.

## Preservación y respaldo

Baseline121:5167archivos;5156intactos y11cambios permitidos con copia previa exacta.1848referencias conservadas;11entregas/índice protegidos. Frozen120 se concilia explícitamente como5110rutas locales antes de esta ronda y53archivadas byteexactas mediante el manifiesto y recibo posterior120. No se reconstruye ni resube120 por faltar archivos retirados deliberadamente. Los paquetes119x86_64/108i686 no se tocan.

Se usa el empaquetador común con configuración por ronda y QA elegida por riesgo. Respaldo de cuatro archivosZIP/SHA/acta/verificación, seguido de cuatro consultas independientes por nombre/tamaño/MD5/carpeta/no papelera. No se llama verificación remota de contenido a un cotejo de metadatos. Limpieza posterior sólo de artefactos propios reproducibles después del respaldo, sin borrarDrive ni partidas/corpus.

## Límites y próximo bloque

Es la primera capa de integración visual. El terreno/estratos, iluminación/cuevas, otras capas de clima/FX, interfaz y arte de estación **no quedan unificados ni acabados** por añadir un fondo. La altura del horizonte sigue media visible determinista, no el suavizador temporal de App: no igualdad frame a frame de todos los renderers. La atmósfera mantiene su generación nativa480×270; el área de mundo Journey sigue674×445.

La matriz usa Xvfb/Mesa/audio dummy y mando virtual. No acredita FPS/GPU GMA950/AtomN270, audio o mando físicos, SDL32/sanitizadores32 ni todo el juego ejecutable32. No shader/FBO, navegador, runtimeJS, táctil o multijugador. No hostiles, fortalezas, combate orbital, salto interestelar o campaña completa.

Siguiente unidad coherente: integrar estratos/terreno con las ediciones y el dueño actual; después iluminación/clima/FX. No regenerar fieldLayout sobre excavaciones restauradas ni volver al laboratorio para simular continuidad.
