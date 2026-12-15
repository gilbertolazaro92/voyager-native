# Control de publicación · cinco versiones separadas

Los cinco XDC contienen sólo `index.html`, `manifest.toml` e `icon.png`, no ranuras precargadas ni recursos de red. Cada ZIP numerado contiene la versión de código correspondiente. Desde la carpeta `voyager/` extraída: `python3 scripts/release.py /ruta/externa/salida` reconstruye su XDC **y** el ZIP. Node comprueba los módulos y contratos; los recorridos Python usan Playwright, Chromium y WebKit con la red desactivada. No sustituyen pruebas con aparatos físicos.

| XDC | Contratos Node | Qué se comprobó al añadirlo |
|---|---:|---|
| 0.32.0 | 172 | Cinco aciertos, octavo tiro desde frío, bloqueo de 120 pasos a 60 Hz, Broca operativa durante el bloqueo. Ranuras de 0.31.1 intactas, dañadas y apagadas. |
| 0.33.0 | 175 | Tres categorías en 1.024 sistemas; fichas consultables antes de viajar. Baja en superficie y cueva natural con el puntero. Se conservan el casco y las bajas al cargar. |
| 0.34.0 | 177 | Huella de suelo, giro, aviso de 60 pasos, esquiva y roca. La rampa y un puesto protegen a EVA. Encuentro jugado contra un R-1 generado. |
| 0.35.0 | 181 | 2.077 corazones en 8.192 tiradas reproducibles (umbral programado: 25 %). Botín parcial y a plena vida, favoritos, bodega, remuneración única de la sonda fija y cuentas independientes. Botín guardado en el suelo y cobrado en A-01. |
| 0.36.0 | 184 | Las 15 compras por 90 CR; saldo cero tras la última. Mediciones de marcha, vuelo horizontal, ascenso y duración. La recarga de escudo y el combustible del vehículo siguen igual. Capacidades superiores a 100 en superficie y astillero sin truncarse al cargar. |

**Continuidad.** Una partida con una excavación en Selene se guarda en 0.31.1 y pasa por las cinco entregas conservando posición, nave, terreno e inventario. Los seis drones de una órbita guardada en 0.33 mantienen sus bajas, cascos y posiciones hasta 0.36; un viaje de ida y vuelta sí inicia otra patrulla. Comparadas las huellas de 24 sistemas / 230 cuerpos: mismo relieve completo, árboles, iolita, rampa, órbitas y salas que en 0.31.1.

**Un caso jugado.** Se situó EVA junto a dos patrullas generadas en ARCYSS-644 para el ensayo de combate. No se inyectaron recursos. Disparos de puntero, recogida por contacto, viaje y canje en ORBE produjeron 3 CR en la 0.35. Abrir esa ranura en la 0.36 mantuvo el saldo y permitió una instalación. La prueba se repitió por separado con teclado, mando y tacto emulado (WebKit, 667 × 297). El arnés de iolita hace su ruta de extremo a extremo desde el menú: mina cinco vetas, compra N-01, funda y vuelve al camarote en Selene.

## Repetir las comprobaciones

Para reproducir exactamente el mostrador histórico, usa las pruebas del ZIP 0.36.0. [Recorrido y comprobaciones actuales entre A-01 y B-01](ALA-B.md).

```sh
python3 make.py && npm run check && npm test
python3 test/casco_migracion.py /ruta/a/voyager-0.31.1.xdc voyager.xdc
python3 test/continuidad_sistemas.py /ruta/a/voyager-0.31.1.xdc voyager.xdc
python3 test/patrullas_migracion.py /ruta/a/voyager-0.33.0.xdc voyager.xdc
python3 test/taller_web.py --base /ruta/a/voyager-0.35.0.xdc --shots build/taller
npm run patrullas && npm run recuperacion && npm run puestos
```

`test/migracion.py` admite toda la cadena de XDC consecutivos; `test/letrero_web.py --base /ruta/a/voyager-0.31.1.xdc` compara la placa y la ruta. Las migraciones de navegador siempre se hacen en **la misma URL**: no implican que un mensajero comparta datos entre adjuntos independientes.
