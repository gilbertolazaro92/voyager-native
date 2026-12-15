# Una canción de hielo y fuego · 0.53.0

> **Edición actual, 0.53.7:** el agua frena y permite nadar; la lava es más viscosa y causa quemaduras. Las cifras de caudal y las instrucciones siguientes corresponden a la edición histórica indicada. [Interacción actual, controles y rumbos →](INMERSION.md)


> Cuaderno de la edición 0.53.0. Para la congelación y la rotura por caída de las ediciones 0.53.2 y 0.53.3, véase [Hielo de superficie](HIELO.md).

**Primer movimiento: agua.** Es el juego normal de Voyager. No hay ranura de demostración, equipo prestado ni código de prueba que intervenga en las partidas. Los disparos, la asistencia a pie y el vuelo son los de Alcaudón. La corrección de la broca se publicó **antes**, en 0.52.14; sigue incluida aquí.

## Una laguna que puedes visitar

1. En **Jugar → Cargar partida → Rumbo**, introduce **`V1-3X-G00`** e inicia esa expedición. Es la semilla 141 de Sol: el código no copia equipo ni sustituye tus ranuras. Si quieres conservar esta expedición, elige tú una ranura libre.
2. En **ORBEDA-911**, sal a pie desde la rampa y ve **unos 11 bloques a la izquierda**. La primera laguna ocupa cinco columnas en el bosque templado. En este mismo cuerpo hay otra, más profunda, en la pradera.
3. Apunta la broca al **fondo de la orilla derecha**, no al agua. Mantén hasta romper la tierra y suelta: parte del agua ocupa el hueco y el resto de la laguna baja y se nivela. Excavar una salida mayor libera más agua; no es un manantial infinito.
4. Puedes pausar y guardar en mitad de un derrame. **Continuar** recupera el agua que había, hacia dónde iba a moverse y el hueco que excavaste. Volver de otro cuerpo no rellena la laguna.

![Orilla de ORBEDA-911 tal como se alcanza andando](capturas/agua/orilla.png)

![El líquido entra en el hueco del fondo, con la interfaz táctil activa](capturas/agua/desague.png)

## Qué cambia y qué no

- Sólo se generan lagunas en **depresiones existentes de pradera o bosque templado de planetas habitables sin visitar**, si hay dos orillas y espacio. No se excava un estanque a la fuerza, no se cambian las semillas ni se recolocan árboles, vetas o estructuras. Las zonas de llegada y los emplazamientos de misión quedan fuera de la siembra. Se excluyen los biomas fríos hasta la entrega del hielo.
- El agua es una capa **no sólida**. La broca extrae el terreno, no el agua. No se han añadido natación, oxígeno, daño ni objetos nuevos. El terreno de un cuerpo ya visitado en versiones anteriores no se modifica al cargarlo. El guardado sigue siendo manual, salvo los controles de recuperación de vuelo que ya existían.
- Un bloque contiene **16 unidades finitas**. El agua primero busca una salida hacia abajo, después se reparte a los lados dentro de la zona comunicada. El este y el oeste son el mismo planeta: la costura no borra ni duplica unidades. La presión horizontal tiene alcance local; no es un cálculo global del océano.
- El motor despierta los vecinos que realmente pueden moverse; procesa hasta **48 celdas pendientes cada cuatro pasos de juego**. Un depósito quieto no ejecuta visitas de simulación. El dibujo consulta sólo filas y columnas visibles. No hay simulación de fondo en órbita, pausa, interiores, inventario, portal ni en otros cuerpos.
- El registro por cuerpo guarda niveles, fase y orden de la cola. Si el registro no es válido para esa semilla y esas dimensiones, no se siembra agua nueva encima de él al cargar. No se escribe en una ranura por abrirla.

## Pruebas de aceptación

| Pregunta | Comprobación |
|---|---|
| ¿Se vacía un depósito grande? | Recipiente de 32 × 15 bloques sobre otra cámara, un solo tapón en el fondo. Las 7.680 unidades terminaron abajo, sin residuo arriba. Se repitió atravesando la costura; en ambos casos, reposo en 8.976 pasos fijos. El nivel final del recipiente inferior difiere a lo sumo un píxel entre columnas. |
| ¿Puede quedarse oscilando o atravesar paredes? | 60 cilindros con obstáculos y bolsas de agua irregulares. Conservación en cada tic, sólo en aire, niveles 1–16 y reposo en todos los casos. |
| ¿Puedo retomar el derrame? | Guardado del depósito grande con la cola en movimiento; misma evolución que sin interrupción. En el XDC jugable: abrir el desagüe con clic o dedo, guardar, recargar el navegador y usar Continuar. Mismos estados de agua a lo largo de 160 pasos; mismo inventario, misma excavación y mismo estado tras ir a otro cuerpo y regresar. |
| ¿Se respeta una partida anterior? | Una ranura del XDC anterior en el mismo almacenamiento nativo conserva la excavación y los 3 materiales de prueba. Abrirla no cambia sus bytes ni le añade lagunas. El mismo rumbo en una expedición nueva sí las genera. |

**Medición comparada con 0.52.13.** Chromium 159, entrada táctil emulada, mundo de 704 columnas, lienzo lógico 417 × 186. Dos pasadas por versión y perfil, 480 fotogramas medidos durante el derrame por versión/perfil. Misma cantera, cámara, orden alternado y lectura del lienzo en ambas versiones. Valores en ms de **paso de juego más dibujo**; no son una promesa de FPS de pantalla.

| Perfil | Mediana .52.13 → .53.0 | P95 .52.13 → .53.0 | P95 del cálculo de agua por tic activo |
|---|---:|---:|---:|
| CPU normal | 3,1 → 3,3 | 4,0 → 5,2 | 0,2 |
| CPU ralentizada 4× | 18,1 → 18,5 | 24,9 → 22,8 | 1,1 |

En ambos perfiles, máximo de 48 celdas por tic. La diferencia de P95 con CPU 4× no demuestra una mejora de rendimiento: hay dispersión entre pasadas. La prueba funcional también se ejecutó sin red en WebKit con tacto. **Falta probar Delta Chat en un teléfono físico.** Con estos resultados se conserva el agua dinámica en esta entrega; no se añaden paredes irrompibles como si hubiera fallado. Si las pruebas combinadas o un dispositivo real revelan problemas de estabilidad o rendimiento, la alternativa pedida sigue siendo el depósito protegido por sedimento para el agua y por obsidiana para la lava.

## Reproducir

```sh
python3 make.py && npm run check && npm test
python3 scripts/probar_agua.py --port 8133            # / juego; /guia.html cuaderno
python3 test/agua_web.py --base /ruta/0.52.14.xdc    # Chromium y WebKit con Playwright
python3 test/agua_coste_web.py --base /ruta/0.52.13.xdc
```

**Siguientes entregas, no incluidas:** lava más lenta y prueba conjunta; después hielo **sólo en la fila superficial** del agua fría; después rotura al caer desde **más de cinco bloques** (cinco exactos no bastan). Antes de tocar el hielo natural del terreno, confirmar el alcance con el jugador.

## Desde 0.54.5: agua bajo la roca

Las cubetas y cifras anteriores son de superficie. Las [grutas de goteo](GRUTAS-DE-GOTEO.md) añaden depósitos finitos a la misma simulación, no una segunda reserva que se rellene al cargar. Una ranura antigua sigue con su propia distribución.
