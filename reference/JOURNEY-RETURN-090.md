# 090 — Regreso local de estación al planeta de origen

## Recorrido conectado

Journey → Controller/Transaction → panel/escena/host SDL → vuelo físico Ship1.6.11 sobre el terreno ya restaurado → guardado/reanudación conjuntos. Sólo después de aceptar una salida física de la estación, con combustible positivo y sin modal abierto, aparece **Regresar al planeta de origen**. Exige checkpoint previo como las otras fronteras de fase.

El tránsito local dura 1,7 s de simulación, igual que la ida; no consume ni regenera recursos durante ese intervalo. No es un salto ni una nueva ruta: sólo regresa al cuerpo ligado de la superficie retenida, en su órbita original. Después, controles de vuelo existentes y primaria aterrizan mediante braking/descent/flare/touchdown/landed. No se altera Ship1.6.11 ni se añade un coste inventado al tránsito. La recarga de combustible durante vuelo alto inactivo y estancia en suelo sigue siendo la del modelo original, distinta de la reserva RI-01.

## Autoridad y publicación

- `ReturnFlight` es un dueño separado dentro de Journey. No se convierte una Session extendida en el antiguo SurfaceFlight base.
- El paquete de salida aceptado conserva **mochila, bodega, favoritos, créditos, mejoras, liners, herramienta y capacidad, salud, escudo, demora de escudo, combustible de jet, reactor, almacenes y progreso** vigentes. No se reconstruyen desde Native ni se redistribuyen pilas.
- La trayectoria sólo posee geometría física, pasajero cautivo y combustible de nave vivo. El combustible que arranca el regreso es el del recibo vigente; a partir de ahí manda el frame físico. El combustible del recibo queda como dato de salida, nunca se aplica de nuevo.
- La geometría se clona de la superficie/órbita histórica validada. Sus metadatos e inventarios Native son historia, **no recursos gastables**. No se aplica fieldLayout nuevo sobre excavaciones, no se cambia el anchor ShipX de los codecs Native.
- El propietario no expone setters de recursos, reset, restore de checkpoints, desembarque ni mutación de su antiguo Session. Tampoco habilita transferencias de carga, sistemas RI-01 o servicios durante el regreso. El HUD sí lee los recursos vigentes. EVA libre/minería y continuar viajes desde este nuevo estado quedan fuera de 090.
- Construcción y validación completas antes de consumir la estación. La transacción clona, publica un único fichero y sólo después intercambia el dueño vivo. Antes de clonar se comprueba también el modal del propietario ORIGINAL, porque los codecs cierran modales efímeros. Fallo anterior al rename conserva dueño/fichero anteriores; fsync de directorio incierto conserva la publicación completa y permite confirmarla.

## Persistencia

Se mantiene el sobre experimental separado de Native24–29. Las fases existentes **siguen escribiendo exactamente Journey1**. La nueva fase escribe **VY-JOURNEY-2**, versión JSON2 y fase `return`: salida de estación completa, frame físico y elapsed local. La superficie no se duplica en el frame. Cabecera/versión/fase coherentes, CRC, longitud, esquema cerrado y límite conjunto12 MiB. El lector nuevo lee Journey1 y Journey2; el lector anterior no puede leer el regreso2. No se reescriben partidas históricas de forma automática ni se declara Native30.

El lector valida fase de cabina cerrada, geometría/combustible acotados, posición/altitud, pasajero a bordo y combustible de jet conforme al equipamiento actual, incluida capacidad aumentada. Un tránsito aún no terminado exige el frame inicial de salida exacto. El estado no prueba cronología histórica frente a un editor que reconstruya un fichero válido: no es un mecanismo antitrampas.

## Alcance de QA y entrega

Pruebas nuevas CPU: ruta de servicios real, RI-01 comprado/instalado/recargado64, mejoras de herramienta y tanque, liner y créditos restantes; Native25–29 con una excavación adicional; continuación exacta tras carga; cabina/reset/carga no autorizados; corrupción/versiones/tamaño; fallos IO, publicación incierta, escritor obsoleto y recuperación. SDL/OpenGL real: ratón publica regreso; foco/pausa; mando virtual inicia aterrizaje sin repetir primaria mantenida; teclado guarda; capturas tránsito/órbita/suelo y recursos HUD. Ver resultados definitivos en qa/final90.json.

Ronda de fuentes con arnés SDL integrado y compilación sintáctica App, no paquete jugable nuevo. Último jugable0.86.0 no incorpora087–090. No certificación Atom/GMA950, FPS, ABI objetivo, entrada física o DAC. No EVA libre/minería Journey, daño ambiental conjunto, navegación interestelar, autosave Journey ni Native30.
