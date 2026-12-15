# A-01 · Comprar materiales

**Voyager: Alcaudón 0.52.7.** En el astillero, baja de Alondra y ve por **D0 → H0 → A → A-01**. Acércate al mostrador de ORBE. Usa **Comprar materiales** para gastar créditos de taller y recibir metal; usa **Canje** para la operación contraria. No se compra desde el Atlas ni hace falta tener el AC-01 o el RI-01.

| Operación | Cobre | Hierro |
|---|---|---|
| Comprar materiales: lo que pagas | 1 CR por **1 cobre** | 2 CR por **1 hierro** |
| Canje: lo que recibes | 1 CR por **2 cobres** | 1 CR por **1 hierro** |

El canje también paga 1 CR por una chatarra o por tres esquirlas de iolita. Un hierro comprado y revendido pierde 1 CR; comprar y revender dos cobres también pierde 1 CR. El kit N-01 sigue costando 20 esquirlas libres y el lote de 20 termoxitas sigue costando 10 CR.

## Elegir y confirmar

- **Teclado:** abre ORBE con **E**. Desde el catálogo pulsa **↓** y **Intro** para entrar en Comprar materiales. **↑/↓** eligen el metal; **Intro** confirma una pieza. **←/→** alternan entre Catálogo y Comprar 1. **Esc** vuelve sin comprar.
- **Mando estándar:** abre con **X**. Usa la cruceta (o stick de navegación) para elegir y **A** para confirmar; **B** vuelve. Mantener A no repite el pedido.
- **Táctil o ratón:** abre el mostrador, pulsa **Comprar materiales**, toca la fila del metal y después **Comprar 1**. Tocar la fila no compra. Pulsa **Catálogo** para volver.

El panel muestra el saldo actual, el precio de cada metal, las unidades libres que llevas y el saldo que quedaría al comprar el seleccionado. Cada confirmación entrega **una sola unidad** a una pila no favorita de la mochila de EVA o a un hueco vacío. Si no cabe o faltan créditos, no descuenta nada. No mueve favoritos ni bodega. Para comprar otra pieza, confirma de nuevo. En el juego completo, guarda desde **Pausa → Guardar** antes de cerrar.

[Catálogo](capturas/orbe/catalogo-es.png) · [Hierro seleccionado, sin comprar](capturas/orbe/precios-es.png) · [Mostrador táctil en inglés](capturas/orbe/precios-en.png) · [Recibo](capturas/orbe/recibo-es.png).

## Cuánto se paga realmente en M-01

| Objetivo | Materiales en ORBE si partes de cero | Pago en M-01 | Total si compras todos los metales |
|---|---|---|---:|
| Adquirir el AC-01 | 6 hierros × 2 CR + 4 cobres × 1 CR = 16 CR | 20 CR + esos 6 hierros y 4 cobres | **36 CR** |
| Reparar hasta 10 de casco | 1 hierro + 1 cobre = 3 CR | 1 CR + ese hierro y ese cobre | **4 CR** |

Son dos operaciones en dos mostradores, no nuevas tarifas del taller. Si traes los metales como botín, pagas en créditos sólo los **20 CR** del módulo o **1 CR** del tramo. Todos los enemigos reales, también los planetarios, siguen dando un hierro y un cobre. Se pueden combinar botín y compra: si ya tienes el hierro para reparar, basta comprar un cobre y reservar el crédito del taller. [Botín y reparación](ALCAUDON-METALES.md).

## Probarlo sin tocar tus ranuras

La visita **materiales.html** del cuaderno empieza frente a ORBE con una expedición guardada en 0.51.4: 4 CR, 2 hierros y 3 cobres. Compra un hierro y un cobre: te quedarán **1 CR, 3 hierros y 4 cobres**. Es una muestra temporal; una partida nueva no recibe esos recursos. En el cuaderno, **Juego completo** abre el contenido original del XDC. Para probar el banco con el AC-01 ya instalado hay otra visita, **Presupuesto M-01**.

```sh
python3 make.py && npm run check && npm test
python3 test/orbe_materiales_web.py --xdc voyager.xdc             # Requiere Playwright, Chromium y WebKit
python3 scripts/probar_alcaudon.py --port 8127                    # Cuaderno ES/EN y visitas
```

**Verificación de esta versión:** 300 comprobaciones de modelo aprobadas y 126 archivos JavaScript sin errores de sintaxis. Se probó además el XDC sin conexión en navegadores. Cubren elección, cancelación, repetición deliberada, falta de saldo, mochila llena con favoritos, último hueco, reventa y partidas guardadas. En un recorrido de teclado se abrió una ranura escrita por 0.52.6 sin reescribirla: desde M-02, EVA pasó por A-01 a comprar el par y volvió a M-01. El casco subió de **76 a 86**, el saldo pasó de **12 a 8 CR**, y los favoritos se conservaron después de guardar y volver desde el título. También se recorrió el mostrador con mando en Chromium y con tacto en WebKit. No se ha probado Delta Chat en un teléfono físico.
