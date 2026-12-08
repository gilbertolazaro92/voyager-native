# Guía PC037 — contrato y evidencia

## Qué se traslada y qué se adapta

Autoridad visual: `original-1.6.7/src/game/pad_guide.js`, conservado intacto. La guía original se titula CONTROL DE VUELO y enumera vuelo/órbita/mapa/modoarma: esas promesas NO se trasladan al port terrestre. `src/pc_guide.hpp` conserva panel402×208, paleta y silueta por posiciones estándar, con cuatro páginas y dos vistas explícitas **PC** / **Mando**, en español/inglés. Las filas son una adaptación auditada contra las rutas que existen en `main.cpp`, no un nuevo oráculo de mecánicas ni una equivalencia textual integral con el original.

- EVA: caminar, salto, jet inmediato por tecla/cruceta y retardo0.5s del stick; mira/herramienta, acceso/luz, zoom y pausa según dispositivo.
- Mochila/bodega: selección/arrastrePC, tomar/colocar, acciones, cantidad, vistas/páginas y vuelta; favoritos y permisos actuales, sin equipo ni sistemas inventados.
- Alondra/cuaderno: acceso/cancelación de acercamiento/esclusa, cuaderno sólo sentado estable y navegación/fichas conocidas.
- Sistema/consulta: guardar/cargar desde pausa, ajustes, calidad/FPS/pantalla; teclas de prueba claramente rotuladas. F5/F9 normales abren bancos; `--game` conserva el atajo diagnóstico de guardado directo.

F1 abre desde EVA/pausa/mochila/cuaderno, seleccionando la página contextual y el dispositivo activo. La selección PC/Mando de la guía es **previsualización**, no conecta un dispositivo ni cambia las reglas del juego. Flechas/PGUP/PGDN o LB/RB navegan páginas; Tab/Y cambia vista; F1/Esc/Enter o A/B/Menú vuelve. Ratón dispone de anterior/siguiente/vista/volver. Desde mando, entrada por Pausa → Ayuda; no se inventa otra combinación global.

## Modal real

La guía queda encima de la mochila/cuaderno sin confirmar ni cancelar una pila pendiente ni leer fichas. Captura/gesto de ratón se cancela con la barrera existente. Cerrar restaura el contexto previo; cerrar ayuda desde pausa nunca reanuda el mundo. Teclas de juego/prueba/guardado/ajustes se consumen mientras la guía está abierta; SDL_QUIT y Ctrl+Q siguen saliendo. Foco pasa al frontend; al desconectar mando se conserva ayuda con pausa y teclado/ratón disponibles. No cambia guardado15, generación, inventario, recursos, física, PRNG ni progresión.

Las ayudas de pieEVA/acceso son ahora bilingües y siguen la modalidadPC real. El panel de mochila muestra botones de mando cuando se usa; el botón del cuaderno muestra L3 en lugar deK y su pie distingue índice/ficha. La consulta no convierte vuelo, salud/recuperación, armamento, mapa, reactor ni multijugador en módulos portados. **Táctil excluido por decisión del usuario, no pendiente.**

## Pruebas y límites

`node --experimental-vm-modules tools/export_pc_guide.cjs` ejecuta `padHelp` original sin modificar con adaptadores que sólo registran sus órdenes. `pc-guide-1.6.7/geometry.txt` compara14rectángulos/sus colores; reporte registra dos arcos, posición de panel y botónvolver. No necesita npm/Canvas. Los círculos se rasterizan con la elipsepixel nativa existente: no se declara equivalencia del antialias de Canvas ni igualdad de píxeles para el panel adaptado.

`tests/pc_guide_tests.cpp`:16paneles (4páginas×2idiomas×2vistas), pureza/determinismo, cajaopaca, caracteres/límites, vueltas de página y botones, hints, leyendasPC/mando. Las1,338,188comprobaciones incluyen bucles de opacidad, NO son1,338,188escenarios distintos.

`tests/pc_guide_game_tests.cpp`:AppSDL/OpenGL1.4 real por32/64,28frames,84checks; aislamiento, pila/cuaderno intactos, retorno a pausa, foco y mandoSDL virtual muestreado (A/LB/RB/Y/B/desconexión),16paneleslocalizados. `tests/pc_guide_interactive.py`:procesoSDL i686/X real, teclado/ratón4páginas/es/en/cambioPC-Mando/botones/redimensión750×490 y bloqueo de guardado. La comparación determinista usa sólo el panel opaco: el atenuador original.94 deja ver un6% del FPS cambiante del fondo.

Los arneses históricos usaban `--show-help` como congelación no modal mientras F9/F5 escribían estado. Ahora usan `--start-paused` y Escape para reanudar. Mismas fixtures, expectativas y aserciones; adaptación registrada en `qa/harness-adaptation37.json`. El nuevo flag es arranque de diagnóstico/QA, no guardado ni estado persistente.

`sh tools/check-pc-guide.sh` amplía036:21CPU+18GL por arquitectura,18arnesesSDL32 (al finalizar PASS). No equivale a todo `validate.sh` histórico. Evidencia final en `qa/targeted37.log`, `qa/internal-notes37.json`, `qa/closure37.json` posterior al ZIP. Restaurar corpus históricos antes de repetir en workspace podado: `WORKSPACE.md`.

Sólo texturaPOT512² ya existente del frontend, sin texturas nuevas, shaders/FBO, browser ni JS en ejecución. Sin mediciones nuevas de FPS/memoria/pausas en EM250/Atom/GMA950.
