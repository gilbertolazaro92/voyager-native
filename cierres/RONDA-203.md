# Cierre 203
Fecha: 2026-12-14T17:05:05+00:00
Nivel: completa → completa
Cambió: Retira640x360 manteniendo480x272/800x450/960x540 e IDs historicos; migraID4 a800x450. Selector con fecha/hora real del archivo y AUTO sin miniatura, paginacionAudio visible; preserva bancos y regresiones202.
Probado enfocado: ui203-oracle — PASS.
Humo arranque/carga/guardado: ui203-smoke — PASS (alcance del plan).
Matriz ejecutada: normal, i686, sanitizadores, sdl_gl.
No probado: Hardware/EM250/FPS, audio/mando fisicos, musl y SDL32. Miniaturas reales y paridad globalWeb pendientes. Sin paquete ni Drive solicitados.
Riesgos: Fechas son mtime local del registro, no tiempo de juego ni fecha Web. Retirar un preset no limita resize fisico de ventana. Sin esquemaJourney/Native nuevo; auto separado y seislegacy conservados.
Siguiente: Continuar interfaz original y contenido ordinario pendiente; optimizar despues, sin rutina de paquetes ni cierres anteriores.
Hashes: SHA256 agregado rutas+bytes 2eaa97a0b00641a78ed16102ad37c207d04babbb44fe5f91b22f218f1c812e7d; individuales en mensajeGit.
Git: este cierre y 16 archivos en commit nuevo; etiqueta ronda-203.
Evidencia: /home/user/.cache/voyager-round-close/203-i9jqdt57 (logs locales, no recibos adicionales).
Respaldo remoto: no solicitado por este script; sin ZIP/subida; tras subir, un único GET tamaño/MD5.
