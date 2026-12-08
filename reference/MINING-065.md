# Ronda065 — alcance de minería1.6.11 integrado en Linux

## Autoridad y cambios

Originales intactos `original-1.6.11/src/game/{mining,drill_run,scene_game,live_motion}.js`; contratos del original en `test/equipo.js`. No se usan goldens1.6.7 para definir las correcciones nuevas. Facciones/multijugador y controles táctiles permanecen fuera de alcance.

`inMiningRange` aplica exactamente la regla común original:
1. Coordenadas relativas por columna de EVA y fila de referencia, con costura cilíndrica.
2. Rechazar `dy>2`, incluidas diagonales inferiores.
3. Radio circular normal `hypot(dx,dy)<=3.35`.
4. Fuera del radio, corredor superior: `head=floor((py-30)/16)`, `levels=head-ty+1`, niveles1–3, `abs(dx)<=min(levels,2)` y orientación hacia delante. El valor por defecto `facing=0` acepta ambos lados, como el original para orientación desconocida. La orientación no restringe retroactivamente el círculo normal.

Selección sin puntero conserva los primeros tres puntos (pecho/rodillas/bajo pies), después recorre tres niveles desde la cabeza con diagonales0…min(nivel,2) delante. Se conserva el orden y el retorno de columnas no envueltas de los tres primeros puntos; las del corredor sí se envuelven.

Teclado, ratón, mando, facetas de termoxita/iolita, vegetación, snap y continuación usan el rango común con orientación real. El puntero sostenido hacia terreno o faceta gira EVA **antes** de comprobar alcance, incluso con movimiento en sentido contrario. Hover no gira; snap/continuación/objetivo fijado no reciben ese giro temprano. La vegetación tampoco: mantiene su regla original de giro después de poder actuar. Giro/cambio de posición que invalide un objetivo fijado detiene la acción hasta soltar; no busca automáticamente otro objetivo.

Cursor de mando hasta−80px por encima de EVA, límite inferior57 y horizontal±62 sin cambios, velocidad76/umbral.22 originales. HUD/marca/rayo/cursor consultan el mismo rango orientado. No hay cambios en daño/combate ni en duraciones, cuotas, rendimiento de minerales o capacidad de mochila.

## Persistencia y alcance de la corrección

No nueva receta ni formato: `state.hpp`, codecs y generación no cambian. Native24–29 conservan identidad/ediciones/inventario al recargar. El comportamiento corregido de la herramienta se aplica también al continuar una partida histórica; no se promete conservar el antiguo bug de alcance como regla por versión de guardado. No hay siembra, rellenado ni modificación retroactiva del terreno.

Progreso del gesto/swing/rayo son transitorios, como antes. El arnés de comparación exacta asienta horizonte y herramienta en reposo antes de generar miniatura; no suprime ni ignora THUMB al comparar. Capturas superiores/inferiores usan un fixture de bloques controlado para ver límites; ese terreno sintético nunca se guarda. Las pruebas de guardado usan sólo excavaciones reales de roca en superficies procedurales.

## Pruebas reproducibles

- `sh tools/check-mining65.sh`: SHA256 de vectores/fuentes originales; CPU64 y AppSDLGL1.4, compilación serial.
- `sh tools/check-mining65-sanitizers.sh`: CPU ASanUBSan y CPUi686. No equivale a juego completo32.
- `sh tools/mining-regression65.sh`: sondas064, pradera063, iolita062, selección061, origen060, controlesPC, patrullas, consola, combateApp y termoxitaCPU/App64.
- Regenerar únicamente el corpus nuevo: `node --no-warnings --experimental-vm-modules tools/export_mining65.cjs`. Node sólo desarrollo, sin npm/canvas ni dependencia de ejecución nativa.

Oráculo:106212filas:72072rangos,9600selecciones,9600snap,9600continuaciones,4800drillPoint y540cursor de mando. Mining/drill se ejecutan como módulos originales enVM; drillPoint/padToolPoint son métodos originales extraídos literalmente, no un modelo alternativo de sus fórmulas. Múltiples subpíxeles, suelo/cabeza, bordes, ambos sentidos, orientación0, costura y cuatro patrones de terreno; disponibilidad/empates/huellas de facetas. SHA/procedencia en `reference/mining-1.6.11/manifest.json`. CPU añade latches, soltar/rearmar, no giro temprano de snap/vegetación y límite circular frente a caja.

App: gestos reales porupdateTool y mandoSDL virtual muestreado porstepGame; selección sin puntero, límites arriba/abajo, giro temprano, cambio de objetivo, pérdida de foco, excavación/inventario y recarga exacta24–29, repositorio/banco. Las regresiones iolita/termoxitaCPU/App64 cubren facetas existentes; no presentar fixtures ausentes de suites históricas comoPASS.

`tools/check-reference-1.6.11.py` conserva el estado histórico del ingreso de referencia (antes065). No se reetiqueta esa comprobación como si sus fuentes siguieran intactas tras esta implementación; esta ronda usa baseline65/audit65 y el verificador nuevo.

Fuentes0.65.0 integradas, no nuevo paquete ejecutable; binarios048 y último jugable058 preservados. Sin viaje/fieldLayout completo/interiores ni QA física/FPS/global histórica. Arte nativo en uso no se borra por la retirada del atlas web heredado.
