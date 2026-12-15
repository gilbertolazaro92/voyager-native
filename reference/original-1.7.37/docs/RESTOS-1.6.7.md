# Restos de arte y código anteriores a la fusión, revisados en 1.6.7

Revisión pedida antes de la 1.6.7-bis. El arte de Voyager **no son PNG sueltos**:
va embebido como JSON en `index.html` (`window.VOYAGER_ASSETS`) y el terreno se
compone por código en `src/game/land_strata.js` (clase `Strata`). Por eso los
restos de la fusión con Perilunio estaban dentro del propio HTML, no en carpetas.

## Retirado en esta revisión

| Resto | Qué era | Por qué se retira |
|---|---|---|
| 42 tiles de 16×16 (`dirt`, `grass`, `stone`, `ore_*`, `crystal`, `sand`, `sandstone`, `snow`, `ice`, `ash`, `bedrock`, `ash_ore`, tres variantes cada uno) | Capa de píxeles procedurales que dibujaba el terreno en el motor viejo | Ningún nombre de tile aparece como cadena en los 222 módulos empaquetables; el terreno real es `Strata`. Peso muerto en cada XDC (≈14 KB). |
| `tilePal` (44 colores) y `tileCanvas()` | La paleta y el compositor de esos tiles | Único consumidor de los tiles; sin ellos no compila sentido. `tileCanvas()` tenía cero llamadas en `src/`, `test/` y `scripts/`. |
| `src/core/external-link.js` (71 líneas) | Superposición de enlaces nativos para botones de canvas | Módulo huérfano: ni lo importaba `main.js` ni estaba en `SOURCES` de `make.py`. Se archiva, no se borra. |
| `assets/icon.png` (73 KB) | Icono anterior del webxdc | No coincide con el `icon.png` de la raíz que sí se empaqueta (`7aec…` frente a `fd8a…`). |
| `art/orbita_de_cobre.py` | Generador de arte de una entrega vieja | `make.py` no lo usaba. |

Los archivos retirados se conservan en `docs/archivo/restos-1.6.7/` por si hiciera
falta comparar. `art.py` queda sólo con la marca, el icono y la tipografía.

## Lo que NO era resto

- **`src/game/eva_model.js`** empieza con un comentario `PERILUNIO · Sprite EVA-01`:
  es el modelo del traje heredado de la fusión y **sigue en uso activo**.
- El logotipo (`assets/logo.png` → base64), la fuente bitmap de 63 glifos y el
  `icon.png` de la raíz se usan de verdad.

## Arnés ajustado en la misma pasada

La limpieza obligó a actualizar pruebas que describían la edición anterior:

- `test/smoke.js` — la aserción de arte espera ya sólo `font,logo,logoSize`.
- `test/interfaz_web.py` — la portada moderna no lleva `changelog`; la lista real
  es `play,crew,seed,lang,settings,controls,credits` y la etiqueta de semilla es
  «SEMILLA INDIVIDUAL» / «SOLO SEED». El umbral de tinta del rótulo se calcula
  sobre la longitud de la etiqueta (antes era un 200 fijo pensado para una
  etiqueta más larga).
- `test/historial_web.py` — el caso «sin historial en portada» comprueba la lista
  exacta de siete botones.
- `test/rotulo_web.py` — acepta las versiones `1.6.0`–`1.6.7` y la lista de siete
  botones. **Sigue en rojo**: compara píxeles contra capturas de referencia de
  ediciones antiguas y necesita un patrón visual nuevo para 1.6.x.
- `test/vestigios_web.py` — tras «Continuar» espera a que el mundo esté listo en
  vez de contar 63 fotogramas fijos: el autoguardado tarda algo más y la prueba
  fallaba de forma intermitente **también con el XDC 1.6.7 ya publicado** (2 de 6
  ejecuciones). Con la espera: 5/5 en las dos versiones.
- `test/ajustes_web.py` — tras recargar espera a que los ajustes guardados estén
  aplicados antes de comparar niveles y zoom (el guardado podía llegar después
  del primer fotograma).

## Pendiente de decisión (no tocado)

1. **`src/game/changelog.js` (90 KB) no llega al juego.** Está fuera de `SOURCES`,
   `scene_title.js` no tiene `renderChangelogPanel` ni botón de historial, y
   `test/historial_web.py` da el caso por archivado. O se reconecta el panel al
   menú, o se mueve a `docs/` y las pruebas de portada que aún esperan el botón
   `changelog` (`interfaz_web`, `rotulo_web`, `pad_web`) se ajustan.
2. **22 exportaciones que ningún módulo referencia.** No se han borrado: varias
   son duplicados de lógica viva (la entrega nueva frente a `handTargets`) y otras
   parecen restos de versiones anteriores de la fortaleza. La lista:

   `bancoFootAt`, `bancoLabel`, `CHANGELOG`,
   `factionFeuds`, `factionVote`, `foeReason`, `foeNews`, `startForce`, `fortOf`,
   `fortCleared`, `safeHp`, `fortresses`, `handTargets`, `CAPACIDAD`,
   `ALCANCE_PICO`, `nearBody`, `tooFar`, `cardDest`, `findPerch`,
   `FRIEND_WIRE_ALIAS`, `requestText`, `scrapQuote`, `FORT_GUARDS`.

   Ojo: varias las usan las pruebas de Node (`test/fortaleza.js`,
   `test/enemistad.js`, `test/intercambio.js`, `test/coordenadas.js`,
   `test/recuperacion.js`, `test/estacion_fortaleza.js`, `test/entrega_banco.py`).
   Retirarlas obliga a retirar también su prueba, así que es una decisión de
   producto, no de limpieza.
