# Mundos indómitos · 0.54.0

**Mundos indómitos / Untamed Worlds** es el nombre de la serie 0.54 completa, que incluye los mundos hostiles. La revisión [0.54.7 · Señal de retorno](SENAL-DE-RETORNO.md) conserva los nombres de cada parche y no modifica adjuntos históricos.

**Actualización 0.54.1:** [Horizontes](HORIZONTES.md) amplía sólo una selección de planetas sin visita previa. El visor y el pronóstico siguen siendo informativos.

**Actualización 0.54.2:** [La baliza caída](LA-BALIZA-CAIDA.md) avisa del siguiente frente de nieve después de reparar un sensor local. No modifica el pronóstico del Atlas ni introduce daño.

## Leer el destino antes de aterrizar

En órbita, abre el **Atlas**, selecciona un mundo y pulsa **Ficha** (**F**, **X/□** o el botón táctil). También puedes mantener el dedo sobre el mundo. Abrir o cerrar una ficha no inicia un viaje, gasta combustible ni marca el destino como visitado.

- **Hostiles** responde a «¿dónde puedo encontrar patrullas o un claro vigilado?». Conserva los niveles de riesgo anteriores. No informa sobre el tiempo.
- **Pronóstico** responde a «¿qué ambiente caracteriza esta órbita?». Señala la ventisca en yermos glaciales, la tormenta abrasadora en yermos ardientes y, en parte de las órbitas muy cercanas, calor con radiación continua. Son lecturas del catálogo, no avisos de una tormenta en curso. **«Sin daño» se refiere al clima y a la radiación en esta versión**, no a una caída, a una patrulla ni a la lava que tocas. La temperatura media sigue visible.
- **Origen protegido** identifica el planeta en el que empezó tu expedición, incluso si es un yermo. **Mundo previo** identifica un planeta que ya habías visitado antes de esta serie. Las lunas conservan sus temperaturas y biomas; no reciben los nuevos peligros planetarios. El astillero tiene su propia ficha con casco, salas y servicios.

![Dos lecturas de UMBOSS-795 antes de viajar](capturas/ambiente/atlas.png)

**Otra lectura reproducible:** en una expedición por rumbo `V1-1-G00`, selecciona **NOXEON-270 (P0)** desde órbita. Es una de las fichas que señala **Calor + radiación continua**. No necesitas viajar allí ni exponerte para leerla.

## Probar el visor sin arriesgar una partida

Esta ruta corresponde a la visita de **HELEDA-580, 512 columnas**, en la 0.54.0 (`V1-2A-G00`). Una expedición nueva de ese rumbo en la 0.54.1 tiene 704 columnas y otras coordenadas. Para repetir exactamente el recorrido, usa tu visita anterior o **Jugar → Importar** con el [archivo de la rampa exportado por 0.54.0](ruta/HELEDA-0.54.0.voyager.json), incluido en el ZIP editable. En **Cargar partida → Importadas**, abre esa copia y acepta el aviso de versión. Las importaciones tienen un banco separado.

1. En **HELEDA-580**, camina a la derecha de Alondra, pasa el laboratorio y busca el **extremo libre del cable** junto a la antena rota. Abre con la broca un pozo de tres columnas bajo ese extremo hasta llegar a la galería de D-12. En esta ruta hay diez bloques de desnivel, pero buena parte ya es aire. No hace falta entrar en la cúpula.
2. Desde el pie del cable camina **tres bloques a la derecha**. Cuando la roca quede sobre todo el traje, el visor dirá **A cubierto**. Guarda desde pausa y pulsa **Continuar** al volver al juego: debe seguir diciendo **A cubierto**.
3. Vuelve al pie del cable: en el fondo del pozo, a la **misma altura**, el visor dirá **Expuesto**. Regresa tres bloques a la derecha para recuperar **A cubierto**. Puedes usar el faro en ambos sitios: que el faro se encienda no significa que haya techo.

[Galería con techo](capturas/ambiente/galeria.png) · [Pozo abierto al cielo](capturas/ambiente/pozo.png)

