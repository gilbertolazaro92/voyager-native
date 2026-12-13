# Interfaz189 — carta consultiva clásica / base1.7.50 parcial

## Frontera del bloque

Cuatro vistas relacionadas del App clásico: **carta local, sistema remoto, plano de salas y atlas galáctico**. `catalog_console.hpp` sólo incluye el compositor nuevo y delega `draw`. El comprobador congela literalmente contra188 todos los manejadores, acciones, geometrías de controles/hit, proyección, generación, cachés, propietarios, formatos, economía, `main.cpp`, Frontend, StartupConsole y el `stellar::Chart` compartido conJourneyAtlas. No se amplía la capacidad del laboratorio ni se crea una segunda expedición.

| Vista | Implementación / adaptación explícita |
|---|---|
| Carta local y remota | Fondo de90estrellas originalstarmap_ui, posiciones/brillo originales por semilla; paleta de carta, órbitas planetarias y lunares, límites de banda, sol, anillos y marcas de fortaleza. Se mantiene la transformación nativa0.6/0.7, época0, lista y selección reales para que el dibujo siga coincidiendo conel puntero. Cuerpos son símbolos consultivos, no se afirma port completo de `drawBody` ni igualdad de capturasWeb. |
| Ficha lateral / estado | Selección y superficie vinculada diferenciadas. Semilla, ancho, temperatura y riesgo del catálogo; sonda/vigilia sólo con lectura real disponible. TextosUTF8 ajustados porglifos y acentos nativos; el catálogo almacenado no se abrevia. La consulta remota no hereda el sondeo local por coincidirunID. |
| Plano | Sala, ancho y puertas del grafo nativo real; toda puerta conserva su destino y hotspot. Controles visibles de sala/mapa; S0ordinaria frente a fortaleza aplazada. Es diagrama consultivo, no abordaje, entrada ainterior ni permiso de visitar fortalezas/F0. |
| Atlas | La proyección/estrellas/ruta existentes ya son compatibles: se conserva `Chart.draw` literal para no alterarJourneyAtlas. Se envuelven **sólo en la consola clásica** textos y botones; teclas de puerto/ruta corresponden aR/LB yV/RB. Costes teóricos no se presentan como carga disponible, ni selección como salto. |
| Botones | `atlas_chart.chartButton`1750: tres primitivas y alineación/paleta exactas, aplicadas a geometría nativa. El rótuloC/X es una **leyenda de teclado/mando**, no un nuevo botón de ratón: command9 histórico no copia. No se añade unhandlerSDL ni se retira una acción funcional para maquillarlo. |

El tamaño/lista/puertas nativos requieren una adaptaciónPC de la cartaWeb: **no paridadpíxel global**, no tráfico multijugador, estado de visitas, reserva de energía, viaje o permisos de fortaleza inventados. Los dos nombres de esquema/banco y los datos retenidos siguen en sus autoridades previas.

## QA

`tools/catalog189-oracle.mjs` ejecuta fuentesoriginales1750 cotejadas porSHA:22casos con ochochartButton,630puntos de fondo y centros/radios de siete sistemas generados por el código original. La pruebaCPU verifica colores, primitivas, alineación, coordenadas originales, UTF8/acento exacto contra `uiText`, límites y coste acotado del compositor, estados locales/remotos y todos los planos de64semillas. RegresionesCPU59 y66 conservan sus aserciones;66 usa el corpus histórico1.6.11 preservado y verificado, **no** uno regenerado conotra versión.

AppSDL/OpenGL1.4 real: teclado, ratón, rueda, mando virtual, foco,640×480/960×540 y ES/EN. Recorrido guardarNative→carta→plano→puerta→atlas→sistema remoto→volver al mismo plano/sala; redibujado y consultas conservan el estado completo; F5/F9/herramientas no atraviesan el modal. Al cerrar, cargaNative real compara estado y archivo byte a byte y descarta toda consulta transitoria.

Las suitesApp59 y66 se incrustan conaserciones literales: se renombran entradas y se explicita el retorno0 implícito de `main`. La subprueba de versiones66 usa los seis archivosNative24–29 reales delApp066, preservados desde072 y cotejados con su manifiesto. Se carga cada fixture antes de sus comparaciones **sin cambiar ninguna aserción ni versión esperada**: la receta fresca actual generaNative30 desde115 para los casos que66 esperaba27–29; no se regenera un supuesto archivo histórico ni se rebaja la comparación. Su cwd/qa son nuevos en scratch, no sobrescriben capturas históricas. RegresiónHost179 por el consumidor compartido delatlas: sólo identidad adaptada en scratch. Humo frío repite guardado/carga y consultas principales. Resultados oficiales en `cierres/RONDA-189.md`; capturas/logs persistidos fuera delrepo enqa189.

## Estimación y pendientes reales

Se indicó alusuario **10–15% restante aproximado antes de189**, como estimación por bloques, no métrica certificada ni garantía detiempo. Después de este bloque falta auditoría dedicada deChoose/Ready/Film y arte deapertura, más correcciones que revele el recorrido final integrado. No repetir como pendientes completos losbloques185–188 ni dar toda la interfaz por terminada por haber renovado lacarta.

Reducción de movimiento/alternativa semántica y funcionesPortal/táctil/multijugador requieren equivalentePC con consumidor real; no se añaden opcionesinertes. El porcentaje no incluye funcionalidades de juego aplazadas ni EM250. No se prueba aquí rendimiento/hardwareEM250, i686/sanitizadores, audio/mando físicos, paridadpíxel global ni la apertura completa. EM250<10FPS sigue después deUI; su causa y mejora no están acreditadas. Sin ZIP/Drive/jugable/poda.
