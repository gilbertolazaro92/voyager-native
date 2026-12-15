# Acta de pruebas · 1.0.0-alpha.2, candidata local

**Artefacto probado:** `voyager-1.0.0-alpha.2.xdc`, SHA-256 `ad402467c72d7cd9fa524c41fe1698a39dcecd4a3e9c5ac79846fea663f97efe`. Los navegadores ejecutaron el `index.html` extraído de este XDC. No se usó el fichero de desarrollo en lugar del paquete.

## Un viaje completo con dos pilotos

Chromium **159.0.8154.6** y WebKit **27.2**, almacenamiento nativo por perfil, puente de mensajería controlado por el arnés. Semilla `123456789`. Se repitió la secuencia primero con **Ada** como creadora y después con **Luz** como creadora.

| Paso | Resultado observado |
|---|---|
| Salida | Ambas EVA entraron por primera vez en `G00/S0/D0`. Ada compró la mejora en el banco B-01 y el núcleo en M-01. Las cuentas empezaron sin RI-01. Salud máxima: Ada **120**, Luz **100**. Cada una embarcó y despegó en su Alondra. |
| Rumbo | Ada compartió `G00/P0`. Luz lo marcó sin moverse, consumir combustible ni cambiar la mochila. El aviso y la marca continuaron tras reabrir. Retirar el aviso no retiró la marca aceptada; ésta siguió ahí incluso al volver sin poder leer el historial. |
| Cruce | Se invocaron la instalación y la recarga normales del juego: 60 unidades de RI-01. Con cuota local agotada se rechazó el salto **sin cobrar**. En el salto real a `G01` se guardaron origen `G00`, avance **0,700 s** y reserva **40**. Setenta pasos de simulación en segundo plano no avanzaron el cruce. Tras reabrir y ejecutar los dos pasos del botón Entrar se leían **0,733 s**, aún en el cruce. Llegada con **40**; segunda reapertura sin otro débito. La vuelta **ordenada aparte** a Sol dejó **20**. |
| Galería | Luz viajó, aterrizó y salió a pie en `G00/P0 · ZYXYSS-269`; abrió una galería de **5 × 4** casillas. Cierre con 20 pendientes. Reapertura incluso sin poder leer el historial: terreno y mochila intactos. Tras recuperar el receptor se compartió el lote. Dos entregas no duplicaron nada. |
| Reencuentro con el mundo | Tras cerrar a la minera, la otra piloto terminó el salto, regresó y aterrizó: las **67.392** casillas tenían el mismo SHA-256 `f3cba2145909eefad11ba894eca574fb5e7c2abeeb87730a0646badd5b567571`. El barrido real `moveSuit` pasó de **x=136 a x=196**, apoyado y con una pared al final; sin mineral añadido a la mochila de la visitante. Las ranuras y el diario de Individual no cambiaron. |

## Mundo, economía y resolución

- Con la radio simulada intercambiando poses reales, la segunda Alondra **aterrizó sobre la misma huella** en la que ya estaba la primera. Separadas las rampas, EVA caminó de **x=109 a 141,1** a través de otra EVA y su nave en **x=128**. Usar la rampa ajena no la embarcó. La propia sí la llevó a cabina y volvió a bajarla; la otra piloto seguía en tierra. Dos extracciones locales independientes de una veta de termoxita dieron **5 y 5**. Después del gasto de dos unidades, la recarga, ecos repetidos y una llegada tardía: **3 / 5 / 0**. Inyectar un fallo de almacenamiento durante el golpe devolvió terreno y mochila a su situación previa; no salió un cambio huérfano.
- Se excavaron **10 bloques** bajo el apoyo guardado de EVA. La primera caída al reabrir conservó salud **100**; una caída normal desde la misma altura dejó **91**. No se restauró el suelo.
- En la luna `P0L0`, dos instalaciones N-01 independientes dieron una disputa. Un bloque bajo la zapata en **(59,155)** se abrió antes de conocer la casa; el hueco siguió existiendo bajo el hábitat. Al llegar la otra reclamación, la ocupante salió al umbral. Votos diferentes abrieron una segunda ronda sin cobro. Tras recarga, el acuerdo unánime dejó **una sola** vivienda de Mar, **MAREA SUR**. La reclamante que cedió recibió **1 kit y sus 7 cobres favoritos** después de volver: había cerrado antes del último voto y la devolución sobrevivió a otra reapertura con la mochila llena. Se entregó al liberar sitio. Repetir el historial y reabrir no repitió la devolución. Visitar la vivienda no permitió usar placa ni almacén.
- Una tercera instalación hecha sin conocer el acuerdo reabrió sólo **Mar / Noa**, no a la piloto que ya cedió. La ficha lunar pudo leerse desde D0 sin añadir esa luna a las visitas del lector. La visitante cerró después en la habitación de Mar. Al volver con la disputa ya registrada reapareció **fuera, en x=1095**, el umbral. En el mismo ensayo se instaló y visitó un **segundo hábitat en el planeta P0**, independiente del lunar; un nuevo plano sobre la colonia conocida no comprometió otro kit.
- En lógica pura: **720 permutaciones** con duplicados de las dos solicitudes y las dos vueltas de votación. Una vista parcial no decide; un voto en la bandeja no consuma una reserva. Se mantienen las pruebas separadas de propuestas y votos de **origen** de la alfa anterior.

## Regresión y repetición

`npm run check` y **454** comprobaciones de `npm test`. La suite de muelle comprobó nuevamente la expedición por adjunto, las diez salas, presencia/expiración, una sola escucha cuando el historial está sano, ausencia del creador, semilla `0` y `4294967295`, sin directo y recuperación de cuota local. En Individual se verificó **alpha.1 → alpha.2** en teclado y tacto: cancelar no escribe, exportar tres partidas, importar sin pisar las locales y volver al cliente anterior. Se reabrieron las tres visitas de la serie anterior (recicladora, D-12 y AC-01) sin tocar la ranura ocupada. El panel de equipo pasó **216** comprobaciones de pintura por motor, en español e inglés. Ninguna excepción JavaScript ni petición externa inesperada en los ensayos multijugador.

```sh
python3 make.py
npm run check && npm test
python3 test/travesia_web.py --xdc voyager.xdc          # viaje en ambos sentidos de autoría + terreno/colonias
python3 test/muelle_compartido_web.py --xdc voyager.xdc
python3 test/partidas_web.py --base /ruta/a/voyager-1.0.0-alpha.1.xdc
python3 test/ajuste_web.py
python3 test/visitas_ajuste_web.py
python3 scripts/release.py /ruta/fuera/del/proyecto
```

Python con Pillow y Playwright (Chromium y WebKit instalados) y Node. El arnés aprovisiona el **precio** de algunas compras, los kits de ensayo y las coordenadas de golpes/caídas: no pretende certificar que dos humanos reunieron a mano todos esos recursos. El viaje desde D0, las transiciones de nave, el guardado local, el cobro del salto, las extracciones, la física, la fundación y los votos sí usan los componentes jugables. Un dispositivo por piloto; no se ha certificado la edición simultánea del mismo piloto desde dos dispositivos, pérdida total de almacenamiento ni comportamiento a escala de un chat masivo.

**No se ha acreditado la entrega entre dos clientes reales de Delta Chat.** La [lista de aceptación en chat](TRAVESIA-COMPARTIDA.md#prueba-pendiente-en-dos-delta-chat-reales) es la condición para proponer una publicación. Una previsualización en el navegador sin puente no cumple esa condición.
