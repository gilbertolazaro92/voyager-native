# Ronda066 — atlas galáctico de consulta en Linux

## Integración real y frontera

`M` / `Y` abre la consola ya integrada; `G` / `X` abre ahora el atlas de32estrellas original de `galaxy.makeGalaxy`. Ratón, flechas/cruceta/stick, rueda y botones navegan de verdad por eventosApp y mandoSDL muestreado. El atlas, los puertos, la ruta sugerida, los catálogos de estrellas y los planos remotos son consultables durante una partida normal, no una demostración CLI.

Es **consulta**, no viaje: origen de las cotizaciones siempre **Sol/G00 de referencia**, tanto en una partida local no vinculada como en una superficie de catálogo. No se marca una estrella como visitada, no se revela estado guardado remoto ni se afirma conocer combustible disponible. No existe botón SALTAR ni operación equivalente, no se instala terreno, no cambia EVA/Alondra, no se descuenta inventario/carga/CR ni se abre un slot. No se añade progreso galáctico falso al guardado. Sin importación de códigos, webxdc, enlaces externos, red, chat ni controles táctiles.

## Mecánica y representación

-32estrellas/4sectores originales con espectroK/G/A, coordenadas, nombres, semillas y puertos. Espectro y puertos visibles; no se sustituye cada estrella por otro catálogoSol.
- Proyección de480×270 tomada de `galaxy_ui.renderGalaxy`: mapa319×210 en(5,26), escala `min((319-25)/106,(210-17)/51)`, centro y redondeoMath.round. Hit13px estricto, selección más cercana con empate por orden. Controles tienen prioridad; coordenadas inválidas y fuera del mapa no seleccionan.
- Anillos18/36/54unidades desdeSol y cotización0/20/40/60 según `galaxy.fare`; sin confundir cotización con permiso de salto. Líneas, anillos, polvo y marcas se rasterizan con primitivasPainter/OpenGL1.4, recortadas al mapa. El marco, rótulos y adaptaciónPC no son equivalenciaRGBA Canvas1×1.
- `stellar_navigation.hpp`: `firstLeg` original de `bearings.js`: minimiza coste×100+tramos; empates estrictos conservan orden de atlas. Ruta completa por sucesivos primeros tramos, con control de ciclo y suma. `nextPort` ordena puertos noSol primero, distancia², índice; si la selección no es puerto empieza por el primero. La interfaz recorre sólo32estrellas; el núcleo también se coteja con96.
- Calcular ruta/seleccionar puerto no mueve nada. Ruta se recalcula al seleccionar, no por fotograma. Generación de sistemas sólo al confirmar inspección. No se ejecuta `fieldLayout`, `makeSurface` ni expansión de horizontes por consultar.
- Confirmar muestra el catálogo **crudo** de `galaxy.systemFor`: planetas/lunas/riesgo/fortaleza/astillero. Mismo selector/mapa local y planos deStation, incluyendo puertas/nodos/anchors y fortaleza real. No son interiores jugables ni una reserva de botín/servicios.
- `G`/View vuelve sistema→atlas→consola local. Se conserva exactamente cuerpo, plano y sala locales al volver. `ESC`/M/B/Y/Start cierra la consola completa, como antes. Al reabrir se vuelve a la referencia local, nunca se adopta la estrella consultada.

## Controles PC

- Local: `G`, botónGALAXIA, `X` o View → atlas.
- Atlas: flechas/cruceta/stick/rueda/botones< > eligen; clic en estrella sólo selecciona. `TAB`/Enter/A/botónSISTEMA inspeccionan.
- `R`/PageUp/LB/botónPUERTO recorre puertos por orden original desdeSol; `V`/PageDown/RB/botónRUTA alterna sólo su dibujo. Home/botónSOL eligeG00.
- `C`/X/botónCÓDIGO en el atlas copia sólo `V1-<semillaBase36>-Gxx` al portapapelesSDL tras acción explícita, con resultado visible. `C` también copia desde la vista de sistema. Ningún autoguardado, fichero ni partida entra en ese texto.
- En sistema remoto, X o View/G vuelve al atlas; A/Tab mantiene el selector de planos. LB/RB cambia sala del plano, igual que en la consola local.
- ESC/M/B/Y/Start cierra desde cualquier vista, sin reutilizar esa pulsación para actuar en el juego.

