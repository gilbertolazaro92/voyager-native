# Journey125 — traje, herramienta y contacto térmico actuales

Fuentes0.125.0/base1.6.14. Adaptador privado y sin estado JourneySuitArt consumido por JourneyHost. No cambia App/SceneArt, Strata, surface::State, economía, entradas, física, codecs ni pasos RNG. No se implementa estación/campaña simultáneamente.

## Unidad integrada

- El cuerpo visible de la expedición inicial/Return se rasteriza con eva::scaled a MODEL_SCALE*evaScale, origen redondeado igual a SceneArt::drawEva. Sprite de spans privado del Host, limitado al raster88×100máximo. Se conserva el compositor técnico de estación sin tocarlo.
- Se aplica tinte de agua/lava según centros de píxel, cámara redondeada, columnas envueltas y altura de volumen actuales. El hielo locked no tiñe como agua líquida. La aritmética replica SceneArt::wetTint sin modificar el renderizador compartido y se compara directamente con él en QA.
- scorch::paint existente añade hollín y brasas por las14placas de eva::plates; se escribe sólo en píxeles opacos de la copia del traje. Orden nativo: modelo escalado → medio líquido → hollín/brasas.
- scorch::flames existente obtiene raíces y recorta contra aire/terreno/agua/lava actuales, usando el contacto térmico actual y el mismo pose/rig/escala. No hay llama residual cuando termina el contacto o a bordo. Para tiempos válidos de partidas>1e8segundos se usa modo reducido nativo estático y se evita frame=int(time*9) fuera de rango; no se cambia el tiempo del modelo.
- La herramienta/taladro/arma usa copia tintada por el mismo medio y mano redondeada nativa, incluido espejo horizontal; NO recibe hollín del traje ni se altera el frame compartido de tool::get/weapon.
- El Host consume GroundSurfaceView actual o retainedSystems cuando no hay superficie activa. No conserva punteros a World/Flow/Player, ni guarda otra simulación. Marcas, contacto y caducidad se leen, nunca se adelantan al dibujar. Las comparaciones de Sprite::set se hacen por bytes: ningún key de puntero puede reutilizar un cuerpo anterior tras carga o cambio de pose/medio/marcas.
- Cuerpo, llama y herramienta pasan por el recorte del mundo del Host, antes del tinte global/luces/HUD. Sin texturasGL adicionales. Los contadores de diagnóstico son presentación privada no persistente.

## QA proporcional y frontera

`rounds/000125-traje.json` + `tools/check-suit125.py` ejecutados por `tools/round_close.py enfocada`; resultado final en el único `cierres/RONDA-125.md`≤15líneas. Logs y tiempos de compilación/ejecución en el scratch indicado allí, sin actas/recibos paralelos. Compilaciones seriales GCacotado, no binario jugable de distribución.

CPU125: poses/marcha/agachado/vuelo/natación/aire, ambas direcciones y escalas .616/.8/1; cuerpo exacto eva::scaled+scorch::paint, llamas exactas contra kernel nativo, tinte con muestras de color conocidas/agua congelada/seam/alpha intacta, rechazo de escala/marcas/dimensiones inválidas y bytes de terreno/volúmenes inmutables. RegresiónCPU124 literal incluye123.

SDL125: comparación directa con SceneArt::wetTint en cuerpos/herramientas, y píxelGL completo de cuerpo+llamas contra SceneArt::drawEva en24combinaciones. Se incluye main.cpp con entrada renombrada sólo para acceder al renderizador original nativo sin extraerlo ni modificarlo; NO se ejecuta la portada/App completa. Host real con memoria térmica y celda de lava en aire válido junto a pies actuales: diferencia de imagen respecto al mismo dueño sin hollín, redraw sin mutación/caché obsoleta, resize/foco, F5/reanudación exacta, y Return pagado después de desembarque real. RegresionesSDL123/124 recompiladas literalmente sin relajar aserciones de teclado/ratón/mando virtual/fences/líquidos/luz/GL. Humo125 independiente con nueva carga–F5–reanudación en perfil aislado, reutilizando el binario de pruebas del mismo scratch.

Retrabajo de desarrollo: primera prueba Return comprobaba dibujoEVA todavía en cabina cerrada. Se corrigió el recorrido del arnés para abrir rampa y completar desembarque legítimo antes de exigir sprite; no se debilitó la aserción ni se cambió la lógica del juego.

No probado: oráculos originales históricos scorch/frost/lava1.6.7 ausentes; NO se regeneran ni se afirma paridadJS nueva. Sin matriz i686/sanitizadores ni App/título completo; no hardwareAtom/GMA950/FPS, sonido/mando físicos. Costo de rasterización acotado pero no medido en hardware objetivo. Rig/sonido de nave, otrosFX/relieve, estación/interfaz, encuentros/bloqueos/campaña siguen pendientes; no paridad visual global. Entrega122dual y guardados/históricos protegidos. Sin ZIP/Drive/jugable nuevo por rutina.
