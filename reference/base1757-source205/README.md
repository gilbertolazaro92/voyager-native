# Voyager 1.7.57 · Lema de la portada

La esquina superior izquierda del menú principal muestra el lema de VOYAGER: **Descubre el universo**. La etiqueta obsoleta «1.6» deja de aparecer; en inglés se muestra **Discover the universe**.

[Pruebas 1.7.57](docs/PRUEBAS-1.7.57.md) · [Implementación funcional 1.7.37–1.7.57](docs/IMPLEMENTACION-1.7.37-1.7.57.md) · [Pruebas 1.7.56](docs/PRUEBAS-1.7.56.md) · [Pruebas 1.7.55](docs/PRUEBAS-1.7.55.md) · [Perfilador optativo 1.7.54](docs/PRUEBAS-1.7.54.md) · [Vegetación dibujada por sectores 1.7.53](docs/PRUEBAS-1.7.53.md) · [Optimización y preset Original 1.7.52](docs/PRUEBAS-1.7.52.md) · [Silueta F0 tras volver a la órbita 1.7.50](docs/PRUEBAS-1.7.50.md) · [Reentrada a F0 tras expulsión 1.7.49](docs/PRUEBAS-1.7.49.md) · [Reentrada segura a cofres vacíos 1.7.48](docs/PRUEBAS-1.7.48.md) · [Cierre del cofre vacío 1.7.47](docs/PRUEBAS-1.7.47.md) · [Cofres seguros y guarnición triple 1.7.46](docs/PRUEBAS-1.7.46.md) · [Silueta orbital F0 1.7.45](docs/PRUEBAS-1.7.45.md) · [ORBE y guarnición F0 1.7.44](docs/PRUEBAS-1.7.44.md) · [Reentrada a F0 1.7.43](docs/PRUEBAS-1.7.43.md).

[Pruebas 1.7.18](docs/PRUEBAS-1.7.18.md) · [Pruebas 1.7.17](docs/PRUEBAS-1.7.17.md) · [Pruebas 1.7.16](docs/PRUEBAS-1.7.16.md) · [Asedio por oleadas 1.7.15](docs/PRUEBAS-1.7.15.md) · [Cañones a la vista 1.7.14](docs/PRUEBAS-1.7.14.md) · [Port Linux 1.7.x](docs/PORT-LINUX-1.7.md) · [Diseño](docs/DISENO-1.7.md).

# Archivo del proyecto: Voyager 1.1 · Colonias en el mapa (`1.1.0`)

**Multijugador.** Los planetas y las lunas con colonia muestran quién la fundó y el nombre grabado en la placa del N-01. Leer el mapa o tocar un rótulo no inicia un viaje. [Cómo nombrar tu colonia y leer el mapa](docs/COLONIAS-1.1.md) · [Ensayos](docs/PRUEBAS-1.1.md) · [Orden de las siguientes versiones](docs/RUTA-MULTIJUGADOR-1.X.md).

### De la edición 1.0

**Ahora se ve quién está minando.** En la misma superficie y con directo, el compañero mueve el brazo, levanta la broca y apunta el haz al bloque; la grieta sigue su progreso real. La mochila muestra su llama, y Alondra su inclinación, motores, tren, aproximación y salida del muelle. Al soltar se apaga el efecto; si se pierde el directo hay medio segundo de margen. No se repiten animaciones al volver. [Guía ES/EN y capturas](docs/ANIMACIONES-1.0.md) · [Ensayos y límites](docs/PRUEBAS-1.0.md).

**Multijugador → Pausa → Chat.** El Atlas tiene su carta estelar y el chat su sobre. Ya no hay botón de chat sobre la partida. La banda superior da avisos visuales de 4 segundos, seguidos de contadores separados de mensajes personales y de grupo. Las novedades en ausencia vuelven en un solo resumen. El texto y los nombres no aparecen en el HUD. [Guía con capturas / English](docs/AVISOS-ALFA-6.md) · [Acta y reproducción](docs/PRUEBAS-ALFA-6.md).

