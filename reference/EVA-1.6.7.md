# EVA-01 — bloque nativo 0.15.0 / referencia 1.6.7

## Qué cambia

Se sustituye la selección de 32 poses exportadas del atlas por el **dibujo procedural C++ del traje seco base**. `eva_art.hpp` traslada primitivas, cinemática inversa de dos eslabones, piernas, brazos, mochila, cuerpo, casco, toberas y transiciones de `eva_model.js`1.6.7. Sin intérprete JS, navegador ni nuevas dependencias de ejecución.

El mundo usa ahora las mezclas continuas originales `walk/air/fly/crouch`, anticipación del salto y compresión de aterrizaje, fase por distancia y tiempo del actor; el traje se refleja con el sentido dentro de su composición, no cambiando sólo un sprite. Se conserva la miniatura nítida original: componer88×100 a escala1 y reducir a70×80 por vecino más cercano para escala0,8. El empate exacto de muestreo elige el texel inferior como Canvas en este corpus; esa corrección es local, no cambia el compositor de presentación.

La lámpara opcional se dibuja en el casco durante la noche nativa. Los anclajes de mano y óptica están trasladados y comprobados, pero **no implican una herramienta SUA jugable completa**. La escena aún dibuja el traje sin herramienta sostenida. Natación, placas térmicas/quemado, rig de diagnóstico superpuesto, personajes/personalizaciones y equipo permanecen fuera de esta ronda. No se presentan poses neutrales como si fueran todos los estados de EVA.

## Movimiento

`Player::step` amplía el subconjunto seco de `Player.service/stride`1.6.7: temporizador de aterrizaje, anticipación, impacto visual, mezclas exponenciales y apagado de potencia al agotar combustible. Admite intensidad fraccionaria de propulsión para la lógica y pruebas; los controles jugables siguen siendo teclado digital. No se afirma integración de ejes analógicos de mando para conducir EVA.

Se conservan barridos/colisiones de terreno seco, peldaño de un tile, techo, paredes, contacto, costura circular, preparación/buffer de salto, gravedad/ritmo según anchura, recarga en suelo y bloqueo del propulsor hasta soltar tras agotarse. La evolución de estas variables se contrasta con el original. **No se añaden aún salud, escudo, daño por caída, muerte/retorno, fluidos/hielo ni factores de mejoras**: requieren estado, interfaz y recuperación conectados; no basta añadir una cifra de salud que el juego no gestione.

## Guardado v4

Las partidas actuales escriben `VOYAGER-NATIVE-PROTOTYPE 4`, con PLANET3 intacto para la receta e identidad y un bloque nuevo:

```
EVA4 vx vy facing phase t prep buffer power walk air fly crouch land impact jetLatch onGround
```

Posición/fuel siguen en la cabecera; cámara, reloj/tiempo jugado y miniatura siguen en META2/THUMB. La suma exterior incluye EVA4. Se validan finitud, límites de velocidades/relojes, tiempos de preparación/buffer/aterrizaje, mezclas0–1 y campos discretos. La carga pasa por el mismo candidato temporal y preparación gráfica del hito0.14 antes de publicarse.

Se preserva el contacto muestreado del último paso, en vez de recalcularlo al restaurar: la minería puede eliminar su apoyo *después* de caminar en el mismo tick, y al despegar puede existir una holgura menor que0,02. Cambiar ese flag al cargar altera el siguiente paso respecto a una partida ininterrumpida. No se intenta usar el checksum como protección contra trampas.

Datos de esta etapa: `$XDG_DATA_HOME/voyager-native-dev-0.15/` o `~/.local/share/voyager-native-dev-0.15/`. Los directorios anteriores no se borran ni migran. Preferencias en `voyager-native-prototype` como antes. Por indicación del usuario, no se invierte en nuevas migraciones ni se garantiza compatibilidad entre hitos; los lectores anteriores que permanecen no cambian esa política.

## Recursos gráficos y coste

Una textura GL1.4 POT128×128, reservada perezosamente al mostrar EVA, contiene el rectángulo70×80. Se actualiza sólo al cambiar la clave exacta de pose; no se cuantizan tiempo, mezclas ni fase para reducir fotogramas. La caché no crece con la cantidad de poses. Se libera al sustituir planeta/destruir escena. Los cruces de polígonos reutilizan capacidad entre filas, sin alterar su orden ni fórmulas. No hay shader/FBO ni texturas NPOT obligatorias.

No hay todavía benchmark físico del coste de este dibujo en Atom N270/GMA950. Los resultados de llvmpipe no son sus FPS ni garantizan una cifra de memoria total del juego.

## Oráculo y pruebas

`tools/export_eva.cjs` ejecuta **los módulos originales sin cambiar sus fórmulas**. Se añaden sólo entradas/capturas. Para movimiento se desactivan los callbacks aleatorios de polvo/huellas, no la física; salud/escudo pueden evolucionar en el original pero no se comparan ni se atribuyen al port. Diez geometrías incluyen tres planetas originales y siete escenarios sintéticos de anchura/peldaños/techo/muro/foso. Fuentes y huellas en `reference/eva-1.6.7/report.json`.

- **30 secuencias /22.000 pasos /19 campos** comparados a60/120/30Hz, con giros, intensidad fraccionaria, salto/buffer, agotamiento/soltar/reencender, costura, paredes, peldaños, techo y66contactos de aterrizaje. Error absoluto máximo observado: **5,68434×10⁻¹⁴**, tolerancia1e-8 en trayectorias. No se redondea el estado para hacerlo coincidir.
- **320 poses /4.608.000píxeles RGBA exactos** del modelo y miniatura frente a Canvas original; ambos sentidos, fases/tiempos grandes y fase negativa, mezclas, anticipación/aterrizaje, vuelo, lamp on/off/ausente y postura de mano opcional. Incluye límites temporales del destello del visor. Grip/lens coinciden dentro de1e-12.
- **86 instantáneas y10.320 pasos posteriores** de guardado/restauración: los19campos se conservan exactamente y la evolución coincide con la trayectoria ininterrumpida. Rechazo de valores no finitos/fuera de rango aun con checksum recalculado.
- Total **870.909comprobaciones EVA por arquitectura**; i686/64 y ASan/UBSan64.
- **644checks SDL/OpenGL1.4**,320miniaturas leídas de la GPU: **1.792.000píxeles RGB** exactos frente al original; reutilización de una pose idéntica y limpieza de textura. Esta prueba GPU no afirma equivalencia general de todo Canvas/OpenGL ni compara el canal alfa del framebuffer de ventana.
- `eva_interactive.py`: eventos realesSDL i686, vuelo con propulsor, pausa, guardado/carga y reinicio del proceso; velocidad, combustible, fase/mezclas y flags idénticos al restaurar pausado. No es un benchmark de hardware.
- Se conservan las pruebas de planeta,846checks SceneArt/App,322huellas de arranque por arquitectura,18vistas nocturnas nativo0.12 y el resto de regresiones.

## Límite de esta ronda

Se cierra **cinemática/pose seca + render procedural + continuidad de guardado** como bloque validado. No se encadenan supervivencia, inventario y líquidos sin integrar sus reglas y recuperación. El estado global individual sigue estimado orientativamente en10–15%; millones de píxeles o pruebas no son porcentaje del juego completo. Siguiente: otro bloque delimitado de EVA/supervivencia o herramienta/minería/inventario, con oráculo y guardado propios. Galaxia, clima y naves continúan pendientes. Multijugador excluido.
