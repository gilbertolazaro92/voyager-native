# Trasladar una partida individual · Voyager

**1.0.0-alpha.2:** en Multijugador el registro personal abarca nave, EVA, lugar, salto pausado y operaciones pendientes del mismo adjunto y piloto. El terreno colectivo se incorpora por separado; no se importa ni exporta una expedición multijugador desde las ranuras de Individual. [Travesía compartida](TRAVESIA-COMPARTIDA.md).

**1.0.0-alpha.1 (histórico):** las seis ranuras de **Individual** y sus archivos de intercambio siguen separados de **Multijugador**. El regreso al muelle se guarda por expedición y piloto, en el dispositivo, al moverse o salir. No se comparte una ranura con la tripulación. [Guía de Punto de encuentro](PUNTO-DE-ENCUENTRO.md). En la portada, lo que las guías antiguas llaman «Jugar» se llama ahora «Individual».

**Serie pre-1.0:** se leen por separado el banco local, el de importadas y el diario de la serie 0.x. Sus claves antiguas no se sobrescriben. `0.54.7 < pre-1.0 < pre-1.0.1 < pre-1.0.10 < 1.0.0-alpha.1 < 1.0.0`. Un archivo posterior a la edición que lo abre se rechaza entero. [Cómo pasar a El ajuste final](EL-AJUSTE-FINAL.md).

**pre-1.0.1:** la base y su revisión comparten banco cuando el cliente lo permite. Para conservar el punto exacto al que volver en pre-1.0, exporta primero o guarda la .1 en otra ranura. No se convierte al leer; una ranura escrita por .1 no se abre con la base anterior. El faro del casco conserva su estado de cueva o de exterior nocturno. [Prueba y visita nocturna](LUCES-DE-MANIOBRA.md).

**0.54.7:** morir o recuperar no sobrescribe ranuras. El [llavero LR-01 y los cofres pendientes](SENAL-DE-RETORNO.md) viajan juntos, incluidas las exportaciones y los saltos interestelares. Cargar un estado anterior restaura sólo aquel estado.

**Compatibilidad 0.54.0:** se conservan las ranuras y los mundos recorridos, por estrella y cuerpo. La primera llegada nueva queda fechada por edición, no por la fecha de creación de la partida. El visor vuelve a leer el techo del túnel restaurado, no un icono guardado. [Detalles de Mundos indómitos](MUNDOS-INDOMITOS.md).

Desde la portada, abre **Individual → Exportar partidas** o **Individual → Importar partidas**. No confundas el archivo con un **Rumbo**: un rumbo inicia una expedición por coordenadas; el archivo lleva la expedición tal como la guardaste, con el traje, la nave, la mochila y el progreso de sus mundos. No incluye preferencias del dispositivo ni la partida que aún no hayas guardado en una ranura.

[Ver la portada](capturas/partidas/05-portada-keys.png) · [Ver el menú Jugar en móvil](capturas/partidas/06-jugar-touch.png)

### Exportar

Marca **entre una y tres** de las seis ranuras (locales o importadas) y pulsa **Descargar archivo**. La copia `.voyager.json` sirve sin conexión. En Delta Chat, **Adjuntar al chat** prepara el archivo para que tú elijas el destinatario; Voyager no envía partidas automáticamente. Si el visor no permite descargar, **Ver texto** selecciona la copia para copiarla manualmente. Exportar no cambia las partidas, su fecha ni el destino de Continuar.

### Importar

1. Elige el `.voyager.json` o pega su contenido y pulsa **Comprobar texto**. Comprueba los planetas y versiones de la vista previa. Hasta aquí no se ha escrito nada.
2. **Confirmar importación** guarda **todo** el archivo en los primeros huecos libres de **Partidas importadas**. Hay tres huecos extra, aunque las tres locales estén ocupadas. Nunca se destruye una partida para hacer sitio. Si no cabe el archivo completo, está dañado, pertenece a una edición posterior o el dispositivo no puede guardarlo, no se escribe ninguna de sus partidas.
3. Para jugarla, abre **Individual → Cargar partida → Importadas**. En el selector, pulsa la pestaña, **I** en teclado o **LB** en mando para cambiar de banco. Al guardar desde esa expedición, la pausa señala su ranura importada y pide confirmación antes de sobrescribir. Para hacer espacio, puedes exportar una importada y después pulsar **Borrar** junto a la fila correspondiente en su banco; el aviso empieza en **Cancelar**.

### Compatibilidad en un solo sentido

- **Continuar** está atenuado cuando no hay partida que reanudar.
- **Misma versión:** carga normal. **Partida anterior:** Continuar, Cargar desde la portada y Cargar desde la pausa muestran la versión de creación, la del último guardado y la actual. Puedes cancelar sin tocar nada. Si el guardado antiguo no registraba una versión, se avisa sin inventarla.
- **Partida o formato posterior:** se bloquea la carga o la importación; no se intenta convertirla hacia atrás. Los números de versión se comparan por componentes (por ejemplo, 0.53.10 es posterior a 0.53.9).
- Al pasar de 0.53.3 o anterior, Voyager lee las tres ranuras y el diario antiguos sin escribir en sus claves originales. Si vuelves a 0.53.3 en el mismo almacenamiento, esa edición sólo ve **sus copias anteriores**, no lo que guardaste en la nueva. A partir de 0.53.4, el lector también rechaza los guardados de versiones posteriores. Para conservar la posibilidad de volver, no sustituyas tu única copia exportada.
- El archivo contiene JSON con marca de Voyager, versión, 1–3 registros y comprobación de integridad; máximo **8 MiB**. Esta comprobación detecta daños, no certifica quién envió el archivo. Las miniaturas son PNG locales; no se cargan imágenes ni scripts de Internet.
- En un visor con almacenamiento efímero, descarga o copia el archivo antes de cerrar. La comprobación con Chromium y WebKit y un puente webxdc de prueba no equivale a una prueba en un teléfono físico con Delta Chat.

```sh
python3 make.py && npm run check && npm test
python3 test/partidas_web.py --base /ruta/voyager-0.53.4.xdc
python3 test/partidas_mundo_web.py --base /ruta/voyager-0.53.3.xdc
```

[Exportar tres partidas](capturas/partidas/02-exportar-keys.png) · [Vista previa en móvil](capturas/partidas/03-importar-touch.png) · [Banco importado](capturas/partidas/04-importadas-keys.png) · [Aviso de versión](capturas/partidas/01-aviso-keys.png)
