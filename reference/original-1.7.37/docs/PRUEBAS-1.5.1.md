# Voyager 1.5.1 · Relaciones en el menú del contacto

**Paquete:** `voyager-1.5.1.xdc` (680 123 B, SHA-256 `fa5a490f285e9b64fa8192addd937ee33df2b5b28c713aecba38e3032cab5804`). Manifiesto `1.5.1`, nombre de adjunto **Voyager: 1.5** (la serie no cambia de nombre). Sin cambios en el esquema de guardados: 1.5.0 y 1.1.0 las siguen leyendo.

## Lo que trae

| Pieza | Qué hace | Dónde |
|---|---|---|
| **Relación a la vista** | El menú ☰ del hilo privado abre con «Relación: neutral / amigos / pide amistad / amistad pedida / solicitud caducada». El estado nunca es una acción. | `channels_desk.js` (`.pm-rel`) |
| **Proponer / aceptar / rechazar / cancelar** | Sólo con un contacto **verificado**, y sólo la acción que cambia algo: el menú no ofrece lo imposible. | `relation_log.js` → `relationActions()` |
| **Bilateral de verdad** | Una propuesta no es amistad: hace falta el `yes` del otro, con el reloj de la propuesta como referencia. Un sí suelto no vale. | `relation_log.js` → `relationEvent`, `relationOf` |
| **Neutral por defecto** | Sin eventos no hay relación, y rechazar no deja tercera categoría: los dos vuelven a neutral, sin anuncio de reproche. | `NEUTRAL`, `relationOf` |
| **Caducidad justa** | La **propuesta** sin responder caduca a los 7 días de juego y se dice. La **amistad hecha no caduca**: sobrevive a cerrar el hilo, a una ausencia larga y a que el otro cambie de aparato. | `OFFER_MS` |
| **Dos caminos de entrega** | Un sobre del mismo mensajero del adjunto (`voyager.expedition` con `op:"friend"`) para que el interesado lo tenga sin abrir nada, y una línea en el grupo para que un tercero lo atestigüe. | `friend_port.js` → `deliver()` |
| **Repetición sin acuse** | Lo propio que no consta se repite cada medio minuto por el presupuesto de envío, no por fuera de él. Los repetidos se descartan por reloj: no crean una segunda amistad. | `FriendPort.pump`, `crew_link.js` |
| **Libro local** | Los eventos viven en `voyager.relations.v1/<identidad>`; el estado se deduce al leer, no se guarda como verdad aparte. | `friend_book.js` |

**Lo que no trae:** la **enemistad**. Decisión tomada antes de escribir código: se declara cuando exista su primer efecto real (robar cofres, 1.5.4). Un botón de enemistad sin consecuencias sería una amenaza de mentira. Tampoco hay lista pública de amistades: el grupo ve el hecho de cada pacto, no un censo.

## Lo que la prueba encontró

Tres cosas que no eran como parecían:

1. **`crew_link.post()` no sirve para sobres de sistema.** Exige que el paquete sea la propuesta pendiente (`this.pending === p`), porque es la cola de la negociación del adjunto. El primer intento de mandar la amistad por ahí se quedaba en la cola para siempre. Se añadió `postSystem()`: mismo tope de tamaño y mismo presupuesto de envío, sin ese filtro.
2. **El enlace se crea antes de tener identidad y almacén.** `FriendPort` nacía con `by: undefined` y un libro sin almacén, así que nada se guardaba. Ahora `sync()` reata el libro cada vez que cambian la identidad o el almacén, y conserva lo que ya estaba en memoria.
3. **Un evento con `name` y sin `ask` no es válido** (sólo la propuesta no lleva `ask`). Lo descubrió la sonda al probar «cancelar» a mano; la validación estaba bien y la sonda mal, pero conviene dejarlo escrito porque es contraintuitivo.

## Cómo se prueba

- **`test/relaciones.js`** (dentro de `npm test`, 14 casos): neutral sin eventos, propuesta vista desde cada lado, bilateralidad, respuesta anterior a la propuesta, rechazo, caducidad a los 7 días frente a amistad que no caduca, ecos repetidos, amistad no retirable en solitario, basura y terceros fuera, nombre recortado, acciones del menú y anuncio con los dos nombres.
- **`test/relaciones_web.py`** (dos pilotos con hilo verificado, un tercero, capturas): neutral de partida, proponer/recibir, aceptar y anuncio en el grupo con los dos nombres, cerrar el hilo sin perder la amistad, rechazar sin tercera categoría, caducidad de la propuesta con la amistad intacta, y comprobación de que **no existe enemistad** en ningún lado.

```
1.5.1 · relaciones: neutral por defecto, amistad bilateral con el sí del otro, rechazo
que deja neutral, propuesta que caduca a los 7 días, amistad que persiste al cerrar el
hilo, anuncio del grupo con los dos nombres y ninguna enemistad todavía, 0 errores.
```

## Regresión completa

`python3 scripts/verificar_1_5.py`: **16 suites de navegador**, **sintaxis** (212 módulos) y **527 comprobaciones de lógica**, con el XDC comprobado entre suites. Todo verde.

- **Franjas y muelle** comprobaban la versión clavada: ahora `muelle_compartido_web` acepta cualquier `1.5.x` (la serie no cambia de nombre) y `franjas_web` pide la versión exacta de la entrega. `ajuste_web` conoce 1.5.1.
- **Personal y coordenadas** siguen verdes con el menú ampliado: las acciones nuevas se añaden sin mover las de 1.5.0.
- **Travesía (1.0)** pasó suelta; encadenada falló una vez por un cierre de página en `land()` y volvió a pasar en la repetición. Queda anotado como inestabilidad del arnés, no del juego.

## Publicación

| Archivo | Drive |
|---|---|
| `voyager-1.5.1.xdc` (680 123 B) | `1HK4wRCTYHuZBKzs2oKdbXfMplBv1yrV2`, carpeta `1.5` = `1SPrG26nzcImSdJCaLl_z0doUu9qskbCk` |
| `voyager-1.5.1-proyecto.zip` (16 445 474 B) | `1qophTMvPnMrN7P0Ykmie1DQSUxCMw0Bq` |

El XDC descargado de Drive se cotejó byte a byte con el sellado. Nada borrado.
