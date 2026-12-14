# Base 1.7.57 — ronda 205, migración parcial

## Fuente e integridad
Original de Drive `1npXS90-ygSE0r_4t2JHBq5Nj9UbkYbK2`, VOYAGER_1.7.57_proyecto.zip, 6.679.916 bytes. MD5 af2c1e6a6ad55d0b3b62564d649dd2c1; SHA256 22360d2b172b26e5e296a8dd86c45a9537ad03b62e878d85f45d24e1dd09af20. CRC de los 763 archivos y package.version1.7.57 verificados. Las notas PRUEBAS-1.7.57 e IMPLEMENTACION-1.7.37-1.7.57 del ZIP se cotejan por MD5 con los archivos separados de Drive.

Frente a1756: 754 iguales, 7 modificados, 2 nuevos y 1 retirado (la nota consolidada anterior). Inventario completo en BASE-1757-DELTA-205.json. Delta exacto de nueve archivos, incluidos index.html/voyager.xdc como datos, nunca ejecutados. Subset legible de siete archivos; no contiene todos los módulos del original.

`python3 tools/restore-base1757.py NEW_DEST [VERIFIED_ORIGINAL1756]` restaura763 archivos con hashes; sin argumento previo reconstruye offline137→1750→1756→1757. Destino nuevo externo al proyecto. Rechaza existentes, enlaces y fuentes anteriores inválidas antes de escribir. Mantener referencias/voyager-1.7.37-original y deltas1750/1756: son dependencias, no basura histórica.

## Implementación nativa205
- Portada y submenú Jugar: lema exacto «Descubre el universo» / «Discover the universe», sustituye la adaptación «EDICION NATIVA». Igual geometría, tipografía, menú, acciones y animación. El fondo congelado usado en la intro pasa por el mismo compositor y su caché por idioma.
- Ajustes gráficos bilingües: sexto preset muestra ORIGINAL; en pausa muestra original. Id interno supremo y todos los parámetros se conservan. El renombre de1752 no activa índices, cachés, nuevos controles, perfilador, calidad adaptativa ni límites nuevos de dibujo.
- Identidad de fuentes0.205.0/base1.7.57. No se modifican formatos Native/Journey, dueños, economía, simulación, entrada ni arte.

## Limpieza autorizada
Mantenimiento previo de3734c retira32 copias del subset1756 (720.734 bytes) sin borrar historia Git o Drive. `python3 tools/restore-reference204.py NEW_DEST` recupera exactamente las32 desde el commit fijado de ronda204, con SHA256; el auditor204 conoce la recuperación bajo demanda. Los deltas siguen disponibles y no dependen del subset eliminado.

La limpieza anterior dejó fixtures201 sin ejecutables; las tres rutas de QA están incorporadas al mantenimiento. Permanecen los corpus antiguos usados por herramientas/pruebas y los datos mínimos qa200/qa201. Las entregas compiladas anteriores están sólo en el respaldo Drive de consulta, no en el workspace. Tras validar205 se retiran la descarga duplicada, originales temporales y ejecutables de QA propios; se conservan fuentes/logs y no se crea un jugable nuevo.

## QA elegida y límites
Contrato exacto de cambios contra204, integridad de763 archivos, restauración con caché vacía, rechazos de destino/fuente inválidos y recuperación32/32 del subset retirado. Oráculo independiente ejecuta textos originales1757, verifica hashes e idiomas. CPU203 mantiene literalidad de fixtures201 y regresiones de slots/fechas/resoluciones. App SDL/GL real comprueba glifos del lema, Jugar, retorno, fondo de intro/cambio de idioma, ajustes y tamaños permitidos; Host203 recorre F5/AUTO/legacy/Selene/pausa/recarga.

Resultados ejecutados sólo en cierres/RONDA-205.md. No certifica paridad global, FPS/hardware, audio/mando físicos ni campaña completa. Sin nueva matriz i686/SAN: sólo cadenas y composición sin cambios de memoria/dueños/formatos. Las exclusiones de fortalezas/oleadas/F0 siguen; S0 ordinaria incluida. Pendientes previos de contenido y miniaturas siguen abiertos, optimización después.