| Lectura de EVA | Qué comprueba |
|---|---|
| **Expuesto** | Hay cielo abierto sobre al menos una parte del traje. La profundidad, la noche, un árbol dibujado o el nivel del agua no bastan. |
| **A cubierto** | Hay techo sólido sobre todo el traje. Vale la roca natural, la que dejes sobre una galería excavada y una placa intacta si nadas por debajo. Un techo no es una esclusa: la galería y las ruinas dañadas no detienen la futura radiación. |
| **Sellado** | EVA está en un compartimento estanco: Alondra con la maniobra de cierre terminada, el N-01 o salas conectadas por esclusa. Estar al lado de la nave o del puesto no sella el traje. |

## Cómo se respetan las visitas

No se regenera el terreno ni se guarda el estado «a cubierto»: se lee la geometría **después** de restaurar la excavación y a EVA. El catálogo usa la distancia orbital real y un generador separado por semilla, nunca la posición aparente del icono. La inspección no construye un `Planet` ni consume azar del clima o del combate.

La primera llegada guarda `envSince` en el registro del **cuerpo dentro de su estrella**. Un registro anterior sin marca, incluso un guardado antiguo que sólo describe el cuerpo actual en campos sueltos, no se moderniza al reescribir la ranura. Un mundo sin visita en esa misma partida sí puede recibir una marca nueva. Para las siguientes entregas, comparar **la edición de primera visita** con la edición que introduce cada novedad: ni un pronóstico visto en .54.0 ni una mina excavada en una edición anterior autorizan a insertar un peligro posterior en un mundo ya recorrido. La inspección orbital por sí sola no cuenta como visita.

## Etapa de equipo y próximas etapas ambientales

La etapa de equipo está disponible desde 0.54.4: [Equipo de expedición](EQUIPO-DE-EXPEDICION.md). La numeración de las etapas de daño y criaturas sigue abierta.

| Etapa | Qué se probará por separado |
|---|---|
| 1 · Equipo · disponible | **B-01**, banco EVA: frío **6 CR**, calor **9 CR**, radiación **12 CR**. Atenúan el 75 % de su canal en el visor del equipo. A-01 sigue siendo el canje. No hay aún daño por clima ni protección por tocar lava. |
| 2 · Tormentas | Ventisca cortante y tormenta abrasadora, con aviso antes del primer daño; escudo antes que vida. Entrar bajo techo detendrá la exposición meteorológica. La lluvia corriente seguirá siendo segura. |
| 3 · Radiación | Atmósfera continua en algunos planetas muy cercanos a su estrella, también de noche y con buen tiempo. Sin módulo, sólo un interior sellado ofrecerá protección total. Propuesta de equilibrio si coincide con una tormenta: aplicar el mayor daño, no la suma. |
| 4 · Tierra | Escarabajo de escoria: raspa el terreno y carga en línea recta. Acechador de hielo: deja un surco antes de saltar. Ambos se podrán esquivar sin combatir. |
| 5 y 6 · Líquidos | Primero la anguila de estela en agua; después la salamandra de crisol en lava. Ondas y burbujas anunciarán la embestida. Sólo en cuencas con espacio: nunca en todo charco ni atravesando hielo intacto. |
| Después · Mazmorras | **Fundición de basalto primero:** chimenea partida, canales al rojo y compuerta de mantenimiento. Una mazmorra por versión; probar entrada, salida, botín y recarga. Para después, sin orden fijado: Archivo bajo la banquisa, Estación de bombeo inundada y Observatorio del perihelio. |

## Repetir las comprobaciones

`python3 make.py && npm run check && npm test`. Con Playwright, Chromium y WebKit instalados: `python3 test/ambiente_web.py --base /ruta/voyager-0.53.8.xdc`. `--shots DIRECTORIO` guarda las capturas del recorrido. `test/partidas_mundo_web.py --base /ruta/voyager-0.53.8.xdc` compara la simulación de lava, agua y hielo tras recargar o importar en un perfil vacío.
