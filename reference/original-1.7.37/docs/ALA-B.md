# Servicios del astillero · del historial al taller independiente

Cada paquete se construye por separado sobre el anterior. Se conservan el plano procedural, los identificadores de sala y el almacenamiento de cada ranura.

## Ruta en 0.37.0

Desde el muelle cruza a **H0**, el vestíbulo. No hace falta volver a la nave para pasar de un servicio al otro.

| Desde H0 | Placa en español / inglés | Qué se hace allí |
|---|---|---|
| Izquierda → ala A → primera puerta (A-01) | **TIENDA / SHOP** | En el tambor **ORBE 01**, compra un maletín N-01 por 20 iolitas, o abre **Canje** para recibir 1 crédito por cada pieza de chatarra no favorita de la mochila. No se toca la bodega. |
| Derecha → ala B → primera puerta (B-01) | **TALLER EVA / EVA LAB** | Entra, camina hasta la mesa con el casco y pulsa **Usar banco EVA**. Escoge una de las cinco ramas e instala por **3, 6 o 9 CR**, según el nivel. El banco no vende maletines ni canjea chatarra. |

**Controles.** Cruza cada puerta y acciona el banco con **E**, **X / □** en mando o **B** en pantalla táctil. También puedes pulsar el aviso de acción. Dentro del panel, cambia de rama con arriba/abajo, confirma la instalación con Intro o A, o toca la rama y luego **Instalar**. **Dejar el banco**, Esc o el botón de retroceso del mando cierran el panel: sigues junto a la mesa en B-01, sin abrir ningún catálogo.

**Al actualizar.** Si guardaste en A-01, al continuar sigues allí. Ni los créditos ni los niveles instalados en 0.36 se recalculan o se cobran otra vez. En un cliente que aísle el almacenamiento de cada adjunto, dos XDC distintos pueden mostrar ranuras distintas; no borres la anterior. No es necesario pasar por las versiones intermedias.

## 0.36.1 · Historial sin fechas

En **Menú → Historial de cambios**, cada bloque empieza por `VER` y su número. Se mantienen todas las notas en español e inglés, su orden y el desplazamiento. El selector de ranuras no cambia: la fecha y hora siguen identificando cuándo se guardó la partida.

## 0.36.2 · Una placa para la tienda

Desde el vestíbulo entra en el ala A. La puerta se reconoce por **TIENDA** (en inglés **SHOP**), en el hueco que ocupaba el código. Una línea de siete píxeles a 1× sobre una placa de 11 de alto: 41 de ancho en español y 33 en inglés, frente al antiguo cartel de 84. La placa ya no está apilada sobre otra. El foco de interacción coincide con el nombre; A-01 sigue siendo el identificador en el plano y los guardados.

## 0.37.0 · Taller del ala B

Ambas placas usan la misma letra de 5 × 7 y el mismo marco de 11 píxeles. En el nombre de dos palabras las astas de E y L ocupan cuatro píxeles, dejando seis de aire entre las palabras: **TALLER EVA** ocupa 58 píxeles de ancho y **EVA LAB**, 42. No hay una segunda placa de código debajo. El esquema de generación sigue en versión 1; el banco ocupa `S0/B-01/fixture-01`. La cercanía y la sala se comprueban también al realizar la transacción, no sólo al dibujar un botón. Cambian el lugar y el acceso, no los atributos de EVA, la Alondra ni el reparto de enemigos y recompensas.

## Capturas del juego

![La primera puerta del ala derecha, en una ventana de 480 × 255](capturas/ala-b/03-taller-es.png)

[TIENDA en el ala A](capturas/ala-b/02-tienda-es.png) · [SHOP](capturas/ala-b/04-shop-en.png) · [EVA LAB](capturas/ala-b/05-eva-lab-en.png) · [Ficha del Atlas](capturas/ala-b/09-ficha.png).

![EVA frente a su banco: casco, diagnóstico y herramientas en B-01](capturas/ala-b/06-banco-b01.png)

[Panel de módulos con los 3 CR ganados](capturas/ala-b/07-modulos.png) · [Catálogo de ORBE sin acceso al banco](capturas/ala-b/08-orbe.png) · [Historial sin fechas](capturas/ala-b/01-historial-es.png).

## Comprobaciones reproducibles

- **Ediciones sucesivas:** 184 contratos Node en 0.36.1 y 0.36.2; 186 en 0.37.0. Se verificaron 39, 40 y 41 cabeceras del historial respectivamente en cada idioma. Las notas y el desplazamiento siguen disponibles. Las ranuras conservan la fecha y la hora.
- **Recorrido con una ranura 0.36.0:** disparos y recogida de chatarra, viaje y 3 CR en ORBE. Se recuperaron tanto el saldo pendiente de gastar como, en otra ranura, una mejora de escudo ya pagada. Ambas volvieron al mismo punto de A-01. En 0.37.0 se recorrieron las puertas hasta el banco y se instaló una mejora con teclado, mando y tacto, en ejecuciones separadas. Cerrar y recargar devuelve a B-01; no se vuelve a descontar el precio. El canje real y las 15 compras conservan su balance.
- **Dibujo:** dos planos, 36 vistas de cubierta. Comparación a escala 1:1 con 0.36.2: ningún píxel nuevo fuera del banco y de la placa de B. En una ventana táctil de 480 × 255 y otra de 667 × 297 se cotejó la placa bajo el HUD con la misma región del escenario sin interfaz: ambas enteras en español e inglés. Los 1.024 planos de prueba mantienen primero A-01 y B-01, con la puerta de vuelta separada de cada anclaje.
- **Continuidad:** partida de Selene con excavación conservada a través de las tres entregas; 24 sistemas y 230 cuerpos con las mismas órbitas, salas, terreno, rampas y vetas que 0.36.0. Sin red en las pruebas con Chromium y WebKit. Son emulaciones, no certificación de un teléfono físico ni del almacenamiento compartido entre adjuntos de un mensajero.

Desde las fuentes extraídas, con Node, Python, Pillow y Playwright:

```sh
python3 make.py && npm run check && npm test
npm run historial
npm run letrero -- --base /ruta/voyager-0.36.2.xdc
npm run taller -- --base /ruta/voyager-0.36.0.xdc
npm run puestos
python3 scripts/release.py /ruta/externa/de/salida
```
