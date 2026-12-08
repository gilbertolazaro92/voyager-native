# 100 — Materialización CPU de superficie compartida

## Frontera e integración

`surface::Systems` en `src/surface_restore.hpp` extrae el bloque CPU que ya ejecutaba `App::installPlanet`. No es otro simulador. `surface::Restored` publica un valor completamente construido: planeta natural, mundo editado, jugador base, contadores, metadatos, hábitat y sistemas materializados. App mueve ese valor a su estado después de preparar sus recursos gráficos; SurfaceFlight lo retiene con acceso de sólo lectura y JourneyVisual usa sus volúmenes de agua/hielo/lava.

El bloque compartido materializa:

- Mochila y bodega de las dimensiones válidas; proyección de descubrimientos del cuaderno.
- Acceso, pasajero y anclaje persistido, con validación de colocación.
- Huellas; estado conservado de fauna terrestre y aves.
- Agua, cola de actividad y orden de celdas, fase, hielo/sincronización con terreno; lava y exclusión de solapamientos.
- Geología térmica/iolita y las ramas de pradera/sondas con sus validaciones de procedencia.
- Recuperación, salud/gracia/caída y compatibilidad entre carga sellada y mochila.
- Combate, escudo/arma, puesto y patrullas con validación de sus emplazamientos naturales.
- Contacto de lava y memoria de quemaduras. El fallback histórico sin `scorch` se calcula ahora antes de publicar el estado de App, no después del intercambio del mundo.

Ni audio/GL/ventana ni meteorología de presentación están dentro del valor. El relieve y otros recursos de dibujo siguen bajo el host. No se transfiere ningún reloj global ni se simulan peligros al dibujar o durante el vuelo.

## Propiedad y recursos

Los sistemas dentro de SurfaceFlight son una **materialización histórica Native**, no el dueño mutable EVA de Journey. En ReturnFlight las fuentes actuales siguen siendo `departure_->resources().state()` y su recibo asentado; la mochila histórica, salud Native y herramienta histórica no sustituyen recursos o equipo pagados. No se ofrece un getter mutable ni una API para importar recursos.

`water::Flow::other` sólo puede existir durante `PairScope`: se rechazan pares prestados en datos que se pretenden almacenar. Copias de las colas mantienen sus propios iteradores. Sistemas/hábitat no conservan punteros al mundo de origen, por lo que se pueden mover sin invalidación por cambio de dirección del mundo.

El cambio de carga de SurfaceFlight actualiza también su proyección materializada de mochila/bodega/cuaderno antes de serializar y publicar. No regenera terreno, flora ni campos.

## Publicación y ausencia histórica

Toda validación CPU y el fallback térmico terminan antes de comenzar la publicación del mundo de App. Un fallo al construir el candidato no reemplaza la partida activa. Esto no promete rollback universal de cualquier fallo posible durante todas las operaciones gráficas o todas las asignaciones posteriores del host.

No se ejecuta `fieldLayout` sobre terreno excavado ni se siembran nuevas piscinas, fauna, patrullas o yacimientos por la ausencia de campos antiguos. La receta natural y la superficie editada mantienen funciones distintas; el anclaje no se desplaza al aterrizar en otra longitud.

Native1–29 y Journey1–3 conservan su formato. No Native30, nueva migración automática, archivo ni EVA libre parcialmente habilitada.

## Verificación y límites

Referencia test-only `tests/materialize100_reference.hpp`: extracción del bloque CPU del `main.cpp` congelado antes de 100, junto con el fallback térmico previo. Comparar esos valores es una referencia de integración C++ previa, **no un nuevo oráculo JavaScript**. La regresión CPU99 se conserva y ejecuta íntegra.

Matriz y comandos reales en `qa/evidence100/{native,i686,sanitizers}`; recibos globales `qa/final100.json`, `qa/validation-records100.json`, `qa/identity100-promotion.json` y `qa/equivalence100.json` cuando presentes. Las incidencias del arnés no se ocultan: `qa/failures100.json`.

La prueba de App incluye minería, ecología, cultivo, agua, hielo, lava, quemaduras, recuperación, Native24–29, y siete recetas de nueva partida con snapshot/reload y rechazo de mochila inválida sin cambiar mundo/escena. Journey/SDL comprueba consumo real de los líquidos materializados, teclado, ratón, mando virtual, foco, pausa, resize y F5/reanudación. i686 es CPU, no juego SDL de 32 bits. Sanitizadores CPU incluyen LSan; sólo SDL/Mesa usa LSan desactivado.

Sigue pendiente el dueño **mutable** EVA de Journey: aplicación de movimiento/herramientas/encuentros/ecología/daños sobre recursos y capacidades actuales, con terreno editado y publicación/archivo conjuntos. Esta ronda elimina la carga dinámica duplicada y proporciona sus datos a consumidores reales, pero no declara completado ese hito ni introduce una distribución jugable. Últimos jugables: x86_64 093 e i686 086.
