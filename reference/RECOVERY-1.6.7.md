# Contrato041 — retorno EVA de superficie local

Autoridad: originales1.6.7 `return_ledger.js`, `return_anchor.js`, `return_field.js`, `return_art.js`, `return_panel.js`, `player.js` y `core/foley_bank.js`. Fuentes preservadas. El exportador de desarrollo `tools/export_recovery.cjs` ejecuta funciones originales en VM; sustituye sólo constantes de interiores y rescate orbital ajenos al subconjunto. Ningún navegador, JS o Node es necesario para jugar/compilar el nativo.

## Ciclo coherente

- Traje base:100salud. Sólo daño por caída en expediciones **nuevas** con recuperación habilitada. Distancia<7.95tiles:0; de ahí `round(5+2max(0,tiles−8))`, directamente a salud. Se conserva el origen previo al barrido, ascenso/jet/nado lo reinician. No daño de lava, temperatura, radiación, asfixia ni combate; no escudos/upgrades aparentes.
- Salud0 fuera de cabina sella únicamente las16casillas de mochilaEVA, cantidades y favoritas. La fila es a la vez llave y caja; no hay copia de inventario material, botín duplicado ni coste inventado. Bodega32 intacta. Mochila vacía provoca retorno sin crear llave vacía.
- Pérdida1.3s → regreso junto a Alondra → sincronía0.8s → gracia3s. Salud y depósitoJET del traje se restablecen, como el original; posición y combustible de **Alondra** no se rellenan ni se trasladan durante el retorno. El mundo no se excava, deseca ni regenera para crear apoyo. Pausa/foco/modal congelan la simulación.
- Ancla sobre apoyo seco de ancho16 y alturaEVA49.6, roca o placa fraccionaria de hielo. Búsqueda conectada, costura cilíndrica, prioridad cueva≥2tiles; respaldo de orilla abierta al cielo. Sin atravesar paredes ni apoyar dentro de agua. Si pierde apoyo se busca otro; carga retenida incluso si no hay ancla. Reintento de anclas ausentes cada0.6s, consulta sin mutar recursos.
- `C`/Xde mando junto a una caja: recogida íntegra si cabe. Si faltan huecos, panel con número de pilas/huecos real y ningún traslado parcial. Varias cajas cercanas permiten elegir. Se exige distancia/línea libre/EVA exterior; no acceso remoto a materiales.
- MochilaEVA: `L`, clic en LLAVES o stick derecho de mando abre llavero. Izq/der ficha, arriba/abajo acción, Enter/A confirma, Esc/B vuelve al contexto anterior. Guiar/apagar sólo afecta al visor. LRno ocupa casilla de material. Visor muestra dirección horizontal, distancia y profundidad locales, no un mapa ni radar multijugador.

## Continuación nativa19

RETURN19 y VITAL19 añaden filas/selección/serie/fase/tiempo/salud/gracia/origen de caída al estado18. Datos acotados, IDs ascendentes seguros, filas≤4096, casillas válidas, selección existente, puntos finitos y pareja vital/retorno obligatoria. Rechazo por etapas antes de reemplazar la expedición válida. Se conserva pérdida y sincronía intermedias: cargar no repite el sellado ni entrega la carga. Ecos visuales no persistidos, puramente cosméticos. La ausencia histórica se conserva sin habilitar daño silenciosamente. Sin promesa nueva de migración/importación de progreso web.

## Evidencia y límites

Oráculo independiente en `reference/recovery-1.6.7/manifest.json`:2500planes originales con huecos/favoritas,540consultas de ancla en6escenarios (superficie/cueva/paredes/agua/hielo),4000distancias de daño,29rectángulos originales de caja viva,3cues/16428samples exactos. CPU verifica planes completos y conservación por recurso, soportes/búsquedas, persistencia/rechazos, recogida atómica y audio. App real comprueba ciclo/persistencia/entradaPC/conservación/caída/legado, con SDL/OpenGL1.4 en32/64; arnés independiente de proceso i686 comprueba pausa/reinicio/panel/negativa/recogida. Sanitizadores ASan/UBSan separados.

Panel/visor y eco reducido son adaptación nativa, no equivalenciaRGBA completa de Canvas ni bandas de reconstrucción originales. Sin estructuras/interiores de recuperación, órbita, rescate multijugador, lava, combate, vuelo/galaxia ni controles táctiles. Sin medición física Atom/GMA950; Xvfb/Mesa no acredita rendimiento objetivo. Este bloque no completa supervivencia ni el port global.

Batería `tools/check-recovery.sh` (041+040..034), `tools/check-recovery-sanitizers.sh`. Estado de ejecución final y cifras en `qa/internal-notes41.json`; cierre de respaldo/limpieza sólo en `qa/closure41.json` posterior al ZIP.
