# Bienvenido, viajero · Primera apertura de VOYAGER 0.39.0

La cabina, el cortometraje y el menú son escenas del mismo XDC. No hace falta descargar una película ni empezar una partida para verlos. En un teléfono, abre en horizontal y toca **Español** o **English**. Puedes cambiar el sonido antes de elegir: el selector espera en silencio todo el tiempo que necesites.

## Verla, saltarla y repetirla

| Al abrir en este almacenamiento… | Aparece… |
|---|---|
| No hay ranuras ni idioma elegido | La cabina de la VT-02, con dos teclas de idioma y el control de audio. |
| Se cerró antes de elegir | El mismo selector. Aún no se guardó ninguna preferencia. |
| Se eligió idioma en el estreno, pero no se llegó al menú | **Comenzar / Begin** en el idioma recordado. El gesto vuelve a habilitar el sonido y la proyección arranca en **0:00**, no en el último plano. |
| Ya existe una ranura, un idioma de una edición anterior o un estreno terminado/saltado | El menú habitual. La opción **Continuar** conserva su posición si hay partida. |

Durante la proyección, mantén **Saltar / Skip**, **Esc** en teclado o **B** en mando durante un segundo. Soltar antes, arrastrar fuera de la tecla o cancelar el toque no hace nada. En la consola puedes usar las flechas y **Enter**, la cruceta y **A**, el ratón, el tacto o los botones nativos con **Tab**. **M** alterna el sonido. Si el navegador exige un gesto para habilitar el audio —por ejemplo, al usar sólo un mando— pulsa **Audio**. Sin dispositivo de sonido la secuencia sigue siendo jugable.

Para verla otra vez: **Créditos → Repetir presentación** (*Credits → Replay presentation*). Usa el idioma actual, no pide elegirlo otra vez y devuelve al menú principal. No hay una opción nueva en el menú raíz. Cerrar durante una repetición tampoco rearma el estreno.

## Ocho compases · 60 BPM · 32 s de proyección

| Tiempo | Plano | Español / English |
|---|---|---|
| 0–4 | Amanece en la pradera. Nota grave; un pulso después, la segunda palabra entra en cobre, a mayor tamaño. | **Bienvenido, viajero** / **Welcome, traveler** |
| 4–8 | El punto de vista avanza entre juncos; la frase completa cabe también en la ventana pequeña. | Aquí comienza el viaje más asombroso de tu vida: / The most amazing journey of your life begins here: |
| 8–12 | Dos velarias se levantan del roble con la voz aguda. | **explora** / **explore** |
| 12–16 | La bruma cede al polvo. Cambia el bajo y la óptica del R-1 gira hacia EVA. | **combate** / **fight** |
| 16–20 | Del polvo a la nieve. EVA activa el maletín; se abren los apoyos y se enciende la esclusa del N-01. | **construye** / **build** |
| 20–24 | En la luna, una campana y un pulso de luz despiertan la baliza. | **encuentra!** / **discover!** |
| 24–30 | Sin intertítulos. El PNG original de **VOYAGER** aparece despacio y queda entero antes del paso de la nave. | — |
| 30–32 | La Alondra cruza por delante del rótulo de izquierda a derecha. La popa recorta el menú real; no hay destello ni estela luminosa. | — |

Las cuatro palabras se **sustituyen**. La imagen no es una grabación: comparte los dibujantes del horizonte, roble, velarias, EVA, R-1, N-01, instalación lunar, planeta anillado y Alondra. El barrido utiliza el contorno alfa del casco. La partitura «Espacio profundo» está escrita como notas, duraciones, velocidades y posiciones estéreo; tres timbres sintetizados en Web Audio, sin archivos de sonido externos, permisos MIDI ni conexión.

El reloj de audio gobierna la imagen cuando suena la música. En silencio se usa el reloj monótono. Al ocultar el documento o aparecer la cortina de giro, se corta la salida y se conserva el pulso **sólo en memoria**. Al volver se programan de nuevo las notas vivas y las que faltan. El tiempo en el selector o bajo la cortina no consume partitura.

## Capturas del XDC

[Cabina en 480 × 255](capturas/presentacion/cabina-480.png) · [Primer saludo](capturas/presentacion/bienvenida.png) · [Velarias](capturas/presentacion/velarias.png) · [Puesto de tundra](capturas/presentacion/puesto.png) · [Baliza en inglés](capturas/presentacion/discover.png) · [Cruce de la Alondra](capturas/presentacion/cruce.png).

## Persistencia y pruebas

`Game.start()` consulta `FirstOpening`; las vueltas normales desde una partida no pasan por ese filtro. El marcador `voyager.presentation.v1` contiene únicamente `pending:es`, `pending:en` o `done`. El idioma continúa en `voyager-language`. El español por defecto de `Localizer` **no** cuenta como una elección anterior. No se añaden campos a las ranuras, no se regenera la semilla y no se crean planetas para rodar las postales. Si el cliente deniega el almacenamiento, el juego sigue funcionando en memoria; no puede recordar la decisión al cerrar. Dos adjuntos distintos pueden tener almacenamientos separados.

```sh
python3 make.py && npm run check && npm test
# Extrae el XDC, bloquea HTTP(S), cronometra la proyección, mide la mezcla real y juega las rutas.
# Requiere Playwright con Chromium y WebKit (véase README).
npm run presentacion -- --shots build/presentacion
# Servidor opcional: / es el HTML del XDC, no una muestra ni un visitante forzado.
python3 scripts/probar_presentacion.py --port 8103
# Pruebas independientes sobre una edición anterior ya guardada:
python3 test/rotulo_web.py --base /ruta/voyager-0.38.0.xdc
python3 test/interfaz_web.py --base /ruta/voyager-0.38.0.xdc --hud igual
python3 test/continuidad_sistemas.py /ruta/voyager-0.38.0.xdc voyager.xdc
python3 test/migracion.py /ruta/voyager-0.38.0.xdc voyager.xdc
```

Se comprobaron el estreno en español y la proyección completa en inglés desde Créditos, las dos vías de entrada para veteranos, el cierre antes del final, el salto corto/largo/cancelado y el tacto al girar. Las comparaciones con 0.38.0 cubren la integridad de las ranuras, el menú raíz a tres tamaños, el HUD, la fauna y 24 sistemas / 230 cuerpos. Los dispositivos móviles son emulados: no es una prueba en un teléfono físico.
