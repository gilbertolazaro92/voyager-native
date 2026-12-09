#142 — servicios cotizados y entrega Linux64 solicitada

Fuentes0.142.0 / guía1.7.37 **PARCIAL**. Unidad: interfaz de los modelos de servicios YA integrados. No cambios a cobros, precios, inventarios, RNG, dueños, economía, Native/Journey/work ni permisos. Fortalezas/oleadas/F0 siguen aplazados. Las compras/materiales137 que aún faltan no se consideran implementadas por añadir cotizaciones.

## Integración real

`JourneyServicePanel` sólo produce texto+disponibilidad desde `workshop::upgradeQuote`, `linerQuote`, `supply::shopQuote` y `exchangeQuote`. `JourneyPanel` usa esos resultados para sus comandos existentes; el dueño revalida al ejecutar y no recibe una cotización confiada del cliente.

- Siete mejoras: seis ramas históricas más minería. Nombre, rango/máximo, valor actual/siguiente y costeCR; walk/flight en%, cargador en disparos, minería en×1.00/1.25/1.50 con Cu/Fe. MAX y escasez deshabilitan la orden. Las pilas favoritas y bodega no pagan.
- Páginas de módulos y entorno realmente separadas: no se presentan órdenes de compra que correspondan a la otra página. Filtros FR-01/CT-01/RD-01 a6/9/12CR, reducción normalizada75% e INSTALADO sin doble cobro. No equivale a inmunidad, curación ni reducción universal de daño.
- ORBE: kit20IO con número de iolitas libres, falta deIO/hueco y espera de la pinza. Se sigue usando el stock/cooldown real, no un inventario de catálogo inventado.
- Seis intercambios existentes: libres(L), créditos obtenibles, resto(R) y tasa material:CR. Fav/cooldown/lotes vacíos y tope de créditos determinan disponibilidad; no se permite un canje ALL que el modelo rechazaría por desbordar saldo. No se añade compra de minerales ni balance nuevo.
- Etiquetas≤40caracteres verificadas, misma paginación, rueda/Tab/flechas/ratón/mando del panel vigente. Sin nuevos bindings ni widgets superpuestos. Sin serializar la página o sus cotizaciones.

## QA de esta frontera

OráculoQA ejecuta funciones originales137 extraídas sin modificar:3200cotizaciones de siete mejoras/tres filtros, cuatro rangos, diez saldos y ocho combinaciones de filtros. SHA de los originales cotejado con inventario126 y regeneración gzip/provenance byteexacta. Las pruebas nativas comparan valores/precios/límites/disponibilidad/texto y ausencia de mutación; kit/canjes se contrastan además con los modelos nativos vigentes, con favoritos, inventario lleno, espera y topeCR. No se atribuye todo el comercio137 a este subconjunto.

SDLGL1.4: origenNative dotado explícitamente como fixtureQA, vuelo y entrada real aS0, caminar aORBE/B-01, cotizaciones antes/después de obtenerCR, rueda para paginar, tres compras de salud hastaMAX sin curar, dos de minería conCu/Fe, tres filtros, páginas excluyentes, kit pagado/cooldown, focos, redibujado, F5/recarga/nuevoHost. Cantidades iniciales dotadas NO son una campaña legítimamente ganada. Regresión literal local120 para teclado/ratón/mando virtual/confirmación/resize/viaje. Resultado terminado: cierre y logs, no este listado de alcance.

**Sólo se compila64bits por orden de esta petición.** No se repite matriz32 ni cambia el objetivo históricoi686 del proyecto. Esta frontera es una proyecciónreadonly, no cambios de dueño/economía/formatos; los codecs/mecánica de141 no se amplían. No hardwareAtom/GMA950/FPS/audio/mando físicos ni paridadglobal137/partidasWeb. Workv4 con minería sigue siendo rechazado por lectores anteriores, como ya se documentó en141.

## Compilación y entrega expresamente autorizadas

`tools/deliver-playable142.py prepare SCRATCH` compila el juego real x86_64 genérico/O2/GCC14 en directorio externo; no reutiliza un ELF antiguo. Comprueba ayuda/identidad, siete tipos de superficie, calidad6, título/opciones/ayuda, reanudación del checkpoint pagado de las pruebas y flujo del ejecutable real Nueva/cancelación/F5/Continuar/Cargar mediante XTest. Carga assets desde ruta del ejecutable, con perfiles aislados y sin depender del cwd. No son mediciones de FPS sobre hardware físico.

Tras cierre/tag142, `pack SCRATCH NUEVO.zip` verifica fuentes y hash del mismoELF, incluye fuentes de reconstrucción/assets/README/launchers/checkpointQA opcional, añade identidad/tag/ABI y cierre único, coteja CRC+SHA de TODOS los miembros, comprueba que el únicoELF es64bits y vuelve a probar el ZIP extraído y su lanzador con el menú real. La demo requiere carpetaNUEVA y no toca partidas del usuario. Se mantiene122dual sin reemplazarlo.

Proyecto completo: `pack_source_snapshot.py` después del cierre, con Gitbundle/referencias/QA/original137 completo, sin caches/operativos externos/binarios de juego. El proyecto y el jugable son ZIP separados. Subida expresa a carpetaDrive vigente, sin cambiar permisos/borrar versiones; UNA consulta independiente size/MD5 por cada archivo subido. Los resultados de entrega se conservan fuera del proyecto para no modificar el commit congelado ni crear otro cierre. No afirmar que el cotejo metadata es descarga remota del contenido.

Estimación orientativa vigente140:~70%(65–75%)/14–22rondas del portPC autorizado completo, no medido por pruebas/rondas/archivos ni cuenta atrás. Ronda142 resuelve la proyección de servicios, no libroequipo/DEBUG, comercio137 restante, perfiles/navegación/campaña normal o consolidación. Revisar por bloques funcionales; fortalezas y modos excluidos no cuentan.
