# Alfa 6 · Verificación de Pausa y comunicaciones

**Paquete:** `voyager-1.0.0-alpha.6.xdc` · **645 762 bytes** · SHA-256 `c4ed4f7a5f279897ba65c7a70a3b025c44be58e9c3c05ac4fa16b40cfea3286b`. La prueba usa el HTML dentro del XDC. Chromium 159.0.8154.6 y WebKit 27.2 ejecutan el juego con almacenamiento y criptografía nativos; el mensajero y el reloj de prueba están simulados. Ningún resultado de esta acta es una prueba física en Delta Chat ni una auditoría de seguridad.

### Lo que se observó en el juego

| Caso | Resultado |
|---|---|
| Símbolos ausentes en Pausa | En Alfa 5 el marco existía, pero la celda del Atlas y la de Chat tenían **0 / 0 píxeles de tinta**. En Alfa 6 tienen **27 / 29**. Continuar, Ajustes y Salir conservaron **31 / 18 / 33**. Misma medición sobre el lienzo real en teclado ES y táctil EN. |
| Acceso y lecturas | Ya no existe el botón flotante ni su zona pulsable; J y LB+RB no abren Chat. Entrar por Pausa con teclado, tacto y mando abre el selector neutral. Cerrar vuelve a Pausa. Sólo entrar en Grupo lee el grupo y anuncia «chateando» si hay directo. |
| Mensaje o solicitud personal | Tres perfiles recibieron el mismo historial repetido. Sólo Iria vio **«Solicitud personal»**; aceptar/cotejar no generó avisos de texto. Dos textos verificados formaron un solo **«2 mensajes personales»**, sin remitente ni contenido del mensaje en el HUD. Noa no obtuvo avisos personales. |
| Duración y colisiones | Justo antes de 4 s el aviso aún se ve; pasado ese límite se sustituye por los iconos y sus cifras. Los ecos no reinician el plazo ni duplican lecturas. Los bordes inferiores del carril permanecieron por encima o al ras del inicio del escenario y del lienzo en 320×200, 480×270, 667×297 y 844×390 CSS px. Los contadores y el texto del aviso no invaden otros elementos de la banda. |
| Silenciar / reactivar | El interruptor del selector no abre Grupo. En el perfil silenciado llegaron públicos sin aviso, se acumularon en Grupo y Personal siguió avisando incluso sin canal en vivo. Al reabrir persistió el silencio; al reactivarlo no hubo ráfaga vieja. El próximo mensaje público sí avisó. |
| Regreso sin reproducir el historial | Iria tenía dos personales ya anunciados y aún sin leer. Recibió dos más y uno de Grupo en ausencia, con Grupo silenciado. Al volver vio **«Al volver: 2 personales»**, con cuatro personales sin leer. Reapertura sin novedades: marca 4, **sin otro resumen**. Con Grupo activo y otra ausencia: **«Al volver: 1 personal · 2 de grupo»**. |
| Pausa en el salto | Un mensaje personal no paró el viaje ni tapó la tecla de Pausa. El control táctil abrió el menú, no directamente el chat. El reloj de salto, combustible y carga se mantuvieron mientras se leía; al continuar se llegó a G01 sin otro débito. En la regresión de radio, la otra EVA recorrió H0 mientras el piloto estaba en pausa. |

### Contrato de lectura local

La banda ocupa su propia fila fuera del lienzo en Multijugador: no se buscan coordenadas a ojo encima de los indicadores. El tamaño jugable no cambia al recibirse un mensaje. El visor no recibe el texto ni un nombre para componer los avisos. Cuenta las filas nuevas del grupo y, en Personal, sólo la proyección validada de solicitudes accionables y mensajes autorizados del buzón descifrado. No interpreta un sobre crudo que circula por el grupo como «mensaje para mí».

