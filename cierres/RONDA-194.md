# Cierre 194
Fecha: 2026-12-14T01:19:52+00:00
Nivel: enfocada → enfocada
Cambió: Terreno del juego normal: buffer XY/UV acotado, envíos GL agrupados sin reordenar subidas al atlas y eliminación de modulación blanca redundante; resolución, arte y partidas intactos.
Probado enfocado: terrain194-focused — PASS.
Humo arranque/carga/guardado: terrain194-smoke — PASS (alcance del plan).
Matriz ejecutada: ninguna.
No probado: EM250/Atom/GMA950 físicos, FPS allí, audio/mando físicos y campaña completa. No se distribuye nuevo jugable194; la entrega193 se conserva.; grupos omitidos: normal, i686, sanitizadores, sdl_gl
Riesgos: La reducción de envíos GL no garantiza la misma ganancia en todos los drivers. Se preservan los subidos parciales y el orden para evitar texturas de páginas reutilizadas.
Siguiente: Medir la entrega193 en EM250; continuar sólo con cuellos verificados, manteniendo la interfaz pausada. No dar por corregido el fallo físico por Mesa.
Hashes: SHA256 agregado rutas+bytes 98af67f1adb1b924026dc3698f90127b4ad1dbabd0844096e7ad3b4a66d1fcda; individuales en mensajeGit.
Git: este cierre y 12 archivos en commit nuevo; etiqueta ronda-194.
Evidencia: /home/user/.cache/voyager-round-close/194-v14gylow (logs locales, no recibos adicionales).
Respaldo remoto: no solicitado por este script; sin ZIP/subida; tras subir, un único GET tamaño/MD5.
