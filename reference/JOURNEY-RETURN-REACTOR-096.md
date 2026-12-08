# 096 — RI-01 del dueño actual en la cabina de regreso

## Objetivo y dependencia integrada

Cerrar el hueco funcional entre el reactor/economía de estación089 y la cabina de regreso090/093: una pieza comprada puede regresar sin instalar; la misma expedición debe poder instalarla y recargar con su material **actual**, no con las bolsas del Native histórico usado para reconstruir geometría. Es una operación real de equipo/recursos y continuidad del dueño existente; no otro modelo aislado, ni el dueño EVA completo.

## Autoridad y acceso

- ReturnFlight exige llegada completada, sin tránsito repetido, nave realmente `landed`, pasajero sentado y a bordo, altura <=0,05, rampa/escotilla cerradas, piloto >=0,999, motores <=0,01 y tren >=0,999. Órbita, maniobras, encendido y tránsito no conceden permiso.
- El permiso se deriva de la física viva cada vez. No se acepta pose/contexto/stock del llamador ni un catálogo consultivo como presencia física.
- Instalación desde la pila seleccionada de la mochila16. Una pieza RI-01 no protegida se consume una vez y la reserva instalada empieza en0.
- Recarga desde el panel de sistemas: una termoxita libre de mochila equivale a una unidad de reserva, hasta100. No consume favoritos ni bodega32; retirar de bodega requiere la acción explícita existente de carga.
- La apertura de sistemas excluye carga/instalación y congela reloj, motores y recursos; no permite encendido/EVA a través del panel. Se revalida incluso al invocar directamente dueño/Controller.

## Frontera transaccional

`Journey` despacha las mismas operaciones tipadas a estación o regreso. `ReturnFlight` valida su cabina actual; sólo su `StationExpedition` privado puede solicitar a la Session ya liquidada una modificación de reactor de regreso.

La Session copia únicamente recursos vigentes para el cálculo, llama a la mecánica reactor1.6.11 existente, prepara un Frame candidato y utiliza `publishResources`: **live + origen de recursos + recibo retenido inmutable** se preparan antes de intercambiarlos sin lanzamiento. Se rebasa todo el equipo/material, no sólo la mochila, para no resucitar el pago por reset/reentrada. No se reabre una Session liquidada ni se entrega un setter de recursos.

La geometría y el Native histórico siguen siendo historia congelada: inventarios/anchor/terreno excavado no se reescriben, ni se aplica fieldLayout nuevo. La física/combustible siguen con su dueño anterior; esta operación no regala combustible ni copia su valor histórico al relanzar.

## Persistencia y escena

Se conserva **Journey2** para regreso, Journey1 para estación y Journey3 para tránsito repetido. No hay nuevo campo/esquema, migración implícita ni Native30 parcial. El guardado existente incluye los recursos cambiados de Session; abrir el panel es estado efímero y no reaparece al reanudar. Un fallo previo a publicación conserva el fichero anterior y el dueño actual cambiado para reintentar; un archivo corrupto no reemplaza una partida válida.

El panel de regreso ofrece Sistemas y, en la mochila, Instalar RI-01. HUD/reserva/bandas se leen del mismo recibo actual. Se reutilizan controles PC, foco, pausa, selección y barreras de generación/serial existentes; Tab cierra sistemas sin pasar una acción al mundo. La cobertura del panel bloquea el hotspot de audio superior. No hay controles táctiles.

## Aceptación y QA por riesgo

- Compra real → salida física → regreso → aterrizaje → instalar vacío → cargar60 → retirar64 de bodega → cargar sólo40 → relanzar y volver a la estación con reserva100/pagos conservados.
- Rechazos exactos sin mutación: fases incorrectas, índices/pieza equivocados, favoritos, falta de panel o instalación, capacidad llena, comando repetido y almacenamiento bloqueado.
- Comprobar ausencia de paso de mundo/fuel/reloj/input a través del panel; guardado/reanudación exactos, fallo IO/reintento y corrupción sin perder dueño válido.
- CPU principal y regresiones inmediatas089/093; corpus independiente original067 conservado, sin regenerar. i686 y ASan/UBSan/LSan64 acotados a los recursos cambiados. SDL/OpenGL1.4 real con teclado/ratón/mando virtual y ASan/UBSan64; LSan desactivado sólo en SDL por asignaciones globales de Mesa/Xlib.

Resultados efectivos y límites ejecutados: `ESTADO-PORT-096.md`, `qa/final96.json` y `qa/validation-records96.json`.

## Fuera de alcance

No se habilitan saltos, navegación estelar, EVA/minería/daños/líquidos/ecología de regreso, reset de regreso, Native30, generación nueva de terreno ni compilación jugable por rutina. Sistemas en vuelo inicial conserva el alcance anterior. No paridad global/hardware/FPS/ABI por estas pruebas. Últimos jugables: x86_64=093 e i686=086; ninguno incluye094–096.
