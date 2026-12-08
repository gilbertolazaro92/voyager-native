# Novedad086: abrir expediciones desde el titulo habitual

En **`jugar.sh`**, llega al titulo y elige **EXPEDICIONES / EXP.**. Si hay una sesion normal activa, primero debe guardarse correctamente: si falla, no se cierra ni abre el gestor. App/audio/ventana/SDL se liberan antes de ejecutar el gestor. Al salir de el se abre una App nueva en el titulo; suelta teclas/botones/ejes para continuar. No se reanuda una copia mutable del mundo anterior detras de la expedicion.

Tambien puedes seguir abriendo `gestor-expediciones.sh` directamente. Ese lanzador separado termina al salir del gestor, sin abrir el titulo habitual. La opcion CLI directa `--journey-*` mantiene su comportamiento.

**Ahora se aceptan bancos NATIVOS `.vnbank`** de intercambio o privados, ademas de Native crudo24–29. Elige archivo → elige UNA entrada compatible → confirma copia a ranura vacia. VOLVER y CANCELAR son predeterminados. Las entradas vacias o incompatibles se muestran con motivo; nunca se importa otra automaticamente. No se modifica el banco original. Si el archivo cambia mientras lo previsualizas, vuelve a abrirlo.

`demo/seleccion.vnbank` es un **banco de laboratorio**, no una partida personal: entradas1(Native25) y2(Native26) junto a nave; entrada3 demuestra un rechazo por EVA lejana. `demo/origen.native` conserva la prueba individual. Desde el gestor iniciado por titulo, busca la carpeta `demo` de la entrega con el explorador; el lanzador separado ya la usa como carpeta inicial.

No se mezclan ranuras ni se vuelcan recursos de Journey sobre la partida normal antigua. La copia abre otra rama explicita de un Native publicado. No JSON/web/Native30, ni caminar libre/mineria en Journey, ni nuevas rutas/retornoestacion-planeta/autosaveJourney. Guia tecnica en respaldo: `reference/JOURNEY-MENU-BANKS-086.md`.

---

## Contexto de085 (con las ampliaciones086 indicadas arriba)

# Novedad085: gestor de expediciones con seis ranuras propias

Abre **`gestor-expediciones.sh`**. Elige una ranura VACIA, busca un **Native24–29 crudo** compatible y previsualiza. Cancelar es predeterminado: selecciona IMPORTAR para confirmar. El original no se mueve ni modifica. Luego elige la ranura para jugar. Al cerrar la expedicion, el dialogo guardar/volver/descartar regresa al gestor.

La carpeta `demo/origen.native` es una **partida Native25 de laboratorio junto a la nave**, no una partida personal ni una migracion automatica. El lanzador separado abre el explorador en `demo` al elegir una ranura vacia. Selecciona `origen.native`, no `journey.vyjourney` (este ultimo es el otro formato experimental y no es Native crudo).

Controles: arriba/abajo o eje/dpad, Enter/Espacio/A o clic, Esc/B para volver, F5/Y para refrescar. Suelta botones/ejes entre acciones. Tambien puedes arrastrar un archivo Native: abre confirmacion, no importa directamente.

Ranuras en `$XDG_DATA_HOME/voyager-native-expeditions` o `$HOME/.local/share/voyager-native-expeditions`. Para otra carpeta: `./gestor-expediciones.sh --journey-slots NUEVA_RAIZ`; debe existir su padre. La raiz puede crearse, pero ningun slot existente se sobrescribe. Lo corrupto o reservado se muestra OCUPADO: conservamos esos archivos para recuperacion manual desde respaldo. No se incluye borrar/sobrescribir ranuras.

El gestor085 descrito en esta seccion era raw-only;086 anade bancos NATIVOS .vnbank. No admite bancos/guardados webJSON ni Native30. Si EVA esta lejos de la nave, acercala y exporta de nuevo: no hay teletransporte ni caminar libre en este host. 086 agrega acceso desde el titulo; los formatos de slots habituales y Journey siguen separados. Contrato completo en el respaldo: `reference/JOURNEY-SLOTS-085.md`.

