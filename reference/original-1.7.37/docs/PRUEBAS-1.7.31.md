# Pruebas 1.7.31 · Asedio a F0

## Brief aprobado

- F0 recibe casco exterior propio y arte interior de fortaleza ruinosa, a juego. Se conserva S0.
- Reutilizar la generación determinista de salas de la estación; no reutilizar su identidad visual/comercial.
- D0 (muelle) y H0 (vestíbulo) quedan seguros. Patrullas visibles recorren A/B; las demás habitaciones tienen escuadras.
- Enemigos activan el combate por proximidad con la lógica de centinelas existente. En combate, puertas de habitación selladas; al limpiar, se reabren con el mecanismo de proximidad normal, sin contraseña.
- No hay tiendas ni servicios. Se conservan cofres de munición y materiales.
- La fuerza escala con peligro/extensión; salas y pasillos despejados persisten por planeta.

## Implementación

- Lámina exterior F0 completamente separada de S0, con casco de asedio, cañones inutilizados, brecha, refuerzos y marca F0; icono del mapa específico.
- Paleta, revestimiento y daños interiores exclusivos: blindaje ennegrecido, placas rotas, cableado, tuberías y luz de emergencia.
- Se han eliminado servicios y retos de contraseña de F0; S0 mantiene sus servicios y su arte.
- Guarnición en cada habitación generada y patrullas en los dos corredores. Los cuatro modelos de custodio de las mazmorras se reparten de forma determinista; el combate usa el traje existente y escala por peligro/tamaño. Botín y limpieza persisten.
- Pruebas de unidad cubren seguridad de entrada, población, falta de códigos/tiendas, bloqueo de puertas durante combate, reapertura tras limpiar, botín y persistencia.

## Verificación

- `npm run build` — generado `voyager.xdc` VOYAGER 1.7.31.
- `npm run check` — sintaxis correcta.
- `npm test` — pasó: **TODAS LAS PRUEBAS PASARON**, más prueba de modelo de estación.
- `python3 -m py_compile test/estacion_fortaleza_web.py test/afilada_web.py art.py` — correcto.
- No se pudo ejecutar la captura Chromium de `test/estacion_fortaleza_web.py`: el entorno no tiene instalado el módulo Python `playwright`. Falta validar visualmente el casco y el interior en Delta Chat/WebView.
