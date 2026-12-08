#087 — Carga dentro del mismo dueño de expedición

## Consumidor real, no módulo aislado

JourneyScene/Panel/Host existentes ahora permiten consultar la mochila de16ranuras y la bodega de32, elegir pila con ratón o botones del panel, elegir cantidad1/10/64, enviar, retirar, enviar coincidencias libres y cambiar la protección de una pila. El panel muestra vacías, identificador de material, cantidad y [P] de protección; no crea otro inventario independiente ni callbacks de mutación genérica.

Se abre con **Mochila / bodega...** en el panel habitual de expedición. La selección inicial es CERRAR, no transferir. El panel de acciones pagina como antes. Las filas de pilas usan el mismo rectángulo para dibujo/hit-test, transformado por el letterbox. Clic en una pila sólo la selecciona y revoca entradas: no transfiere, ni actúa sobre el mundo. El panel de carga no simula vuelo/superficie mientras se consulta. La zona AUDIO del mundo queda cubierta e inactiva; M/R3 sigue disponible. Tab/Back cierra la vista de carga, sin enviar recursos. Teclado, ratón y mando SDL; sin controles táctiles.

Guardar, reintentar, recuperar y el diálogo explícito de descarte siguen accesibles. Cerrar la vista NO guarda automáticamente. F5/Y mantiene su significado de checkpoint explícito. Al cerrar el host, se conserva el contrato guardar/volver/descartar082. El panel no concede permisos: incluso una acción forjada vuelve a validarse en Controller y SurfaceFlight.

## Autoridad y permisos

`SurfaceFlight` sigue siendo el único dueño activo durante superficie/vuelo. Su snapshot inmutable contiene mundo RESTAURADO, Player de base, metadatos completos y Native de base; el frame vivo contiene la nave y pasajero físicos actuales. Los inventarios autoritativos se consultan desde ese snapshot. El Native de base se actualiza al cambiar recursos; ya no debe interpretarse como los bytes originales inalterables de importación. El archivo fuente externo no se modifica.

Las operaciones de carga usan `cargo::ground`/`cargo::link`/`cargo::reason`/`cargo::execute` existentes, sin editar sus reglas:

- En superficie: depósito sólo dentro del radio real del relé, nunca por una coordenada enviada por la UI.
- Retirada: únicamente acceso estable sentado `ready`/`landed`, no el flag visual amplio aboard. Una animación de rampa, encendido, vuelo u órbita no es cabina autorizada.
- Las pilas favoritas no se envían; el destino no rellena pilas protegidas.
- Capacidad parcial, pilas de64 y selección por índice original, incluida la ranura32 de bodega.
- Coincidencias: todos los materiales libres de mochila ya presentes en bodega, no otra modalidad de retiro ni permiso para omitir favoritos. La cantidad seleccionada1/10/64 no limita esa operación global explícita.
- Cambiar protección de mochila exige acceso libre o cabina estable; protección de bodega exige cabina estable. Ninguna operación permite eludir un ciclo de recuperación activo.
- No se ofrecen operaciones de carga de superficie durante tránsito/llegada/estación: esos recursos pertenecen a sus dueños y servicios existentes. No se toca un historial congelado como si fuera stock vivo.

Comandos tipados sin importación arbitraria de JSON, geometría, inventario ni estado del viaje. Índices y cantidades validados antes de consumir la autorización; generación/serial y foco/pausa/liberación impiden replay o comandos en otro contexto. La UI muestra motivos como cabin/far/ramp/full/favorite/empty. La edición de stock sólo marca dirty si realmente cambia; una negativa por permisos/cantidad no se convierte en un guardado ficticio.

## Commit en memoria y persistencia

Para una operación autorizada:

1. Comprobar permisos con la nave/pasajero reales, y reservar la siguiente época de checkpoints.
2. Copiar el snapshot COMPLETO ya restaurado, incluyendo terreno excavado y todos sus metadatos. **No generar otro mundo ni aplicar fieldLayout fresco.**
3. Aplicar el modelo de transferencia/protección a las dos existencias de la copia. Comprobar inventarios válidos16/32.
4. Actualizar proyección legacy de bolsa, serializar Native con el codec existente y validar ese registro completo. No introducir Native30 ni omitir metadatos opcionales heredados.
5. Publicar mediante un único cambio de puntero y avance de época, sin asignación/IO después del commit.

