# RI-01 dentro del dueño real de estación — contrato089

## Unidad integrada

Completa compra física existente→pila mochila→instalación desde cabina→tarjeta sistemas→recarga→reserva→guardado/salida/reentrada. Reutiliza reactor.hpp original1.6.11, no reemplaza sus algoritmos ni crea otro inventario. No habilita navegación, saltos ni retorno al planeta.

## Autoridad y límites

WorkshopVisit deriva reactor::Cabin de Visit.aboard/shipPhase, nunca de un catálogo, distancia o booleano de UI. Opening/closing/boarding/disembark no autorizan; hold/capture/berth/release del astillero conservan la semántica MooredShip original. Sólo la fase Station tiene comandos nuevos; Flight/Transit/Arrival los rechazan, sin cambiar codecs Native.

Instalar requiere índice real EVA0–15 con RI-01 libre. Consume exactamente1, instalado=true y carga0, sin regalo de reserva. Núcleo protegido, vacío, otro item, instalado duplicado o servicio abierto rechazan sin mutar. La pila seleccionada desde bodega no instala: retirar primero a mochila.

Sistemas abre sólo desde la cabina de este dueño y sin servicio abierto. Recharge exige tarjeta systems/reactor y cabina; usa sólo termoxita libre EVA, una unidad por punto, hasta100. No consume favoritos ni bodega. Core/cargo/eva/cuenta/almacenes no se separan. Cinco bandas de20 son lectura de reserva, NO permiso de salto.

La compra conserva precio30IO+20CR, duplicados y disponibilidad reales; UI muestra precio/motivo desde coreQuote. Los tests ganan20CR reciclando20scrap en tienda física, pagan30iolitas y compran una sola pieza; no inyectan saldo en el dueño Journey.

## Publicación y persistencia

Session publica copia Frame+base completa de recursos y, en espera, recibo derivado del mismo Session sellado. El helper privado de publicación se comparte con cargo088 para impedir divergencia de reglas de reset/epochs. Reserva objetos antes delswap; incrementa epoch sólo por recursos cambiados. No se reabre Session sellada ni se expone setter/snapshot mutable.

Instalación y recarga revocan checkpoints anteriores y actualizan origen de recursos completo conservando pose071. Reset no restaura núcleo/mineral consumido. Tarjeta modal es efímera y no se serializa, como servicios existentes; guardar conserva el recurso, reanudar cierra permisos y exige nueva liberación.

Una tarjeta abierta bloquea reatraque/cambio de fase incluso tras guardar: el controlador comprueba el dueño original ANTES de que el staging por codec cierre modales. Guardado conjunto usa formatos Session071/Station076/Journey078 intactos. Native externo/superficie histórica no se reescriben.

## Consumidor real y QA

JourneyController añade acciones tipadas, límites de índice, generación/serial, fence, dirty y bloqueo por IO. JourneyPanel ofrece instalar sólo para RI-01 seleccionado en mochila, tarjeta systems con carga/bandas/motivo y recarga cotizada. Scene dirige teclado/ratón/mando almodal, Tab cierra por comando tipado. Host enmascara hitboxAUDIO cubierto y muestra feedbackRI-01; no cambia motor de audio.

Arnés mínimo nuevo primero. Matriz enfocada CPU64/i686/sanitizadores64/32+LSan, SDL64/i686/sanitizadores64; SDLsan32 no ejecutado. Regresiones inmediatas088CPU+SDL y principal087+082 una vez native; oráculo067 fijado del original1.6.11 no regenerado. Corrupción/replay/fallosIO/publicaciónincierta/staletoken/consumo/protegidos/reset/salida/reentrada. Resultados efectivamente terminados en qa/final89.json, no inferir PASS sólo de este contrato.

## Limpieza y entregables

Limpieza previa: qa/workspace-cleanup89.json. Sólo manifiestos de limpieza duplicados exactamente en recibos finales de rondas cerradas/verificadas, y cachéPython. Todos1948archivos frozen088 intactos; no originales/pruebas/partidas/BMP066 ni22entregas protegidas borrados. No podaDrive.

Fuentes0.89.0, no ejecutable nuevo. Último jugable086 excluye087/088/089. Sin EVA libre Journey/Native30/autosave/retornoestación-planeta, nuevo motor, certificaciónhardware/FPS/ABI. Mantener49/100 sin inflarporpanel/pruebas.
