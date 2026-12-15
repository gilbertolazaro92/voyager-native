# Acta técnica · Voyager 1.0.0-alpha.5

**XDC de referencia:** `voyager-1.0.0-alpha.5.xdc` · **641 428 bytes** · SHA-256 `4edb359206170692e3b7f074053cc289a4229897029f2ce4c94988a08b370cec`. Se prueba el `index.html` extraído de este paquete. Los perfiles usan motores, criptografía y almacenamiento **reales del navegador**; el arnés **simula webxdc** y entrega cada actualización de estado a **todos**. No es una prueba en dos instalaciones reales de Delta Chat ni una auditoría de seguridad independiente.

## Casos de aceptación

| Situación | Qué debe observarse en el XDC |
|---|---|
| Selector neutro | Mar tiene un mensaje de grupo sin leer. Abre Chat, Personal y una ficha: el grupo sigue sin leer. En la vista de Noa no aparece «Mar está chateando». Sólo al entrar en Grupo se activan su lectura y su señal habitual. |
| Iria ausente | Iria ya registró su clave y sale. Mar escribe **una solicitud sin texto**, que se guarda antes de transmitir. El enlace rechaza el envío: «Solicitud pendiente de envío». Tras el eco: «Solicitud anotada». Iria vuelve con el historial repetido y recibe una solicitud. |
| Permiso y clave | Antes de aceptar no hay campo de escritura. Aceptar tampoco basta: se rechaza una confirmación con un código distinto, y si sólo uno confirma, ninguno puede enviar texto. Los dos comparan el mismo código completo por la vía de confianza simulada por el ensayo. |
| Mismo sobre en manos ajenas | Se entregan exactamente los mismos JSON a Mar, Iria y Noa, incluidos duplicados. Noa intenta abrir las actualizaciones completas con su propia clave válida y no obtiene el contenido. No hay nombres, claves de los interlocutores, texto, tipo de operación, `notify`, `summary` ni `info` privados en el sobre público. |
| Dos parejas | Mar e Iria pueden conversar mientras Mar mantiene otro contacto verificado con Noa. Cada destinatario ve el texto de su pareja, no el de la otra. No se mezclan permisos, contadores ni borradores; un borrador privado no aparece al pasar a Grupo. |
| Historial y pendientes | La transacción de cuota fallida deja el borrador y no crea un envío fantasma. Un mensaje guardado con el transporte rechazado conserva **el mismo sobre e ID** después de cerrar la vista. Tras los ecos repetidos se leen **tres mensajes**, no seis. Abrir sólo el hilo de Mar no marca los del grupo. |
| Rechazar, cerrar y bloquear | Rechazar permite otra solicitud. Cerrar impide continuar y conserva el historial autorizado. Bloquear descarta nuevas solicitudes de ese piloto; desbloquear y reproducir de nuevo el historial no resucita las descartadas. La conversación con un tercer piloto sigue funcionando. |
| Otra clave, misma cuenta | Un cuarto perfil entra con el **mismo `selfAddr`** que Iria pero con claves nuevas. No lee su historia ni obtiene permiso. La tarjeta nueva no reemplaza la antigua. Mar cierra/cancela el contacto anterior, inicia una petición al nuevo, compara un código distinto y sólo entonces envía. El teléfono nuevo tiene un mensaje, el antiguo conserva los tres anteriores. |
| Cliente incompatible | Dos perfiles de prueba sin Web Crypto o sin IndexedDB dejan Personal inactivo. El usuario sí puede elegir Grupo y escribir explícitamente al grupo; no hay sustitución silenciosa del canal privado. |

**Motores:** Chromium 159.0.8154.6 y WebKit 27.2. Teclado, tacto y mando. Los registros de las ranuras de Individual permanecen iguales antes y después. La suite independiente `private_crypto_web.py` comprueba además ida y vuelta entre motores; rechazo por ID, bytes o expedición cambiados; claves privadas no exportables; reapertura de la clave nativa y de un registro local cifrado, y rechazo al usar otro contexto local. Las imágenes de la [guía de vuelo](PERSONAL-ALFA-5.md) proceden del XDC y de identidades ficticias.

## Cierre de la edición

- **200 módulos JS** comprobados y **473 comprobaciones de lógica** (las 467 anteriores más seis invariantes de Personal). El ZIP incluye dependencia y licencia, fuentes de integración, pruebas y cuatro capturas. Desde una extracción sin `index.html`, icono ni XDC generados, la reconstrucción debe producir **el mismo XDC y el mismo ZIP byte por byte**; se cotejan ambos antes de publicar.
- **Grupo:** 60 mensajes consultables; 55 nuevos se cuentan una sola vez. Sin directo sigue habiendo historial y nunca se infiere presencia. Con mensajero limitado a 1 600 ms, una mina, un rumbo, un mensaje de grupo y una tarjeta pública ocupan turnos distintos sin adelantar el límite. La pausa personal en salto conserva reloj, combustible y carga mientras otro piloto puede recorrer H0.
- **Continuidad:** se ensayan el muelle y los desacuerdos de origen, vuelo y economía personal, excavación y pactos de colonia, franjas, seis dibujos clásicos frente a la Alfa 4, fichas personales previas, importación/exportación de Individual y las tres visitas preparadas. Estas pruebas no sustituyen a la comprobación física indicada al final.