Para jugar, envía el XDC en **un mensaje nuevo** en Delta Chat y abrid todos el mismo adjunto. En el selector **Pausa → Chat** puedes **silenciar o reactivar los avisos de Grupo** sin abrirlo; el ajuste no afecta a los mensajes personales, a los mensajes guardados ni a los demás pilotos. Para escribir en privado, **Pausa → Jugadores activos → Escribir**: el primer mensaje abre el hilo, no hay permiso que pedir y el texto **no va cifrado**, como el propio hilo avisa. [Cómo se ve y qué se retiró](docs/PRUEBAS-1.6.5.md). **Individual permanece separado.**

**Se mantienen:** [chat grupal e indicativos](docs/RADIO-ALFA-3.md), [franjas de EVA y Alondra](docs/FRANJAS-ALFA-4.md) y [vuelo, minería, rumbos y colonias](docs/TRAVESIA-COMPARTIDA.md). Cada adjunto enviado es una expedición: no se copian conversaciones ni permisos de un adjunto a otro.

**Reconstruir sin CDN:** `python3 make.py`, `npm run check`, `npm test`. Con Playwright, Chromium y WebKit: `npm run multi:colonias`, `npm run multi:animaciones`, `npm run multi:avisos`, `npm run multi:personal`, `npm run multi:radio`, `npm run multi:franjas`, `npm run multi:travesia`, `npm run multi:muelle`. Para reproducir XDC y ZIP: `python3 scripts/release.py /ruta/de/salida` fuera del árbol del proyecto. Desde 1.6.5 el mensaje privado va **en claro** y la criptografía salió del proyecto: `private_crypto.js`, `src/third_party/hpke_suite.js` y `scripts/hpke/` se han **borrado**, no quedan como residuo. El hilo se abre con **Escribir** desde la lista de pilotos de la pausa y el primer mensaje ya llega. Desde 1.6.6 la **solicitud de amistad llega como mensaje del hilo**, con «Aceptar» y «Rechazar» dentro: avisa como cualquier mensaje y se responde ahí mismo. Desde 1.6.7 hay un **banco de pruebas** en el menú principal (mantener pulsado el logotipo cinco segundos) que sólo afecta a la expedición siguiente, la **entrega en mano** pregunta cuántas unidades salen, las **lunas** crían iolita y tienen vestigios, la **termoxita** se canjea en ORBE y el juego **se autoguarda** al volver al menú o cerrarse.

