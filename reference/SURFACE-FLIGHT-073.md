# Superficie → vuelo físico → órbita → retorno — fuentes073

## Frontera funcional

Integra el acceso de suelo existente con la física de `ship.js`1.6.11 y con la carga real de superficies nativas24–29. `SurfaceFlight` posee la superficie excavada validada, el pasajero y la nave viva; observa órbita sólo después de ascender físicamente en ese mismo dueño. Se elimina así la necesidad de inventar presencia a partir del atlas para el siguiente consumidor.

**No es el dueño completo de expedición ni una escenaApp jugable.** Falta viaje local a un destino real, entrada/salida legítima del astillero, consumo del receptor072 con recursos extendidos, continuidad conjunta a disco y conexiónSDL/arte/audio/supervivencia. No existe método de teletransporte `arrive`, carga de unJSON orbital ni permiso de estación por consultar un mapa. No se abre un botón de viaje enApp.

La siguiente integración debe consultar el dueño **vivo** al comenzar un tránsito y asentar todos los recursos/escenas juntos. La vista `Presence` es un dato, no un token transferible ni un permiso que pueda reutilizarse tras aterrizar o restaurar un checkpoint. Aún no hay consumidor de servicios; los checkpoints de simulación no pueden convertirse en una vía para cobrar recompensas y retroceder.

## Nave física

`ship::Flight` reutiliza `Access` para el tramo de suelo ya existente; no modifica ese código ni sus codecs. Porta la cadena ignition/lift/flight/braking/descent/flare/touchdown de1.6.11:

- Despegue sólo desde ready/landed, piloto a bordo, cota≤.05, puerta/rampa cerradas y combustible≥8. Encendido1.62s, elevación2.64s, tren y potencias asimétricas originales.
- Traslación con aceleración, barrido de≤4px y parada frente a la ladera; envoltura cilíndrica. Consigna vertical **absoluta**, empuje/velocidad/estabilización y balanceo originales; no sigue el relieve como si fuera un tren.
- Órbita a1150px, histéresis hasta bajar de890px, mezcla espacial de260px. `canNavigate` exige faseflight, órbita, combustible positivo, sin emergencia ni amarre de pecio.
- Frenado.89s, descenso dependiente de altura, flare.86s y touchdown1.08s. Las reservas de hábitat/baliza/ruinas se consideran en unión; frenado busca un lado despejado y no rebota entre dos reservas.
- Consumo por motores/RCS y recuperación original: puede recuperar combustible al mantener altura>700 sin ejes; no confundir con reactor de salto. Agotamiento durante encendido/elevación/vuelo fuerza aterrizaje y corta motores. No agrega combustible, precio ni energía por consulta de mapa.
- Entrada `dt` finito0<dt≤1, ejes finitos dentro de[-1,1]. Las garantías de no publicación parcial corresponden al dueño transaccional, no a editar los campos del struct de pruebas.

No se simula aquí ActorFX/dibujo/aleatoriedad de partículas, sonido o controlesSDL. El tramo de suelo conserva el acceso nativo seco existente; no se certifica una nueva integración de medios, daños, supervivencia o marchaEVA por añadir vuelo.

## Dueño de superficie y presencia

`SurfaceFlight::open(raw)` parsea y aplica el registro mediante el loader consciente de su receta y continuación. Instala las celdas rotas y overlays históricos **antes** de usar el mundo. Conserva elPlayer aplicado, no sólo `SaveRecord.motion`, cuyos x/y/fuel se completan en `applyPrototype`.

El mundo/metadata originales son inmutables y compartidos internamente por referencia const; cada comando publica sólo una candidata pequeña de nave/pasajero. **No se copia ni regenera todo el terreno por tick.** No se aplica `fieldLayout` fresco sobre excavaciones, no se redistribuyen minerales/encuentros ni se consumen/reponen los inventarios retenidos por volar.

La vista orbital incluye systemSeed/body del origen guardado, x y altura reales. Native24 puede probar vuelo físico local, pero **no recibe una estrella/cuerpo fabricados**: `orbit()` permanece vacío sin origen aunque el modelo físico alcance altura orbital. En25–29, elOrigen validado conserva su receta y cuerpo; no se tomaG00/Sol consultivo como autoridad de posición galáctica.

`replace` valida todo en una candidata antes de sustituir el dueño. Checkpoints C++ opacos de la nave/pasajero están ligados al linaje y época del dueño; no hay serialización externa que permita fabricar uno. Restore ajeno falla; reset restaura el estado inicial y revoca la época. Son controles del modelo en memoria, **no un sistema de respawn jugable, rollback global o snapshot a disco**.

`retainedSurface()` y `retainedMeta()` son historia de entrada. El combustible/pose actual de nave/pasajero están en elFrame vivo; no cargar el snapshot antiguo como si contuviera esa continuación. Tampoco se exporta un `.vyn` con una nave que aterrizó en otra columna: sus anchors históricos participan en validaciones de geología/hábitat. Resolver esa continuidad íntegramente antes de un loaderApp; no falsificar el anchor ni debilitar codecs1–29.

## Comparación independiente

`tools/export_flight73.cjs` evalúa **todo el ship.js original sin modificar**, actor_terrain yutil originales. Para evitar DOM/canvas hay adaptadores numéricos explícitos de geometría/TILE16/FLOOD_RANGE80 yFXno-op. `beaconReserve` se extrae sin cambiar su cuerpo del original. Pasajero mínimo en el pie real de puerta, con soporte de16px; stride fuera de contrato lanza error, no se emula una marchaEVA alternativa.

`reference/ship-flight-1.6.11/manifest.json` fija hashes de8fuentes originales y del corpus.36casos/79200ticks/14fases,10455ticks con navegación física y11177en emergencia. Incluye tresdt, terrenos escalonados/cilíndricos, distintas reservas y combustibles8/15/35/100. Se comparan30campos de nave y8del pasajero por tick, respuestas y fases. Los goldens anteriores no se regeneran con1.6.11.

El dueño se prueba además con6snapshotsApp reales24–29 de072, tres excavaciones por caso, boarding/closing/launch/ascent/orbit/braking/descent/touchdown/exit,42replays exactos de checkpoint, fuentes/slots/favoritos/bodega/overlays retenidos y misma asignación de mundo antes/después. Los fixtures de puerta son colocaciones explícitas de prueba hechas con los codecs existentes, **no teletransporte añadido al juego**. No hay nueva generación de fixturesApp ni cambio enAppsrc066.

Reproducir:

- `sh tools/check-flight73.sh`: hashes, oráculo de vuelo y dueño sobre superficies reales.
- `sh tools/check-flight73-sanitizers.sh`: ambos arneses conASanUBSan yCPUi686.
- `sh tools/flight-regression73.sh`: frontera072 adyacente. El corpus histórico de acceso1.6.7 motion/ramp fue podado: se informa NOT_RUN, noPASS ni regeneración. También sigue ausente el corpus catálogo048; no se ejecuta ni se regenera.

NoAppQA de escena nueva, nueva entrega ejecutable, juego completo32, rendimientoAtom/GMA950/Void, paridad audiovisual global ni powercut. Fuentes073 ≠ Appsrc066 ≠ ejecutables048 ≠ paquetejugable058. El avance global no se infla por preparar un tramo todavía no jugable.
