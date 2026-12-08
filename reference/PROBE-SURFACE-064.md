# Ronda064 — sondas de superficie de catálogo (Linux / fuentes)

## Activación y autoridad

Nueva partida → CATÁLOGO → planeta elegido `scorched` o `frozen` → IolitaON → SondaON. OFF por defecto. Comparte la fila contextual de encuentros con Vigilia de pradera; preferencias independientes, teclado/ratón/mando. Aplicar preferencias no altera la partida activa. No exige ni añade una entrada de navegación extra.

`probe_surface.hpp` usa el emplazamiento `combat::place` del port044: mismo bioma, huella y exclusiones, calculado sobre el planeta original sin aplicar excavaciones. La política nueva habilita ese puesto para el origen explícito recipe2; no cambia receta de terreno, identidad ni los originales.

Oráculos originales intactos: `src/game/field_layout.js` asigna `post.sleeping = b.danger !== 2`; `field_combat.js` contiene ProbePost/atPost/FieldCombat; `foot_aim.js` excluye dormidas; `probe_art.js` dibuja dormida como inactiva. Rutas relativas a `reference/original-1.6.7/`.

El roster usa `field::createRoster` con el puesto reservado, no un actor añadido después de calcular la cuota. Conserva peligros, sitios, IDs, límites40 y cuotas de fortaleza. No conecta interiores ni fabrica estructuras de fortaleza.

## Estados e interacción

- Riesgo2: sonda activa con IA normal, proyectiles/aviso/pulso/escudo, daño de tornillo, muerte y botín por dueño `puesto`. C reactiva una inactiva al alcance, sin volver a pagar el botín.
- Riesgo distinto de2: dormida permanentemente, HP30 y estado lógico inicial. No actualizar IA/relojes, disparar, colisionar con balas de EVA, recibir daño, entrar en asistencia de mira, pagar botín ni ofrecer reactivación por C. `reset` también es no-op. Aspecto de sonda en reposo/inactiva y sin sombra flotante. No confundir dormida con muerta/pagada.
- Consola de catálogo: estado real sólo para el cuerpo actual vinculado (ACTIVA/DORMIDA/INACTIVA/AUSENCIA GUARDADA); otros cuerpos NO SONDEADA. Abrir la consola pausa el mundo y no genera sondas.

## Native29

`SaveMeta.probes` posee explícitamente el emplazamiento o la ausencia. `PROBES29 1 has` seguido, si existe, por `base phase sleeping`. El codec histórico COMBAT22 no cambia: guarda pose/IA/HP/pago/botín; native29 restaura la política sleeping después de leer el registro y vuelve a validar estado completo. Versiones anteriores no conocen native29.

Validación de origen, cuerpo/tipo, geología27/termoxita, berth, geometría/fase/dormancia, puesto/presencia y roster con reserva antes del commit. Una dormida debe conservar estado inicial completo y altura original, sin botín suyo. Rechazo de downgrade, policy ausente, dueños extraños o falta de geología; los fallos no sustituyen la sesión activa. La preferencia actual no determina cómo se carga una partida.

Locales24, recomendado25, selección26, iolita27 y vigilancia28 no reciben sondas ni cambian al recargar con la preferencia activada. No siembra retroactiva. Guardados de referencia de esas versiones generados por su receta vigente en el arnés y comparación exacta tras cargar.

## QA reproducible y alcance

- `sh tools/check-probes64.sh`: CPU y App64 SDL/OpenGL1.4; Make serial para2GiB.
- `sh tools/check-probes64-sanitizers.sh`: CPU ASan+UBSan.
- `sh tools/probes-regression64.sh`: meadow063, iolita062, selección061, origen060, PC, patrullas, consola y App de combate044.
- CPU:128sistemas/370planetas áridos (19dormidas/351activas;134fortalezas entre candidatos; roster máximo40). No apareció ausencia natural entre esos370; una ausencia se prueba con fixture sintético de biomas no aptos, identificada como tal y no como cobertura procedural natural. No garantiza que todo planeta de cualquier semilla tenga sonda.
- App usa8cuerpos naturales: ambos tipos, activa/dormida, fortaleza40; controles reales y mando SDL virtual muestreado, pausa, continuación30/60Hz, bullets normales/combate/muerte/reactivación/pago único, repositorio/banco/import/export y corrupción atómica.

Fuentes integradas, sin nuevo paquete ejecutable. Binarios048 y ZIPjugable058 intactos. No viaje, multisuperficie persistente, fieldLayout completo, vestigios, interiores, Windows, hardware/FPS ni juego completo32. Baterías globales antiguas necesitan corpus podados y no se declaran PASS. Sin Node ni JavaScript en runtime o en el test enfocado.
