# Combate terrestre local — contrato de ronda 044

Autoridad: originales intactos `field_combat.js`, `robot_response.js`, `player.js`, `foot_aim.js`, `tool.js`, `probe_art.js`, `salvage.js`, `metal_loot.js`, `controls.js`, `return_field.js` de 1.6.7. Código C++17/SDL2/OpenGL 1.4 fijo, sin JavaScript de ejecución, shaders, FBO ni red.

## Unidad jugable

- Nueva expedición local: modo broca/fuego; V, LT estándar o pulsador de HUD con ratón. Disparo X/L, botón izquierdo o RT; E sigue siendo broca, no dispara. Cambio de modo, carga, modal, foco, cabina y desconexión requieren soltar antes de volver a disparar. Stick derecho fija dirección; ayuda angular de mando de 12 grados/208 px, atracción máxima 6 grados, sólo objetivo vivo visible sin pared. No se añade entrada táctil.
- Modelo base `ScrewUnit`: cadencia .18 s, proyectil 308 px/s, vida 1.16 s, calor +1 por tiro, capacidad 8, enfriamiento 3.2/s cuando no dispara, bloqueo 2 s al alcanzar 8; soltar no elimina un bloqueo. Se admite disparo sostenido después del bloqueo si no hubo interrupción. El original de esta herramienta no consume munición material: el coste es térmico. No inventar un débito de recursos.
- Escudo base 100, recarga 25/s después de cuatro segundos. El paso que agota la demora no aplica su fracción sobrante a recarga. Impacto hostil 18 primero contra escudo, excedente contra salud. Gracia de retorno y cabina bloquean impactos. Caída y lava siguen dañando directamente salud; caída reinicia demora del escudo, lava no la reinicia.
- Las recetas locales nuevas `scorched`/`frozen` se tratan explícitamente como encuentro peligro2 para este bloque. No se afirma que todo cuerpo de esos tipos en el catálogo original tenga peligro2: `field_layout.js` duerme la sonda si `body.danger !== 2`. No hay catálogo orbital portado y no se inventa uno. Otras recetas locales tienen herramienta/escudo sin sonda. No se altera el generador de terreno, PRNG de ecología, líquidos ni protección de lava.
- Un puesto por receta yermo si `placePost` encuentra candidato: exclusión 44 tiles de primera rampa y 35 del nacimiento; bioma y pendientes originales, sal 0x534f4e44. Rampa nativa existente `ship::foot`, sin nuevo vuelo. Casco 30, tiro EVA 3, radio 14 tiles y banda vertical 118; movimiento, aviso .83 s con punto comprometido, pulso 119 px/s, vida 1.8 s, demora 1.4 s y persecución cinco segundos después de impacto. No se promete el resto de patrullas por portar esta sonda.
- DDA del primer sólido cilíndrico, esquinas sin atravesar la celda vecina y prueba elíptica de actor por segmento. La pared gana empate. Balas existentes antes del tiro nuevo. No destruye terreno ni vegetación ni daña fauna. Líquido no se convierte en pared. Límites originales 24 balas/18 chispas/24 estallidos, independientes del render.
- Diez impactos inutilizan la sonda. Chatarra 1–3, corazón con probabilidad .25, hierro y cobre uno cada uno, sorteo determinista separado `salvageRoll(seed,0,'puesto')`. Gravedad/colisión/recogida originales; mochila llena conserva el botín, corazón cura hasta 25 y no se consume a salud completa. C/X contextual puede reactivar la sonda junto a su base; `paid` impide un segundo pago. Sin comercio ficticio ni mejora de taller gratuita.
- Impacto letal usa el retorno ya existente, sella mochila, retira balas y restaura salud/escudo/jet al reconectar sin mover Alondra ni rellenarla. No vuelve a pagar un puesto ni se resortea el botín.

## Dibujo

Tres siluetas originales de sonda, 43×35 RGBA, en una cabecera de 18,060 bytes de píxel (no corpus de ejecución). Se componen por tramos de fila sin nuevas texturas GPU. Base, sombra, aviso y barra de casco; post/botín antes de EVA, proyectiles/chispas/estallidos después. Herramienta nativa extendida con cabeza de fuego, 91 ángulos de dos grados × tres bandas térmicas; 273 imágenes comparadas byte a byte con Canvas original. Para mantener la aritmética original, la traslación a 24/26 se hace antes de redondear/rasterizar: las pruebas de broca previas deben volver a pasar, no asumir que seis ángulos anteriores cubrían los extremos verticales del arma.

HUD/pulsador, barra de escudo y avisos son adaptación nativa. Formas y colores del fogonazo y efectos trasladados, no acreditación de igualdad RGBA de toda la escena. Audio de disparo/aviso/pulso usa síntesis nativa; cues de impacto/estallido/recogida son adaptación sonora, no equivalencia WebAudio ni mezcla espacial completa.

## Persistencia y límites

Formato22 agrega `COMBAT22`, `PROBE22` opcional y `SALVAGE22` después de `SCORCH21`. Conserva calor/bloqueo/cadencia, escudo/demora, estado completo de sonda (incluidos aviso/persecución) y botín. Validación numérica/de pertenencia/duplicados y emplazamiento determinista antes de comprometer mundo, inventario o GL. La sonda conserva más continuidad que el resumen original de visita, decisión explícita del guardado nativo. Balas, chispas, estallidos, flash y entradas retenidas son transitorios y se reinician como en la carga original.

Registro21 o anterior sin bloque no recibe sonda, arma ni escudo jugable retroactivos; al guardar22 queda ausencia explícita. Esto preserva la ausencia y rechaza corrupción, no garantiza migraciones generales ni formatos futuros. No se modifica el original ni partidas personales.

Fuera de este bloque, no prohibido para el futuro: roster de patrullas, guardianes/fortalezas, combate interior/orbital/naves, taller y progresión, munición de otros equipos, comercio/estaciones y mapa/vuelo. Telemetría ambiental y cartuchos originales son pasivos: `environment.js` y `env_gear.js` dicen expresamente que no llaman a daño; no convertir sus porcentajes en HP perdidos.

## Pruebas

`tools/export_combat.cjs` ejecuta originales por VM sólo en construcción; expone ProbePost en memoria sin editar archivos originales. Corpus en `reference/combat-1.6.7`, manifiesto con SHA. 6,000 pasos de unidad, 5,400 de encuentro completo, 3,000 de escudo, 5,000 segmentos geométricos, 40 colocaciones/botines, 2,000 punterías, tres sprites y 273 fotogramas de arma. `tests/combat_tests.cpp` compara estado, balas, botín e inventario; además prueba límites y serialización. App y SDL/i686 prueban integración real, no sólo funciones aisladas.

QA `tools/check-combat.sh`: nuevas pruebas 32/64, SDL/i686 teclado/ratón y arnés SDL de mando virtual; encadena 043..034. Sanitizadores por separado `tools/check-combat-sanitizers.sh`. La evidencia efectiva está en `qa/final44.log`, no en cifras anunciadas antes de correrla. Xvfb/llvmpipe no es Atom/GMA950/EM250 ni ABI Void; hardware físico pendiente.
