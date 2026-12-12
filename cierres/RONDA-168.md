# Cierre 168
Fecha: 2026-12-12T08:12:58+00:00
Nivel: completa → completa
Cambió: Selector minimo480x272 con cuatro opciones, migracion estable de preferencias antiguas y fuentes0.168.0; build jugable i686 solicitada se entrega por separado despues del cierre.
Probado enfocado: resolution168-audit — PASS.
Humo arranque/carga/guardado: resolution168-smoke — PASS (alcance del plan).
Matriz ejecutada: normal, i686, sanitizadores, sdl_gl.
No probado: HardwareAtom/GMA950, FPS/audio/mando fisicos, SDLsan, paridadglobal/Web. No repetir economia/Native38 sin cambios. Fortalezas/oleadas/F0 aplazados.
Riesgos: ELF32 dinamico requiere SDL2/GL/zlib/libstdc++ y ABI del host; i686 con SSE2. 480x272 es raster, UIlogica sigue16:9. Arte/fragmentacion640 preexistentes no se reparan aqui.
Siguiente: Inventario consolidado de diferencias pendientes1750 y priorizacion; preservarExpediciones y alcanceparcial.
Hashes: SHA256 agregado rutas+bytes c4dfc39238d543ddfafdb2ecf776409a07ae3c5d496b31753b1332ea1ebfe26b; individuales en mensajeGit.
Git: este cierre y 12 archivos en commit nuevo; etiqueta ronda-168.
Evidencia: /home/user/.cache/voyager-round-close/168-lo5eufzp (logs locales, no recibos adicionales).
Respaldo remoto: no solicitado por este script; sin ZIP/subida; tras subir, un único GET tamaño/MD5.
