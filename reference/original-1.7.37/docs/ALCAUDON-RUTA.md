# Voyager: Alcaudón · plan de entregas

Base de comparación: **Vestigios 0.51.4**. La primera entrega, **0.52.0**, implementa las decisiones aprobadas. Los cuatro hitos siguientes se implementaron por separado hasta 0.52.4. Cada paquete incluye únicamente los hitos hasta su propia versión. **Alondra** sigue siendo la nave; **Alcaudón** es el módulo y su configuración de combate.

## Lo que ya está decidido

- El módulo se compra. Poseerlo no basta: **sin instalarlo no hay encuentros espaciales**.
- En combate, Alondra se transforma a pantalla completa. La silueta de caza conserva rasgos de la nave original; se despliega una minigun láser rotativa arriba y un soporte de misiles buscadores debajo. Tras lanzar un misil, el siguiente ocupa el soporte con una animación; con la reserva a cero, el soporte queda vacío.
- Ambas armas usan munición finita. Una **tienda nueva** en las estaciones solares vende **3 disparos láser por 1 CR** o **1 misil buscador por 1 CR**. No cambia el canje de ORBE.
- El escudo de la nave absorbe daño antes que el casco. El casco se repara en las estaciones solares que tienen el taller del reactor RI-01. Estas reservas son de **Alondra**, no la salud/el escudo de EVA ni el combustible o la carga del reactor.
- Los enemigos aparecen por la derecha en encuentros aleatorios durante viajes locales entre planetas y lunas. El jugador mueve a Alondra con el stick por el sector izquierdo; A y B se adaptan sólo durante el combate. Al salir se restablecen los controles de vuelo.

## Orden de entrega

| Entrega | Qué podrá hacer el jugador | Qué debe seguir funcionando |
|---|---|---|
| **0.52.0 · Módulo** | Comprar e instalar Alcaudón, distinguir «en mochila» de «montado» y ver casco, escudo y reservas en Alondra → Sistemas. Aún no hay combates. | Una ranura de 0.51.4 carga sin módulo, sin daño ni enemigos. Sin cobros dobles. El equipo instalado, el saldo y los contadores se conservan al guardar, cambiar de cuerpo y saltar de sistema. |
| **0.52.1 · Servicios de muelle** | Visitar la nueva armería y comprar lotes; reparar el casco en el Taller Alondra M-01. | Comprar sin saldo, comprar un lote que no cabe o reparar un casco intacto no cobra créditos. El nuevo acceso no desplaza los servicios o las puertas de ranuras anteriores. |
| **0.52.2 · Prueba de vuelo** | Entrar voluntariamente a un simulador desde el muelle: mover la nave, mantener A para disparar láser, pulsar B para lanzar un buscador y observar su recarga. | La simulación no gasta reservas reales, no da recompensas y no activa encuentros en el mapa. Los controles funcionan en táctil, teclado y mando. |
| **0.52.3 · Transformación** | Ver la animación completa sobre el mismo caza que se va a pilotar; poder abreviarla en repeticiones. | La secuencia no gasta munición, no arranca con A/B pulsados y ningún enemigo hace daño antes de que se entregue el control. |
| **0.52.4 · Encuentros en ruta** | Con el sistema instalado, interceptar enemigos al viajar, resolver la batalla y retomar el destino original. | Sin módulo: cero sorteos. Un encuentro como máximo por trayecto; sin duplicar gasto, recompensa ni tirada al cargar. Salida definida si se acaba la munición o se pierde todo el casco. |

El orden protege dos cosas: los viajes que ya funcionan y las partidas que todavía no tienen Alcaudón. En la base, el banco del reactor ya está en **M-01** y distingue adquirir una pieza de montarla a bordo. El tránsito local y el salto interestelar del RI-01 también son rutas distintas: no hace falta alterar la segunda para introducir el combate de la primera.

## Decisiones de diseño

- **Aprobado e implementado en 0.52.0:** adquirir el módulo en M-01 e instalarlo a bordo, sin exigir el RI-01. Precio: **20 CR + 6 hierros + 4 cobres**, para dar otro uso al botín de Vestigios. Proteger favoritos y comprobar espacio antes de cobrar. Carga inicial: **18 disparos y 3 misiles**, una vez al instalar, con depósitos de **90 y 12**.
- **Defensas aprobadas:** 100 de casco y 50 de escudo. El escudo empieza a recargarse tras 5 segundos sin impactos (ritmo inicial de la implementación: 10 puntos/s). El casco permanece dañado. En 0.52.0–.3 el desgaste real no tiene fuentes de daño; en .4 impactan los interceptores en vuelo.
- **Servicios:** armería separada de ORBE; presupuesto antes de reparar en M-01. **1 CR por cada bloque de hasta 10 puntos**, gratis si no falta casco.
- **Rutas:** 25 % en cada trayecto entre dos cuerpos naturales distintos, planetas o lunas del mismo sistema, sólo con AC-01 montado. Puertos y saltos interestelares seguros. Aviso previo y máximo un encuentro por trayecto.
- **Desenlaces:** victoria: 3 chatarras y continuación al destino; retirada: origen con desgaste; derrota: remolque al último astillero visitado sin perder inventario ni regalar casco. El simulador no altera la economía.
- **Lectura y controles:** confirmar la entrega del control antes de aceptar fuego. Distinguir misil en recarga de soporte vacío. Se conservan las ediciones anteriores y los puntos de restauración manuales.

**0.52.5 · Botín:** todos los enemigos reales dejan 1 hierro y 1 cobre. Sin tirada adicional; en vuelo se recuperan al ganar. [Economía y compatibilidad](ALCAUDON-METALES.md).

**0.52.6 · Reparación con repuestos:** cada tramo de hasta 10 cuesta 1 CR + 1 hierro libre + 1 cobre libre. Presupuesto sin cobro; transacción sólo al confirmar. No cambia la armería ni el precio del módulo.

**0.52.7 · Comprar materiales:** A-01 → ORBE vende 1 cobre por 1 CR o 1 hierro por 2 CR. Canje y M-01 mantienen sus tarifas. [Guía del mostrador](ORBE-MATERIALES.md).

**0.52.9 · Arte orbital integrado:** perfil A Alondra afilada, interceptores de tecnología ajena, pulsos, buscadores y reactor. La 0.52.8 sólo fue un ensayo local. [Guía y capturas del cliente normal](COMBATE-ORBITAL.md).