Opciones: `--journey-menu`, `--journey-slots DIR`, `--journey-browse DIR`, `--journey-import NATIVE` (solo previsualiza), y silencio/volumen084. Los lanzadores antiguos de esta entrega siguen disponibles.

---

# Novedad084: sonido de expedición

Turbinas estéreo, acceso a nave/astillero y señales de operaciones/guardado. Silencio: **M**, **R3** o botón **AUDIO**. Respeta pausa/foco. Opciones adicionales de `expedicion.sh`: `--journey-silent`, `--journey-no-audio`, `--journey-volume 0..100`. Volumen/silencio de sesión, no se escriben a tu partida. La falta de dispositivo de audio no bloquea la expedición. No se certifica escucha ni hardware real.

Los límites del recorrido experimental continúan: no EVA libre/minería de superficie, no retorno estación→planeta, no slots normales/autosave/Native30. Audio parcial, no soundscape completo. Contrato: `reference/JOURNEY-AUDIO-084.md` en respaldo de fuentes.

---

# Voyager Native0.86 — Linux i686, modo de expedición experimental

Este paquete contiene el prototipo habitual y una **vista técnica interactiva** de la cadena de expedición. El host SDL/OpenGL de esa cadena permite: vuelo físico, tránsito local, llegada, estación, servicios existentes, guardado y recuperación. **No es el arte final ni el juego completo.** El arranque habitual y su HUD conservan la identidad histórica App066; la versión de estas fuentes y del nuevo modo es0.86.0.

No necesita navegador, Node ni JavaScript de ejecución. Sólo teclado, ratón y mando SDL. Sin shaders, FBO ni multijugador.

## Presentación heredada083

Nave en superficie con arte nativo de cabina/rampa/apoyos y EVA procedural durante acceso y estación. Cámara de vuelo con anticipación acotada, indicadores de altitud/velocidad/combustible, guía contextual y avisos de guardado multilínea. En órbita se usa casco/cabina nativos con toberas sencillas: faltan tren/inclinación/FX completos. Estación todavía esquemática; audio parcial añadido en084. No cambia física, formato ni permisos. No habilita EVA libre/minería de superficie.

## Probar sin tocar tus partidas

Extrae en una carpeta NUEVA. Conserva siempre tus partidas originales. Para probar la expedición con una partida de laboratorio cerca de la nave:

```sh
chmod +x *.sh bin/voyager-native-i686
./probar-expedicion.sh "$PWD/mi-prueba-nueva"
```

La carpeta indicada **no debe existir**: el script falla en vez de copiar encima. La demo procede de un fixture de laboratorio Native25, no de tus partidas ni de una partida nueva normal. Tiene recursos de prueba y una presencia de sistema válida; no representa balance de campaña.

Para volver a esa expedición:

```sh
./expedicion.sh --journey-resume "$PWD/mi-prueba-nueva"
```

Para arrancar el prototipo habitual:

```sh
./jugar.sh
./jugar.sh --game
```

## Controles y recorrido corto

- **E / clic derecho / X del mando**: contexto. Cerca de la nave inicia el embarque.
- **Espacio / clic izquierdo / A**: acción primaria. Tras completar el embarque, inicia el encendido.
- **WASD o flechas / stick izquierdo o D-pad**: ejes de vuelo y desplazamiento en estación.
- **Tab / Back**: entrar o salir del foco del panel.
- **Enter o Espacio / A**: elegir fila del panel. Arriba/abajo navega; también hay clic y rueda.
- **F5 / Y**: guardar; **Esc / Start**: pausa.
- Cerrar la ventana con cambios o disco no confirmado abre **Guardar y salir / Volver / Descartar**. Volver es la opción inicial. Si el guardado falla no sale; si su durabilidad es incierta exige reintentar o elegir explícitamente otro camino.

