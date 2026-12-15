# Verificación · Paisajes de expedición

Referencia: `voyager-0.19.0.xdc` del Atlas. Las cuatro ediciones son acumulativas; cada ZIP editable incluye el XDC que recompila. No hay red, paquetes npm de ejecución ni texturas remotas en la partida.

| Versión | Comprobaciones Node | Tamaño XDC (B) | SHA-256 del jugable |
|---|---:|---:|---|
| 0.20.0 | 141 | 247218 | `1235d1ff0bfcc1f5a0fe5baebd238ba5fb13bfcdf16285eb7700e9c195e6dd06` |
| 0.21.0 | 141 | 254965 | `fad1bcbcbd0f4a912a7982db60854c7689dfa55293ee10f991d671a2d14af84a` |
| 0.22.0 | 141 | 257976 | `ea5fe9de28b277a2ba0952d5a1e5649bd35257cbb2f716db4f88017c48e00a5c` |
| 0.23.0 | 144 | 261942 | `8187db8112cff378a1a779084d226f927b1e874d7eb9579dcbed9c216529e6bd` |

## La misma escena, no sólo una imagen parecida

Arcorn-785 (P2), sistema `123456789`, cuerpo `123666264`, pradera, 10:52, cámara `(5312, 2300)`, zoom 1 y mundo lógico de 480×270. Se renderiza en Chromium el XDC que se entrega, también el 0.19.0 original, con el mismo reloj y el mismo encuadre. Se comparan estado, actores, herramienta y composición. No se coloca ningún árbol ni se despeja el terreno para la captura de la nave.

- Los cuatro dibujos de la capa EVA + Alondra + herramienta, sobre alfa, son idénticos al Atlas. En el compuesto, sobre 10.066 píxeles de máscara opaca, 0.20–0.21 tienen cero diferencias; en 0.22–0.23 hay **un** píxel cuyo verde difiere en una unidad por redondeo al componer sobre el nuevo horizonte. No se ha cambiado el modelo para compensarlo.
- Con la misma semilla, el render inmóvil se repite sin cambios. En el encuadre, 40 placas cacheadas; mover 0,1 píxeles sin cruzar el redondeo no obliga a repintarlas. El límite es de 256 sectores por cuerpo. Extraer el apoyo en x=0 invalida la placa local y el vecino al otro lado del mundo, no una placa lejana.
- En 8 sistemas se compararon 69 cuerpos, entre ellos 27 lunas: todas las casillas, tipos de terreno, filas de superficie, biomas, aparición y datos de 398 árboles y 588 matas coincidieron con el generador del Atlas. No es una prueba exhaustiva de todas las semillas. Los fuentes de `eva_model`, `alondra_model`, `actor_terrain`, `actor_fx`, `player`, `ship`, `orbital_climate`, `landing_radar`, `boot_trail`, `celestial`, `selene`, `starsystem`, `inventory` y `mining` se compararon byte a byte con 0.19.0.

## Pruebas de campo del jugable final

- **Superficie.** Un roble real: aciertos en 3.846 píxeles opacos de su dibujo muestreado y 6.010 de espacio no seleccionable. Con el ratón se taló sobre el tronco; con la herramienta se recogió una hoja visible. Se comprobó que excavar bajo una raíz intacta no tira el árbol y que retirar su propio apoyo sí deja madera. Una semilla del inventario dio el brote, el árbol joven y el adulto en la misma columna; las capturas usan el reloj de crecimiento del juego sin asignar la fase.
- **Horizontes.** Siete familias del fondo continental y de regolito probadas, con selección lunar diferenciada; los cinturones se reutilizan al andar, cierran su circunferencia sin salto y desaparecen en órbita. La calidad más baja dibuja un cinturón y la más alta tres; la prueba cuenta las propias capas enviadas al lienzo, no pintar más rectángulos para simular calidad.
- **Excavación.** En la columna 143 se abrieron con cuatro pulsaciones mantenidas las filas 155–158. EVA cayó por el hueco real hasta el apoyo en la fila 164. La luz en la boca de la cámara pasó de 0 a 1,75 en la escala interna de 0–6; la pared del fondo dio «aire», sin recompensa. Se guardó dentro y se restauraron los mismos cortes y los mismos píxeles de pared. En otra cámara, la inclusión real de hierro `(143,178)` se agotó y entregó una piedra conforme a la tabla original; no se inventó un metal de inventario.
- **Marcas.** Con progreso 0, cuatro esquinas, 48 píxeles y ninguno fuera de sus esquinas. A 0,30 y 0,96 se contaron 8 y 19 píxeles de fisura fuera de las esquinas; ninguno se salió del bloque. Las marcas se dibujan por encima del punto de contacto del haz. En un corte de ensayo de hielo/piedra, 32 perfiles transversales dieron una sola unión irregular, nunca un doble borde.
- **Calidad.** Las seis calidades, desde ultrabajo hasta supremo, a 0,75× y 1,8×. No cambió la matriz de materiales. En el subsuelo cerrado un temporal forzado no pintó copos ni velo. La luz de la boca dobla por aire, no atraviesa un tabique, y se apaga al taparlo en el ensayo de geometría; probado también a través de x=0.

## Regresión de juego y guardado

Las cuatro versiones pasaron la regresión Node y la batería de Chromium 159.0.8154.6 sobre el HTML extraído de cada XDC: teclado y ratón, tacto apaisado 844×390, iframe de origen opaco sin almacenamiento ni puente y mando estándar emulado. El recorrido incluye superficie, rampa, ascenso continuo, mapa, inspección y confirmación de viaje, llegada, combustible y emergencia. También radar, huellas, planeta padre en el cielo y misión opcional de Selene: llegar, extraer la faceta real con la herramienta, reparar, guardar y volver. Se comprobaron desconexión y reconexión del mando. **0 excepciones JavaScript sin capturar y 0 peticiones HTTP(S)** durante esas pruebas sin conexión.

En una misma URL/almacenamiento de ensayo se abrió una ranura 0.19 en 0.20 → 0.21 → 0.22 → 0.23: órbita lunar, nave con 43 de combustible, jet con 31, salud 76, escudo 54, inventario, catálogo, excavación y estado de Selene conservados. No se presupone que dos adjuntos de un mensajero compartan esa ranura. No se hicieron mediciones de FPS ni pruebas en teléfono, mensajero o mando físico.

## Repetir las comprobaciones

```sh
python3 make.py
npm run check && npm test
python3 test/webview.py
python3 test/paisaje_web.py --base /ruta/voyager-0.19.0.xdc --shots build/paisajes
python3 test/territorio.py /ruta/voyager-0.19.0.xdc voyager.xdc
python3 test/migracion.py /ruta/voyager-0.19.0.xdc /ruta/voyager-0.20.0.xdc /ruta/voyager-0.21.0.xdc /ruta/voyager-0.22.0.xdc voyager.xdc
```

Requisitos: Python 3.11+, Pillow, Node y, para el navegador, Playwright con Chromium. Para empaquetar: `python3 scripts/release.py ../entregas`. Las capturas reproducibles están en `docs/capturas/paisajes/`, los protocolos en `test/` y la descripción técnica en [PAISAJES.md](PAISAJES.md).
