# Cierre 195
Fecha: 2026-12-14T08:07:51+00:00
Nivel: enfocada → enfocada
Cambió: Descartado scissor por diferencias RGBA; optimización CPU conservadora de alfa: identidad sin redondeo, tabla de256 para opacidad uniforme y descarte previo. RecorteGL194 intacto; regresión de resize real y candidato rechazado sólo en tests.
Probado enfocado: clip195-focused — PASS.
Humo arranque/carga/guardado: clip195-smoke — PASS (alcance del plan).
Matriz ejecutada: ninguna.
No probado: EM250/Atom/GMA950 físicos, driver y FPS allí, SDLGL i686/sanitizado, audio/mando físicos y campaña completa. CPU i686/san sí dentro de enfocada; no nuevo jugable195.; grupos omitidos: normal, i686, sanitizadores, sdl_gl
Riesgos: La LUT conserva el redondeo original y no omite alpha0 ni currentColor. GananciaCPU aislada no certifica mejora del frame ni hardware EM250; scissor rechazado no entra en producción.
Siguiente: Continuar optimizaciones de costes medidos CPU/fill del frame principal, preservando calidad y partidas; comprobar EM250 sin certificarlo por Mesa. Interfaz pausada.
Hashes: SHA256 agregado rutas+bytes e5b5ec31ab22a61ceb86b6973041846eeb50380f723135aaa781ff269228b6d7; individuales en mensajeGit.
Git: este cierre y 13 archivos en commit nuevo; etiqueta ronda-195.
Evidencia: /home/user/.cache/voyager-round-close/195-2cbq4gyw (logs locales, no recibos adicionales).
Respaldo remoto: no solicitado por este script; sin ZIP/subida; tras subir, un único GET tamaño/MD5.
