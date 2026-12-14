# 204 — Adopción de la base1.7.56 (migración nativa parcial)

Orden: actualizar la versión base de1.7.50 a1.7.56. Esta ronda incorpora el original verificado, actualiza identidad/planificación y clasifica el delta; **no equivale a portar automáticamente las funcionesWeb nuevas**. El único cambio en `src` es `build_identity.hpp`: fuentes0.204.0, base1.7.56, estado«migración parcial». Mecánicas, render nativo, preferencias y partidas conservan literalmente las fuentes203. La versión del paquete auxiliar de extracción de assets es independiente y no cambia.

## Procedencia verificada

El usuario indicó que acababa de subir la fuente tras una primera búsqueda sin coincidencias; no se adoptó1.7.55 como sustituto. Drive devolvió `VOYAGER_1.7.56_proyecto.zip`, id`1LkesIqLtMl1oatLVM5A-zG1U_xWvHJi2`,6679074bytes,MD5`c39506b559c8d773a56c6524d5551ac5`; bytes descargados coinciden. SHA256`3ebe6df069e301e70bea668bedf22688dc668d45d813b5bb28b91db23e2d3795`. CRC de762entradas PASS;762archivos regulares seguros, sin enlaces/rutas escapadas/duplicados; `package.json.version=1.7.56`.

Las notas separadas de Drive se cotejaron por MD5 con las del proyecto: `IMPLEMENTACION-1.7.37-1.7.56.md`(id`1a8Ss5Sfy0O_2RB4H0Irlk7M3qbMfnbFa`,7266bytes,MD5`a304e0a474f0096907c8d5681134ec7c`) y `PRUEBAS-1.7.56.md`(id`1bS0QSfrtqfDjEkZaaJkevdvb8ZEwS-_L`,907bytes,MD5`cf0d984b63bc670486b544dffe061714`). Sólo lectura/descarga; sin modificaciones remotas ni subida.

## Delta exacto frente a1750

Se verificaron primero los755archivos del original1750 contra `BASE-1750-DELTA-145.json`. Resultado: **728iguales,23modificados,11nuevos,4retirados**. Los retirados del NUEVO original son la nota consolidada1750, dospyc y `test/station_model.mjs`. **No se borran del original1750 ni de su archivo histórico**; sólo no forman parte del árbol1756 reconstruido.

`BASE-1756-DELTA-204.json` conserva inventario completo, hashes previos/nuevos y retirados. `base1756-delta204.tar.xz` contiene los34archivos modificados/nuevos exactos, incluidos los artefactos generados `index.html`/`voyager.xdc`:1588672bytes,SHA256`326ae7e6dbe421fedd43f8b523eccef8aca5e10e155daa28867c7d49d4f4dffe`. El subset `base1756-source204` guarda32archivos de código/documentación/pruebas, sin esos dos generados. El original completo762archivos se reconstruye sin red y sin ejecutar su JavaScript/Python:

```sh
python3 tools/restore-base1756.py /home/user/.cache/original1756-nuevo
# También acepta un original1750 completo verificado como segundo argumento.
```

Destino nuevo, fuera del proyecto/original. Sin segundo argumento reconstruye1750 temporalmente desde sus dependencias históricas verificadas; nunca necesita copiar/eliminar el original de trabajo ni depender de una caché previamente restaurada. Se validan todas las dependencias/delta antes de crear el destino. Se rechazan destinos existentes, enlaces finales, rutas de entrada inseguras, archivos no regulares/duplicados y hashes erróneos.

## Clasificación funcional51–56

| Cambio original | Estado en el port204 |
|---|---|
|1.7.51: opciones gráficas independientes, escala0,5×–4×,30/45/60/ilimitado, calidad adaptativa optativa|Referencia conservada; **no integrado**. Los ajustes nativos vigentes de calidad/zoom/audio/FPS siguen siendo los de202/203. No agregar modos de resolución ni limitar/saltar simulación por copiar el motorWeb.|
|1.7.52: caché de perfil/arco orbital/contextos y nombreSupremo→Original|Pendiente de análisis diferencial nativo; no copiarCanvas ni cambiar presets silenciosamente. Ninguna promesa de mejoraFPS.|
|1.7.53: índice circular de vegetación visible y orden original|Referencia pendiente; mantener selección/orden/crecimiento/tala actuales. Contenido antes de optimización.|
|1.7.54: perfiladorWeb optativo con ventana240muestras|No integrado. No activar por defecto ni añadir consola dentro del juego; diagnósticos nativos siguen en terminalLinux.|
|1.7.55: índices por columna para `treeNear`/`treesInColumn`, actualizaciones al plantar|Referencia pendiente. Debe demostrarse equivalencia en empate, envoltura, nuevas listas y tala antes de sustituir búsquedas nativas.|
|1.7.56: incluir `lowLightSurface` en `headlamp_art.caveLight`|La fuente original cambia una condición de render. **JourneySolarLight ya tieneLowLightSurface y JourneyLightingGL ya dibuja casco para toda área noNone**. No aplicar un doble parche ni afirmar equivalencia completa sin oráculo; auditar el comportamiento existente y la rutaApp por separado.|
|Módulos mixtos/pruebasF0|Se conservan como referencia, no autorización de fortalezas/oleadas/F0. S0 ordinaria y accesoExperimental conservados.|

## Reglas que prevalecen sobre valoresWeb

- Se mantiene la decisión203: **480×272,800×450,960×540**. No reintroducir640×360 al actualizar referencia. IDs3/5/6 y migración4→5 permanecen literales.
- Banco normal nuevo3manuales+AUTO aparte; las seis expediciones anteriores no se mueven ni sobrescriben. CargarAUTO/legacy abre copia de trabajo; F5 y autoguardado conservan sus cercos202.
- Tab/I/Select inventario; Esc/P/Start pausa; ajustes/radar funcionales; diagnósticos sólo en terminal. La actualización de referencia no revierte las adaptaciones nativas solicitadas.
- No nuevos precios, generaciones, recursos ni formatoJourney/Native. No importar partidasWeb ni adoptar contenido ausente en partidas históricas.
- La entrega Linux64 **0.203.0 sigue en base1.7.50**, conservada byte a byte. No se recompila ni sube204 automáticamente por esta orden; no se modifica ningún cierre anterior.

## Validación proporcional

`tools/check-base1756-204.py`: identidad/scope(fuentes203 salvobuild_identity), inventario/delta/subset/hashes, reconstrucción sin caché previa y rechazo de destino existente/enlaces/oldcorrupto, preservación1750, registros independientes201 y regresiónCPU203; HostSDL203 completo incluyendo Selene, foco/pausa/F5/copiaAUTO/legacy y humo. No se ejecuta código de la referencia nueva ni se invocan sus scriptsnpm. No se repiten i686/sanitizadores por una actualización de identidad sin cambio de propietarios/serialización/render. Resultados definitivos únicamente en `cierres/RONDA-204.md` cuando exista; no certifica port1756 completo, equivalencia globalWeb, hardware ni rendimiento físico.
