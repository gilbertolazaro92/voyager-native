# Voyager: Alfa 3 · Chat de la expedición

**1.0.0-alpha.3 · Guía de vuelo ES / EN**

Envía el **XDC una sola vez en un mensaje nuevo** de un chat webxdc. Cada piloto abre ese mismo mensaje y entra en **Multijugador**. Pueden estar en cubiertas distintas, en diferentes estrellas o entrar en días distintos: **hay una conversación para esa expedición**, no una por sala. No se envía el texto al chat nativo de Delta Chat. Otro adjunto tiene su propia expedición e historial. Individual no tiene botón de chat ni publica presencia.

## Leer y escribir

1. Pulsa **Chat** en el juego o **J** en teclado. Con mando: **Pausa → Chat** o mantén **LB** y pulsa **RB**. Abrir el panel pausa solo tu simulación: EVA, Alondra y el avance de tu cruce se quedan en su punto. Los demás siguen jugando y el mensajero puede seguir intercambiando cambios.
2. Escribe y pulsa **Enviar**. Con teclado, **Enter** envía y **Mayús+Enter** permite un salto de línea. En táctil, toca el campo para escribir. Con mando, enfoca el campo y pulsa **A**: aparece una botonera de letras; la cruceta elige, **A** escribe, **X** añade espacio, **Y** borra, **LB** cambia mayúsculas y **Start** envía. **B** vuelve desde las letras al panel. En la conversación, **LB/RB** desplazan el historial con mando.
3. **Volver**, **Esc** o **B** en el panel te devuelve al juego. No se consume otro salto ni se reinicia la maniobra. El texto que aún no has enviado no sale del dispositivo. Un borrador sin enviar no es un mensaje pendiente: no cuentes con recuperarlo tras cerrar la app.

**El contador** corresponde a todos los mensajes ajenos que no has abierto, incluidos los anteriores a tu primera entrada. Abrir el panel los marca como leídos **para ti**; las otras personas no reciben un acuse de lectura. Tus envíos nunca aumentan tu contador. **Ver mensajes anteriores** amplía la lista en pantalla sin borrar ni volver a contar el historial.

| En tu panel | Qué significa |
|---|---|
| **Pendiente** | El mensaje se ha guardado en tu dispositivo con un identificador. El juego reintenta el envío mientras tienes abierta la expedición. Puedes cerrar y volver al mismo adjunto: se reutiliza ese identificador. |
| **Anotado** | El mensaje ya figura en el historial que te devuelve el mensajero. No confirma que otro dispositivo lo haya recibido o que otra persona lo haya leído. |
| **Sin directo · chat por historial** | No hay canal en vivo para las señales de los pilotos. El texto y sus pendientes siguen funcionando por separado. |
| **No se ha podido guardar el envío** | No se ha aceptado ni enviado ese mensaje. El texto queda en el campo; libera espacio o copia el borrador antes de salir. Si un texto no cabe en una actualización del mensajero, el panel lo indica y conserva lo escrito. |

## Señales de los pilotos

Son **avisos breves del juego**, no entradas de la conversación ni notificaciones del sistema. Sólo aparecen con canal en directo, en tu expedición abierta. No se cuenta a personas presentes en el chat de Delta Chat pero ausentes del juego.

- **«Mar se ha conectado»**: empiezas a recibir presencia en vivo de Mar en esta expedición. Cambiar de cuerpo, de sala o de estrella no repite el aviso.
- **«Mar está chateando»**: Mar abrió el panel y su piloto está en pausa. Se anuncia al grupo una vez y se indica junto a su piloto cuando lo ves, y en el panel de quienes tengan directo. Al cerrar el chat desaparece el estado. No se comparte cada pulsación ni el contenido de su borrador.
- **«Mar se ha desconectado»**: has recibido su despedida al salir de la expedición. Poner el juego en segundo plano o perder el dibujo del avatar **no** es una salida confirmada.
- **«Mar ha perdido el enlace»**: llevas **60 segundos** sin señal de esa piloto a la que ya observabas. **«Mar ha recuperado el enlace»** indica que vuelve su señal. Si tu propio cliente no ofrece directo, no se fabrican avisos a partir de mensajes antiguos.

[Envío pendiente](capturas/radio3/01-envio-pendiente.png) · [Conversación de Mar e Iria](capturas/radio3/02-chat-de-la-expedicion.png) · [Aviso real del juego al perder señal](capturas/radio3/03-perdida-de-enlace.png) · [Chat sin directo en inglés](capturas/radio3/04-sin-directo-en.png)

## English · Expedition chat

All pilots open **the same XDC message**. In Multiplayer, tap **Chat**, press **J**, or hold **LB** and press **RB** on a controller. Only your pilot pauses while you read or compose. Use **Send / Enter** to post; **Back / Esc** returns to play. On a controller, focus the text field and press **A** for the letter grid.

The badge counts **all** unread messages from others, including earlier history on your first visit. Opening the panel marks them read on this device. **Pending** survives a close and retries with the same ID. **Logged** is not a delivery or read receipt. Group text works without live presence. With the live channel, pilots see brief connection notices and **is chatting** status, not drafts. Losing a signal for 60 seconds is reported separately from leaving. Presence notices never become chat history.

## Repetir la prueba en un chat real

Dos cuentas, dos dispositivos y el **mismo adjunto**. No hace falta compartir direcciones ni datos privados para registrar el resultado.

- [ ] Abrir en ambos, pulsar Chat sólo en uno, escribir **sin enviar** y comprobar que el otro ve el estado pero no el borrador. Cambiar de sala en el segundo mientras el primero sigue en pausa.
- [ ] Usar un mensaje reconocible. Desconectar la red del emisor, enviar, cerrar y volver. Recuperar red y comprobar una única copia **en el receptor**, no sólo «Anotado» en origen. Algunos clientes aceptan el mensaje en un historial local incluso sin red.
- [ ] Entrar tarde: los textos anteriores cuentan como no leídos; al abrir y volver el contador no se repite. Los avisos de presencia antiguos no aparecen.
- [ ] Comparar **Salir de la expedición** con poner la app en segundo plano, esperar un minuto y volver. Si el cliente no ofrece el canal en vivo, comprobar texto y contador sin atribuir entradas o salidas.

**Entorno de las pruebas automáticas:** XDC en Chromium y WebKit independientes, transporte webxdc simulado, sin dos teléfonos reales. [Acta técnica y reproducción](PRUEBAS-ALFA-3.md). El vuelo, la minería común y las votaciones conservan las reglas de [Travesía compartida](TRAVESIA-COMPARTIDA.md).
