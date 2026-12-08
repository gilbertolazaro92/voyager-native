# Contrato098 — capacidades derivadas del traje / original1.6.11

## Autoridad y consumidores

`src/eva_capabilities.hpp` define un perfil de valor sin setters de máximos. Sólo acepta los seis rangos enteros0–3 en el orden original health, shield, walk, flight, tank, charger. Por defecto representa el traje base. No posee recursos, no instala equipo, no cobra, no serializa ni restaura inventarios.

- Salud/escudo/jet:100+20*rango; caminar/propulsión:(100+10*rango)/100; cargador:8+2*rango.
- `Player::step` aplica caminar sólo en suelo sin potencia y propulsión cuando hay potencia; conserva desplazamiento libre en aire. La velocidad de embarque asistida explícita no se multiplica por módulos.
- Ascenso: factor de vuelo en aceleración neta ascendente con motor y techo54*S*RATE; descenso/jump/gasto17s/recarga55s sin cambios. Límite de recarga del jet proviene del perfil.
- `ship::Access::step` transmite el mismo perfil al movimiento asistido.
- Escudo:25/s tras la espera original, techo derivado; impactos escudo→salud sin curación de salud. Caídas/lava no ganan protección ficticia por liners.
- `combat::Unit`: umbral, barras y normalización visual según cargador; cadencia0,18s, bloqueo2s y enfriamiento3,2/s intactos. Aumentar el cargador durante bloqueo no recalienta ni desbloquea el arma: el original `ScrewUnit.fit` conserva calor previo. Un bloqueo con calor8/10/12 en capacidad superior es alcanzable. No se añade un segundo propietario del arma de estación (`screw::Unit` sigue vigente allí).
- `surface::Body` transporta el perfil derivado en cada llamada síncrona. Movimiento, servicio, arma y recuperación lo usan; App ya consume ese camino con perfil base. Recuperación restaura máximos actuales, no siempre100; fases1,3s+0,8s y gracia3 se conservan.
- `ReturnFlight::capabilities` deriva de `resources().state().work`, nunca del Native retenido por trajectory. Journey consulta el retorno/estación actuales; vuelo inicial y tránsito inicial siguen base. Los tránsitos repetidos conservan ReturnFlight, por tanto no caen a base. Panel muestra valores actuales/máximos.

## Compatibilidad y límites

Los parámetros nuevos tienen default base. Validadores base y codecs Native1–29 siguen rechazando salud/escudo/arma fuera de sus límites históricos. Ningún campo capabilities nuevo se guarda: los rangos ya pertenecen al archivo Journey existente. Journey1–3 y sus fronteras de publicación/recuperación no cambian. No se permite salir en EVA de Journey, no se fabrica Native30 ni se aplica generación de campo a excavaciones restauradas.

Este perfil desbloquea la mecánica mejorada para el futuro dueño completo de superficie. **No es ese dueño**: faltan estado conjunto de terreno/ecología/líquidos/daños, anclaje procedural y commit/archivo completo. No se presta autoridad de stock a trajectory ni se promete rollback de asignaciones fallidas durante un frame mecánico in-place.

## Oráculo independiente fijado

`tools/export_suit98.cjs` ejecuta módulos originales1.6.11 en VM de Node sólo para construir el corpus. Hashes de fuentes en `reference/suit-098/manifest.json`; corpus gz fijado, exportador se niega a sobrescribirlo. El runtime C++ no necesita Node/JS.

4096combinaciones;512casos/51200ticks con22campos de estado, agua, dos anchuras/gravedades, envoltura, suelo/jet/agote y embarque asistido;1000pasos de arma;320servicios/impactos;92pasos de recuperación. Se comparan muestras de medio previas al movimiento. FX/render/trails no participan; `rescueBoard=true` excluye deliberadamente geometría/reubicación de costa. No afirmar oráculo de render, costa ni geometría de rescate por ese corpus.

`tests/suit98_tests.cpp` compara C++ con esos vectores y comprueba rechazos, validadores base, perfil alto en consumidores compartidos y semántica de bloqueo tras mejora. `suit98_journey_tests.cpp` paga seis módulos en salas reales, regresa, verifica dueño actual frente al Native histórico, exactitud Journey2 y conservación ante recarga corrupta. `suit98_sdl_tests.cpp` usa Host/Scene reales, teclado/ratón/mando virtual, foco/pausa/redimensionado/F5 y captura GL1.4.

Ejecución reproducible: `python3 -B tools/check-suit98.py native|i686|sanitizers|extracted`. Son arneses QA, no compilación de distribución. Sanitizadores CPU con LSan; SDL/Mesa sin LSan únicamente. No corpus históricos regenerados.
