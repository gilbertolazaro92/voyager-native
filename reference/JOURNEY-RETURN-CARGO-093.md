#093 — Mochila y bodega de la cabina de regreso

## Contrato integrado

El Journey de regreso permite enviar, retirar, enviar coincidencias y proteger/liberar pilas **desde la cabina realmente aterrizada**, sobre los inventarios vigentes del recibo de expedición. Reutiliza operaciones/cantidades1/10/64, apilado, capacidad y protección de `cargo_command.hpp`; no añade una economía ni convierte el Native histórico en stock actual.

`ReturnFlight::cargoReady()` exige tránsito concluido, fase `landed`, pasajero a bordo y sentado, nave no inmovilizada, altura≤0,05, escotilla/rampa≤0,001, piloto≥0,999, motor≤0,01 y tren≥0,999. En tránsito, órbita, encendido, frenada, descenso y contacto, se rechazan **también favoritos**, sin tocar inventarios. El encendido revoca el permiso inmediatamente. Una vista de contexto no es un permiso transferible: cada comando vuelve a consultar la geometría viva.

## Único dueño y publicación

`ReturnFlight` conserva la separación090: trayectoria física por un lado, dueño de estación ya liquidado por otro. Sus getters de mochila/bodega leen el recibo vigente, nunca `trajectory().retainedMeta()`.

El nuevo camino es privado: ReturnFlight→StationExpedition→Session. Sólo tras comprobar cabina real se pide una operación sobre la Session liquidada y su recibo. No se expone contexto inyectable, setter de recursos, segunda entrega, reinicio ni callback de commit. Se prepara una copia del frame y se reutiliza `publishResources`: live, baseline de recursos y recibo inmutable se publican mediante swaps sin asignaciones posteriores que puedan lanzar. Las asignaciones/copias ocurren antes. El origen de recursos se rebasa entero, no sólo las bolsas: no se revive mineral consumido, pago o equipo al recargar.

**No cambia el formato.** Sigue Journey2 para Return, Journey1 para las fases anteriores y los esquemas internos existentes. Guardar valida y escribe el mismo registro conjunto. Se mantiene el control de revisión, bloqueo/reintento de disco y staging de recuperación existentes; no es una transacción entre varios ficheros.

La geometría conserva terreno restaurado, excavaciones y ancla Native histórica. No se aplica un layout nuevo ni se reescribe ese Native para actualizar bolsas. El combustible físico sigue siendo el de la trayectoria, no una copia nueva del combustible histórico de salida.

## Consumidores reales

Journey y Controller despachan estas operaciones a ReturnFlight; el Controller conserva dirty, rechazo con disco bloqueado y vallado de comandos. El panel ofrece «Mochila / bodega de cabina...» al aterrizar. Tab/Back lleva al panel; ratón/teclado/mando siguen usando los controles de carga existentes. La selección inicial es cerrar, nunca transferir. El modal detiene pasos del mundo. Al cerrar vuelve el panel; salir al mundo permite encender motores, lo que deshabilita de nuevo la carga. La ayuda de vuelo refleja el acceso de cabina. Sin controles táctiles.

## Verificación093

- CPU64 e i686:56 comprobaciones por modo; mismas56 bajo ASan/UBSan/LSan64. Tránsito/órbita/fases de descenso deniegan, aterrizaje real habilita, encendido revoca, inválidos/favoritos, conservación, aislamiento del Native, recursos/equipo, roundtrip exacto Journey2, Controller/dirty, fallo antes de rename/reintento, carga corrupta sin reemplazo.
- ASan/UBSan/LSan32:43 comprobaciones de dueño con una sola decodificación; no repetición del grafo largo de IO32san090/091. Sus timeouts anteriores siguen incompletos.
- SDL/OpenGL1.4 real64 y sanitizado64:192 comprobaciones por modo; ratón, teclado y mando virtual, cantidades, favoritos, foco, confirmación mantenida, modal sin pasos, F5/autosave/reanudación exacta y revocación al encender. LSanCPU activado; LSanSDL desactivado por bibliotecas externas.
- Regresión inmediata de estación una vez en arquitectura principal:189CPU y521SDL, sin alterar tests históricos. No batería histórica global ni reconstrucciónApp/juego: el usuario compila en Debian13.
- Un supuesto equivocado del test inicial (pila libre10) se corrigió usando la partida original real: sólo7termoxitas protegidas, y bolsas históricas distintas. No se regeneró ni enriqueció la partida. Tres compilaciones paralelas agotaron240s sin llegar a ejecutar tests; se conservaron diagnósticos y se repitieron **secuencialmente**, todosPASS. No atribuirlo a un fallo funcional ni prometer aceleración.

## Límites

No habilita EVA libre, minería Journey, servicios de estación desde el planeta, nueva ruta al astillero, saltos, reset ni Native30. El dueño retenido de estación no se reabre: sólo mantiene los recursos de Return. No se certifica agotamiento de asignador, corte eléctrico exhaustivo, hardware objetivo, ABI, FPS ni mandos físicos. Último paquete jugable086 no incluye087–093. Es una ronda de fuentes e integración probada, no un ejecutable nuevo.
