# 102 — Dueño mutable CPU consumido por la App

## Qué cambia de verdad

`surface::State` reúne el terreno editado, identidad/procedencia, acceso/pasajero, mochila/bodega/cuaderno, anclaje, corteza natural, vegetación/RNG, fauna/aves, agua/hielo/lava, campos minerales/probes/watch, marcas térmicas, combate/recuperación, reloj/cámara, clima y herramientas transitorias.

La App contiene **una instancia real** y sus nombres históricos son referencias a sus subobjetos, no copias ni inventarios de sincronización. `surfaceBody`, herramientas y ecología toman sus vistas de esa instancia. Se prohíbe copiar/mover la App: sus referencias/recursos SDL/GL no deben apuntar a otra instancia. El dueño CPU sí admite copia profunda, movimiento y reemplazo por staging.

No es todavía el dueño de recursos extendidos de Journey. Es la frontera mutable del consumidor App existente; Journey/ReturnFlight continúan sin EVA libre y sus recursos actuales no se sustituyen por los del Native histórico.

## Instalación y publicación

1. La restauración 099/100 valida/materializa el mundo completo y sus sistemas.
2. `State::stage` consume esos valores y el hábitat restaurado, incluyendo flora cortada/plantada y su RNG. Es una frontera interna de datos ya materializados, no una API para importar recursos de terceros.
3. Se construyen clima inicial, relieve y cachés/recursos de presentación candidatos sin cambiar el dueño vigente.
4. El renderer candidato enlaza la vegetación del candidato; no se crean dos conjuntos mecánicos editables.
5. El estado CPU se intercambia por movimientos sin asignación; las direcciones de sus miembros permanecen estables para las referencias del host. Se intercambia la escena y se corrigen sus punteros de estratos. El renderer viejo libera sólo su vista/cachés.

`StateData` tiene comprobaciones estáticas de movimiento no lanzable. Esta publicación CPU no equivale a una garantía universal de rollback frente a cualquier error posterior de audio/GL/sistema operativo. La ruta conserva la frontera de staging de App sin prometer transacción GPU.

## Vegetación y vida del renderer

`Vegetation` contiene biomas, árboles, plantas, bosque/esterilidad y la caché CPU botánica acotada. El renderer mantiene una vista compartida explícita a esos mismos datos. Puede retener el estado viejo hasta terminar un dibujo, pero `destroy` **no borra los árboles/plantas del dueño**; sólo libera su vista. El renderer aislado aún puede crear datos propios para sus pruebas de caché.

La API es `art.vegetation().nativeTrees` y equivalentes. Las pruebas históricas afectadas sólo cambian esa ortografía, no sus expectativas. El producto conserva el orden de crecimiento, meteorología, pradera y aves.

## Copia, reemplazo y captura

- Copiar `State` duplica vegetación y caché botánica; las colas de líquidos reconstruyen sus iteradores mediante sus constructores existentes. No se comparte ningún vector mutable entre ramas de simulación.
- Se rechaza copiar un dueño con un par de líquidos prestado activo; `Flow.other` sólo vive dentro de `PairScope` síncrono.
- `replace` carga y prepara completamente un candidato antes del intercambio. Un fallo de parseo, validación o viewport deja el dueño y su vista de vegetación vigentes intactos.
- `capture` centraliza la lista mecánica de `App::snapshot`. La miniatura GL sigue en el host. Ajusta `access.y` en una copia local, no en el acceso vivo: tomar una captura ya no modifica la simulación.
- `save` usa el serializador Native existente, calcula las cinco proyecciones derivadas desde la mochila y vuelve a parsear el resultado antes de devolverlo. No añade otro formato ni guarda objetos/punteros crudos.

La instalación intercambia los inventarios completos con el cuaderno vinculado, pero prepara sus épocas observacionales con los mismos valores que conservaba el intercambio de slots previo. La comparación estricta detectó que cambiar esas épocas alteraba dos avisos de páginas no leídas en el recorrido de recuperación; se preserva la semántica anterior, sin enmascarar BOOK15. Esos contadores no autorizan comandos ni recursos; las barreras de entrada/época de instalación del host siguen siendo independientes.

## Alcance de persistencia

Se conserva exactamente el contrato Native existente, no se afirma snapshot bit a bit de todos los transientes. Clima/partículas, barreras de entrada, cachés, herramientas activas y otros transientes reinician igual que antes en la restauración de App. El formato emitido depende de los metadatos presentes según el serializador Native1–29 existente. No se introduce Native30/Journey4 parcial ni se serializan rangos de equipo como si fueran autoridad vigente de Journey.

Para EVA Journey completa siguen pendientes la adopción del dueño con los recursos/capacidades extendidos actuales y su publicación/archivo conjunto, además de escena/controles completos. No basta insertar la mochila Native histórica en ReturnFlight ni hacer caminable un terreno a medias.

## Evidencia y comparación

La batería CPU incluye la regresión íntegra de materialización100, Native24–29, copia/movimiento, colas, rechazo sin publicación, captura equivalente a la lista de asignaciones previa y simulación de una rama con movimiento/líquidos/combate/ecología seguida de roundtrip.

La batería App incluye regresiones de minería/cultivo/ecología/líquidos/daños/recuperación/combate, siete recetas, jardín27 natural de960ticks, pausa/modal, guardado/reload y render. Afirmaciones adicionales verifican las direcciones compartidas, la independencia de copias y que destruir el renderer no borra la vegetación CPU.

La comparación previa usa `main.cpp` pre102 con **sólo un adaptador de ortografía de acceso a vegetación** para compilarlo contra el renderer actual. Conserva las asignaciones previas de snapshot y la simulación anterior; no es una comparación con todos los headers previos ni un oráculo JavaScript nuevo. Los hashes de ambos main y la transformación se registran por separado.

No se regeneran corpus históricos ausentes. La compresión de QA anterior, registrada en `qa/workspace-cleanup-after101.json`, se respeta: no se restauran indiscriminadamente decenas de MB para repetir rondas cerradas.
