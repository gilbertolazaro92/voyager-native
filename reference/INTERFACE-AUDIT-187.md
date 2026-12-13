# Interfaz — actualización187

Complementa185–186, sin reescribir auditorías ni declarar paridadglobal. Fuentes0.187.0, objetivo1.7.50 parcial.

## Bloque cubierto y límites

| Consumidor | Resultado real |
|---|---|
| App / PackUI | Marco, rejilla4×4, páginasEVA/bodega, cantidades y acciones ya seguían inv_ui. Se conservan y verifican, no se atribuye un portado desde cero. Se acotan nombre/cantidad, botones, notas y leyendas por glifos; no se modifica la nota fuente ni el inventario. Esclusa se rotula como tal. |
| App y Host / BookUI | Marco e índice de siete filas ya seguían cabinet_ui.19usosES/EN siguen exactos por ID; no se reescriben datos. AjusteUTF8 de palabras largas y nombres acotados. Mostrar una ficha no ejecuta lectura; ésta sigue en el comando previo. |
| App / recuperaciónLR | Marco376×192, icono llave original178, caja física ampliada, índice/total, guía separada de consulta, caída/anclaje reales, resumen de carga, controles originales visibles y compartidos. No se añade carta nueva ni recogida remota. |

AdaptacionesPC explícitas: el App sólo conoce un mundo local y no tiene metadatos galácticos por llave; muestra «Superficie actual / Registro nativo local», sin inventarlos. Mantiene los IDs/ordenNative históricos0..18 (vesperita18, frente al ordinalWeb3), importante para partidas, movimiento del cursor y lectura. El oráculo compara geometría de filas por ordinal visible y textos de uso por nombre estable, no afirma mismo ordenWeb. Controles de equipo/sistemas no implementados en el laboratorio no aparecen como falsos botones; se conservan las acciones disponibles y los accesos existentes. El detalleLR resume la primera pila cuando sólo hay una ficha, como el original, sin desplegar una falsa lista interactiva.

## QA y conservación

`check-classic187.py` exige literalidad186 de todos los src/tests previos salvo identidad y los tres headers de presentación. En ellos sólo permite render, helpers de ajuste y includes; protege expresamente todos los handlers/cálculos/operaciones previos, y también main.cpp, dueños, codecs, assets y entregas169. Nuevo layoutLR es sólo geometría/dibujo.

Oráculo fresco1750 ejecuta cabinet_ui/wikiUse, inv_ui, return_panel, panel_ink y return_art verificados contra inventario145:76vistas de biblioteca (19×2idiomas×índice/detalle), cuatro combinacionesLR (física/llave y una/varias), tres vistasEVA/bodega y un corpus de trazos de llave.84registros, no84recorridos jugables. Se comprueban las geometrías compatibles/los controles nativos, no botonesWeb de capacidades inexistentes. CPU comprueba también conservación, todos los usos completos, límites y palabrasUTF8 largas.

AppSDL real: medioarrastre con favorita, rechazo por mochila llena, reintento de recogida física única, Guiar/Apagar/Volver y paginación, biblioteca a bordo tras embarque real, lectura, segunda página de bodega, foco, mando virtual y640×480/960×540. Humo abre/recorre/guarda/cargaNative y compara serialización fija byte a byte. RegresiónpunteroApp histórica sin alterar aserciones,186SDL con identidad esperada adaptada sólo en scratch,177SDLHost literal (consumidor de BookUI/words). No se ejecuta la suiteCPU177 dependiente del corpus114 histórico; los usos1750 aquí se ejecutan frescos, no se finge restaurar ese golden.

## Pendiente

- App clásico: carta/consola de catálogo necesita revisión específica; controles de equipo completo/vuelo no se inventan con cambios visuales.
- Frontend: Choose/Ready/Film, Controls/Credits, Seed experimental, Slots/ConfirmNative y transferencias. No volver a marcar como pendientes completos los FullSlots/FullConfirm/Settings185 ni visor/pausa186.
- Host: módulos172–184 conservan sus alcances;177 es la regresiónHost pertinente a esta dependencia. No se atribuye reejecución de toda la matriz.
- Portal/táctil/multijugador/exploración sin modelo nativo no se simulan; fortalezas/oleadas/F0 aplazados, S0 normal incluida.
- Tras la interfaz: diagnosticar y resolver EM250<10FPS. Sin medición hardware/FPS, audio/mando físicos, i686/sanitizadores ni App clásico jugable completo acreditados187.

Cierre ligero sinZIP/Drive/jugable/limpieza; conservar respaldo183 y entregas169.
