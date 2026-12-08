# Mochila/bodega con ratón PC — ronda036

## Bloque coherente

Arrastre de pilas con compromiso **al soltar**, selección con clic, botón Mover/Enter para la colocación explícita existente, previsualización de icono/cantidad sin retirar el origen, resaltado de origen/destino, división/fusión/intercambio mediante las mismas reglas de Inventory. EVA16 y bodega32 en dos páginas; pila/mitad (ceil)/una/exacta, favoritos y permisos de cabina conservados. Los botones del panel también se activan al soltar sobre el mismo botón, no al presionarlo.

Sólo PC: **mouse, teclado y mando**. Táctil y multijugador están excluidos, no pendientes. No se añaden descarte al mundo, equipo, producción, consolas, vuelo ni otros sistemas para justificar el gesto.

## Autoridad original

Fuentes1.6.7 intactas: `pack_pointer.js`, selección de `pack_ops.js`, vista previa de `inv_ui.js` e `Inventory.move` real de `inventory.js`. Hashes y corpus en `pack-pointer-1.6.7/report.json`. `tools/export_pack_pointer.cjs` ejecuta el constructor y los handlers originales con un canvas/eventos de prueba, incluido su mapeo de coordenadas con escala1.5 y desplazamiento; no replica sus decisiones en otro supuesto oráculo. Ejecuta además8000movimientos de Inventory original, con salida normalizada de fav ausente→false.

`src/pack_pointer.hpp` contiene el modelo puroPC. Las claves numéricas son adaptadores de `slot:N` y controles existentes; el0 del botón cerrar es válido. Umbral de arrastre original estrictamente>4px lógicos, hitboxes semiabiertos y primer destino coincidente. Volver al origen después de superar4px no produce un clic. Un mouseup duplicado no puede comprometer dos veces. No hay débito en mouse-down/move, ni objetos fuera del inventario esperando colocación.

`PackUI.pointerSlots` traduce los slots a índices absolutos16..31 en página2 y delega en Inventory.move, sin cambios en inventario, capacidad, favoritos ni guardado. Clic frío sólo selecciona como en el original: para tomar y colocar sin arrastrar, usar **Mover o Enter**, después elegir destino. No retirar stock al tomar. Un arrastre fallido no crea una operación pendiente nueva. No se permite reorganizar la bodega desde la superficie; depositar requiere la acción explícita existente y retirar/reorganizar cabina terrestre estable.

## Cancelación y adaptaciones nativas explícitas

- Soltar fuera del panel o sobre un control incompatible: ninguna pérdida, descarte ni operación inventada.
- Cambiar banco/página invalida el arrastre; no se arrastra entre EVA y bodega ni de página a página. Para cambiar banco usar A bodega/Retirar. La colocación con Enter sí conserva su origen entre páginas de una misma bodega, como antes.
- SDL_CaptureMouse se solicita para recibir la suelta fuera de la ventana, sin hacer fatal que la plataforma no lo admita. Si se obtuvo captura, su pérdida detectada cancela. Foco/minimizado/ventana oculta/carga/cambio modal también cancelan; al perder foco la mochila conserva su política nativa de cerrarse sin tocar stock.
- El sello nativo amplía banco/página con dimensiones ventana/drawable/viewport y época del planeta; resize/fullscreen/DPI no pueden interpretar una suelta con la geometría anterior. Eventos de otras ventanas cancelan y no se procesan como clics del juego.
- Teclado o acción de mando durante un arrastre cancelan el gesto de ratón antes de actuar: adaptación segura para mezclar entradasPC, no una afirmación de identidad con el orden de eventos web. SDL se atiende secuencialmente; no se serializan gestos ni una cola de objetos pendientes.
- La previsualización usa la geometría33×15, desplazamiento+6/−17 y límites originales. Reutiliza iconos/paleta existentes, sin atlas nuevos. El panel sigue siendo el subconjunto nativo previo, **no** se declara equivalencia integral de `inv_ui.js`.

## QA y reproducción

`node --experimental-vm-modules tools/export_pack_pointer.cjs` regenera el corpus036 sin dependenciasnpm externas. `sh tools/check-pack-pointer.sh` ejecuta el bloque036 y toda la batería focal035; para esta última restaurar los corpus históricos con WORKSPACE.md.

Pruebas del bloque:

- CPU32/64:24000eventos contra handlers originales (clic/arrastre, captura cancelada, layout ausente/cambiado, otrosIDs, botón secundario ignorado, bordes y umbral);8000movimientos contra Inventory.move real, con todas las ranuras/favoritos exactos y conservación de unidades. Casos extra NaN, clic frío, autorización de bodega y colocación explícita. 369984checks por arquitectura PASS,1406clics y1556arrastres admitidos; resultado final en `qa/targeted36.log`.
- App/SDL/GL1.4: eventos de ratón con coordenadas reales, stock intacto antes de suelta, ghost, mitad/intercambio/lleno/vacío/favoritos, botones al soltar, cancelación por teclado/resize/carga/foco, guardado observacional, permisos de superficie/cabina,32ranuras y continuidad de colocación con teclado entre páginas. 37checks y6frames por arquitectura PASS GL0. No equivale a comparación integral de paneles originales.
- Prueba real i686 con xdotool/Xvfb: captura y suelta fuera de ventana, previsualización, cantidades, intercambio y favoritos, envío explícito, páginas de bodega, foco con otra ventana y stock idéntico tras reiniciar proceso. Captura `qa/native-pack-drag-live-036.png`.
- Regresión completa focal035, sanitizadores, audio ausente, extracción y respaldo se confirman sólo con los logs/acta de cierre036. No se afirma `validate.sh` histórico completo ni FPS/compatibilidad de hardware físico por usar Mesa/Xvfb.

Formato de guardado sigue15; no se guardan Pointer/Hold/Layout/Event, no hay migración nueva garantizada. Datos originales, recursos de ejecución, generación, física y reglas de recursos intactos. Evidencia final `qa/internal-notes36.json`, `qa/closure36.json` después de respaldo y limpieza.
