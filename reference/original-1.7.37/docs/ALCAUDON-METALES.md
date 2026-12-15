# Hierro y cobre para Alondra

## 0.52.5 · Botín uniforme

Cada enemigo real derrotado deja **1 hierro y 1 cobre, siempre**. No hay una segunda tirada ni un metal más raro. Si recoges seis bajas a pie desde cero, tendrás 6 hierros y 6 cobres: **M-01 pide 20 CR, 6 hierros y 4 cobres** por el AC-01. Reserva los metales para el módulo y vende la chatarra libre en ORBE (1 pieza = 1 CR) si te faltan créditos.

| Dónde | Cómo recuperar los metales | Qué no cambia |
|---|---|---|
| Superficie, praderas y cuevas | Acércate a los restos de drones, monociclos R-1 y de la sonda del puesto. | La patrulla sigue dejando 1–3 chatarras y la misma tirada de corazón. Los restos sin recoger persisten al guardar en esa visita; cambiar de cuerpo los abandona. Rearmar la sonda fija no paga dos veces. |
| L-07, D-12 y Estación Nácar | Pasa junto a los restos del Agrimensor, la Lapa, el Husillo o el Custodio. Si no cabe un metal, puedes volver por él. | 2 chatarras en L-07/D-12, 3 en Nácar; el contenido de los cofres es independiente. |
| Ruta entre planetas y lunas, con el AC-01 instalado | Cada derribo suma 1 hierro y 1 cobre al salvamento. Tras los tres, **Recoger y seguir** entrega 3 hierros, 3 cobres y las 3 chatarras de victoria. | Retirarse o ser remolcado no entrega botín. El simulador no da metales. Si no cabe en la mochila, se intenta la bodega y se reserva el resto hasta que haya hueco. |

Guardar y cargar no vuelve a sortear ni duplica lo recogido. Las pilas favoritas se respetan. Las bajas ya resueltas en versiones antiguas no reciben metales retroactivos. No hay que instalar el módulo para obtener metales a pie. En **0.52.5** el taller todavía repara sólo por créditos.

[Restos de la Lapa](capturas/metales/restos-d12.png) · [Recogida en D-12](capturas/metales/recogida-d12.png) · [Manifiesto de victoria](capturas/metales/salvamento-0525.png). Capturas en el XDC.

**Pruebas de la 0.52.5:** 286 comprobaciones de modelo. En Chromium, un R-1 de superficie dio los dos metales después de guardar el botín en el suelo; en la ruta D-12 → Nácar se conservaron por separado metales de cofres y guardianes. Una partida de 0.52.4 conservó su chatarra pendiente sin recibir un segundo premio al cargar. El viaje P3 → P5L0 dio tres pares una sola vez. Se comprobó también el simulador sin premio y la retirada con una baja sin liquidar. WebKit probó recogida, carga y remolque. No se probó un teléfono físico.

## 0.52.6 · El casco también necesita repuestos

En **D0 → M-01 → banco → Alcaudón → Presupuesto**, cada tramo de **hasta 10 puntos de casco** cuesta **1 CR + 1 hierro + 1 cobre**. Se redondea hacia arriba una sola vez para la cantidad que confirmas. El presupuesto compara **Disponible**, **Tramo** y **Total** con una columna para cada recurso. Consulta o cancela gratis. El taller comprueba los tres recursos al confirmar: si falta cualquiera, no descuenta los demás. Sólo acepta metales **no favoritos de la mochila de EVA**, igual que para el módulo; no consume desde la bodega ni desde cofres. La armería M-02 sigue cobrando sólo créditos.

| Casco antes | Acción | Casco después | CR | Hierro | Cobre |
|---:|---|---:|---:|---:|---:|
| 76 | Un tramo | 86 | 1 | 1 | 1 |
| 76 | Reparar todo | 100 | 3 | 3 | 3 |
| 99 | Reparar todo | 100 | 1 | 1 | 1 |
| 100 | Ya íntegro | 100 | 0 | 0 | 0 |

**Si te remolcan sin repuestos:** el casco no se repara gratis. Sal del puerto hacia un planeta con patrullas y baja con EVA: ni ese tramo desde el puerto ni su regreso activan intercepciones. Puedes conseguir los metales a pie y vender chatarra para los créditos. Si los tienes en la bodega o marcados como favoritos, pásalos a la mochila o desmárcalos antes de pagar.

**Prueba rápida:** la visita `reparacion.html?idioma=es` parte de una expedición de muestra guardada frente al banco después de una victoria en 0.52.5. Se recuperaron tres pares en P3 → P5L0 y se volvió a M-01. Quedan **12 CR, 3 hierros libres, 3 cobres libres**, un hierro y dos cobres favoritos y casco **76**. Elige **Reparar todo** para comprobar que quedan **9 CR**, los favoritos intactos y casco **100**. No se tocan las ranuras del juego completo ni se regalan estos recursos en una partida nueva.

[Presupuesto ES](capturas/metales/materiales-es.png) · [Presupuesto táctil EN](capturas/metales/materiales-en.png) · [Recibo](capturas/metales/recibo-es.png).

```sh
python3 make.py && npm test
python3 test/reparar_metales_web.py --xdc voyager.xdc
python3 scripts/probar_alcaudon.py --port 8126
```

**Validación de la 0.52.6:** 290 pruebas de modelo aprobadas. El mostrador se recorrió con teclado, mando y tacto (Chromium y WebKit). El presupuesto de 24 puntos se canceló sin cargo y se pagó tanto junto como en dos tramos. Tras guardar y volver desde el título se conservaron el casco reparado, 9 CR y los favoritos. Otra partida con casco cero y sólo metales favoritos llegó remolcada: no hubo cobro ni reparación gratuita. La muestra portátil completó la reparación en un iframe sin red. No se ha probado dentro de Delta Chat en un teléfono físico.

## 0.52.7 · Comprar los metales que faltan

ORBE vende cobre a 1 CR y hierro a 2 CR por unidad en **Comprar materiales**, no en Canje. El botín uniforme sigue disponible y M-01 no cambia de tarifa. [Precios de compra y reventa, controles y ejemplos](ORBE-MATERIALES.md).
