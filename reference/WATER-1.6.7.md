# Agua templada — bloque039

## Alcance jugable

Sólo nuevas recetas iniciales **garden**, rama cálida PRAIRIE/TEMPLATE de `water_field.js`. Agua finita en aire preexistente, sin tallar relieve ni avanzar RNG. Exclusiones reales: aparición, atraque, grupos de fauna y troncos. No hay objetos de catálogo orbital, ruinas o vetas de Orbe que simular con reservas ficticias. La ayuda de proximidad `shores` se contrasta en el arnés, pero no se activa en el juego sin su política original.

No incluye cubetas frías, hielo, lava, daño, ahogo, supervivencia ni recuperación. Las demás recetas siguen sin agua nueva; **frozen no tiene hielo/agua a medias**. No equivale a surfaceWater completo ni al catálogo orbital. PC sólo mouse/teclado/mando, sin táctil.

## Autoridad y adaptación

Originales1.6.7 intactos: water_flow, water_field, liquid_suit, player.stride, actor_terrain, eva_model, water_art y liquid_suit_art. `src/water.hpp` traduce el caudal cálido, con Map ordenado por clave para las celdas y Set de activación de **inserción** (lista + índice; copia reconstruye iteradores).16unidades/tile, presupuesto≤48 cada4pasos y alcance24. Minería real despierta la cola sólo después de extraer con éxito y capacidad de mochila. Sin fuentes infinitas ni evaporación. Render/lecturas/menús no despiertan agua.

Perfil EVA local: fill por área, profundidad contigua desde botas y corrección de apoyo subpíxel; nado desde48px. Resistencia/velocidad vertical/brazada originales, bankStep≤1tile con techo y apoyo, carry/guard contra ignición involuntaria al emerger. Fórmulas secas intactas. El acercamiento asistido de Alondra recibe el mismo perfil real; putOnSurface limpia la brazada/guardia como el original. W/S o flechas; stick vertical/cruceta en mando. El mando inicia nado sin esperar la retención de jet seco. No se añaden salud/daño.

Arte: brazada y puntos grip/lens con rotación0.38rad alrededor(0,-27). Rasterización nativa de rectángulos transformados por centro de píxel: adaptación **sin promesa de identidadRGBA con antialias Canvas rotado**. La ruta seca conserva sus golden exactos. TintaRGB(37,124,207) al50% source-atop exclusivamente en alfa de traje y herramienta intersectado por agua; nunca pantalla completa, lectura de framebuffer para tintar, shader ni FBO. Cachés incluyen swim/stroke y refrescan tinte móvil. Se conserva paleta del agua superficial original; no se acredita el módulo completo de visibilidad profunda/grotto.

## Persistencia

Formato nativo17: WATER17 tras HEAT16 y antes de META2, seguido SWIM17. Guarda identidad/dimensiones/masa, celdas ordenadas, cola **en su orden real**, fase, brazada/carry/guard. La codificación es texto nativo, no se presenta como JSON/base36 interoperable web. Validación contra terreno regenerado + overlay + minería antes del commit; masa, sólidos, identidad, cantidades, cola y cinemática no se reparan silenciosamente. Guardados anteriores sin agua quedan secos; un volumen vacío no se rellena. No se ofrece garantía nueva de migraciones. Banco y ranuras conservan el registro completo.

## Prueba y reproducción

`npm ci --ignore-scripts`, `node --experimental-vm-modules tools/export_water.cjs`: original sin cambios en disco; se agrega sólo en memoria una exportación de la función privada naturalPools para aislar la rama cálida. El manifiesto enumera huellas. **6000pasos de caudal**, **7200pasos de movimiento**, **96mundos de cubetas** (70con agua;2064celdas acumuladas), **56poses grip/lens**. Las trayectorias incluyen fondo, somero, superficie, orilla, techo, costuraX, salpicadura/seco. No son mediciones de FPS ni pruebas de daño/frío.

`sh tools/check-water.sh` añade CPU y aplicaciónSDL/GL por arquitectura a038–034. `sh tools/check-water-sanitizers.sh` verifica ASan/UBSan64 CPU/App. La aplicación prueba cubeta natural real, minería/cola/masa/carga/banco, rechazo transaccional, tinte alfa y mandoSDL virtual. La prueba interactiva i686 usa teclado real por X11 y reinicio de proceso. Evidencia final y cierre/respaldo: qa/internal-notes39.json y qa/closure39.json; no inferir cierre sólo por este documento.