**En Individual, visitas preparadas de la serie anterior:** importa una de las [tres visitas pre-1.0.8](docs/ECOS-DE-LA-EXPEDICION.md#tres-visitas-listas-para-jugar). Puedes plantarte ante la recicladora con un lote 3+5, entrar en D-12 con su guardián vivo o pilotar el AC-01 con un solo disparo. Son archivos separados: no sustituyen una partida local. En una expedición normal, **K / L3 / libro de cabina** abre la Wiki de los objetos descubiertos por EVA.

**Luces de maniobra.** Al anochecer puedes encender el casco de EVA a pie con **T**, **R3** o el icono de linterna. Alondra abre automáticamente un foco de proa y otro de popa; cada uno ilumina hasta cinco bloques desde su lente. Funcionan en tierra y en la toma y salida, no durante todo el vuelo. [Guía y capturas](docs/LUCES-DE-MANIOBRA.md) · [Visita importable a las 22:32 en HELEDA-580](docs/ruta/NOCHE-ALONDRA.voyager.json).

**Entrega base de la serie pre-1.0.** En **Mochila → EVA o Alondra → Estado** cada mejora tiene el mismo icono que en su banco de instalación. La ficha amplía la pieza y conserva su nivel, estado y guía. La portada ya no lleva historial. [Guía rápida con capturas](docs/EL-AJUSTE-FINAL.md) · [Hoja de ruta pre-1.0.x y decisiones de diseño](docs/RUTA-PRE-1.0.md).

**Partidas individuales:** se ha verificado guardar, cargar, exportar e importar en esta edición. No se exige compatibilidad con ediciones antiguas. Si el mensajero aísla adjuntos, traslada sólo tus partidas individuales por **Individual → Exportar / Importar partidas**. Una expedición multijugador sigue perteneciendo a su adjunto. [Detalles](docs/PARTIDAS.md).

**Para jugar:** envía `voyager.xdc` a un chat compatible con webxdc y abre el adjunto. `index.html` es el componente interno del XDC; no se distribuye un HTML jugable por separado.

**Serie anterior · Mundos indómitos. Señal de retorno (0.54.7):** si EVA pierde toda la vida, vuelve junto a Alondra. Lo que llevaba en su mochila queda en una caja blindada. Abre **Mochila → EVA → LR-01**, elige la señal y sigue el visor. Junto a la caja, **E / X-□ / B táctil** recupera todo o indica cuántos huecos faltan. Si no llevabas carga no se crea otra llave. [Guía de rescate y capturas](docs/SENAL-DE-RETORNO.md) · [Visita importable: seis chatarras en Nácar](docs/ruta/NACAR-LR01.voyager.json).

**Relieves de caverna (0.54.6):** cada caverna natural de un planeta o luna **sin visitar** tiene al menos una formación. En MIROSS-831 hay agujas de escarcha en el techo y junto a las botas; en los yermos ardientes encontrarás prismas y arcos de basalto. La broca no decora sus propios túneles. Los mundos de tus visitas anteriores conservan exactamente su aspecto. [Guía, rumbos y fotos](docs/RELIEVES-DE-CAVERNA.md) · [Visita importable en la cueva glacial](docs/ruta/MIROSS-ESCARCHA.voyager.json).

**Grutas de goteo (0.54.5):** en **ARCIRA-441**, el goteo se oye a través del último tramo de roca. Abre el paso y enciende el faro: verás la franja de nivel entre dos pozas. Si perforas el borde de piedra, la de arriba alimenta a la de abajo y no vuelve a llenarse. **Rumbo `V1-WY-G00`**, o [visita importable ya en la orilla](docs/ruta/ARCIRA-TERRAZAS.voyager.json). [Grutas: ruta, otros cuatro hallazgos y capturas](docs/GRUTAS-DE-GOTEO.md). Se generan sólo en cavidades naturales de cuerpos sin visitar; no hace falta abandonar una expedición anterior.

**Equipo de expedición (0.54.4):** en el banco EVA **B-01 → Protección ambiental** se instalan frío (6 CR), calor (9 CR) y radiación (12 CR). En la mochila, el botón **Estado** de cada inventario abre una guía de sus piezas: verde para lo montado, gris pulsable para lo pendiente. [Guía, capturas y visita opcional con 27 CR](docs/EQUIPO-DE-EXPEDICION.md). El clima aún no resta vida ni escudo.

**Rastros cruzados (0.54.3):** en RADEON-314 (`V1-B4-G00`) el parte de L-07 y la placa de D-12 describen la misma veleta desde dos puntos distintos. Basta con cualquiera. [Rastros cruzados: ruta, capturas y guardados](docs/RASTROS-CRUZADOS.md).

**La baliza caída (0.54.2):** en algunos yermos glaciales extensos todavía sin visitar hay una veleta escarchada. Sigue el cable azul, excava con la Screw-It-All y reinstala el sensor en el mástil. Desde entonces, Alondra te avisa brevemente antes de que nieve en ese planeta. Reparar la veleta no requiere compras ni inicia una cuenta atrás.

**Prueba rápida:** en **Individual → Cargar partida → Rumbo**, usa **`V1-4-G00`**. En **MIROSS-831 (P3)**, camina **20 bloques a la derecha de la rampa** hasta la veleta. El L-07 a 33 bloques conserva una pista opcional. Puedes guardar a mitad o irte a otro mundo sin perder el sensor. [Guía de la baliza, capturas y verificación](docs/LA-BALIZA-CAIDA.md).

**Horizontes (0.54.1)** se mantiene sin ampliar más mapas: selección de planetas extensos con más lugares; las lunas y los pequeños conservan su terreno. [Ruta de VELEDA-566 y censo de Horizontes](docs/HORIZONTES.md).

El Atlas y el visor de la 0.54.0 siguen distinguiendo pronóstico, enemigos, techo e interior sellado. [Ruta histórica del cable, refugios y plan ambiental pendiente](docs/MUNDOS-INDOMITOS.md). Esta revisión no añade daño por clima ni radiación.

[Atlas orbital](docs/ATLAS.md) · [Galaxia](docs/GALAXIA.md) · [Partidas](docs/PARTIDAS.md) · [Lava y quemaduras](docs/QUEMADURA.md) · [Natación](docs/INMERSION.md) · [Hielo](docs/HIELO.md). Los recorridos de ediciones anteriores describen el relieve histórico; una visita guardada lo conserva. Las demás guías están en `docs/`; el historial bilingüe de las series anteriores se conserva en `src/game/changelog.js` dentro del proyecto editable, no en el juego.

### Primer vuelo en Individual

1. En **Nueva partida**, estás junto al pie de la pasarela. A pie, ←/→ o A/D caminan, **Espacio** salta y **↑/W** activa la mochila. El salto y la mochila son controles distintos.
2. Con las botas en tierra, pulsa **E** cerca de Alondra. EVA se acerca y sube. Puedes cancelar con **E** durante el acercamiento. Espera a que cierre la esclusa y aparezca **En cabina**.
3. **Espacio** inicia la ignición y el despegue. En *En vuelo*, pilota con flechas o WASD. Mantén **↑** para llegar a órbita sin cambiar de modo; al soltar, el piloto automático estabiliza el nivel. **M** abre el mapa en órbita: elige un destino y confirma con Enter.
4. **Espacio** aterriza donde estés (con la pequeña deriva del frenado). También puedes bajar con ↓ hasta que la nave complete la toma. Cuando el tren esté apoyado y los motores parados, **E** abre la esclusa y baja al astronauta por la rampa. Desde tierra también puedes volver a despegar sin salir.

| Acción | Pantalla táctil | Mando estándar |
|---|---|---|
| Caminar / dirigir; jet o altura | Stick izquierdo, arriba para jet/ascenso | Stick o cruceta |
| Saltar / despegar / aterrizar | A | A |
| Embarcar / cancelar acercamiento / salir en tierra | B (esclusa) | X |
| Abrir mapa en órbita y viajar | Estrella, destino y **Viajar** | Y, dirección, A |
| Activar la consola de Selene a pie | B junto a la terminal | X junto a la terminal |
| Mochila / pausa | Mochila / pausa | Vista (Select) / Menú (Start) |
| Cambiar Broca / Fuego, a pie | Tocar la placa del modo bajo el escudo | Gatillo izquierdo LT o L2 |
| Apuntar / usar la herramienta | Mantener sobre el objetivo | Stick derecho / gatillo derecho RT o R2 |
| Consultar ficha / volver | Mantener sobre el mundo / Volver | X (cuadrado) / B (círculo) |

**Exploración.** Ratón o dedo mantenido sobre el terreno: usar la Screw-It-All. La B táctil no pica. **I** abre el inventario; **Esc** pausa y permite guardar en tres espacios. Se conservan la minería, la vegetación y siembra, los biomas, el clima, el ciclo día/noche, el daño por caídas, el escudo y el progreso de cada cuerpo. El combustible de mochila y el de nave son independientes. Al agotar el de la nave no se puede mantener el vuelo: aterriza de emergencia. Reposta en tierra antes de otro despegue.

### Construcción y entrega

Desde `voyager/`, con Python 3, Pillow y Node.js:

```sh
python3 make.py
npm run check
npm test
```

`python3 scripts/release.py RUTA_DE_SALIDA` produce el XDC versionado para jugar y el ZIP editable para respaldo; la salida debe estar fuera del proyecto. No ejecutar un exportador de HTML como paso de entrega. Subir los respaldos a la carpeta de la serie (`1.1` para esta entrega) en **VOYAGER - Respaldos**. El workspace conserva únicamente el proyecto activo.

Para probar el mismo paquete en un navegador sin generar otro entregable, `python3 scripts/probar_xdc.py` sirve el contenido del XDC en el puerto 8133. El puente de mensajería sólo está disponible en un cliente webxdc.

Las fuentes editables están en `src/`, `template.html`, `make.py`, `art.py`, `font*.py`, `assets/` y `art/`. No editar el bundle a mano. Las pruebas web utilizan Playwright; cuando una prueba comparativa requiera una versión anterior, se puede recuperar su XDC de Drive en un directorio temporal, sin volver a archivar la versión en el workspace.
