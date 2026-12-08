# Consola de catálogo — integración059

## Qué se ha conectado realmente

`src/catalog_console.hpp` es un adaptador CPU/UI; `src/main.cpp` lo posee, lo abre desde eventos reales (M, HUD, Y) y lo dibuja directamente por Painter/OpenGL1.4. No es otro test aislado ni requiere bandera de depuración. Es accesible en una partida normal, en EVA libre o cabina sentada, sin rescate/animación/modal/pausa. La ayudaPC explica los enlaces nuevos. Disponible al compilar estas fuentes; el paquete ejecutable058 publicado anteriormente no cambia solo.

Catálogo `makeSystem(world.seed)` home, visitables originales (incluye lunas/astillero), colores/datos de Celestial, layout/position originales048 a t=0 escalados a un panel de consulta. Lectura de tipo, temperaturaC, ancho en tiles, peligro y fortaleza, sin regenerar relieves. No se sustituye la receta actual ni se afirma que ese catálogo es la expedición de una partida local048. Cartel visible permanente de NO VINCULADO A ESTA SUPERFICIE / SIN VIAJE.

El astillero usa su Station real; la fortaleza usa makeFortress(body.seed/body.id/body.name/system.seed). Se pueden consultar nodos, ancho, anchors y posiciones de puertas; flechas de sala o clic de puerta siguen los enlaces reales. Es un **esquema nuevo de referencia**, NO renderer de estación o mapa1×1 original. No personaje visitando, colisiones, NPC interactivos, combate, cofres, servicios o teletransporte. No estimación de avance por módulos.

## Entrada y simulación

- M/ratón/Y abre, ESC/M/B/Y/Start cierra; flechas/cruceta/stick eligen cuerpo, rueda/clic también. TAB/Enter/A alternan plano; PageUp/Down o LB/RB cambian sala. Clic en puerta consulta destino del enlace. Filas visibles se desplazan para que la selección final de catálogos grandes siga accesible con ratón.
- Overlay exclusivo: consume entradas para que no abran inventario/cuaderno/ajustes ni ejecuten minería/disparo/carga/guardado de atajo. Quit/CtrlQ/F11 y eventos de ventana conservan su ruta; dropfile se libera sin importar nada. Ratón sintético táctil y dedos se rechazan antes de la consola; sóloPC.
- Usa coordenadas de ventana→drawable→viewport lógico, incluidas bandas/resize. Rechaza clic de ventana ajena; repetición no abre/cierra/toggle dos veces.
- Se añade a inputContext/barreras de soltar, a exclusionesHUD/sonido y a guardas de stepGame y fieldBook.step. No avanzan reloj/jugador/recursos/IA mientras se consulta. Herramienta se interrumpe como en otros modales; no se consume munición para entrar/salir.
- Foco/minimizado pasa al Frontend, congela entradas; el primer muestreo de vuelta requiere soltar. Desconexión de mando activo cierra consola y pausa. No doble acción por evento crudo + muestreo.

## Propiedad, guardado y límites

Estado transitorio owned por App: semilla, selección, plano/sala y copia de catálogo. Caché sólo mientras no cambie la semilla o el dueño instale otra partida. installPlanet (newGame/restoreRecord) resetea; no punteros a world/Inventory/save ni archivos de progreso, sin cambio de schema24/migración. No añade catálogos falsos a snapshots ni convierte el mundo local en cuerpo orbital. No modifica los módulos048–058 de generación/combate/vestigios.

Los datos geométricos previos ya tenían cotejo contra originales;059 prueba la adaptación/propiedad/rutas de App. Comparar el adaptador con makeSystem/makeFortress garantiza que no introduce otra generación, NO constituye un nuevo oráculo independienteJS ni se anuncia como tal. No nueva garantía de identidad universal de guardados ni rendimiento de hardware.

## Evidencia

`tests/catalog_console_tests.cpp`:1024semillas, orden/planes exactos, visibilidad de filas, controles/colores/geometría finita, topología de todas las puertas, caché/reset/reapertura y catálogo no mutado, ambos idiomas; ASan/UBSan CPU. Sin corpus externo niNode.

`tests/catalog_console_game_tests.cpp`: compila el main real, crea SDL/OpenGL1.4, abre mediante eventos de teclado/clicHUD, consume acciones cubiertas, pausa90pasos con snapshot serializado completo24 idéntico, selecciona/consulta sin instalar mundo, navega plano/puerta, resize/ratón de otra ventana/foco, mando virtual SDL real (Y/cruceta/A/LB-RB/B/RT retenido/desconexión), carga real/reset y semilla nueva. Capturas de mapa/plano y GL_ERRORS0. Regresión de tests anteriores de controlesPC y límitecatálogo. Se prueba que consultar no cambia la partida; no equivale a probar viaje o persistencia orbital.

QA `sh tools/check-console59.sh`; `sh tools/check-console59-sanitizers.sh`; `sh tools/console-regression59.sh`. CPU/App64 en Xvfb/Mesa, no nuevo ejecutable distribuible, juego completo32/hardware/batería histórica entera. Las capturas adaptadas no sustituyen un cotejo gráfico1×1. Se conservan runtimes048 y ZIP058. Respaldo de fuentes y compilación/retest desde extracción antes de limpieza recuperable de temporales propios; históricos remotos/partidas originales intactos.
