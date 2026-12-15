# Validación · Inventario y bodega

Tres ediciones acumulativas sobre **0.23.0 Galerías**. El XDC de cada una se extrajo, se jugó en Chromium sin red y se comparó byte a byte con el obtenido desde su proyecto editable. El XDC sólo contiene `index.html`, `icon.png` y `manifest.toml`.

| Edición | Contratos Node aprobados | Bytes XDC | SHA-256 del jugable |
|---|---:|---:|---|
| 0.24.0 · Manejo de pilas | 146 | 266908 | `727e296a10ae842f84d27a991d1b8f8e092eee177a2fdcad75c31e2f56cf7193` |
| 0.25.0 · Orden y favoritos | 148 | 267948 | `71f68b3dbf70f50e99ed6c4e79f1a3ccb85e37f59f11c4c2c00fe8ac533c259d` |
| 0.26.0 · Bodega de Alondra | 154 | 272489 | `90c80cdc3a8cb9416ab1475925253cb335f6f23fbd489138c09ae2e6237e2a08` |

## Casos con resultado observado

| Operación | Resultado |
|---|---|
| Dividir 41 piedras por la mitad | Salen 21 y quedan 20. Si sólo faltan tres para llenar el destino, viajan tres. Una colocación inválida no cambia el origen. |
| Semillas | Selección, arrastre y cancelación no gastan unidades. Plantar en terreno apto gasta una del hueco elegido. En suelo estéril no gasta ninguna. |
| Orden y cintas | Orden estable por categoría y nombre visible en ES o EN. Un hueco marcado no se mueve ni se rellena al organizar o transferir. La marca acompaña a un movimiento manual. |
| Enlace exterior | Con la rampa a X=4, tanto +10 como −10 cuadros permiten depósito, también al cruzar X=0. +11 y −10,001 lo bloquean. En vertical: +10 sí; +10,001 y −11 no. En diagonal: (6,8) sí; (6,8,01) y (8,8) no. No es la zona de embarque. |
| Capacidad | 31 pilas de madera llenas + 52 piedras en la bodega. Al ofrecer 40 piedras entraron **12**; las otras **28** permanecieron en su casilla. Bodega final: **2.048/2.048** unidades. Al retirar hacia un saco que admite sólo 2, el resto se conserva en la nave. |
| Apilar coincidencias | Un destino vacío no admite el atajo. El pedido colectivo usa sólo tipos presentes antes de pulsar; la cantidad elegida para el envío individual no limita ese pedido. En la captura de la pradera se transfirieron 32 piedras y 19 maderas (**51**), no el resto del saco. También se probó un pedido parcial de 49 unidades con huecos y pilas protegidos. |
| Sin automatismo | Minar con el saco lleno junto a la rampa no cambió el tile ni añadió nada a la bodega. Al liberar una casilla, el material real entró en el saco, no en la nave. |
| Permisos | En el exterior próximo, pestaña de bodega consultable pero sin retirada, movimiento, orden ni marcado remotos. Cabina en tierra y vuelo: bidireccional. Sin enlace durante la pasarela y apertura/cierre. |
| Viaje y ranuras | Un cristal favorito colocado en el hueco 32 conservó su ubicación y unidades al recargar el navegador y viajar a otro cuerpo y volver. Nueva partida: mochila y bodega vacías. Ranura antigua: conserva el saco y carga una bodega vacía. |

`test/carga.js` añade 2.048 operaciones reproducibles sobre un saco y otras 4.096 alternando dos contenedores; conserva los totales por material y todas las pilas entre 1 y 64. `test/carga_web.py` usa la interfaz de cada XDC para arrastrar, cancelar, cambiar el foco con mando, activar botones, paginar y enviar. Incluye teclado en inglés, tacto emulado en **844×390** y **480×255** apaisados, cancelación del sistema y dos dedos. No son mediciones en un teléfono o mando físicos.

## Regresiones fuera del inventario

- `test/webview.py`: vuelo continuo, aterrizaje normal y de emergencia, estación Selene, navegación de mapa, modo táctil y mando estándar; también un iframe opaco sin puente ni persistencia. En los tres jugables: **0 peticiones HTTP(S) y 0 excepciones JS** en Chromium 159.0.8154.6.
- `test/migracion.py` y `test/carga_slots.py`: cruce bajo la **misma URL de ensayo** de 0.23→0.24→0.25→0.26. Se mantienen la excavación lunar, posiciones, combustible, tripulación y materiales; la división de una pila y su favorito se conservan al pasar de versión. No se promete que adjuntos distintos de un mensajero compartan almacenamiento.
- `test/territorio.py`, 0.23 contra 0.26: 8 sistemas, 69 cuerpos (27 lunas), 398 árboles y 588 matas. Mismos terrenos, materiales, biomas y puntos de llegada. `test/paisaje_web.py`: en el encuadre aprobado, capa de actores y herramienta idéntica; **0 diferencias entre los 10.066 píxeles opacos** de la composición. Pasaron también galería real, mena agotable, soporte de raíces, 7 familias de horizonte y 32 juntas hielo/roca. No se modificaron los modelos de EVA/Alondra ni el catálogo de botín.

## Repetir

```sh
python3 make.py
npm run check && npm test
python3 test/carga_web.py --shots build/carga
python3 test/webview.py
python3 test/paisaje_web.py --base /ruta/voyager-0.23.0.xdc
python3 test/territorio.py /ruta/voyager-0.23.0.xdc voyager.xdc
# Suministra los cuatro jugables en orden a migracion.py y carga_slots.py.
python3 scripts/guia_carga.py ../Voyager-guia-de-inventario-y-bodega.pdf
```

Las capturas de `docs/capturas/carga/` son del XDC en ejecución. Las combinaciones de materiales se preparan para mostrar o ensayar operaciones concretas; no son equipamiento inicial ni nuevos recursos del mundo. `guia-mochila.png` muestra 19 maderas seleccionadas, `limite-parcial.png` muestra las 28 que quedan y `cabina-pagina-2.png` la segunda página real de Alondra. Véase [reglas y controles](CARGA.md).