Recorrido de demo: E → esperar embarque → Espacio → W para ascender → F5 → Tab → seleccionar viaje al destino real → esperar tránsito → F5 → aceptar llegada → A para captura → X/contexto para salir a cubierta. En estación, acércate a puertas y dispositivos y usa contexto; el panel ofrece sus acciones cuando el modelo concede el modal. Guarda antes de aceptar fronteras de llegada/salida/reatraque. No hay aceptación ni guardado automáticos.

Suelta botones y ejes tras cargar, pausar, cambiar foco, cambiar mando o usar una acción del panel. Esa barrera es intencionada: evita acciones retenidas y clics que también actúen sobre el mundo.

## Crear desde un Native propio, de forma explícita

Sólo Native24–29 compatibles con la cadena existente. Crear exige una carpeta de repositorio existente y **sin un journey previo**:

```sh
mkdir "$PWD/otra-expedicion"
./expedicion.sh --journey-create /ruta/copia-de-partida.vyn --journey-dir "$PWD/otra-expedicion"
```

No modifica el Native de origen ni migra slots normales. No combina automáticamente antiguos archivos experimentales de estación. Si existe un registro, crear falla en vez de sobrescribirlo; para cargar se usa `--journey-resume`. Una lectura corrupta/ausente nunca inicia silenciosamente otra partida. Si la creación se publicó pero falla después el dispositivo gráfico, vuelve con **resume**, no intentes crear encima.

**Limitación importante:** la EVA libre/minería de superficie sigue en el prototipo habitual. Este modo visualiza su superficie retenida y el vuelo, pero no permite caminar libremente desde una posición remota hasta la nave. Para importar un Native útil para este recorrido, debe estar ya junto a la nave; si no, usa la demo de laboratorio. Native24 no recibe un sistema/destino ficticio.

## Estado gráfico y límites

Geometría técnica basada en datos reales: terreno visible retenido, pose de nave/pasajero, sala, puertas, dispositivo y tripulante. Rectángulos y texto bitmap, no paridad visual del original. Panel con letterboxing y texto recortado. Los identificadores de servicio son todavía técnicos; caracteres noASCII se muestran como interrogaciones. Resolución recomendada mínima960x540; la legibilidad física a escalas inferiores no está certificada.

No incorpora audio nuevo de expedición, apuntado/minería del mundo, nuevas rutas, regreso de estación al planeta, Native30, autosave ni integración de esta expedición en slots del menú habitual. La carga conserva el último guardado explícito, no un frame no guardado. Las ofertas del panel son consultivas: el modelo revalida precio, stock, cercanía, página y cooldown.

`--journey-frames N` es una opción de QA **sólo de render**, sin simulación ni guardado implícito; no sirve como benchmark de jugabilidad.

## Requisitos, integridad y recompilación

Linux x86/i686 con SSE2, SDL2, OpenGL1.4, zlib y libstdc++. El binario es **ELF32 dinámico**: en Linux64 requiere loader y bibliotecas32. No incluye libc ni drivers. La compilación del sandbox no garantiza ABI de un Void antiguo o musl. Consulta `qa/build-validation.json` y el recibo de entrega; si el ABI no coincide, recompila en el equipo objetivo, **sin copiar libc de otra distribución**.

```sh
sha256sum -c SHA256SUMS
file bin/voyager-native-i686
ldd bin/voyager-native-i686
./recompilar-i686.sh
```

El script usa `make -B -j1 ARCH=i686 all`, nunca `-march=native` ni un fallback64. Se incluyen fuentes y assets para el ejecutable; las baterías/corpus completos están en el paquete de fuentes separado. Instala las dependencias de desarrollo de SDL2/OpenGL/zlib/C++17 para32bits de tu distribución y configura pkg-config hacia su ABI cuando compiles con multilib.

La QA automatizada usa eventos SDL inyectados, mando virtual y Xvfb/Mesa por software. **No demuestra teclado/mando físicos, audio nuevo, FPS, AtomN270/GMA950 ni hardware real.** ASan/UBSan gráfico se ejecuta sin LSan por las dependencias externas SDL/Mesa; las pruebas CPU de dueño se ejecutan con fugas habilitadas. No se afirma crash/powercut ni asignación exhaustivos.
