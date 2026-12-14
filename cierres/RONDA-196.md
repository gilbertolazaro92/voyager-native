# Cierre 196
Fecha: 2026-12-14T08:35:48+00:00
Nivel: enfocada → enfocada
Cambió: Contador FPS del HUD con tiempo real entre presentaciones, actualización estable y reinicio al volver del foco; espacio reservado sin solapamiento. Formato acotado compartido con HUD clásico, sin modificar simulación ni partidas.
Probado enfocado: fps196-focused — PASS.
Humo arranque/carga/guardado: fps196-smoke — PASS (alcance del plan).
Matriz ejecutada: ninguna.
No probado: EM250/Atom/GMA950 físicos, FPS allí, SDLGL i686/sanitizado, audio/mando físicos y campaña completa. Sin nuevo jugable196.; grupos omitidos: normal, i686, sanitizadores, sdl_gl
Riesgos: FPS mide cadencia de presentaciones de la aplicación, no refresco físico del monitor. El HUD se oculta con paneles modales. No implica mejora de rendimiento global.
Siguiente: Continuar rendimiento del juego principal con costes medidos y verificar contador/fluidez en EM250; interfaz general sigue pausada.
Hashes: SHA256 agregado rutas+bytes 29906e01e10c6fb5ce61b32352f27b8dcbdc95e1905fa2ac38925d5ab7ad2d03; individuales en mensajeGit.
Git: este cierre y 15 archivos en commit nuevo; etiqueta ronda-196.
Evidencia: /home/user/.cache/voyager-round-close/196-yj__qo68 (logs locales, no recibos adicionales).
Respaldo remoto: no solicitado por este script; sin ZIP/subida; tras subir, un único GET tamaño/MD5.
