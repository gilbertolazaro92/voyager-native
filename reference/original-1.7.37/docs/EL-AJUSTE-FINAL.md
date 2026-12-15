# El ajuste final · pre-1.0

**Entrega base.** La primera revisión jugable de esta serie es [Luces de maniobra · pre-1.0.1](LUCES-DE-MANIOBRA.md).

**Primera entrega de la serie.** El adjunto se llama **Voyager: El ajuste final** junto al icono. La imagen de la aplicación no ha cambiado. En inglés, el título dentro del juego es **The Final Tune-Up**. Esta versión estrena el equipo ilustrado y retira el historial de la portada. Para saber qué viene después, consulta la [hoja de ruta](RUTA-PRE-1.0.md): las mecánicas de las siguientes versiones **aún no están activas**.

![Portada de la primera entrega pre-1.0](capturas/ajuste-final/portada.png)

## Ver las diez piezas sin comprar nada

1. Empieza junto a la rampa de Alondra. Abre la mochila con **I**, **Vista/Select** o el botón táctil de mochila.
2. En la pestaña **EVA**, pulsa **Estado EVA** (en un visor pequeño, **Estado**). Atajos dentro de la mochila: **T** o **R3**. Cada fila enseña su pieza, nombre y nivel o estado. Selecciona una para ver el dibujo ampliado junto a la referencia y leer dónde se consigue y qué hace. **Volver** primero cierra la ficha y luego te devuelve al mismo inventario.
3. Cambia a **Alondra** junto a la pasarela o a bordo y abre **Estado Alondra**. Reconocerás el **reactor RI-01** por su bobina de cobre y el **AC-01 Alcaudón** por sus aletas plegadas. Si todavía no tienes la pieza, su ficha también se puede consultar. **Sistemas** sigue siendo el panel operativo de la cabina.

![Las ocho mejoras de EVA. Las tres ambientales se distinguen por forma además de color.](capturas/ajuste-final/eva.png)

| En el cuaderno de estado | Dibujo | Dónde volverás a verlo |
|---|---|---|
| Vida · Escudo | Corazón con pulso · placa de campo | Banco de EVA **B-01**, lista y detalle |
| Marcha · Vuelo · Autonomía | Bota · tobera con llama · depósito | Banco de EVA **B-01**, lista y detalle |
| Frío · Calor · Radiación | Cartuchos con el copo FR-01, el motivo térmico CT-01 y el distintivo radiológico RD-01 | **B-01 → Protección ambiental** |
| Reactor interestelar · Alcaudón | Bobina cerámica y cobre RI-01 · módulo de aletas AC-01 | **M-01** y **Sistemas** de Alondra |

Son los dibujos del taller, no diez símbolos de otra familia. Un indicador de nivel o la palabra **Pendiente**, **Instalado** o la ubicación de la pieza sigue acompañando al icono. No se necesita distinguir colores para saber si una mejora está montada. Consultar no instala, cobra ni mueve nada; tampoco gasta una llave LR-01.

![Estado de Alondra con un reactor instalado y un Alcaudón pendiente](capturas/ajuste-final/alondra.png)

[Ver una ficha en detalle](capturas/ajuste-final/ficha.png) · [Ver el banco B-01](capturas/ajuste-final/banco.png) · [Visita opcional al banco con 27 CR](ruta/BANCO-EVA-27.voyager.json).

## ¿Puedo seguir mi expedición?

Sí. Si tu cliente comparte el almacenamiento, **Jugar → Continuar** lee las ranuras de 0.54.7 y las anteriores y te avisa de la edición. Si cada adjunto tiene su propio almacenamiento, exporta desde el anterior e importa el `.voyager.json` en el nuevo. En ambos casos, las señales pendientes, el equipo y los mundos visitados pertenecen a la partida, no al nombre del adjunto.

Abrir, consultar o cancelar no convierte las ranuras. Al guardar desde pre-1.0, se conserva la versión de creación y se registra por separado la edición que escribió. La serie pre usa claves propias para los espacios locales, importados y el diario de viaje: cada banco se copia sólo cuando se escribe en él. Una edición 0.x seguirá viendo **sus antiguos guardados**, no lo jugado en pre. **Guarda o exporta en la edición donde estés jugando**; las dos copias no se sincronizan. Si falta espacio, no se reemplaza la copia de origen. [Guía de partidas](PARTIDAS.md).

## Comprobar el paquete

`python3 make.py && npm run check && npm test` reconstruye el XDC y prueba el juego. La versión técnica de npm es `1.0.0-pre.0`; la que aparece en los archivos de partida, el manifiesto y el juego es **pre-1.0**. El sufijo público siguiente será `.1`.

Con Playwright, Chromium y WebKit instalados:

```sh
python3 test/ajuste_web.py --base RUTA_AL_XDC_0.54.7 --shots CARPETA_DE_CAPTURAS
python3 test/equipo_expedicion_web.py --base RUTA_AL_XDC_0.54.7
python3 test/jugar_web.py
```

La primera prueba coteja las piezas **ya dibujadas** en las listas, fichas, bancos y pestañas a 320×170, 384×205 y 480×270 en ES/EN. También abre la visita de Nácar en la 0.54.7, guarda allí, la continúa en pre-1.0, recupera las seis chatarras y lleva ese nuevo estado a otro perfil por archivo. Al volver a la 0.54.7 su llave sigue en su sitio. La segunda prueba compra y monta equipo por los mandos reales del juego. La tercera prueba el menú tanto en el lienzo como mediante botones accesibles; las ranuras siguen mostrando fecha y hora.
