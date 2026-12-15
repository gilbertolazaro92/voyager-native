# La senda del rebaño · Voyager 0.41.0

[Cómo abrir el cuaderno de prueba](#abrir-y-repetir-las-visitas)

**Una familia, dos encuentros.** En NOXLER-559 puedes quedarte en la repisa y ver qué cambia entre un bocado y el siguiente. En HELAXI-723 conviene mirar hacia donde vuelve la cabeza el primer adulto: la patrulla no viene a por la cría.

| Visita del cuaderno | Qué probar | Qué debería pasar |
|---|---|---|
| **Pasto · NOXLER-559** · P2, columna 209 | Espera unos segundos sin moverte. Luego camina hacia la cría y detente. | Los tres bajan el hocico y mastican con las patas quietas. Cambian de pasto sin abandonar el claro. A distancia moderada observan y luego vuelven a lo suyo; muy cerca, uno de los adultos se pone entre EVA y la cría. |
| **Ronda · HELAXI-723** · P2, columna 283 | Al entrar, mira a la derecha. Sigue al dron con la vista y después compara la posición de la cría con el borde del terreno. | Los adultos levantan la cabeza hacia el centinela. La familia retrocede junta, deja de correr cuando alcanza suelo firme y vigila. El dron da el alto a EVA y su pulso puede dañar el escudo. |

[Familia pastando](capturas/manada/pasto.png) · [Adulto junto a la cría](capturas/manada/guardiana.png) · [Llegada del dron](capturas/manada/ronda.png) · [La ficha antes de aterrizar](capturas/manada/ficha.png).

### Reglas de esta edición

- **Pasto cercano, no migración.** Al cambiar de lugar, la cría avanza hacia un parche alcanzable. Los adultos se ajustan a su posición real: si se retrasa no siguen de largo hacia el destino. La semilla ordena los parches, con preferencia por hierba presente. El balanceo de patas depende de la distancia recorrida; al comer se mueve la mandíbula mientras los pies permanecen quietos. La animación no cosecha fibra, añade marcadores ni rellena zanjas.
- **EVA no siempre es una amenaza.** Una aproximación visible llama la atención. Si se queda quieta a una distancia prudente, los animales se tranquilizan; si invade el espacio de la cría, el adulto de su lado se interpone. Un disparo o un chorro de propulsión cercanos hacen que miren al origen y se retiren juntos. Al cesar la amenaza pasa un breve intervalo de vigilancia antes de reanudar el pastoreo. Bajo la lluvia conservan el corro de resguardo.
- **Hay un centinela real sólo en ciertos claros.** Desde órbita, la ficha dice **«Peligro / Cuevas y claro vigilado»** o **«Risk / Caves and watched meadow»** si hay ronda. No se marca la posición de los animales. El emplazamiento se elige sobre el terreno original: a lo sumo una patrulla adicional por planeta apto, lejos de la llegada. Puede ser un dron o, en terreno suficientemente llano, un R-1. Las patrullas habituales de cuevas y mundos de alto riesgo conservan su distribución. El planeta inicial y las lunas siguen sin hostiles. La rampa y los puestos siguen siendo refugios.
- **La fauna observa, no combate.** Para detectar un robot cuentan distancia, línea de visión y que el robot esté en servicio. Los disparos y el botín siguen perteneciendo al sistema de combate de EVA y las máquinas. Ningún trípode tiene puntos de vida, recompensa ni ataque.
- **Guardados.** El territorio se repite al cargar o regresar; no se almacena una pose de cada animal. Un centinela desactivado sigue inactivo al cargar la misma visita. Al salir a otro cuerpo y regresar se renueva la ronda, como las patrullas antiguas, sin sumar un duplicado. Excavación, tala, progreso y carga se guardan como antes. Como siempre con webxdc, dos adjuntos distintos pueden usar almacenamientos distintos.

### Abrir y repetir las visitas

Desde la raíz del proyecto, con Python y Pillow para el constructor:

```sh
python3 make.py
python3 scripts/probar_manada.py --xdc voyager.xdc --port 8105
```

Abre la portada del puerto elegido. `/pasto.html` y `/ronda.html` arrancan a pie; `?idioma=en` abre cualquiera en inglés. Las dos usan **guardados de 0.40.0** incluidos en `docs/pradera/pastos.json`. El cuaderno no coloca ni da órdenes a los animales o a los robots: carga el guardado con el juego nuevo y encuadra la cámara. Cada visita usa almacenamiento temporal; recargar vuelve al comienzo y no toca las ranuras del juego completo. `/juego.html` es exactamente el HTML extraído del XDC, con su primera apertura y su guardado normal. El cuaderno y las fotografías son externos al adjunto.

### Qué se verificó

- `npm run check && npm test`: **212 contratos** en el conjunto de pruebas de Node. Seis nuevos sobre pastoreo y masticación, cría rezagada, reacción gradual, ocultación por roca, ruta cortada y planes reales de dron/R-1, incluido un R-1 en HELEON-654. El censo y los contratos anteriores de suelo, copa, lluvia y costura continúan pasando.
- `npm run manada -- --shots /tmp/manada`: sobre el XDC extraído y sin red, con Chromium de escritorio y WebKit táctil. En NOXLER: hocico en movimiento con apoyos quietos, otro pasto, fibra intacta, acercamiento a pie, jet y disparo. En HELAXI: ficha ES/EN, aviso, retroceso con los tres animales visibles, impacto en escudo. En escritorio, además: desactivación con el puntero, carga en la misma visita, regreso desde Selene y rampa segura.
- `python3 test/pradera_web.py --base RUTA_AL_XDC_0.40.0`: aviso de lluvia, posaderos, tala, excavación, costura de UMBYSS-950 y conservación de las ranuras. `test/continuidad_sistemas.py ANTERIOR ACTUAL` comparó **24 sistemas y 230 cuerpos**; `test/migracion.py ANTERIOR ACTUAL` mantuvo inventario, órbita y hueco excavado.
- `test/interfaz_web.py --base ANTERIOR --hud igual`, `test/rotulo_web.py --base ANTERIOR`, `test/historial_web.py`, `test/presentacion_web.py --suite todo`, `test/sonido_web.py --suite campo` y `test/patrullas_web.py`: visor, menús, historial, película, sonido de campo y combate previo. Para la comparación de imagen de ARCORN se recompuso una segunda vez el mismo fotograma sin dibujar trípodes en **ambas** versiones: el terreno, EVA, los demás actores y el visor fueron idénticos píxel por píxel. Las ranuras de prueba con calor, sonda y bodega se recargaron en el mismo origen, con los datos originales intactos.
- Con el cuaderno servido: `python3 test/cuaderno_manada_web.py --url http://127.0.0.1:8105`. Comprueba ambos enlaces sobre reloj real, ES/EN, aislamiento de ranuras, ausencia de recursos externos y coincidencia exacta del HTML completo y del XDC con sus archivos.

**Límite de la 0.41.0:** no cambia el área de vuelo de las velarias ni sus posaderos. No hay termoxita, taller de reactor, recarga ni salto entre sistemas en esta edición.
