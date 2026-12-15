# Ecos de la expedición · pre-1.0.8

**Qué escuchar.** En exploración, el sello de la carta es breve: sólo aparece al registrar un tramo nuevo o pasar de órbita a primera toma. Los faros conservan su servo de maniobra; la linterna de EVA mantiene su interruptor manual. La Wiki anuncia el hallazgo cuando puede mostrarlo; pasar una página no vuelve a descubrir el objeto. Ninguna de estas señales forma un bucle.

| Acción en el XDC | Disparador auditado | Qué no debe ocurrir |
|---|---|---|
| RC-08: confirmar un lote válido | Prensa, giro y salida del mineral; después, aviso del cuaderno si es nuevo. | Cobrar o sonar como éxito si no hay material o hueco. |
| Alcanzar a un robot | Servo local al inicio de su reacción; fragmentación sólo en la baja. En el AC-01 se distinguen láser, buscador, pulso enemigo, daño y rotura del reactor. | Sonido al pintar chispas o por sostener una tecla con el depósito vacío. |
| Entrar en L-07, D-12 o las salas hostiles de Nácar | Arranque lejano, apoyo cercano y señal de identificación. El acierto y el fallo tienen cierres distintos. | Pista sonora sobre cuál de las tres opciones elegir. |
| Quedarse sin munición en un contacto real | Aproximación por estribor → cierre de esclusa → transferencia de cajas → sello del recibo. | Sonido de transferencia en simulador, retirada, victoria o recibo ya abierto. |
| Pausar, silenciar u ocultar | Se cierran las fuentes. Reanudar continúa desde el tiempo de escena. | Ambiente que siga bajo la pausa o repetición de los pasos ya alcanzados. |

**Mezcla.** Ajustes → Audio conserva General, Silencio y los niveles por familia. El servo y la baja en tierra pertenecen a Campo; el abordaje y el combate orbital, a Nave; el cuaderno, las claves de respuesta y el recibo, a Interfaz. Que un encuentro ocupe la pantalla no abre las pistas de viento o motores externos. Con movimiento reducido se omite la aproximación larga, no la contraseña ni el recibo. Los avisos y el daño tienen prioridad sobre la decoración.

## Tres visitas listas para jugar

En el XDC, **Jugar → Importar partidas**. Elige **uno** de estos archivos, confirma y ábrelo en **Cargar partida → Importadas**. Cada visita ocupa un hueco importado libre; ninguna reemplaza una ranura local. Son situaciones preparadas, no recompensas para tu partida.

- [RC-08: lote mixto](ruta/RC08-LOTE-MIXTO.voyager.json). Estás frente a la tolva en **B-02** con tres tierras y cinco piedras. Interactúa, comprueba el coste y confirma. El mineral también puede ser un primer hallazgo para la Wiki.
- [D-12: el umbral](ruta/D12-UMBRAL.voyager.json). Cruza la puerta y suelta el botón. La Lapa despierta antes de ofrecer las tres palabras. Se puede jugar la visita sin revelar aquí la respuesta.
- [AC-01: la última salva](ruta/AC01-ULTIMA-SALVA.voyager.json). Aviso en ruta desde P3: te queda un disparo láser, sin misiles. Si quieres ver el abordaje, despliega el AC-01 y dispara. La mochila lleva tres cobres y un hierro; la bodega, cinco cobres. Comprueba el recibo y el cuerpo en el que terminas.

![Una Lapa despierta ante las tres opciones de identificación.](capturas/ajuste-final/01-identificacion.png)
![Alondra y el interceptor unidos durante la transferencia.](capturas/ajuste-final/02-acople.png)
![El manifiesto separa las pérdidas de cada inventario.](capturas/ajuste-final/03-recibo.png)

## Repetir la prueba

Desde la raíz del ZIP editable, con Node, Python, Pillow y los navegadores de Playwright instalados:

```sh
python3 make.py
npm run check && npm test
python3 test/escucha_web.py --xdc voyager.xdc         # misión y escenas, sonido / silencio
python3 test/ecos_de_impacto_web.py                   # fuentes reales de EVA y AC-01
python3 test/visitas_ajuste_web.py                    # importación de las tres visitas empaquetadas
python3 test/clave_web.py                             # teclado, mando y tacto
python3 test/asalto_web.py                            # pausa, última salva, recibo y Continuar
python3 test/flight_contact_web.py --xdc voyager.xdc  # victoria, abordaje y remolque
python3 scripts/release.py ../entrega-limpia           # XDC + ZIP fuera del proyecto
```

La misión Selene parte de la superficie, despega, sigue el eco, aterriza, extrae el cristal, repara la terminal, guarda y carga, sale y vuelve a la misma luna. El segundo recorrido usa visitas preparadas para probar ambas respuestas del guardián, caminar a RC-08, leer la Wiki a bordo y sufrir un abordaje. Se observan **fuentes reales de Web Audio y muestras de la salida**, sin altavoz ni micrófono, en un navegador sin red. Las dos pasadas deben dejar el mismo estado de misión e inventarios. Las comprobaciones se hacen sobre el XDC; no certifican hardware móvil ni un cliente físico de Delta Chat.

**English.** Quiet chart and library confirmations; distinct guardian power-up, close approach and passcode-ready chirp. Boarding has an approach, airlock clamp, cargo transfer and manifest seal. Menu pauses stop encounter audio. `test/escucha_web.py` repeats the Selene mission and focused encounters with sound on and off, checks real audio output, and compares game outcomes.

## Medidas de la prueba de entrega

| Recorrido | Fuentes iniciadas con sonido | Pico digital con sonido | Fuentes y pico en silencio |
|---|---:|---:|---:|
| Misión Selene, incluida la recarga de navegador | 126 | 0,535383 | 0 / 0 |
| Guardianes → RC-08 y Wiki → abordaje | 137 | 0,376804 | 0 / 0 |

Los picos están en la escala lineal de la señal (no son dB SPL). La frecuencia del dispositivo y el número de pasos que coinciden con el reloj real pueden cambiar la cuenta de fuentes entre ejecuciones. En la doble pasada se compararon el inventario y el estado final de la misión: coincidieron. Durante las pausas del despertar y del abordaje se avanzaron 270 pasos de prueba: no avanzó la animación, no se solicitó otra nota y no quedó ninguna fuente de encuentro.