El registro local de **aviso atendido** es independiente de **mensaje leído**. Se conserva con la fila correspondiente para reconocer repeticiones; en Personal no se crea una lista en claro de nombres, permisos o textos. Reabrir espera a cargar el lote inicial del buzón. La preferencia de Grupo se guarda por origen de expedición, semilla y piloto en el almacenamiento de este dispositivo. Si no se puede guardar, el selector avisa de que el cambio sólo vale para la sesión. No hay un mensaje de protocolo de «notificación», `notify`, sonido ni confirmación pública de lectura. Los clientes y los dispositivos comprometidos siguen fuera de las garantías descritas en el [acta de Personal](PRUEBAS-ALFA-5.md).

### Regresión en el mismo XDC

Pasaron las once suites de navegador del cierre: los iconos, los avisos, la radio, el chat personal, la prueba independiente de cifrado, muelle y votos de origen, Travesía, las franjas y fichas previas, las partidas de Individual, su representación de equipo y las tres visitas preparadas. Los 60 mensajes de grupo siguieron accesibles; los 55 nuevos no se contaron dos veces. Seis dibujos clásicos coincidieron píxel por píxel por motor con Alfa 5; dos fichas de la edición anterior conservaron H0 y sus recursos. En el ensayo de interfaz pasaron 216 comprobaciones de pintura en cada motor. Las ranuras de Individual no cambiaron al usar comunicaciones multijugador.

Para el sellado se reconstruyen XDC y ZIP desde una extracción a la que se le eliminan el HTML, el icono y el XDC generados. La comparación de ambos binarios y la suite de lógica (473 comprobaciones heredadas y cuatro nuevas) deben pasar antes de publicar. Las sumas finales de ambos archivos se entregan junto al proyecto.

### Repetir la prueba

Desde el ZIP editable, en la carpeta `voyager/`. Python con Pillow y Node para construir; Playwright para Python con Chromium y WebKit para las pruebas de navegador. No necesitas instalar el proyecto en un servidor ni activar un CDN.

```sh
python3 make.py
npm run check && npm test
python3 test/pausa_iconos_web.py --xdc voyager.xdc
python3 test/avisos_web.py --xdc voyager.xdc --shots /tmp/capturas-voyager
python3 test/personal_web.py --xdc voyager.xdc
python3 test/radio_web.py --xdc voyager.xdc
python3 test/private_crypto_web.py
python3 test/muelle_compartido_web.py --xdc voyager.xdc
python3 test/travesia_web.py --xdc voyager.xdc
python3 test/franjas_web.py --xdc voyager.xdc --base /ruta/alpha.5.xdc
python3 test/partidas_web.py --xdc voyager.xdc --base /ruta/alpha.5.xdc
python3 test/ajuste_web.py --xdc voyager.xdc
python3 test/visitas_ajuste_web.py
python3 scripts/release.py /ruta/de/salida
```

`--base` es el [XDC oficial de Alfa 5](https://drive.google.com/file/d/1AASLbZFCRayL0CZtw-GUdz2-QIrnzEzR/view). `pausa_iconos_web.py --base --xdc /ruta/alpha.5.xdc` reproduce el fallo original. El proyecto incluye la biblioteca HPKE y su licencia. Las capturas se tomaron con pilotos ficticios. El anexo `docs/archivo/desarrollo-alfa6.zip` conserva el trabajo preparatorio y registros de verificación; no hace falta abrirlo para jugar, editar o reconstruir.

### Pendiente: dos o tres dispositivos reales

Envía la Alfa 6 **una vez** en un mensaje nuevo del grupo de prueba. En el mismo adjunto, cotejad las claves de la pareja por otra vía de confianza. Haced la prueba con texto ficticio: dos mensajes personales seguidos, uno de Grupo silenciado, una solicitud de otro piloto y un mensaje en ausencia. Comprobad en los destinatarios la duración, los contadores, el único resumen y el silencio al reabrir. En el tercer dispositivo no debe verse **ni el texto ni el aviso** del mensaje de la otra pareja. Probad Pausa en un salto y la posición de los avisos con las barras de vuestra aplicación. Anotad plataforma y versión del cliente; no registréis conversaciones reales ni claves.
