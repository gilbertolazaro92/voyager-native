# Ajustes de la Alondra · 0.50.1

Entra en **Ajustes** desde la consola de portada o desde **Pausa**. En partida, **Volver** sale primero del apartado y después regresa a la pausa, sin mover al personaje. Los cambios tienen efecto inmediato; no hace falta confirmar ni guardar en una ranura.

![Dos apartados en la consola](capturas/ajustes/01-ajustes.png)

## Audio

Para identificar el sonido en tu propio altavoz: **Audio → Viento → Probar viento**. Suena una sola ráfaga a través de tu mezcla, sin reanudar la partida. A **0 %** el viento desaparece y los demás efectos siguen disponibles. **Silencio** apaga todo sin borrar los porcentajes. **Restablecer niveles** devuelve los porcentajes de fábrica, sin quitar el silencio global si ya estaba puesto.

| Barra | Qué controla | De fábrica |
|---|---|---:|
| Volumen general | Toda la salida, incluida la partitura inicial | 100 % |
| Viento | Sólo las ráfagas en superficie y su muestra de prueba | **25 %** |
| Lluvia y tormentas | Gotas y salpicaduras; granos de arena, nieve, ceniza, polvo y cristal. Sin fondo continuo | 100 % |
| Nave | Turbinas, encendido, tren, rampa, esclusas, salto y fondo de habitáculo | 100 % |
| Mochila cohete | Encendido de EVA, chorro, corte y depósito vacío de la mochila | 100 % |
| Pasos y fauna | Botas, salto y aterrizaje a pie; cascos y alas | 100 % |
| Herramientas y combate | Minería, disparos, impactos y maquinaria de montaje | 100 % |
| Interfaz y avisos | Menús, clic del portal, inventario, avisos de combustible, herramienta y radar | 100 % |
| Música | Partitura de la presentación; el vídeo sigue avanzando a 0 % | 100 % |

**Para comprobar el cambio en la rampa:** deja a EVA quieta con la nave apagada. Los primeros 25 segundos de una partida nueva son de calma; espera a que llegue el primer frente y alcance intensidad. **Probar viento** sólo reproduce viento: no es una muestra de tormenta. La lluvia y la arena se oyen con su barra al 100 %, sin necesidad de bajar el volumen general.

![Mezclador con la barra de viento independiente](capturas/ajustes/03-audio.png)

## Gráficos

Elige entre los **seis perfiles de calidad** existentes. La lectura muestra la escala de resolución, las capas de nubes y el máximo de partículas del perfil. **Zoom de la vista (75–180 %)** cambia el encuadre del mundo, no la interfaz ni la física. La rueda, la pinza y los atajos de zoom siguen funcionando durante el juego.

**Portal:** **Automático** sigue la preferencia de movimiento del sistema. **Animado (1 s)** muestra la pieza completa y **Sin zoom** usa un fundido. Tras probarlo, puedes leer «Último cruce» aquí mismo. [Ayuda para Android](UMBRAL.md#0501--cuando-el-visor-no-puede-copiar-la-escena).

![Perfiles de gráficos y zoom](capturas/ajustes/02-graficos.png)

## Mandos y memoria

- Tacto o ratón: toca o arrastra una barra. En una pantalla baja desplaza el contenido; **Volver** permanece a mano.
- Teclado: **Tab** o **↑/↓** para elegir; **←/→** en una barra y **Inicio/Fin** para los extremos. **Esc** vuelve un nivel.
- Mando estándar: cruceta o stick para navegar, izquierda/derecha para variar un nivel en pasos de cinco, **A** elige y **B** vuelve.
- Los porcentajes se guardan en `voyager.mix.v1`; se conserva el interruptor histórico `voyager.sound.v1`. Perfil y zoom usan `voyager.graphics`. Son preferencias **locales de esta instancia**, no viajan en partidas, rumbos ni mensajes. Si el anfitrión deniega el almacenamiento, funcionan durante la sesión. No se cambia el esquema de las ranuras, ni el medio segundo de encendido de la mochila.
- El XDC no usa servicios de sonido ni descargas. `npm run ajustes` recorre el panel real, arrastra las barras y verifica su persistencia. `npm run sonido:brisa` comprueba la calma; `npm run sonido:precipitacion -- --base RUTA/voyager-0.49.0.xdc` compara los dos adjuntos durante los frentes de verdad.
