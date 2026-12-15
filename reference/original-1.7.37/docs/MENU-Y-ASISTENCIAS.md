# Portada y Screw-It-All · 0.52.10–0.52.13

Los cuatro parches son acumulativos y pertenecen al juego normal. Ninguno entrega un módulo, crea una partida de visita ni convierte una preferencia de control en un dato de inventario.

## Ver la transformación

Al llegar al **menú principal**, deja la portada visible. El tiempo no cuenta durante la presentación, en Ajustes o en los submenús. No se exige quedarse quieto ni se desactiva «Continuar».

| Tiempo desde la entrada | Estampa de la nave |
|---:|---|
| 0–1 s | Alondra, VT-02. |
| 1–2 s | Despliegue del **perfil A**: alas, tambor y carril. |
| 2–4 s | Alcaudón, AC-01. |
| 4–4,25 s | Franjas desplazadas de la propia nave recuperan la forma original. No hay flash global ni sonido nuevo. |
| Hasta el segundo 25 | Alondra. El siguiente despliegue empieza 24 s después del primero. |

La estampa es decorativa: no depende de lo que lleves comprado. Si el sistema pide reducir movimiento, o has elegido **Sin zoom** en el juego, la portada muestra las dos siluetas sin despliegue ni bandas. El portal tiene su propio ajuste: **Animado (1 s)** para perfiles sin preferencia válida; **Automático** sigue el sistema, **Sin zoom** usa el fundido breve. Si ya había un modo guardado, ése prevalece.

## Minar

En **modo broca**, apunta al bloque y mantén el dedo, el clic, RT del mando o E del teclado. El contorno indica el bloque real que está trabajando el rayo.

- Un bloque señalado directamente tiene prioridad, aunque otro esté más cerca de EVA. Con **táctil y mando**, si señalas el aire justo al lado de un bloque extraíble, la broca te ayuda a enganchar el primero. No hay ese imán con ratón o teclado.
- Todos los controles encadenan. Al romper un bloque se miran únicamente sus cuatro lados. Gana el **centro más próximo a la mira**; en empate, el más cercano a EVA. Con E sin puntero se usa el punto delante de EVA. Si dos opciones siguen empatadas, hay un orden fijo, no una tirada aleatoria.
- En **0.53.1** se duplica el ciclo completo de cada bloque respecto a 0.52.14/0.53.0. La grieta crece durante todo el ciclo, sin pausa vacía. Tierra: **0,44 s** directo / **0,94 s** encadenado; piedra: **0,68 / 1,18 s**. No se duplica el tiempo de recoger plantas ni de talar. **Soltar descarta el progreso** del bloque sin terminar; sus materiales no se conceden. Si no hay un vecino válido se agota esa cadena: hay que iniciar otra, no se salta una esquina ni una franja de aire.
- Se mantienen alcance, orden de dureza, rendimientos, capacidad de mochila, roca madre y apoyos protegidos. La pinza para zoom y los paneles cancelan la herramienta. B táctil sigue siendo contexto, no el rayo.

## Apuntar a enemigos a pie

Cambia a **modo fuego** con V, LT del mando o el selector de la herramienta en pantalla. El **stick derecho** indica la dirección y **RT** dispara; en táctil, mantén el dedo en el mundo donde quieras disparar.

Sólo táctil y mando reciben la ayuda nueva. El centro del enemigo debe estar delante, visible y a no más de 208 píxeles del mundo. El cono es de 12° a cada lado y la corrección máxima de 6°, con menos atracción en el borde. Se evalúa desde tu dirección original, nunca desde la dirección corregida del fotograma anterior: no hay fijación. Un enemigo fuera de la pantalla, desactivado o detrás de terreno no atrae el cañón. En interiores sólo cuenta el guardián vivo de esa sala.

No se altera la cadencia, el calor, el coste del disparo ni el daño. No se añade ayuda al ratón, teclado o AC-01. Los misiles conservan su propio comportamiento.

## Repetir las comprobaciones

Desde el directorio del proyecto: `python3 make.py && npm run check && npm test`. Las siguientes pruebas usan el XDC empaquetado, Playwright y navegadores instalados:

```sh
python3 test/portal_web.py
python3 test/senal_titulo_web.py
python3 test/mineria_continua_web.py
python3 test/punteria_pie_web.py
python3 test/normal_web.py
# Con la edición anterior de arte orbital:
python3 test/orbita_web.py --base /ruta/voyager-0.52.9.xdc --misma-arte
python3 test/actualizar_vuelo_web.py --base /ruta/voyager-0.52.9.xdc
```

El HTML normal conserva las ranuras cuando el navegador permite almacenamiento. En un visor aislado que lo bloquee, la sesión es temporal. Para jugar en Delta Chat, usa el XDC.
