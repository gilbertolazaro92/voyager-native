# Velarias originales — ronda032 / 0.32.0

## Alcance 🟢🔵

Port nativo de `sail_route.js`, consultas de copa/posadero de `prairie_sites.js`, inicialización de parejas de `prairie_life.js` y `velaria` de `prairie_art.js`1.6.7. Se conserva el azar original consumido tras inicializar los trípodes: no cambian sus sitios, fases o rutinas. Máximo4territorios primarios/8aves, sólo en jardín con territorio admisible. No fauna retroactiva: v13 conserva trípodes pero no añade aves; v1–12 conserva ausencia de ambos. El selector existente permite jardín27/31/35 para explorar.

Vuelo físico completo fuera de cámara, planeo/descenso/posada/traslado, descanso y lluvia, EVA próxima y separación de Alondra. El posadero se apoya en suelo actual o en copas botánicas maduras reales: prioridad, búsqueda de silueta y distancia como el original. Talar, excavar el apoyo o cambiar la etapa de crecimiento invalida el soporte en el siguiente paso. No hay teletransporte al salir de cámara ni terreno artificial. Pausa/ayuda/ajustes/mochila/foco detienen los relojes. Al cargar se conserva la física y se reinicia el clima como antes; no se guarda el chaparrón.

## Implementación

- `src/sail.hpp`: Bird/Pair/Flock, integración de `sail_route`, Habitat con buckets por columna e índices estables de árbol, caché de silueta por especie/variante/altura. Sin punteros conservados a elementos de vectores que crecen.
- `src/sail_art.hpp`: polígonos y primitivas originales con interpolación de ala. Pen conserva su wrapper anterior: el mismo rasterizador de trípodes pasa su regresión completa. No texturas nuevas ni shaders/FBO ni dependenciaJavaScript en ejecución.
- La consulta botánica usa `Library::shape` y `botanicalHit`. Para especies sin copa forestal especializada, `land_flora.js` original consulta un brote genérico37×40; se emula sólo para el contacto, sin cambiar su arte visible.
- Integración en App: estado staged antes del commit, restablecimiento de caché tras restaurar jardín, avance de todas las aves aunque la manada terrestre esté dormida, render recortado y contador `SAILS_FINAL`.
- `src/sail_state.hpp`: SAILS14 dentro del guardado nativo14. Conserva coordenadas/física/modo/reason/perch/avoid; deriva sitio/fase/side de la identidad original. Valida finitud, rangos, direcciones, cardinalidad y coherencia posición/modo/apoyo. La captura remapea índices al omitir árboles plantados talados; sentinel−2 invalida un apoyo eliminado sin teletransportar el ave. Prueba de continuidad con planta eliminada seguida de planta viva. Banco/import/export siguen el sobre nativo habitual, no conversión de guardadosweb.

## QA reproducible

`npm ci --ignore-scripts --no-audit --no-fund` y `node --experimental-vm-modules tools/export_sails.cjs` generan el oráculo desde originales intactos. Hashes de5fuentes y4corpus en `sails-1.6.7/report.json`; no imágenesIA. Node sólo herramienta de construcción. `sh tools/check-sails.sh` ejecuta batería enfocada, no todo `validate.sh` histórico.

- CPU32/64: **24,313,965 checks por arquitectura**.192copas,12escenarios×2400pasos=28,800pasos/115,200estados; guarda/lee/reanuda cada97pasos para continuar contra el mismo oráculo independiente.
- Descenso/planeo/posada/traslado y descanso/lluvia:8,489contactos arbóreos/73,797terrestres. dt1/60,1/30,.05,.1, umbrales de lluvia, EVA, Alondra/hábitat sintético de referencia, tala/siembra/crecimiento/minería y fuera de cámara.
- **896poses RGBA exactas**,5,505,024píxeles CPU.896frames GL1.4 también originales sobre fondo opaco: maxRGB0 en32/64.
- App32/64: **2880checks/914frames por arquitectura**, continuación1800pasos con carga intermedia, v13/14, banco,25mutaciones rechazadas sin cambiar estado vivo, remapeo de árboles, minería, modales/foco, calidad/zoom/resoluciones, población/cachés y regeneración por tipo de planeta. GL_ERRORS=0.
- SDL real i686/xdotool: aves visibles y en movimiento, pausa estable, guardado14 y reinicio entre procesos sin duplicar ni reiniciar física. `qa/sails-interactive32.log`, `qa/native-sails-interactive-032.png`.
- Regresión enfocada: **16CPU+13GL por arquitectura y14SDL32**, incluyendo trípodes35661944CPU/3012App, relieves, faros, huellas, clima, siembra/ecología, broca, bodega, acceso, resolución y EVA. `qa/targeted32.log`. Sin warnings de compilación.
- ASan/UBSan64: CPU y App anteriores PASS; CPU leak-check activo, App detect_leaks=0 por drivers externosMesa/SDL. Compilación O0/g0 limitada a1.2GB virtuales; límite sólo al compilador. Primer intento de ejecuciónCPU con ese límite abortó al reservar shadowASan; ejecución sin límite de direcciones PASS. No se presenta como defecto ni como medición de RAM del juego.
- Comparación con031:66archivos src/assets sin cambios; sólo main/frontend/state/prairie_art modificados y3headers nuevos.229fuentes originales byteidénticas. `qa/protected32.json`.

## Fuera de alcance 🔴

Patrullas/combate/daño, `pocketMeadow/settle` y hábitats jugables, fauna de otros territorios, sonidos de aves, recuperación/supervivencia y vuelo de nave/galaxia. Fixtures de hábitat y nave prueban argumentos de la función original, no habilitan esos sistemas. No se marca completo el módulo de fauna. Sin medición de FPS/RAM/pausas en AtomN270/GMA950 físico; Mesa/Xvfb no lo emula. Port Linuxi686/SDL2/GLfijo1.4, no navegador.
