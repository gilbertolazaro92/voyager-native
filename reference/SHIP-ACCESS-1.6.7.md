# Acceso seco de Alondra — contrato parcial 0.20.0

## Alcance implementado

`src/ship_access.hpp` porta el subconjunto de `Ship` 1.6.7: outside/approach/boarding/closing/ready/landed/opening/disembark; board/context/cancel/exit, permisos free/seated/visibleEVA/aboard, acercamiento con velocidad explícita, parada/salto por atasco, recorrido por cubierta real, escala/agachado EVA, temporizadores de rampa/esclusa/piloto y recarga de combustible en suelo. `landed` sólo tiene prueba sintética nativa de salida; no se simula un aterrizaje para alcanzarlo.

**No está conectado a App, bodega, partidas ni cabina del juego normal.** No vuelo, lanzamiento, altitud, motor, tren móvil, pecio amarrado, interiores, salud/escudos/daño, medios líquidos, efectos, sonido ni persistencia de acceso. La geometría en suelo se obtiene del mismo `ship_surface.hpp` de 0.19. `Player::step` conserva el valor anterior cuando no se proporciona la velocidad asistida opcional; evita alterar el movimiento EVA normal.

## Oráculo independiente y repetible

Herramienta de desarrollo: `npm ci` y `node --experimental-vm-modules tools/export_ship_access.cjs`.

Ejecuta `Ship`, `Player` y el dibujo `ramp` originales, no una reimplementación JS de las fórmulas C++. Adaptaciones explícitas: módulo night_watch sustituido por su constante FLOOD_RANGE=80 (la parte dependiente de navegador no se prueba), export añadido al símbolo privado ramp. Los originales en disco permanecen intactos; hashes y adaptaciones en `ship-access-1.6.7/report.json`.

Terreno seco sintético circular: anchos 32/64/256 tiles, plano y escalones ascendente/descendente/desnivel; coordenadas próximas a costura, distintas distancias al pie y dt 0,01/1⁄60/1⁄30/0,05/0,1. 96 casos ×960 pasos = **92.160 pasos**. Se llama a `Player.service` antes de `Ship.update`, como en la escena no libre. Fuera de acceso sólo se avanza service, sin controles libres: no es un replay de la escena completa. Las comparaciones cubren 10 campos de nave, fase, cuatro permisos y 21 campos de pasajero por paso; tolerancia relativa/absoluta 1e−9. **3.503.055 comprobaciones por arquitectura**, incluyendo tamaño de corpus, lectura de arte, dt/fase inválidos y salida sintética landed.

Siete fases observadas en el corpus original: approach, boarding, closing, ready, opening, disembark, outside. Comandos positivos: context222, board90, cancel3, exit2; también rechazos según estado. No afirmar cobertura exhaustiva de todos los umbrales, del timeout por pared insalvable ni de combinaciones de medios/equipo no portadas.

## Pasarela articulada

`src/ship_art.hpp`: `rampPoints` y `articulatedRamp` calculan articulaciones plegadas/intermedias/desplegadas, transición a cubierta real, peldaños y barandilla. Sin poses precalculadas ni JavaScript en ejecución. La función fija de 0.19 usada por la partida normal se conserva; el parámetro showRamp de render sólo permite quitarla en el ensayo.

256 casos originales ×2 escalas sobre lienzo 256², r en bordes 0/0,015/0,18/0,52/0,58/0,82/1 y valores adyacentes, con/sin cubierta de varios terrenos.

- **Escala 1: 16.777.216 píxeles RGBA exactos**, cero bytes distintos.
- **Escala 0,8: no exacta**; 151.120 bytes distintos entre 67.108.864. Máximo alfa6, máximo RGB compuesto5 en fondos 0/32/255. Tolerancia declarada tras medir rasterización Canvas fraccional, no igualdad RGBA. No se cambia el límite5 de superficie de 0.19: son corpus diferentes.

## Ensayo SDL/GL aislado

`make bin/ship-access-demo` o `make ARCH=i686 bin/ship-access-demo-i686`; iniciar `./ensayo-acceso.sh`. C: contexto/cancelación; R: reinicio; Esc: salir; `--auto` reproduce ciclos; `--frames N --capture imagen.bmp` captura.

Utiliza SDL2/OpenGL fijo1.4, textura POT256² reutilizada y destruida al salir. Muestra fuselaje **fijo abierto** de 0.19, recorrido EVA y rampa móvil; rótulo visible de que NO integra esclusa/piloto/cabina. No se declara composición final ni se sustituye por una cabina falsa. No lee ni guarda partidas; el ejecutable incluye por reutilización las definiciones del renderer, pero no instancia App ni SaveRepository.

`--self-test`: 1.200 cuadros por arquitectura, siete fases y dos ciclos completos; 30 cuadros de transporte GL de la rampa contra CPU nativo (1.966.080 píxeles /5.898.240 canalesRGB), error máximo1 de mezcla, cero erroresGL y textura liberada. No se compara este transporte con composición original completa. Prueba SDL i686 real de teclado: inicio/cancelar/reiniciar/embarcar/abrir/salir, árboles centinela de configuración/datos byte-idénticos.

## Evidencia

`qa/access-{cpu32,cpu64,gl32,gl64}-20.log`, `qa/access-interactive20.log`, `qa/access-sanitizer20.log`, `qa/validation20.log`. Regresiones completas 32/64, superficie/bodega previas, ASan/UBSan64. La imagen `qa/native-access-020.png` es captura nativa del ensayo, no prueba de composición 1×1 final. No benchmark físico EM250/Atom/GMA950.

Siguiente dependencia: composición móvil de esclusa/piloto y oclusión EVA, persistencia transaccional de transiciones; sólo después conexión a controles normales y acceso interno/retirada con permisos revalidados.
