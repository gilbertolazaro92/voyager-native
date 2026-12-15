# El letrero de la tienda · Voyager 0.31.1

> Referencia histórica. Desde la 0.36.2 hay [una placa compacta en lugar del código](ALA-B.md).

**Astillero solar → Muelle → Vestíbulo → Ala A.** Mira la pared del pasillo: la puerta que lleva al tambor ORBE 01 tiene un letrero **TIENDA** y, debajo, la placa **A-01**. En inglés se lee **SHOP**. No hace falta acercarse hasta que aparezca el botón de interacción para identificarla.

![TIENDA y A-01 en dos líneas sobre la puerta del pasillo del ala A](capturas/letrero/01-tienda.png)

[La misma puerta en inglés](capturas/letrero/02-shop.png) · [Vista en el marco táctil apaisado](capturas/letrero/03-tienda-movil.png)

Es una placa de la cubierta, no un botón. Camina hasta la puerta y usa **E**, el botón oeste del mando o **B** en táctil como antes. Las hojas pueden abrirse sin tapar el letrero. La puerta de salida dentro de A-01 sigue indicando el ala A; las demás puertas conservan su destino. ORBE mantiene el precio de **20 esquirlas** por maletín y la [ruta de prospección y fundación](PUESTOS.md).

## Qué se probó

- **Cambio localizado.** El dibujo está en `src/game/yard_decks.js`. Sólo se aplica al paso `A → A-01`; reutiliza la traducción `shopShort` y la fuente de píxel del juego. No se cambian planos por semilla, campos de guardado, inventario, controles ni combate. La placa forma parte de la lámina de la galería, que ya se guarda en caché por idioma.
- **Comparación de imagen.** A escala 1:1 se cotejaron con el XDC 0.31.0 las 36 vistas en español e inglés de dos planos de estación, uno con techo mínimo y varias puertas en A. Se verificaron los píxeles de las letras grandes y del código. Fuera del rectángulo de la placa, las cubiertas comparadas resultaron idénticas.
- **Uso desde una partida anterior.** En Chromium, el XDC 0.31.0 llegó desde el menú hasta el ala A con las entradas del juego y escribió la ranura 2. En la misma URL, el XDC 0.31.1 abrió **Continuar**. Se cotejaron sala, posición, plano de puertas, mochila, bodega y combustible; después se entró en A-01, se abrió ORBE y se regresó al pasillo. La lectura no sobrescribió la ranura ni creó otra. La compatibilidad presupone acceso al mismo almacenamiento; dos adjuntos separados de un mensajero pueden no compartirlo.
- **Táctil y regresión.** Con WebKit, marco de 667 × 297 puntos CSS y tacto emulado, se repitió la entrada desde un punto del mismo recorrido. En el XDC nuevo se volvió a jugar la expedición de iolita hasta el guardado del puesto lunar. Sin solicitudes HTTP(S) ni excepciones JavaScript en esos recorridos. No es una prueba en un teléfono físico.

```sh
python3 make.py && npm run check && npm test
npm run letrero -- --base /ruta/voyager-0.31.0.xdc --shots build/letrero
npm run puestos
```

Sin `--base`, la prueba del letrero crea una partida, lee las letras en la cubierta y prueba la visita en la versión actual. [Decisiones de las versiones 0.32–0.36](RUTA-ROBOTS.md): el ajuste a cinco impactos no formaba parte de la 0.31.1.
