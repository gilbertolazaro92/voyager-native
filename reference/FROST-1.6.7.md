# Contrato040 — agua fría y placas lacustres

Autoridad: `original-1.6.7/src/game/{ice_sheet,ice_art,water_flow,water_field,actor_terrain,player,environment,liquid_suit,liquid_suit_art}.js`. No se modifican módulos originales. `tools/export_frost.cjs` sólo expone `naturalPools` en memoria de una VM de compilación; no hay JavaScript en el juego nativo.

## Bloque coherente

- Nuevas recetas locales `garden` (cupo frío independiente del cálido) y `frozen`: cubetas en aire existente de TUNDRA/ICE_WASTE, exclusiones de aparición, nave, fauna y árboles actuales. No se talla terreno, altera identidad ni adelanta PRNG. Sin inventar robot/estructuras todavía no jugables.
- Una placa por columna fría, exactamente la celda superior, incluso volumen fraccional. Agua y hielo son la misma masa registrada una sola vez en WaterFlow. Los locks impiden flujo, nado y tinte de esa celda; no bloquean las de debajo.
- Formación tras120pasos de superficie en reposo, presupuesto4columnas/paso; una cascada pendiente detiene el reloj. No se encierra a EVA ni se forma una costra flotante. Se usan alturas ACTUALES tras minar, no un mapa inicial obsoleto.
- Colisión EVA, apoyo y techo consultan una vista derivada `World::iceCaps`; `tileAt`, suelo geológico y apoyos de Alondra no cambian. Las consultas no mutan agua, terreno ni mochila.
- Fractura sólo en las columnas tocadas por las botas al caer **más de5tiles** desde el ápice real. Exactamente5 no rompe; barrido con tolerancia. Continúa la misma caída si pierde apoyo. Sin propagación lateral. Partículas24pasos y cue original `mineIce` ya existente.
- **Minería:** el original no permite extraer la placa como recurso. Se mina suelo real con broca/reglas/capacidad vigentes; socavar abre la placa y despierta el caudal. No hay nuevo botín, bloque sólido geológico ni receta de hielo inventados.
- Actualización en App: EVA/herramienta → caudal → hielo; pausa/modales no avanzan los temporizadores. Acceso terrestre consulta el mismo medio y colisiones, sin atribuir vuelo a este trabajo.

## Persistencia18

WATER17/SWIM17 conservan el volumen, fase, cola y brazada; FROST18 añade locks ordenados y cola de esperas relativa; APEX18 conserva el ápice de la caída. La colisión se reconstruye antes de validar colocación EVA. Carga por etapas y rechazo atómico; cabeceras/cantidades/límites/duplicados/identidad/biomas/masa/apoyo/reposo/cola comprobados. Las partículas visuales no se persisten, igual que el original. Un registro17 sin hielo sigue con su agua, pero no gana placas al abrirse ni al reescribirse. Ausencia y volumen vacío no se rellenan. No se promete migración nueva.

## Evidencia y frontera

`reference/frost-1.6.7/manifest.json`:4800pasos caudal/hielo,3600EVA,96mundos jardín/frío (con/sin ampliación y orillas),9registros de dibujo. C++ compara locks, orden y espera, masa, caudal, medio,22campos EVA, ápice y todos los rectángulos/colores del dibujo. Guardado intermedio verifica el paso siguiente con relojes relativos. `tools/check-frost.sh` añade App/GL1.4/32/64 y entradaSDL real i686, más la regresión039..034. Sanitizadores separados.

Las capturas y pruebas no equivalen a una comparaciónRGBA completa ni a hardware Atom/GMA950. Sólo entradaPC mouse/teclado/mando; táctil excluido permanentemente. No se incluyen lava, fuentes artificiales, grutas especiales, daño térmico/caída, salud, muerte/recuperación, combate, mapa, despegue, vuelo ni galaxia. Primero se requiere recuperación completa para activar daño. El port global sigue parcial y no se reestima por número de tests.
