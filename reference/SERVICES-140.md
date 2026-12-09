#140 · Cinco muebles normales S0 integrados

Fuentes0.140.0, guía1.7.37 PARCIAL. Plan `rounds/000140-services.json` escrito antes de producto; autoridad de cierre exclusivamente `cierres/RONDA-140.md`. No nuevo ejecutable de distribución, ZIP o subidaDrive.

## Unidad y consumidor

`journey_service_art.hpp` sustituye el marcador técnico de139 en el Host real. Dibuja sobre el anclaje `fixture-01` de `Visit.cell`, seleccionando por el servicio autoritativo del catálogo, NO por una estación/partida simulada:

- A-01: tambor ORBE01, cajas NIDO, bandejas, manipulador y pinza; progreso desde `saleTime` actual. No se fabrica una venta por el mero paso del reloj.
- B-01: banco EVA, casco de prueba, diagnóstico, herramientas y tornillo; lámpara por `clock`.
- M-01: bancada de ingeniería y bobina cerámica/cobre RI01, con las primitivas originales de EVA para esa bobina; indicadores por `clock`.
- M-02: vitrina de armería AC02, cartuchos y rótulo nativo.
- A-02: recicladora RC08, tolva, pantalla y rodillos; animación únicamente desde `millTime` actual.

Los nombres de sala describen el catálogo vigente, pero el despacho no depende de codificarlos de nuevo en el render. Los otros nodos no adquieren muebles ficticios. Fortalezas/F0 no se dibujan por esta vía.

Geometría C++17 de rectángulos/polígonos/líneas, sin JS al jugar ni texturas nuevas. Canvas ortogonal efímero: traslación, escala positiva y clip local rectangular del tambor, con pila equilibrada y sin punteros al dueño. Se emiten los rectángulos ya recortados al mismo consumidor Host que aplica cámara139, clip674×445, letterbox y alpha de cubierta138. Las motas139 siguen pintándose DESPUÉS, como en el original. Rótulos ORBE01/AC02 con la fuente nativa ya existente; no se afirma identidad con la fuenteWeb.

No se editan Journey/State/App/Strata, economía, recursos, costes, controladores, IO ni formatos. La compra del kit y el reciclaje continúan siendo transacciones del dueño existente; render sólo lee sus tiempos. `millTime` sigue siendo transitorio según el contrato anterior: no se modifica el guardado para fingir que persiste. El arte de un taller no implementa por sí mismo la nueva rama minera1.7.37.

## Oráculo y aceptación

Subset sin modificar `services137-source140`, cada hash cotejado con inventario126 y original completo externo. `oracle-services140.cjs` ejecuta extractosVERBATIM de `supply_art`, `reactor_art`, `upgrade_art`, `flight_supply`, `mill_art`, `panel_ink`, `yard_hull` y `eva_model`. Comprueba además las asociaciones P/L de `land_ink` a SpriteEVA: su scan-converter/Bresenham no se sustituye por los helpers diferentes del casco. Importaciones ajenas a estas funciones no se ejecutan.

Corpus NUEVO `services137-140`:416casos,82.176rectángulos y657.408campos; cinco muebles, ocho relojes hasta1e10, seis fases de venta, cuatro de molino, coordenadas positivas/negativas/semienteras. Se registran rectángulos finales después de transformaciones y clip local, con color/alpha. `drawText` es un stub de QA, no comparación de fuentes ni rasterCanvasglobal. Regeneración siempre en scratch nuevo y comparación byteexacta, nunca se reescribe un corpus histórico.

CPU: todos los campos exactos±1e-9; equivalencia del despacho Visit/cámara; todos los cinco servicios y tres semillas; no mutación snapshot; conservación de pila/clip, diferencias de fases reales, ausencia de ventas imaginarias, límites de fixture, rechazo de selección inválida. Se conserva y ejecuta CPU139 sin relajar sus85.780comandos y1.224cámaras.

SDL/OpenGL1.4 real en Xvfb/Mesa: arnés Host que aborda, asciende a órbita, viaja y llega a S0, captura/desembarca y camina a los cinco servicios por puertas reales. Se comparan detalles visibles del framebuffer con los comandos nativos que el oráculo independiente ya verificó. RGB opaco exacto; únicamente los píxeles identificados de motas posteriores tienen tolerancia±1RGB por cuantización de alphaGL8, sin tolerancia geométrica ni sobre muebles opacos. No se elimina el polvo del producto para facilitar una prueba.

Compra pagada real de kit20IO y reciclaje de8piedras: descontar una vez, iniciar tiempo autoritativo, redibujar sin avance/replay, congelar por pausa/foco/panel, F5/recarga en mitad de venta y finalizar sin nuevos premios. Reabrir Host no reproduce ventas. El recorrido139 incluido conserva todas las salas, cámara, teclado/mando virtual, mouseUI, puertas, foco/pausa/resize/F5reload. DirectGL139 conserva subidas/recorte/estado/destrucción y rechazoF0. Regresiones84 de audio, libro114 y viaje118 literal. Humo separado vuelve a ejecutar los cinco servicios/transacciones y arranque–F5–recarga–nuevoHost.

No se ejecuta matriz completa porque no se cambian dueños compartidos/formatos/economía; SDL sí es obligatorio por el consumidor de render. No probado: App principal completo, i686/sanitizadores en140, Atom/GMA950/FPS, audio/mando físicos, NPC/radio/multijugador, paridadglobalCanvas137, compatibilidad de partidasWeb137, perfilesgalácticos y cambios económicos137. Fortalezas/oleadas/F0 continúan aplazados por el usuario.

## Estimación solicitada, no certificado de paridad

**Aproximadamente70% (banda65–75%) del port funcional PC autorizado**, excluyendo fortalezas/oleadas/F0/multijugador/táctil. Es una valoración orientativa de ingeniería por familias funcionales y riesgo restante, NO tests aprobados/total de archivos/rondas realizadas. Incluye la base nativa heredada y sus pendientes, no sólo el delta614→137. No confundir este porcentaje de planificación con cobertura medida ni con70% de compatibilidad de guardadosWeb.

Ponderación de trabajo para explicar el orden de magnitud (100puntos subjetivos,70estimados cubiertos): núcleo/recursos/persistencia17de20; superficie/minería/flora14de18; navegación/campaña normal9de18; serviciosS0 12de16; presentación/audio13de16; interfaz/libro/banco3de6; consolidación/validaciónobjetivo2de6. Los puntos no convierten funciones incompletas en aceptadas ni acreditan hardware.

**Restan aproximadamente14–22rondas**, si no aparecen cambios de alcance o defectos mayores:

| Bloque restante | Rondas orientativas |
|---|---:|
| Taller/minería137: rama mine, costes materiales, atomicidad, guardados y consumidores |3–4|
| Navegación/perfiles estelares y campaña normal todavía no integrada (incluido viaje interestelar/encuentros nofortaleza) |4–7|
| Interfaz, libro de equipo, textos y banco de desarrollo según alcancePC |2–3|
| Diferencias restantes de mundo/vegetación/iluminación y su integración |2–3|
| Consolidación, regresión amplia, arquitecturas y correcciones de entrega |3–5|

La horquilla antigua de131 (15–25) era para el delta137 y no una cuenta atrás auditada del port total: no se resta una ronda por cada nuevo número. Las siguientes unidades de navegación/economía pueden crecer al tocar fronteras críticas. Hardware real requiere acceso y no puede declararse cubierto por rondas de Mesa. Revisar estimación al terminar dos o tres bloques grandes; no prometer una fecha ni que las funciones aplazadas entren al llegar a100% del alcance actual.