Las vistas const prestadas de mundo/metadatos/inventarios caducan al publicar una operación, igual que las del frame al publicar física. Ningún consumidor nuevo retiene referencias prestadas durante un cambio.

El frame físico no se resetea ni se actualiza con el Native de base al transferir: no teletransporte ni regalo de combustible. Checkpoints de trayectoria anteriores a un cambio de stock quedan inválidos; reset de trayectoria no reinstala inventarios antiguos. No se expone restore público de recursos arbitrarios. Un checkpoint de la época actual sigue siendo válido mientras no cambien recursos.

JourneyArchive conserva exactamente su esquema1: `nativeSurface` actualizado más frame físico. El repositorio guarda un solo registro conjunto de ambos inventarios, terreno e historial/fase existentes. El guardado mantiene expected-token, lock, staging, rename, fsync y rechazo de conflictos anteriores. Fallo antes de publicar conserva stock local y disco previo, bloquea nuevas mutaciones y exige reintentar o recuperar explícitamente. Publicación incierta sigue visible y no se vuelve a aplicar una transferencia para reintentar persistencia. Corrupción al recuperar no destruye el dueño local válido. Descartar sustituye conjuntamente todo el dueño, no sólo una de las dos bolsas.

Tránsito a estación deriva recursos del Native de base ACTUALIZADO. El historial de superficie que acompaña al viaje sigue siendo histórico: no se convierte en otro inventario utilizable. Ni el tránsito ni el guardado vuelven a copiar los recursos originales importados. No hay transacción de escritura sobre el Native externo ni sobre slots normales.

## QA y entrega

`tests/journey87_tests.cpp`: seis versionesNative24–29, terreno realmente excavado y conservación de stock incluidas pilas protegidas; cantidades, capacidad, ranura31/index32, cabina/proximidad/fase real, epochs, reset, reanudación, cinco fallos prepublicación, publicación incierta, stale-token, corrupción, descarte y transferencia real a dueño de estación. SDL/OpenGL real de lectura, selección por ratón, teclado paginado, mando virtual, protección/desprotección, retiro, mantener confirmación, foco y F5. Regresión082 sin modificar embebida; otras regresiones inmediatas elegidas por el runner.

QA de persistencia/memoria incluye i686 y ASan/UBSan64/32, CPU LSanON separado. Compilaciones seriales y parámetros GC/O0 en sanitizadores para2GiB, sin quitar aserciones. El corpus historico `reference/cargo-1.6.7/operations.gz` esta ausente y permanece NOT_RUN, sin regenerarlo. Se crea un oraculo NUEVO, separado, `reference/cargo-087-1.6.11`:24000 casos deterministas de los originales cargo.js/inventory.js/util.js1.6.11 sin editar (adaptador mundo soloTILE=16). El cuerpo de tests/cargo_tests.cpp se reutiliza intacto mediante un adaptador preciso de ruta en cargo87_oracle_tests.cpp. No se reemplaza la evidencia1.6.7 con datos de otra version ni con resultados nativos; el exporter nuevo rechaza sobrescribir el directorio y el runner coteja hashes del corpus y originales. Node es solo herramienta offline de QA, no dependencia de ejecucion del juego.

**Fuentes0.87.0; no nuevo ejecutableApp completo ni ZIP jugable087 en esta ronda enfocada.** Los arneses reales de host prueban la cadena cambiada. El último paquete jugable086 permanece intacto y NO incluye estas funciones. La próxima versión de control deberá compilar/probar de nuevo el App y empaquetar las rondas acumuladas; los binarios de QA no son entrega jugable.

## Frontera que sigue pendiente

Esta integración habilita gestión de carga, no EVA libre/minería ni nuevos recursos. Player.step aislado seguiría omitiendo daños, líquidos, recuperación, ecología y su persistencia; no se activa aquí. No modificar terreno vivo con minería parcialmente integrada, ni reimportar un Native fresco sobre excavaciones. Sin retorno estación→planeta, rutas nuevas, Native30, autosaveJourney, borrado de slots ni paridad total de arte/audio. SoftwareMesa, audio dummy y mando virtual no certifican Atom/GMA950, dispositivos físicos, DAC, FPS o ABI objetivo. Corpus históricos ausentes siguen NOT_RUN.
