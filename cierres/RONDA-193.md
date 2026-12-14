# Cierre 193
Fecha: 2026-12-14T00:04:28+00:00
Nivel: enfocada → enfocada
Cambió: Optimización del renderer de Jugar/Nueva partida: arrays GL1.1 acotados, recorte CPU, color plano y sin mezcla para rectángulos opacos; sprites originales, resolución, simulación y partidas intactos.
Probado enfocado: render193-focused — PASS.
Humo arranque/carga/guardado: render193-smoke — PASS (alcance del plan).
Matriz ejecutada: ninguna.
No probado: EM250/Atom/GMA950 físicos y FPS allí, driver real del usuario, audio/mando físicos y campaña completa. Mesa no certifica solución física.; grupos omitidos: normal, i686, sanitizadores, sdl_gl
Riesgos: Mejora medida sólo en Mesa local; no atribuir causa física ni dar por resuelto el reporte EM250 sin medir allí. Prototipos de texturas y fusión de sprites descartados por diferencias de píxel.
Siguiente: Comprobar rendimiento en EM250 con el driver real; mantener la interfaz pausada. No declarar corregido el fallo físico sólo con mediciones locales.
Hashes: SHA256 agregado rutas+bytes 00b934ea4dc1fd951f13e76b774a9ca7fbdea3eaba5c8ff60b0bf04a1154828e; individuales en mensajeGit.
Git: este cierre y 13 archivos en commit nuevo; etiqueta ronda-193.
Evidencia: /home/user/.cache/voyager-round-close/193-m1wf80hb (logs locales, no recibos adicionales).
Respaldo remoto: no solicitado por este script; sin ZIP/subida; tras subir, un único GET tamaño/MD5.
