# Iolita de superficie — integración062

## Activación y frontera

Nueva partida / origen: CATÁLOGO, elegir un cuerpo natural distinto del inicio recomendado y activar **Iolita ON**. Preferencia guardada con valor predeterminado OFF. Aplicarla no altera la sesión activa. El interruptor no actúa sobre origen local ni recomendado. Las partidas26 continúan sin overlay aun con preferencia ON. No se cambia recipe2 ni la identidad procedural revision1.

La opción experimental separada evita que futuras restauraciones de una receta26 sembrasen minerales retroactivamente. Native27 es un sobre de continuación nuevo: identidad de origen26 + overlay27 explícito. No implica nuevo makeSurface ni equivalencia con fieldLayout050 entero.

## Geología y representación

`io::generate` clona el planeta, instala la termoxita nativa16 ya validada y reutiliza `field::seedVeins050` con sistema/cuerpo exactos y sin puesto inferido. Conserva cuotas, variantes y distancia a nacimiento/amarre; no sustituye el sondeo térmico existente ni sus depósitos. No activa Selene, sondas dormidas, vigilancia especial, vestigios ni interiores. El roster061 sigue calculándose sobre su receta base, no se reubica silenciosamente.

Arte `supply_art.js:oreArt` original: abanico de tres láminas, colores/bandas y espejo de variante1. Se rasteriza mediante Pen CPU existente y rectángulosGL1.4, sin texturas nuevas ni shaders. Sólo se dibujan depósitos cuyo tile sigue siendo14; culling/envoltura y altura siguen al suelo real. No se afirma comparación pixel a pixel Canvas/GL de toda la escena.

`field::veinFacet` aporta límites originales de cabeza visible. Ratón apunta sobre la geoda; teclado usa el frente/pies; mando usa el selector asistido nativo. La faceta sólo selecciona; el taladro real conserva alcance, tiempo, interrupción, capacidad y extracción transaccional. El rendimiento de tile14 en partidas27 es `field::amountOfVein(cuerpo)` (2/4); en partidas anteriores sigue siendo el de su receta nativa anterior. El item es iolita/id4, con inventario/libro de campo existentes; no botín paralelo.

## Persistencia y rechazo

Formato superior PROTOTYPE27; después de HEAT16 y antes de WATER17 se guarda:

```
IOLITE27 1 count
 tx ty top variant
 ...
```

Máximo256, coordenadas dentro del mundo, columnas únicas, ty=top/top+1, variantes0–2. Posiciones derivadas, no coordenadas flotantes arbitrarias. Tras leer origen se exige recipe2, identidad exacta y coincidencia ordenada con generación determinista después del overlay térmico. La ausencia de overlay en27, presencia en26, corrupción, otro origen o degradación se rechazan antes del commit App.

El bloque de procedencia se conserva como CATALOG26 2, con codec26 reutilizado explícitamente; el formato superior27 y IOLITE27 son los que habilitan geología. Capacidad de combate40/160 heredada de26; los límites legacy8/32 no se amplían.

Writer y loader componen base → heat → iolite → broken; original sigue intacto. Depósitos extraídos se guardan como edits sobre overlay, nunca se regeneran al cambiar preferencias. Agua/hielo/lava se validan sobre terreno compuesto. Slots/banco/import/export usan el validador común. No se promete abrir native27 en ejecutables anteriores;048/058 no contienen esta integración.

## QA reproducible y límites

- `sh tools/check-iolite62.sh`: CPU128semillas/1081cuerpos elegidos/8653depósitos; ambas cantidades, tres variantes, cuatro tipos, lunas, reserva, termoxita, codec, rechazo y extracción.
- App SDL/GL1.4: 28cuerpos/3semillas, creación27, teclado/ratón de menú y facetas teclado/ratón/mando; mochila llena conserva mineral, extracción real, inventario/catálogo, depósito minado, slots/intercambio y corrupción atómica;24/25/26 recargan sin adiciones.
- Las comparaciones raw completas incluyen miniatura. El arnés teletransporta cámara/EVA para extraer y asienta explícitamente horizonte transitorio antes de capturar; limpia partículas/broca efímeras al comparar estado en reposo. No excluye THUMB. Usa add/remove reales de inventario, no reemplaza su objeto/época de descubrimiento.
- Sanitizadores CPU ASan/UBSan y regresiones selección061, origen060, PC, patrullas, termoxita CPU/App. Suites históricas save/exchange no ejecutadas por corpus podados; guardado/intercambio27 se prueban en App enfocada.

Es integración de fuentes con QA enfocada64, no entrega ejecutable nueva ni validación física/32bits completa/batería histórica global/FPS. Continuar Linux; Windows no iniciado. Táctil y multijugador excluidos.
