# Carga del astillero — contrato 088

Fuentes0.88.0. Amplía el consumidor087 de inventarios al dueño real de estación, activo o en espera. No habilita EVA libre en superficie ni nuevas rutas.

## Autoridad y publicación

- `WorkshopVisit` deriva Context de Visit/MooredShip original1.6.11: `aboard()` y `shipPhase()`, D0, coordenadas de cubierta sin envoltura, pie real de la nave. No recibe un permiso ni geometría del llamador.
- La política inmutable `cargo.hpp` sigue siendo autoridad de transferencia. Vocabulario tipado común en `cargo_command.hpp`; SurfaceFlight conserva su chequeo adicional de recuperación y sus permisos propios.
- Hold/capture/berth/release del astillero tienen enlace cabin según el original; exit/board no tienen enlace; walk sólo permite depositar dentro del radio en D0. Otro nodo nunca habilita relay. Proteger mochila no requiere estar cerca; proteger bodega requiere cabin. No confundir estas reglas con seated() de superficie.
- El servicio abierto rechaza cambios de carga (`service`) y deshabilita abrir inventario desde ese panel. Cerrar servicio antes de abrir carga; evita dos consumidores UI simultáneos.
- Session prepara copia completa de su Frame y de su origen. Sólo publica tras validar ambos inventarios y reservar los objetos necesarios. Incrementa época para invalidar checkpoints anteriores; actualiza TODOS los recursos del origen (bolsas, pagos, mejoras, herramienta y vitales) para que reset no mezcle pagos anteriores con objetos nuevos, sin cambiar las condiciones físicas exigidas por el esquema071.
- En espera StationExpedition conserva Session sellada: no la reabre ni acepta otra salida. Reserva el recibo derivado actualizado ANTES de intercambiar Session/frame/origen/recibo. No hay inventario JSON adicional; el recibo sigue derivándose del mismo Session al decodificar.
- Al salir y volver a entrar se usan los recursos vigentes del astillero. Native/superficie orbital retenida sigue siendo historia, nunca semilla de recursos nuevos.

## Consumidor real

Journey despacha lectura, motivo y cambio al dueño de la fase Flight/Station. Rechaza Transit/Arrival. Controller mantiene tipado, cantidades1/10/64, generaciones, liberación, replay fence, dirty y bloqueo de almacenamiento. Panel y Scene reutilizan el modal real16/32, filas seleccionables, favoritos, coincidencias, navegación y foco. No nuevo inventario ni carga arbitraria desde UI.

## Persistencia y límites

No cambia Native1–29, Session071, Station076 ni Journey078. Save conjunto existente retiene ambas bolsas, créditos/servicios y dueño actual. No atomicidad entre Native externo y Journey: el externo no se escribe. Referencias prestadas expiran al publicar.

QA088: arnés mínimo CPU antes de regresión; foco en conservación, permisos de etapas/nodos, servicio que gasta stock retirado, salida/reentrada, rollback, corrupción y fallos IO. SDL/OpenGL1.4 real para teclado/ratón/mando virtual. Regresión087+082 una vez en arquitectura principal; i686 y sanitizadores enfocados en la frontera nueva, no repetir la ruta histórica en cuatro variantes. Véase `qa/final88.json` para lo efectivamente completado, no inferir PASS de esta especificación.

Último paquete jugable086 no incluye087/088; no se entrega un App nuevo por esta ronda de fuentes. Sin certificación de hardware Atom/GMA950, periféricos físicos, FPS o ABI objetivo. Sin Native30/autosaveJourney/retorno estación-planeta/EVA libre Journey/daños-líquidos conjuntos.
