# Acta · Voyager 1.0.0-alpha.3

**Juego bajo prueba:** `voyager-1.0.0-alpha.3.xdc`, SHA-256 `b46a770e04a2e0b0aaf53ecaa5bf4925091067fb4d46beff126b5cc01b0064a7`. En cada ensayo se extrajo **el HTML del XDC indicado**. Chromium 159.0.8154.6 y WebKit 27.2, perfiles separados, transporte webxdc controlado por el arnés. No es una certificación entre dos instalaciones reales de Delta Chat.

## Conversación y señales

| Ensayo | Resultado |
|---|---|
| Mensajero acepta tarde | Mar pulsó Enviar con el enlace de historial rechazando escrituras. El mensaje quedó pendiente y reapareció con el **mismo ID** al abrir otra vez. Dos ecos en cada perfil produjeron **una sola copia**, un no leído para Iria y cero para Mar. Si ni siquiera se podía guardar localmente, no se envió nada y el texto quedó en el campo. |
| Piloto en pausa | En pleno salto G00 → G01, el progreso de Mar (**0,200 s**), el combustible (**100**) y la carga del RI-01 (**40**) no cambiaron al escribir o mantener una tecla. Iria entró en otra sala. Al cerrar el chat, Mar terminó el mismo salto con 40 de carga. Desde **G01** envió otro mensaje que Iria leyó en **G00**. |
| Actividad en vivo | Sobre EVA en D0 se dibujó el indicativo con «chateando». En la otra vista aparecieron el aviso y el estado en el panel. El borrador no apareció en la conversación remota. Ni entrar en H0 ni viajar a otra estrella anunciaron una desconexión. |
| Fondo y salida | Poner la WebView en segundo plano no generó «se ha desconectado». Con el reloj de recepción adelantado, antes del umbral no hubo pérdida; pasados **60 s**, exactamente un aviso. Al volver: «ha recuperado el enlace». Salir al menú: una despedida confirmada. Paquetes duplicados o atrasados del enlace anterior no reactivaron al piloto. **Ninguno de estos avisos se convirtió en un mensaje duradero.** |
| Historial y lectura privada | Leo llegó sin directo, con cuatro mensajes anteriores entregados fuera de orden, uno duplicado y otro de distinta expedición. Vio **4** no leídos y después **0**; Iria, que ya los había abierto, siguió en cero tras recargar. Con el mando y la interfaz inglesa, Leo compuso y envió texto. Se probaron **60** mensajes consultables y la carga de anteriores; un lote de 55 nuevos contó 55, no cada eco repetido. |
| Transporte compartido | Con el límite del mensajero fijado a un envío cada **1.600 ms**, hubo un hueco para un rumbo, otro para una excavación y otro para un mensaje, en tres intervalos. Una cola de chat más larga no bloqueó la geometría ni el Atlas. |

## Qué viaja y qué no

- `voyager.group-chat.v1`: identificador de expedición, semilla, identificador inmutable de mensaje, autor, nombre, orden lógico y texto. Una respuesta sigue al mensaje que su emisor ya había leído; dos envíos contemporáneos tienen un orden de presentación estable sin confiar en la hora de los teléfonos. El texto se dibuja como texto, no como HTML ni como instrucciones.
- Cada piloto guarda por separado qué mensajes abrió y cuáles siguen pendientes. Antes del primer envío se tiene que poder escribir el mensaje completo; el eco en el historial confirma el ID. No hay recibos de lectura públicos, marca de tiempo inventada, retransmisión de borradores ni importación de chats mediante las ranuras de Individual.
- La presencia de todos los participantes se observa a través de la radio de la expedición, no de la lista de avatares de la sala. Sólo las réplicas situadas en el lugar correcto se dibujan. El plazo de 60 s no es el plazo de expiración del dibujo ni se aplica cuando el propio cliente no tiene canal activo.

## Regresión y repetición

**460 comprobaciones de lógica** (`npm test`) más las pruebas de los WebViews. Se repitieron las dos autorías del viaje desde D0, la compra personal, el salto pausado, los 20 huecos pendientes y la galería transitable. Pasaron la toma sin bloqueo, caída protegida, los votos en dos rondas, devolución al ausente, visita al umbral, orígenes concurrentes, muelle sin creador y modo sin directo. Se ensayó el intercambio de tres partidas de **Individual alpha.2 → alpha.3**, la vuelta al cliente anterior, **216** comprobaciones de dibujo por motor en ES/EN y las tres visitas preparadas de la serie pre-1.0. Sin excepciones de página ni solicitudes externas inesperadas en las suites multijugador.

```sh
python3 make.py
npm run check && npm test
python3 test/radio_web.py --xdc voyager.xdc
python3 test/travesia_web.py --xdc voyager.xdc
python3 test/muelle_compartido_web.py --xdc voyager.xdc
python3 test/partidas_web.py --base /ruta/voyager-1.0.0-alpha.2.xdc
python3 test/ajuste_web.py
python3 test/visitas_ajuste_web.py
python3 scripts/release.py /ruta/fuera/del/proyecto
```

La prueba de radio usa dos motores, tres identidades y almacenamiento nativo de sus perfiles. Algunas condiciones se preparan (precio/equipo de vuelo, mapa, cuota, duración del silencio y entrega de los paquetes). El panel, la pausa, la escritura, los reintentos, las señales y el vuelo son los de la aplicación. El ZIP editable permite reconstruir XDC y ZIP byte por byte con las mismas herramientas. La [guía para dos dispositivos](RADIO-ALFA-3.md#repetir-la-prueba-en-un-chat-real) distingue lo comprobado en navegador de la entrega del mensajero físico.
