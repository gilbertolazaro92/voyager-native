# Voyager 1.4 · Quién está ahí y en qué aparato

Esta entrega reúne tres cosas que se apoyan en la misma señal: la **lista de jugadores activos** en Pausa, el **radar** de pilotos en los dos mapas y el **relevo** del mando entre aparatos. Ninguna de las tres guarda un historial de posiciones ni publica relaciones privadas.

## Jugadores activos (Pausa)

![Pausa → Jugadores activos: un piloto con señal reciente, sin contacto privado.](capturas/activos14/13-lista-con-piloto.png)

En **Pausa → Jugadores activos** ves quién tiene señal **ahora mismo** en este adjunto. Cada fila dice el estado de la señal, la estrella y el cuerpo cuando los hay, y si tienes un hilo de Personal con esa persona. Elige un piloto y pulsa **Mensaje**: se abre su hilo de Personal, con la misma solicitud, la misma verificación y el mismo bloqueo de siempre.

| Si ves… | Significa… |
|---|---|
| **Aquí ahora** | Llegó una señal de ubicación hace menos de un minuto. |
| **Sin señal hace un momento** | Se le oyó, pero su último aviso ya ha caducado. Sigue en la lista un rato corto y luego desaparece. |
| Un piloto que se va de la lista | Ha dejado de emitir. La lista **no es un registro de visitas**: no guarda quién estuvo. |
| **Mensaje** | Abre el hilo privado. Si no hay contacto, ofrece la solicitud; si está bloqueado, lo dice sin explicar por qué. |
| Tú | No apareces. La lista es de los demás. |

Sin radio no hay lista, aunque haya nombres guardados. Una colonia con tu nombre, un mensaje viejo o una partida importada no convierten a nadie en «activo».

## Radar en los dos mapas

![Carta del sistema: una estrella y el nombre del piloto sobre el cuerpo donde está.](capturas/activos14/18-carta-piloto.png)

En la **carta del sistema** y en el **atlas galáctico** aparece una marca con el nombre del piloto que tiene señal reciente. En el atlas se marca la estrella y el número de pilotos; en la carta, la estrella y el cuerpo.

| Si ves… | Significa… |
|---|---|
| **Iria ⌖** sobre un planeta o una luna | Su última señal decía ese cuerpo. Tocar la marca **centra la vista**: no viaja, no gasta combustible, no concede visita y no publica tu rumbo. |
| Una marca en la **estrella** con el piloto en tránsito | Está en un salto. Se dice la estrella y **no se inventa el cuerpo**, ni una trayectoria. |
| **Pilotos ahora: N** | Cuántas señales vivas hay en esa vista. |
| Nada | O nadie emite, o la señal caducó. No se muestra la última posición conocida para siempre. |

El **bloqueo de Personal no cambia el radar** (decisión acordada): la radio de presencia se difunde a todo el grupo, y filtrar por bloqueo revelaría una relación privada además de ocultar una posición ya difundida. Un radar tampoco sirve para deducir un rumbo guardado.

## Relevo entre aparatos

![Pausa → Continuar en este aparato: la partida local está a salvo y el relevo pide permiso.](capturas/activos14/21-relevo-panel.png)

**Un piloto, un aparato a la vez.** Con la **misma cuenta** y en el **mismo adjunto**, en el aparato nuevo abre **Pausa → Continuar en este aparato → Continuar aquí**. Se envía una petición al aparato que está pilotando.

1. El aparato anterior ve el aviso y decide: **Mi partida está aquí** (deniega) o **Continuar aquí** (confirma). Nada se mueve hasta que confirma.
2. Si confirma, envía su avance: ubicación, combustible, energía, carga, créditos, mejoras y progreso. El aparato nuevo lo recibe **entero, sin sumarse** a lo que tenía.
3. Si **no confirma** (cerrado, sin red o perdido), **no hay segundo control**: se avisa y tu partida local queda exactamente como estaba.

| Situación | Resultado |
|---|---|
| Otra cuenta del mismo grupo | La petición se ignora. Sólo la misma cuenta puede relevarse. |
| El avance no cabe en un mensaje | Se deniega con el motivo de tamaño y no se envía un recorte. |
| La petición caduca (4 minutos) | Vuelve a estado de reposo sin conceder nada. |
| Tarjetas, hilos y claves de Personal | **No se trasladan.** El relevo es progreso de juego, no la mensajería privada. |

El progreso del aparato anterior **no se borra** al ceder: se queda donde está. El aparato nuevo pasa a ser el que pilota; la partida no se duplica y no se reponen minerales ni compras.

## Límites que se mantienen

- La identidad de la cuenta puede coincidir entre dos aparatos; el **almacenamiento local no se replica**. Dos pestañas que comparten almacenamiento no prueban el relevo.
- El XDC enviado en **otro mensaje** es otra instancia: no hay relevo entre adjuntos distintos.
- Ni el apodo, ni un `by` en un mensaje, ni un aviso del mensajero son una autorización para restaurar.
- Se sigue probando con un puente de mensajería simulado: **no se afirma** una prueba entre dos teléfonos físicos.
