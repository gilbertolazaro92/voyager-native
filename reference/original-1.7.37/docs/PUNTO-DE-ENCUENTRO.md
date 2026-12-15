# Punto de encuentro · 1.0.0-alpha.1

**Una expedición por adjunto, un piloto por cuenta del chat.** Esta es la primera alfa de la serie 1.0: la estación es jugable; las naves del multijugador todavía no salen hacia planetas. **Individual** sigue siendo el juego completo.

## Cómo reunirse

1. **Una persona envía el archivo `.xdc` una sola vez a un grupo de un mensajero compatible.** Todos abren ese mismo mensaje. Dos envíos del mismo archivo son dos instancias diferentes; el nombre del grupo o una semilla copiada no son una sala.
2. En **Multijugador**, uno de los participantes escribe un entero entre `0` y `4294967295` o pulsa **Sortear**, y elige **Confirmar semilla**. No tiene que ser quien envió el archivo. Se espera el eco del mensajero antes de permitir la entrada: pulsar el botón no equivale a haber entregado la ficha.
3. Los demás esperan la ficha con el nombre de la estación, el creador y la semilla. **Unirse al muelle** abre por primera vez **G00 / S0 / D0**, a pie. Si alguien no recibe la ficha, una persona que sí la tiene puede pulsar **Reenviar ficha** desde el mismo adjunto; no se necesitan las ranuras ni el dispositivo del creador.
4. Acércate al otro piloto o cruza una puerta con **E / X del mando / B táctil**. En la misma sala se ve su EVA con su nombre del chat; en otra sala no se dibuja a través de las paredes. El indicador **En sala** incluye a tu propio piloto. «Esperando señal» no es una lista garantizada de miembros del grupo.
5. **Pausa → Salir de la expedición** conserva tu posición y progreso de estación en ese dispositivo. Vuelve por **Multijugador → Unirse al muelle**: reapareces en la sala donde estabas, no necesariamente en D0. No escribe en las ranuras individuales. Si el dispositivo no permite guardar, aparece **Sin guardar**. No se transfieren guardados privados al chat.

![La ficha confirmada, en el WebView táctil de prueba: la semilla 123456789 da COBRE-29.](capturas/encuentro/01-ficha-de-embarque.png)

![Dos pilotos en el mismo muelle: el indicativo sobre EVA identifica al compañero.](capturas/encuentro/02-dos-pilotos-en-D0.png)

### Si dos personas crean al mismo tiempo

No hay sorteo ni prioridad por reloj o por remitente. Si se reciben dos propuestas, se guarda la posición de quien ya estaba dentro y se vuelve al terminal. **Sólo los proponentes** tienen botones de voto activos. Cada uno elige una ficha; hasta que todos señalen la misma, nadie puede entrar en ese dispositivo. Se puede corregir el voto. Si aparece otra propuesta concurrente, el nuevo conjunto requiere un acuerdo de sus proponentes. Un dispositivo que aún no ha recibido las otras propuestas no puede conocer esa disputa de antemano.

Si tu propuesta aún no ha vuelto del mensajero, puedes **reenviar la misma** aunque ya se vea una propuesta ajena. Si llega un voto antes de todas sus fichas, el terminal indica **Faltan propuestas**: espera o pide que otra persona pulse **Reenviar ficha**. También se pueden reenviar las propuestas conocidas durante una disputa; reenviarlas no es votar.

Después del acuerdo, **Unirse** entra únicamente en la expedición elegida. No se traslada a un piloto de una semilla a otra, ni se sobrescribe su regreso anterior. El creador no hospeda el mundo: cuando no hay disputa no hace falta que permanezca conectado.

![Acuerdo de origen entre dos proponentes: se cuentan votos, no segundos.](capturas/encuentro/03-acuerdo-de-origen.png)

### Si no aparece otro piloto

- Abrid **el mismo mensaje** y comprobad que estáis en la **misma sala**. La estación, la semilla y la sala deben coincidir.
- **Sin directo** significa que se puede jugar en la estación pero no ver el movimiento de otros. No se sustituyen sus movimientos por mensajes persistentes ni por personajes simulados. Cuando una conexión en vivo deja de enviar, el último avatar caduca. Una pausa local no congela al grupo.
- Fuera de un mensajero con la API webxdc no se crea una expedición ficticia. El visor de desarrollo sin puente deja **Individual** disponible. Para jugar en grupo usa el XDC, no un archivo HTML suelto.

## English · Quick start

Send the XDC **once** to the group. Everyone opens that **same attachment** and selects **Multiplayer**. Any member can enter or roll the shared seed and confirm it. After the messenger returns the record, choose **Join the dock**. First-time pilots start on foot in **G00/S0/D0**, each with their own docked Alondra. Meet in the same room to see each other’s callsigns. Returning on the same device restores your last deck position; single-player slots stay separate. You can play without the creator. Without a live channel the UI says **No live link**: no simulated or stale pilots. Competing proposals block entry once known; the proposers must agree on one record. **Shared flights, terrain edits and planetary colonies are later milestones**, not features of this alpha.