## Propiedad y seguridad de sesión

`survey::Console` conserva una copia local por valor mientras se consulta otro catálogo; atlas/sistemas remotos son propiedad transitoria, no punteros aTerrain/Inventory/Repository. La semilla se toma de `Origin.systemSeed` cuando hay procedencia, no de la semilla geológica del cuerpo. En local sin origen sólo es una referencia derivada de world.seed.

Las lecturas confirmadas de vigilancia/sonda y la marcaAQUÍ se limitan a la consola local vinculada. Los idsP0, etc. pueden repetirse en otra estrella: eso **no** autoriza a mostrar la sonda/roster local allí. Incluso consultarG00 desde el atlas es una referencia cruda separada, no una lectura de la sesión.

Se reutiliza el overlay exclusivo059: pausa reloj, IA, jugador, herramientas y cuaderno; bloquea mochila, guardado, ajustes y acciones de mundo. Eventos ventana/quit/F11/CtrlQ conservan su ruta, ratón de ventana ajena y entrada de fondo se rechazan, no táctil. Al desconectar el mando se cierra y pausa; soltar sigue siendo obligatorio tras cerrar conRT retenido. newGame/restoreRecord resetean también atlas/copia local. Snapshot/codec/generación/recetas24–29 permanecen intactos.

## Verificación reproducible y autoridad

- `sh tools/check-stellar66.sh`: hashes de fuente/oráculo, CPU64 y AppSDL/OpenGL1.4 optimizada.
- `sh tools/check-stellar66-sanitizers.sh`: CPUASan+UBSan y CPUi686, no juego completo32.
- `sh tools/stellar-regression66.sh`: consola059CPU/App, controlesPCApp, minería065CPU/App, sondas064CPU/App. Los arneses adyacentes se compilanO0 para reducir tiempo; el arnés nuevo se compilaO2. No batería histórica global.
- `node --no-warnings --experimental-vm-modules tools/export_stellar66.cjs`: regeneración sólo desarrollo, sinCanvas/npm. Ejecuta los módulos **originales1.6.11** galaxy/bearings y util/reactor; los imports de generación de sistemas y superficies son stubs denegados porque el oráculo nuevo no llama esas funciones. No resultados inventados para satisfacer dependencias. Proyección extraída literalmente del renderer original.

Corpus142152filas:72galaxias completas,139264pares(firstLeg/nextPort/fare),2816proyecciones.64atlas32+8atlas96, semillas límiteuint32; SHA256/orígenes en `stellar-1.6.11/manifest.json`. Oráculo independiente no prueba rawsystemFor con stubs: su integración se coteja contra el generador nativo existente, cuya autoridad histórica048/049 queda explícita. `galaxy.js`, `starsystem.js` y `bearings.js` son byteidénticos en originales1.6.7/1.6.11; no se renombra ni regenera el corpus histórico.

CPU también contrasta coste/tramos de rutas con Floyd-Warshall independiente para128semillas, agotamiento de grafo/puertos/índices, controles y puntos dibujados/hit, finitud/recorte/presupuesto<6000rectángulos por atlas, consulta de todas las estrellas/planos, retorno/copia local y no filtrado de lecturas por colisión de ids. App usa M/G/clics/resize/foco y mandoSDL virtual real; consulta32sistemas y los4puertos, puertas de fortalezas, portapapeles explícito, cierre conRT, desconexión, sustitución de origen y guardados24–29 idénticos.

Fuente0.66.0 integrada; ejecutables048 y paquete058 no cambian. Sin nueva garantíaFPS/hardware/ABI Voidmusl ni prueba del juego completo32. No implementa navegación persistente, rutas guardadas, reactor, saltos, servicios, superficie ampliada, colonias, fortaleza visitable ni interiores. Respaldo/cierre propios se registran posteriormente en qa/backup66.json y qa/closure66.json; nunca reejecutar cierres anteriores.
