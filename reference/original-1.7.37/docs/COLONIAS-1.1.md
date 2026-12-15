# Voyager 1.1 · Quién fundó ese mundo

En **Multijugador**, abre el mapa de tu sistema desde la Alondra. **No hace falta aterrizar** para saber que hay una colonia: una pequeña casa y una línea señalan su planeta o su luna. Puedes leer quién la fundó incluso después de que el fundador salga de la expedición.

![Mapa en un móvil apaisado: el planeta tiene la colonia Costa Norte, de Iria; su luna tiene Luna Azul, de Mar.](capturas/colonias11/01-dos-colonias-movil.png)

| Si ves… | Significa… |
|---|---|
| **Fundó: Iria** | Iria instaló el puesto. Puede darle nombre cuando quiera. El nombre de Iria no es el del planeta. |
| **COSTA NORTE** y debajo **Fundó: Iria** | Costa Norte es el nombre que Iria grabó en su colonia. La luna puede tener otra colonia, con otro fundador y otra placa. |
| **¡ En disputa** | No hay un fundador confirmado por el registro que tienes disponible. La ficha del Atlas distingue un desacuerdo de la falta de antecedentes. Ni la placa vieja ni el último piloto que llegó sirven para decidir. |
| Un mundo sin marca de colonia | No tienes registrada una colonia allí. La estrella, la estación orbital, una ruta compartida o una bandera de visita no son colonias. |

**Toca o haz clic en el rótulo:** se selecciona su mundo. No se mueve la nave, no se consume combustible y no se anota una visita. Mantén para la ficha, o usa **Ficha**. Con teclado o mando también puedes pasar por los cuerpos con las flechas. Si dos lunas se acercan, el texto se separa y sigue apuntando al cuerpo correspondiente. Cuando hay muy poco espacio se da prioridad al seleccionado, se acortan los rótulos y, en último término, queda una marca de colonia. El texto completo está en **Pausa → Atlas de la expedición → Ficha de colonia** o en el acceso al Atlas desde el mapa.

## Poner nombre a tu colonia

1. **Funda el puesto.** Lleva un maletín **N-01** a un claro de un planeta o una luna, baja de la Alondra y elige **Mochila → Maletín N-01 → Montar → Fundar**. Si ya hay un puesto, no se instala un segundo. Si aún necesitas el maletín, consulta [cómo comprarlo en A-01](PUESTOS.md).
2. **Entra en el camarote.** Sube por la escalerilla del puesto y pasa de la esclusa al camarote. Busca la placa de la pared. Acércate y pulsa **E** (teclado), **X / □** (mando) o **B** (táctil).
3. En **Nombrar colonia**, escribe hasta **18 caracteres** y pulsa **Grabar**. Con mando o pantalla táctil, usa el teclado que aparece. Para cambiarlo después, vuelve a la misma placa, borra el nombre anterior y graba el nuevo. No necesitas otro maletín ni pagar otra vez.

**Hay un solo nombre para el puesto, la ficha y el rótulo.** Un visitante puede entrar y leer, pero no escribir en tu placa. La placa identifica la colonia, no cambia el nombre astronómico. Los demás verán el cambio cuando su copia reciba el registro; **«Sin directo» no significa «sin historial»**. Si el dispositivo no ha podido enviar el cambio, otro piloto todavía no puede conocerlo.

[Dos instalaciones en disputa (captura)](capturas/colonias11/02-disputa-movil.png) · [Otro piloto, en inglés, cuando ya no están los fundadores](capturas/colonias11/03-fundadores-ausentes.png) · [Pruebas de esta edición](PRUEBAS-1.1.md)

## Cómo probarlo con un compañero

Envía **una vez** `voyager-1.1.0.xdc` al chat de prueba. Ambos debéis abrir **el mismo mensaje**. Uno funda y nombra; el otro mira su mapa desde órbita sin visitar el mundo. Cambiad la placa, esperad a que llegue la actualización y comprobad que el rótulo cambia. Cerrad el juego del fundador: al volver a abrir el del visitante, la colonia debe seguir allí. Una prueba en dos clientes físicos comprueba el transporte del mensajero, que los ensayos automatizados sólo simulan.

Esta entrega no añade jugadores al mapa ni copia las partidas al móvil. Reenviar un XDC nuevo **no** importa una expedición anterior. [Orden de las siguientes versiones](RUTA-MULTIJUGADOR-1.X.md).

## English · System map colony labels

In **Multiplayer**, open the local system map from orbit. A house and a leader line identify each recorded colony. **Founded by** is the pilot; the optional upper line is the colony name. A planet and its moons have separate records. **Disputed** hides both claimant names and old plaques until the records establish a founder. Labels do not depend on a live radio signal.

Tap a label to select the body without travelling, or hold to inspect it. For the full name on a crowded display, select the body and open the Expedition atlas. Only the founder can **Name colony** at the N-01 cabin plaque: enter up to 18 characters, then choose **Engrave**. Rename at the same plaque. Visiting, marking a bearing and looking at the chart do not confer ownership. Share a single XDC message for a two-client test; a newly sent attachment is a different expedition.
