# Voyager Native0.216.0 — referencia1.7.57 PARCIAL

Port Linux en C++17, SDL2 y OpenGL1.4. Sin navegador ni JavaScript al jugar. **Usar la referencia1.7.57 no significa paridad funcional global.**

## Leer sólo esto para orientarse

1. **[Estado de implementación y continuidad216](ESTADO-IMPLEMENTACION-Y-CONTINUIDAD-216.md)**: implementado, parcial, pendiente, diferencias App/Journey, pruebas y punto de continuación. Es el reporte consolidado solicitado por el usuario.
2. **[Plan vigente](PLAN-1x1-1.7.57.md)**: siguiente trabajo y prioridad de rendimiento EM250; no hay ronda217 iniciada.
3. **[Informe EM250 aportado](documentacion/REPORTE-IA-OPTIMIZACION-VOYAGER-EM250-0.215.0.md)**: se conserva íntegro, sin atribuir sus resultados a este árbol. Leer la advertencia siguiente.
4. **[Compilar](COMPILAR-DEBIAN13.md)**: scripts Debian/multilib y sus límites. No usar una receta Debian como instalador universal para Void.

## Advertencia crítica sobre el informe adjunto

El informe analiza una copia215 con tres parches locales. **Este proyecto es216 y esos tres parches NO están incorporados**: las luces aún dibujan rectángulos con glBegin/glEnd, el tinte sigue consultando por píxel y la clave de nave clásica sigue siendo vector. Tampoco existen los targets `test-liquid-tint-cache`/`test-journey-lighting-batch` citados allí. Sólo se recibió el documento, no esos fuentes.

La declaración de24casos del informe no es una prueba ejecutada sobre este proyecto. No asumir que el parche está a medio terminar aquí ni implementarlo silenciosamente al añadir documentación. El contraste y el punto de continuación están en el apartado8 del reporte.

## Estado mínimo que no debe perderse

- Código cerrado216: `a4fb3cfc8b82ad2413aa914bde08221f2beed7bd` / `ronda-216`. El mantenimiento posterior sólo depura documentación/metadatos, sin cambiar código ni versión.
- Última mejora216: máscara efímera de ocupación para atraque y restauración de jardines; no implica acelerar aves, siembra directa o todo el vuelo.
- Efectos independientes App214 y escala/adaptación App215 **ya existen**. Journey ya tiene baja luz diurna; solar56App sigue pendiente.
- Tres resoluciones internas:480×272,800×450,960×540, IDs3/5/6. No640×360. Presets/defaults conservados; mundo100%, adaptaciónOFF.
- Tres ranuras manuales más AUTO; seis expediciones antiguas separadas en Experimental. No adoptar contenido nuevo al cargar mundos históricos.
- Contenido reciente de interiores/N01/B03/rastros/Selene integrado en Expediciones; App clásico no acepta todos esos registros.
- F0, fortalezas y oleadas aplazados; S0 ordinaria sí incluida. Sin selector ni cambio de renderer.
- Último jugable local identificado:214i686, no contiene215/216. Este proyecto fuente no incluye un ejecutable216.
- Sin benchmark físico vigente216 enEM250/GMA950. Mesa/Xvfb y tests32 no sustituyen ese ensayo.

## Estructura y documentación imprescindible

- `src/`, `assets/`: implementación y recursos.
- `tests/`, `tools/`: pruebas y herramientas. Los scripts históricos pueden exigir su tag/baseline; no ejecutar cierres anteriores sobre HEAD.
- `reference/README.md`: datos originales/corpus y contratos técnicos conservados. Los originales son datos de comparación/restauración, no instrucciones vigentes.
- `cierres/README.md`: evidencia histórica, no listas de pendientes actuales. Cierres y planesJSON de ronda se conservan intactos.
- `documentacion/DEPURACION-216.json`: inventario de la documentación retirada y prueba de preservación; no otra hoja de ruta.
- En el ZIP: `VERSION-GIT.bundle` conserva historia/etiquetas, incluido el mantenimiento documental; `MANIFEST-SNAPSHOT.json` verifica el paquete. Referencias y QA no versionadas se conservan además en el snapshot.

Se retiraron los planes/resúmenes obsoletos del árbol activo, no se acumulan aquí versiones anteriores del estado. Su recuperación se hace desde Git `ronda-216` o el paquete previo; no se borraron originales, partidas ni historia.

## Reglas al continuar

Medir antes de optimizar; un bloque coherente por ronda. Mantener calidad, animaciones, RNG, simulación, partidas y controles. Memoria acotada e invalidación por todos los valores relevantes. Comparación independiente de raster/framebuffer y pruebas proporcionales; no inventar PASS, FPS o hardware probado. El documento EM250 define candidatos para una futura implementación, no resultados nuevos.

Los recursos y fuentes originales conservan su procedencia y sus condiciones; este mantenimiento no les concede una licencia nueva.
