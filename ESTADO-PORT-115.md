# Ronda115 — Vesperita natural y continuidad completa

**Fuentes0.115.0 · guía1.6.14 · sin nuevo jugable.**

## Implementado

- Geodas de cuevas naturales en creación explícita de catálogo con iolite habilitada, con algoritmo original de cuota/PRNG/pared/profundidad/separación. Tile16 y matriz previa separados de la identidad base; no siembra en partidas antiguas ni sobre el terreno editado restaurado.
- Facetas del racimo, arte original de tres puntas/turquesa/ámbar, paletas/inclusiones de tile16 y desaparición tras excavar. Consumido por App y Journey inicial/regresado.
- Minería real indivisible de4 Vesperitas, ID nativo18 sin renumerar otros materiales, dureza/sonido originales y descubrimiento del libro actual. Si sólo caben3, no se extrae ni se pierde el mineral.
- **Native30 completo:** conserva TODOS los bloques persistentes existentes y añade registro de identidad de geodas con selector explícito de las modalidades anteriores27/28/29 (sin extra/pradera/sondas). Sin perder fauna, combate, líquidos, flora, recursos o políticas al dejar de ser28/29.
- Journey5/4 ya encapsulan ese Native completo: persiste la excavación, y el regreso conserva el stock actual incluso después de vender el mineral realmente extraído. Validación del entorno regresado rechaza eliminar la presencia geológica con CRC válido.

Contrato y fronteras de receta/fixtures: `reference/GEODES-115.md`.

## Validación final

Cinco matrices PASS con los mismos inputs: CPU principal, i686, ASan/UBSan/LSan CPU, SDL/OpenGL1.4 y SDL/App con ASan/UBSan. Autoridad: `qa/validation-records115.json` y `qa/evidence115/`.

- Oráculo nuevo independiente del original1.6.14:128entradas de pared/siembra/facetas y12secuencias completas de rectángulos originales del arte. Originales y corpus históricos inalterados, no regenerados.
- CPU115:8456comprobaciones principal (incluidas32muestras de fallos de asignación:31rechazadas y1opcional absorbida con éxito completo);8393i686 y8393instrumentadas. Tres modalidades Native30, ausencia Native27–29, corrupción/checksum recalculado/rechazo sin publicación, ledger/identidad/mochila llena, minería4 real/libro, primer tránsito/cancelación/ORBE4→1CR/regreso con stock gastado.
- Regresiones CPU: libro114728 e inicial113194 en cada matriz; escena111113 y legado10980+9trazas canónicas en principal. Los originales de esas trazas conservan SHA y coinciden con los tamaños/CRC de la ejecución nueva.
- SDL115118 y App11531 por matriz normal/instrumentada: newGame real con tres políticas, herramienta/faceta/render/restore/ausencia histórica; Journey ratón sobre ápice y RB del mando virtual, descubrimiento único, foco/liberación, F5/reanudación sin reponer mineral. Regresiones SDL114110,11383,112211 y111275 por matriz, GL sin errores.

CPU LSan activado. En SDL, sólo LSan del teardown externo Mesa/DBus desactivado. Capturas raw propias compactadas con lectura de vuelta SHA256; PNG finales directos. El generador visual histórico completo no se ejecutó: su entrada `reference/visual.json` ya faltaba; se cotejan directamente los16elementos previos de las tres tablas y se compila/ejercita el apéndice16. No se recrea ese corpus.

## Preservación y límite prudente

Baseline5565archivos,25existentes modificados con copia previa exacta y123protegidos externos cotejados. Fuentes, originales, guardados/terrenos, corpus y entregas históricas conservados. Compactación previa de seis recibos duplicados112–114:6.52MB→176524bytes con lectura de vuelta, sin podaDrive.

Respaldo de fuentes con CRC, comparación de todos los miembros y prueba enfocada desde extracción; ZIP/SHA/acta/verificación remotos cotejados por4GET independientes según recibos de cierre. No se distribuye otro ejecutable. Últimos jugables: i686108 y x86_64102.

Se conserva el orden de capas históricas nativas calor→iolite: portar la función de Vesperita NO acredita paridad de todo `fieldLayout` ni del layout de una partida completa original. El ancla Native sigue fija y los transitorios mantienen los reinicios documentados; no es snapshot exacto del runtime. Para aislar minería se usan fixtures de pose y, cuando hace falta, un túnel legal preexcavado después de sembrar la geología natural; no se afirma haber recorrido físicamente toda esa ruta.

Sin prueba física Atom/GMA950/FPS, mando/audio reales, SDL32/San32, banco de portada, campaña o navegación multisuperficie. Se detiene la ronda en esta unidad geología→herramienta→presentación→archivo/recursos, sin añadir otro módulo aislado ni actualizar un porcentaje global.
