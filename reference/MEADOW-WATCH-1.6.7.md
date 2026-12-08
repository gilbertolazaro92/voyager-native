# 047 — política de riesgo y vigilancia de pradera (núcleo preparatorio)

## Alcance y corrección del anuncio inicial

Este bloque **no activa patrullas en los jardines locales**. La intención inicial de hacerlo en047 se corrigió al verificar `starsystem.js`/`patrol.js`: el inicio original siempre tiene peligro0. Una receta local garden y una semilla de terreno no identifican un cuerpo de catálogo peligro1. No se añade un selector arbitrario de riesgo, no se inventa un catálogo ni se transforma un jardín inicial en planeta visitado.

Se portan piezas completas y comprobables del núcleo, separadas de App:

- `src/catalog_risk.hpp`: entrada tipada de cuerpos y distribución original `assignRisk`. No genera sistemas, órbitas, nombres, clima, fortalezas, Selene, puertos ni itinerarios.
- `src/meadow_watch.hpp`: elegibilidad, emplazamiento físico, lectura potencial/confirmada, caché acotada a un cuerpo inmutable y construcción de un actor normal de combate.
- Pruebas diferenciales32/64 y frontera negativa App/GL/guardado. Ningún cambio de formato: sigue24. Los ejecutables jugables conservan el comportamiento046.

## Autoridad

Originales1.6.7 intactos: `src/game/patrol.js:assignRisk`, `meadow_watch.js`, `field_layout.js`, `starsystem.js`, `prairie_sites.js` y constructores/movimiento de Flyer/Monocycle. El exportador ejecuta esos módulos en VMNode, sólo al desarrollar; no traduce sus reglas para producir los valores esperados. `makeSystem` original suministra1024catálogos de prueba; esto **no** equivale a un generador nativo de catálogo.

### Riesgo

PRNG local `seed ^ 0x01dfa3b7`, una tirada por planeta no inicial, en el orden recibido. Todos los cuerpos se reinician a0; ordenación estable por rango. El alto prefiere no jardín y recibe2; el bajo distinto prefiere jardín y recibe1; los restantes no jardines reciben2 y los jardines0 si rango<.25,1 en otro caso. Inicio/lunas quedan0. Casos vacíos/un candidato/todos jardín/inicio ausente y semillasuint32 extremas incluidos. No se consume RNG del mundo, de órbitas ni de otra capa.

### Vigilancia

Sólo planeta garden peligro1 y `hash2(seed,41,0x73c891ab)>=.42`. Se examinan los sitios suministrados en orden; no hay requisito inventado de tipo compact. En la ruta por defecto se usan los territorios históricos originales, no se ejecuta `pocketMeadow` implícitamente.

Para cada sitio: lado por hash, spans9/8/10/7tiles y después ambos signos; bioma PRAIRIE, distancia a pie de rampa>=18tiles y a spawn>=15. Rueda sólo con hash<.5 y cuatro apoyos planos libres; en otro caso dron. Caja libre y segmento hasta el claro sin muro. Se devuelve el primer emplazamiento válido o ausencia, sin editar relieve, sin recolocar fauna y sin rellenar huecos. Identidad original `R/pradera/tx` o `D/pradera/tx`, zona superficie, fase0/PI.

La lectura distingue none/possible/yes. Un registro de unidades suministrado prevalece sobre el sondeo: una lista vacía confirma ausencia; un id con `/pradera/` confirma presencia histórica incluso si está muerto. No se interpreta una etiqueta de posibilidad como una patrulla real. `Survey` representa una entrada de WeakMap mediante propiedad explícita del propietario: copia inmutable de cuerpo, memoriza también ausencia y no mezcla cuerpos ni guarda punteros prestados. El propietario debe crear otro Survey para otro cuerpo. Sin caché global ni nueva persistencia.

`instantiate` construye un Robot ya existente (Flyer/R-1), sin una IA alternativa y sin tocar `combat::Field`. **No** se añade aún un append jugable, cupo de combate ampliado, serialización de ids pradera ni restauración de este roster: hacerlo aisladamente violaría las validaciones actuales de la partida local.

## Pruebas y reproducción

```sh
npm ci --ignore-scripts
node --experimental-vm-modules tools/export_meadow_watch.cjs
sh tools/check-meadow-watch.sh
sh tools/check-meadow-watch-sanitizers.sh
```

El exportador admite `WATCH_ORACLE_DIR` para reexportación independiente sin sobrescribir la autoridad. Corpus `risk/watch/motion.txt.gz` y hashes en `reference/meadow-watch-1.6.7/manifest.json`. Los corpus se podan sólo después de cotejar el respaldo047 propio; recuperar según WORKSPACE.

-2300casos de riesgo:1024sistemas originales, sus órdenes invertidos y252bordes de listas homogéneas/pequeñas y semillas extremas.
-3952sondeos: terreno original garden/normal, anchos256/448/704; listas vacías/invertidas, tipos/riesgos excluidos. Fixtures geométricas sintéticas128tiles rotuladas separadamente: plano, pared, suelo retirado y biomas vetados, sitios en la costura y rampa próxima. No se cuentan como terreno natural.
-444planes originales:201ruedas/243drones;72sondeos positivos en terreno natural y372en fixtures sintéticas. No son444planetas distintos: hay variantes de entrada por mundo.
-14560filas de movimiento/estado inicial de actores originales, comparadas contra Robot nativo; sin edición de geología. Tolerancia2e-8; error máximo observado consignado en log, no paridad de píxeles.
-App negativo:3jardines locales/nuevas partidas,120ticks por caso, guardado/carga exactos y3framesGL por arquitectura sin inyección de patrullas. No acredita render de un nuevo encuentro.
-Regresión enfocada046..034 con SDL/GL reales deQA; ASan/UBSan de núcleo y fronteraApp. Resultados efectivos sólo en `qa/final47.log` y acta de entrega.

## Pendiente de activación

Un catálogo completo con identidad original, selección de inicio y riesgo; un contexto real de visita a cuerpo garden peligro1; montaje en el orden `fieldLayout`; límite de roster/botín y validación exacta de la continuación con ausencia histórica. No desbloquear estas guardas por aceptar un id nuevo. Tampoco se anuncian fortalezas, viaje o vuelo de nave.

SóloPCmouse/teclado/mando. RuntimeLinuxi686/SDL2/OpenGL1.4 sin navegador/JS/shaders/FBO. Environment/env_gear sigue siendo telemetría, no dañoHP. HardwareAtomN270/GMA950 y ABIVoid físicos pendientes. No se reestima el10–15% global contando tests o helpers.