## Contrato del transporte

`sendUpdate` en una expedición de grupo no es un canal directo al destinatario. Una **tarjeta pública** por clave de dispositivo permite descubrir pilotos que ya habilitaron Personal. Las operaciones posteriores viajan en `voyager.private-box.v1`. La envoltura exterior usa **HPKE Base**, la interior usa **HPKE Auth** con P-256, HKDF-SHA-256 y AES-128-GCM. El contexto autentica la expedición, el identificador de operación y las dos identidades/clave. El cotejo vincula esos mismos extremos, no el apodo. La solicitud no admite texto adicional. Para leer o producir un mensaje de conversación se exigen aceptación y las dos confirmaciones vinculadas a esa sesión. Nunca se confía en la hora del teléfono para otorgar permiso.

Las claves privadas ECDH y de almacenamiento AES-GCM no son exportables; se conservan como `CryptoKey` en IndexedDB. El texto local de los eventos, los permisos y el historial se cifran antes de escribir. Se confirma una transacción antes de llamar al mensajero. Los reintentos reutilizan el mismo sobre; el eco local coincide por contenido e ID. **No** es una garantía de recepción en otro teléfono. El cierre no borra copias remotas ni revoca datos ya leídos. No se promete secreto retroactivo ante el compromiso de una clave, anonimato de horarios/tamaños ni seguridad en un dispositivo comprometido. Se respetan los turnos y límites de `sendUpdate` con las otras operaciones de la expedición.

**Dependencia local:** hpke-js `@hpke/core` **1.10.1** y `@hpke/common` **1.13.0**, MIT. Bundle de 23 510 bytes, SHA-256 `79127ce55e4e96c89d40ce0dfc454fc0146d4fa39bbe1bcf2edc5f0c281637da`, con licencia. La construcción ordinaria no necesita instalar dicha dependencia: ya forma parte del editable. `scripts/hpke/package-lock.json` fija versiones e integridades; `vendor.mjs` permite regenerarla. [RFC 9180](https://www.rfc-editor.org/rfc/rfc9180) · [Semántica de sendUpdate](https://webxdc.org/docs/spec/sendUpdate.html).

## Reproducción desde el ZIP

Desde el directorio `voyager/` extraído, con Python, Pillow y Node.js:

```sh
python3 make.py
npm run check
npm test
python3 test/private_crypto_web.py
python3 test/personal_web.py --xdc voyager.xdc --shots /tmp/voyager-personal
python3 test/radio_web.py --xdc voyager.xdc
python3 test/muelle_compartido_web.py --xdc voyager.xdc
python3 test/travesia_web.py --xdc voyager.xdc
python3 test/franjas_web.py --xdc voyager.xdc --base /ruta/al/alpha.4.xdc
python3 test/partidas_web.py --xdc voyager.xdc --base /ruta/al/alpha.4.xdc
python3 test/ajuste_web.py --xdc voyager.xdc
python3 test/visitas_ajuste_web.py
python3 scripts/release.py /ruta/de/salida
```

Las pruebas de navegador requieren Playwright para Python y sus navegadores Chromium/WebKit. `--base` es el **XDC oficial anterior**. Dos versiones probadas con el mismo almacenamiento del arnés no implican que dos mensajes reales de Delta Chat compartan partidas o conversaciones.

## Aceptación pendiente en Delta Chat real

1. Envía una sola vez el XDC de Alfa 5 en un **grupo de prueba**. Dos personas abren el mismo mensaje; si es posible, una tercera observa por separado. Utiliza texto ficticio, no datos personales.
2. Entra en Multijugador en ambos dispositivos. Envía la solicitud mientras el receptor está fuera. Al volver debe poder aceptar y comparar el código completo por voz o chat individual. No continúes si no coincide.
3. Envía texto sólo a **Personal**. El otro debe poder leerlo; el tercero no debe recibir el texto, una previsualización del mismo ni el estado público «chateando» de esos pilotos. Comprueba por separado que Grupo sigue funcionando.
4. Repite sin red, cierra y vuelve a abrir el mismo adjunto, recupera la red y comprueba **una sola copia en el receptor**, no sólo «Anotado» en el emisor. Prueba también rechazo, bloqueo y un teléfono nuevo sin asumir migración de claves. Anota plataforma/versión del cliente y resultado sin copiar claves privadas ni conversaciones reales.
