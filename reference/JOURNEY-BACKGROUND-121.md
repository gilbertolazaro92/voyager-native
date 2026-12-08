#121 — Fondos nativos en la expedición actual

Base original1.6.14; fuentes0.121.0. Primera integración del compositor visual ya existente con el dueño Journey. No otra superficie jugable, simulación, inventario, catálogo o permiso de viaje. No nuevo ejecutable distribuido automáticamente.

## Unidad y consumidor real

`JourneyHost::draw` sustituye el cielo de nueve bandas decorativas por el fondo derivado de **la superficie vigente**: mundo/semilla, biomas restaurados, reloj de entorno, posición de foco/cámara y transición espacial de la nave actual. Funciona tanto en el dueño inicial como en Return con equipo comprado. Los dueños antiguos de sólo frame usan su entorno retenido de lectura, no un State nuevo.

- Cielo por bioma mezclado y día/noche, estrellas deterministas.
- Sol/luna y sus detalles, nubes por capas y parámetros de calidad existentes.
- Horizonte de las familias de paisaje nativas, capas de paralaje y transición de biomas.
- Se consulta el perfil de calidad ya guardado al abrir el host; no hay un menú/configuración paralelos. Los cambios guardados se aplican al reabrir el host. No se modifican FPS, zoom o resolución por este bloque.

La presentación sigue experimental: terreno plano, iluminación/cuevas, FX, interfaz y arte de estación no se dan por terminados. Este bloque NO unifica aún el compositor de estratos ni todas las capas de clima/luces. No declarar paridad visual global con el original o el laboratorio.

## Reutilización sin copiar la lógica

`native_background.hpp` recibe exactamente los cuerpos previos de `SceneArt::sky/sun/clouds`, con firmas genéricas y un adaptador RGB/alpha. Tanto App como Journey llaman al mismo código. `tools/check-background121-proof.py` coteja la extracción literal contra la copia anterior, y el arnés compara900 combinaciones nativas de bioma/mezcla/hora/calidad con los comandos previos congelados. **Es regresión del port anterior, no un oráculo independiente del original completo.** No se sustituyen ni regeneran corpus históricos ausentes.

Los horizontes reutilizan `landscape::horizon`, sin cambiar su generación. Se componen en dos imágenes674×160 derivadas y una imagen final; la interpolación de dos familias se calcula sobre ambos frames completos, no superponiendo otra familia con transparencia sobre un paisaje ya mezclado. La cámara del horizonte usa altura media de la superficie visible y no un suavizador actualizado al dibujar: repetir draw no avanza relojes. Esto difiere del seguimiento temporal de horizonte de App; no se anuncia como igualdad de cada frame.

Se conserva la disposición inicial de la atmósfera480×270 nativa, como App; el viewport lógico del host continúa674×445 para el mundo y960×540 para interfaz. El clipping común sigue siendo la autoridad. El perfil gráfico decide estrellas, nubes, halo y número de sierras. El fundido hacia espacio mezcla el cielo con el fondo espacial y reduce la opacidad de sol/nubes/paisaje; no introduce otra física orbital.

## Propiedad, invalidación y límites

- No se conserva puntero o referencia de World/State entre llamadas. Las vistas son const y síncronas. No const_cast ni acceso al stock histórico para dibujar.
- `Strata::p` pasa a `const World*`; es la única modificación de Strata. El algoritmo de mezcla y todas las recetas permanecen textualmente iguales. La mezcla se consulta con biomas del entorno real, sin fabricar campos de arte ni regenerar planeta/fieldLayout.
- Atmósfera invalidada por semilla; horizonte por semilla/anchura/familia/capa. Hasta6 bandas en LRU, dos frames completos y una salida; no crecimiento por cada cuerpo visitado ni colección por dirección del dueño.
- Claves de frame incluyen capas y desplazamientos enteros de paralaje; se reutiliza la imagen cuando nada cambia. Recargar o volver a un planeta tras expulsarlo de caché produce los mismos comandos a igual estado.
- Las bandas de horizonte son periódicas con el ancho cilíndrico. Sol/nubes mantienen sus propios períodos del compositor nativo: no se finge que toda la atmósfera tenga el mismo período que el terreno.
- No texturas u objetos GL nuevos, shader, FBO o recursos externos de ejecución. Se usan los spans/quads existentes del host; el dibujo sigue pudiendo asignar memoria de caché y no se promete coste cero ni rendimiento físico.
- Los fallos de asignación pueden dejar una caché incompleta/reintentable, nunca modificar el dueño del juego o publicar stock. Antes y después de dibujar se comparan archivos completos en las pruebas.
- El reloj usado es el del entorno, conservado/suspendido por los dueños existentes durante los tramos donde no simula. No un reloj de pared o de renderer que avance a escondidas al pausar, redibujar o cargar.

## Aceptación y fronteras de QA

Arnés CPU: extracción nativa900casos; mezcla cilíndrica; invalidación por planeta/familia/calidad; día/noche y espacio; caché acotada; redraw/reload exactos; initial y Return comprado/desembarcado; argumentos no finitos/inválidos; fallos de asignación de presentación muestreados sin cambio del archivo conjunto. Incluye regresión120/118 vigente de navegación y persistencia, sin declarar un nuevo oráculo visual de campaña.

SDL/OpenGL1.4 real: regresión de viaje120 con teclado/ratón/mando virtual/foco/confirmación/llegada/reanudación, más suelo inicial y pagado, framebuffer repetido idéntico, calidad,12redimensiones por perfil, F5 y escena App original usando los comandos compartidos en seis calidades y tres horas. PNG directamente disponibles; BMP originales se conservan compactados después de comparación píxel a píxel y SHA256, antes de retirar los temporales propios.

QA escogida: CPU principal/i686/sanitizadores y SDL normal/sanitizado. LSan activo en CPU; desactivado sólo en SDL por teardown externo de Mesa/DBus. Resultados efectivos y tiempos en `qa/evidence121/` y `qa/validation-records121.json` cuando se complete la matriz. Ausencia de corpus históricos de atmósfera no es PASS. No se acredita GPU GMA950, AtomN270, FPS, audio físico ni mando físico desde Mesa/Xvfb/audio dummy.

No cambia Native1–30/Journey1–7, repositorio, IO, controles o permisos de viaje. No encuentros/bloqueos/hostiles, fortalezas, salto interestelar, campaña completa ni banco de portada nuevo. Siguiente integración visual coherente: estratos/terreno y después iluminación/clima/FX sobre el mismo dueño, no volver al laboratorio para simular continuidad.