## Técnica y verificación

- `expedition_log.js`: propuestas inmutables por identificador y versión de generación; votos revisables sobre el conjunto exacto de propuestas. Unas mismas propuestas y votos dan el mismo resultado en cualquier orden. Las copias no incrementan el recuento. Las rondas previas no deciden la actual. La identidad lógica proviene del mensajero (`selfAddr`), nunca del nombre visible. Está pensado para grupos cooperativos: el contenido declarado de un paquete no es una firma de identidad frente a clientes modificados.
- `crew_link.js`: un solo `setUpdateListener` a partir del inicio del historial para el registro y los avisos orbitales existentes; espera al fin de la lectura inicial, admite la retransmisión explícita de la ficha y respeta el intervalo de envío. La respuesta local del mensajero **no** es acuse de recibo de todos los participantes. Una ficha usa un identificador distinto de la semilla; la posición es local por **expedición + piloto**.
- `deck_radio.js`: `joinRealtimeChannel`, muestras breves de posición en `Uint8Array`, movimiento interpolado y latido espaciado en reposo. Filtra instancia lógica, sala, remitente propio, secuencias antiguas y posiciones inválidas. Se corta al ocultar o salir; tras perder latidos un piloto desaparece. No se envían posiciones mediante `sendUpdate`.
- `crew_desk.js` y los módulos de cubierta: historial en lectura, creación, ficha lista, acuerdo, reintento, sin mensajero, guardado local y estado de radio. Nombres tratados como texto. Los mandos pueden sortear y confirmar aunque no haya teclado para escribir una semilla.

```sh
python3 make.py
npm run check && npm test
# Con Playwright, Chromium y WebKit instalados:
python3 test/muelle_compartido_web.py --xdc voyager.xdc
python3 test/jugar_web.py --xdc voyager.xdc
python3 scripts/release.py ../paquetes
```

Los perfiles de prueba usan el **contenido del XDC**, entradas de usuario, almacenamiento nativo aislado y un puente de mensajero **simulado** que separa historial y radio. Cubren entrada tardía, duplicados y desorden, dos creaciones, acuerdo, cambio de sala, salida del creador y ausencia del canal en vivo. El conjunto de pruebas del juego también ensaya las **120 permutaciones** de dos propuestas y tres votos. Esto no es una medición de latencia de Internet ni una prueba de entrega entre dos teléfonos reales. **Prueba manual recomendada:** abrir el adjunto en dos cuentas de Delta Chat, reunirse en D0, pasar a H0, cerrar en una cuenta, reabrir y reencontrarse sin enviar otra copia del XDC.

### Resultados del ensayo de esta alfa

| Caso reproducido sobre el XDC | Resultado observado |
|---|---|
| Una persona que no había enviado el adjunto confirma `123456789`; otra se une | Ambas llegaron a **COBRE-29 / G00 / S0 / D0** por la interfaz. Los rótulos se dibujaron sobre las EVA y siguieron el movimiento. No se registró ningún paso en el historial. |
| Separarse, reunirse en H0, salir y reabrir | No hubo piloto al otro lado de una pared ni presencia permanente tras dejar de recibir radio. Sin la creadora, Leo reabrió en **B-01**, en el mismo punto del suelo. Un nuevo piloto sin directo entró en D0. |
| Cruzar dos propuestas, incluida la llegada de la ajena antes del eco propio | Se conservó el identificador al reintentar, incluso tras recargar. Votos diferentes mantuvieron cerrado el muelle. Sólo el acuerdo permitió entrar con `4294967295`; la posición que se había guardado en la expedición de semilla `0` no se trasladó. |
| Historial con huecos, reordenado o repetido | Un voto sin su propuesta no abrió una partida. Reenviar las fichas desde la disputa recuperó las opciones; un tercero reconstruyó el acuerdo. La misma cuenta y el mismo número de semilla en **otro adjunto** comenzaron una expedición distinta. |
| Mando, tacto, teclado y almacenamiento | Un piloto recorrió todas las salas de su estación por las puertas. Un fallo temporal al guardar se señaló y se recuperó sin tocar las ranuras. La portada y el terminal se comprobaron en español e inglés. |
| Individual **pre-1.0.8 → alpha.1** | Tres expediciones se exportaron, reimportaron y cargaron en los bancos individuales con almacenamiento real del navegador. Cancelar no escribió en la ranura. Las tres visitas de pre-1.0.8 siguieron siendo importables. |

Motores del ensayo: **Chromium 159.0.8154.6** y **WebKit 27.2**. Para repetir también el traslado, facilita al ensayo el XDC anterior: `python3 test/partidas_web.py --base /ruta/voyager-pre-1.0.8.xdc`. No hace falta ese archivo para ejecutar el juego ni para probar el muelle.
