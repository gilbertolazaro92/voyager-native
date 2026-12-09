# 144 — Carta estelar consultable en Journey

Fuentes0.144.0, guía1.7.37 **parcial**. Integra en la expedición la carta nativa antes disponible sólo en la consola de referencia heredada. No añade navegación interestelar funcional ni modifica `galaxy.hpp`, `stellar_chart.hpp`, `star_system.hpp`, dueños, economía, permisos o formatos.

## Frontera completa de consulta

- Acción «Carta estelar / solo consulta» en JourneyPanel. Usa el `systemSeed` de la procedencia autoritativa Flight/Return o de Station; sin procedencia no infiere la semilla del sistema a partir del terreno. No se ofrece durante tránsito/llegada, servicio abierto, pausa/bloqueo o dentro de otro modal.
- Mapa de32estrellas/cuatrosectores, posición, nombre, espectroK/G/A, puerto, códigoV1 y rutas de menor consumo con desempate por escalas. Tarifas20/40/60 y ruta son **referencia desdeSOL/G00**, NO carga disponible ni autorización. No se deducen RI/combustible, no se emite BeginTransit, no se marca visitado ni se instala un destino.
- Selección por flechas/D-pad, clic sobre estrella o botones; siguiente puerto, mostrar/ocultar ruta, volver aSOL, mostrar código y consultar sistema. Los códigos sólo se muestran: no se escribe al portapapeles, no hay chat, red, permisos ni importación de partidas.
- Inspección de todos los cuerpos naturales de cada estrella, paginación por8filas, tipo/zona/temperatura/ancho/atmósfera informativa y presencia de S0 ordinaria. Fortaleza se etiqueta **APLAZADA**, sin construir una visitaF0, terreno o recursos y sin botones de viaje. Consultar no desbloquea nada.
- Los sistemas de inspección son el **catálogo nativo parcial vigente**, no una migración completa de perfiles137, ni prueba de paridad de sus superficies. La carta sí se coteja independientemente contra las funciones originales137 de galaxia/tarifa/ruta/puerto/código. La atmósfera informativa usa la política126. No se toca el generador para hacer pasar una comparación de presentación.

## Modal e inmutabilidad

`JourneyAtlas` retiene una instantánea privada e inmutable (`shared_ptr<const Snapshot>`), sin punteros al dueño. Los paneles copian sólo el puntero de lectura; no reconstruyen galaxia/sistema ni ruta cada fotograma. Una selección prepara/publica una copia efímera; consultar un sistema no adopta ese sistema como destino o dueño. La selección de cuerpo sólo afecta la UI. Recargar o perder disponibilidad cierra la carta; fences normales no la cierran.

Escape/B/E/Q/Tab retorna de sistema al mapa, y del mapa sale. Enter/A ejecuta el control seleccionado (predeterminado: consultar sistema, nunca viajar); flechas horizontales/rueda cambian estrella o cuerpo. Ratón respeta viewport/letterbox. F5, K/L3, herramientas y clic sin control no atraviesan el modal. Al salir se exige liberación de entradas. Libro de campoK/L3 y cuadernoEVA143 siguen independientes. El mundo, audio y efectos de mundo se suspenden en consulta; no se agregan descubrimientos, seriales, compras, recetas, recursos ni datos al archivo.

## Comprobación y límites

Plan previo `rounds/000144-atlas.json`, ejecución `tools/check-atlas144.py`; autoridad final única `cierres/RONDA-144.md`. Oráculo de sólo build ejecuta funcionesoriginales137 sin resultados nativos como expectativas:16semillas/512estrellas/16384pares, coordenadas/espectros/puertos/códigos, primer tramo óptimo y ciclo de puertos; fuentes cotejadas con inventario126 y regeneración scratch byteidéntica. CPU prueba mapa/sistemas/cuerpos/snapshots y archivo completo antes/después, estado inicial/retorno pagado/estación, foco/fences/F5/recarga; regresióncuaderno143. SDLHost real con teclado/ratón/mando virtual, rutas/puertos/mapa/sistemas, foco/resize/F5/reload/nuevoHost, regresiónnavegación126 y libro114. Humo separado con el mismo ELF64 de pruebas y datos nuevos; no crea un jugable de distribución.

No probado: matriz completa/i686/sanitizadores/Appmain distribuido, AtomGMA950/FPS, mando/audio físicos, campaña interestelar, perfilesestelares completos, paridadCanvas/global137, importación de partidasWeb o portapapeles. Fortalezas/oleadas/F0 aplazados; multijugador/táctil fuera de alcance. No ZIP/Drive/jugable nuevo. Estimación~70%(65–75%)/14–22rondas retenida hasta revisión por familias, sin cuenta atrás por número de rondas o pruebas.
