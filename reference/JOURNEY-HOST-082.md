# Contrato082 — host experimental SDL/OpenGL1.4

## Integración efectiva

`src/main.cpp` incorpora sólo el include del host y una derivación explícita para opciones `--journey-*`, antes de inicializar App. Sin esas opciones se ejecuta el cuerpo histórico intacto. Su equivalencia se coteja byte a byte retirando exactamente esas dos líneas, además de regresiones SDL de controles/atlas y smokes de arranque habitual.

`JourneyHost` es consumidor real de JourneyScene081. Posee ese adaptador y dispositivosSDL, no otro Journey, inventario, token o superficie mutable. El llamador mantiene window/context/SDL lifetime; Devices se destruye antes de SDL_Quit. La entrada se despacha una sola vez por frame, con el ticket recién proyectado y dt limitado, sin retaguear eventos antiguos ni recuperar tiempo de pausa.

La activación es **opt-in y técnica**, no el reemplazo del menú/slots ni la paridad gráfica del juego. Sólo teclado/ratón/mando, sin control táctil.

## Bindings

- WASD/flechas: ejes.
- Espacio: primaria; E: contexto; ratón izquierdo/derecho sólo en mundo.
- Tab: foco del panel; Enter/espacio: elegir.
- F5: checkpoint; Escape: pausa.
- Mando normalizado por pc::Devices existente: A/primaria, X/contexto, Y/guardar, Back/panel, Start/pausa, stick izquierdo/D-pad/ejes.

El bucle interactivo obtiene niveles físicos SDL_GetKeyboardState/SDL_GetMouseState después de bombear eventos. El arnés usa eventos de teclado/ratón inyectados en SDL y llama al mismo host con `physical=false` para no fingir que SDL_PushEvent modifica el estado físico del sistema. El mando virtual sí recorre SDL_Joystick/GameController y Devices reales. Se distinguen esas coberturas de hardware físico, que sigue pendiente.

Eventos se filtran por windowID. Foco, minimización/restauración y resize revocan entrada a través de081. Los tamaños transitorios inválidos no llegan a Layout; no hay catch-up del tiempo perdido. El dispositivo también tiene que quedar neutral para confirmar el cierre, incluidos botones/ejes no usados.

## Vista y resultados

Dibujo en OpenGL fijo1.4, sin shaders/FBO/extensiones: quads de terreno retenido visible, nave/pasajero, sala/puertas/dispositivos/EVA, tránsito y panel. Sólo lee los getters const. La consulta de tiles se limita al área visible; no genera campo fresco sobre excavaciones ni crea otro mundo.

Es geometría técnica, no arte, animación, cámara o iluminación paritarios. Bitmap de interfaz existente; caracteres noASCII se representan como interrogaciones. El clipping de texto/quads se hace en coordenadas lógicas; letterbox y transformación al drawableHiDPI comparten escala con el hit-test SDL en coordenadas de ventana. Sin nuevos recursosGL ni texturas asignadas por este host.

Outcome se presenta como texto: errores, rechazos, checkpoint necesario, guardado confirmado/incierto, recuperación e importe/mineral devuelto. La fila habilitada no concede permisos de economía; el modelo sigue revalidando página, stock, precios, cercanía y cooldown.

## Cierre protegido

- Limpio/no bloqueado/durabilidad Confirmed: puede salir.
- Dirty, blocked, Unknown o Uncertain: diálogo propio, pausa la escena y exige liberar antes de confirmar.
- Selección inicial **Volver**. Guardar y salir delega en checkpoint081 y sólo sale limpio, no bloqueado y Confirmed. Un fallo mantiene dueño/revisión, diálogo y bloqueo; el confirm retenido no reintenta. Publicación incierta no equivale a guardado durable.
- Cancelar restaura la pausa anterior y mantiene cambios. Descartar y salir es explícito; no borra el archivo.
- Un diálogo de recuperación ya abierto se resuelve primero; no se apilan decisiones destructivas con un cierre.

No hay autosave al cerrar, pérdida implícita del dueño por un SDL_QUIT ordinario ni conversión de errores a Native nuevo. Esto no prueba seguridad ante crash, terminación externa o corte eléctrico.

## Entrada CLI y archivos

Crear: `--journey-create Native --journey-dir EXISTING_DIR`; reanudar: `--journey-resume EXISTING_DIR`. Mutuamente excluyentes. El repositorio debe ser explícito; creación no sobreescribe uno previo, reanudar no crea un nuevo perfil ni cae a Native. Importa sólo Native24–29 de la cadena soportada y limita la entrada a16MiB. No modifica el Native de origen.

La creación puede publicarse antes de fallar SDL/GL: el registro válido se conserva y debe reanudarse, no recrearse. `--journey-frames N` es sólo render deQA: sin simulación/guardado ni benchmark deFPS.

La vista actual de superficie no añade caminar/EVA libre, minería ni apuntado. Un Native importado debe estar cerca de la nave para el recorrido; se entrega una demo de laboratorio separada y explícita. No inventar teletransporte/órbita para suplir esa limitación. Native24 conserva su falta de enlace de sistema.

## Validación y límites

`tests/journey82_tests.cpp` recorre SDL/GL real en Xvfb/Mesa: píxeles no vacíos, GL sin error,5capturas, embarque/ascenso/tránsito/llegada/servicio/venta/guardado/reload, foco, UI deshabilitada/arrastre, resize/letterbox, mando virtual/hotplug/desconexión, cierre/cancelación/descarte/save/conflicto y no apilar diálogos. El tiempo de tránsito se espera por fase con límite, no suponiendo que68sumas de0.025 alcancen exactamente1.7 en coma flotante.

Runner `tools/check-journey82.py` compila en serie. Modos nativo/i686 incluyen App completa, regresión081, controlesSDL anteriores y atlas066, smokes de ambos arranques y rechazos CLI. Sanitizadores: harnessGL con ASan/UBSan y LSan deshabilitado por dependencias externas SDL/Mesa; modo nativo agrega081CPU con LSan habilitado. No confundirlos con cobertura completa de fugas del host gráfico. La selección terminada y resultados están en QA082, no en el número de versión.

La matriz amplia de persistencia075–081 ya ejecutada en081 no se repite por costumbre: no se cambian sus fuentes/formatos/IO/física. Se comprueban sus consumidores afectados y la integración nueva. El manifiesto de fixture072 conserva el hash histórico de main; el runner verifica todo su cuerpo antiguo intacto, no regenera el corpus ni reemplaza su autoridad con el código modificado.

Paquetei686 aparte: fuentes/assets/binario, lanzadores, demo explícita y sumas; verificación debytes/CRC y smokes desde extracción. No reemplaza binarios048 ni paquetes058/074. Sin promesas sobre Voidantiguo/musl, Atom/GMA950, rendimiento o dispositivos físicos.

Fuera de alcance082: arte final, audio nuevo, slots normales de expedición, caminar/minería/apuntado de este modo, nuevas rutas, regreso estación→planeta, Native30, autosave, crash/allocator-exhaustivo y paridad completa del juego.
