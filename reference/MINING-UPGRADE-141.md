#141 — mejora minera1.7.37: frontera de economía, dueño y excavación

Fuentes0.141.0 / guía1.7.37 **PARCIAL**. Alcance: B-01 de estaciones normales/S0. No fortalezas, oleadas oF0; no nuevo jugable/ZIP/Drive. El arte140 no equivalía a esta economía.

## Contrato integrado

|Rango|Factor de bloques|Compra desde anterior|
|---|---|---|
|0|×1,00|base|
|1|×1,25|3CR +2cobre no favorito|
|2|×1,50|6CR +2cobre +1hierro no favoritos|

Rango máximo2. Las seis ramas históricas mantienen sus índices/precios/efectos; `Record.mine` es extensión separada, no un séptimo índice añadido a sus arrays. La cotización minera expone rango/máximo/factores/materiales y prioridad de rechazo original: máximo, créditos, materiales. Con mochila ausente sólo cotiza como el original; ejecutar SIEMPRE revalida la mochila actual. Bodega/taquilla/favoritos no pagan. Se consumen primero las pilas libres más pequeñas y los empates conservan orden. Todo el débito se prepara antes de publicar mochila, créditos, rango y solicitudes de equipo. No cura ni rellena escudo/jet; no modifica cargador/calor. El dueño Session conserva su staging y sus transacciones existentes.

`Capabilities` deriva el factor del taller ACTUAL. Lo usan Journey/Return y el tick real del terreno, también tras cambiar de cuerpo natural/regresar/recargar. La duración original `(2*dureza + relevo0.50 si encadenado)/factor` sólo altera bloques; no alcance, flora, botín, cantidades ni permisos. La flora sigue su ruta anterior, sin multiplicador. Ningún banco DEBUG/multiplicador arbitrario se persiste o habilita.

## Persistencia deliberada y compatibilidad limitada

Sin mejora, `work.v3` y sus seis claves permanecen byteexactos. Una mejora comprada usa `work.v4`, exactamente siete claves en `levels`, `mine` entero1–2; el resto del Session y sus CRC/envoltorios mantienen sus formatos. No se amplía Native1–30 ni se añade inventario/equipo al entorno aparcado. El lector estricto rechaza `mine` en v3, ausencia/extras/rango0/3/fraccionario en v4 y versiones desconocidas; no normaliza un archivo estricto corrupto. La normalización permisiva `workshop::record` sigue separada del codec estricto.

**Los ejecutables anteriores no aceptan un taller v4**: rechazo explícito es preferible a cargar y perder la mejora. No afirmar retrocompatibilidad hacia lectores viejos, ni compatibilidad con partidasWeb1.7.37. Versiones de guía, fuentes, work y Journey son independientes. El122dual distribuido NO recibe cambios.

## Interfaz PC

Fila minera accesible en primera página del servicio de módulos (no en la página de entorno); muestra rango/factor actual y siguiente, costeCR/Cu/Fe y máximo. `-CR` o`-Cu/Fe` indican lo que falta y deshabilitan la compra; `Cu`=cobre, `Fe`=hierro, sólo material no favorito. La orden también se valida en el dueño, no depende de que el botón esté habilitado. Se conservan teclado/ratón/mando, fences de foco y F5/recarga. No se pretende portar el libro de equipo/Web ni renovar todo el panel en esta ronda.

## Evidencia reproducible y matriz por riesgo

`tools/oracle-mining141.cjs` ejecuta cuerpos originales137 sin modificar en un contextoQA, no reimplementaciones nativas para calcular esperados. Subset original hasheado frente al inventario126. Se extraen `eva_upgrades`, Inventory, `removeFree`, `atFixture/fitUpgrade` y duración de bloques:3780casos de cotización/pago (rangos inválidos/cap, CR, Cu/Fe, favoritos/página) +36duraciones de seis familias/encadenado/rangos. Regeneración en directorio nuevo y comparación exacta gzip/provenance. No runtimeJS al jugar.

`tools/check-mining141.py` separa oráculo, CPUprincipal, i686, ASan+UBSan, SDLGL, SDLinstrumentado y humoHost. CPU: transacciones reales desde origen completo/vuelo/ORBE/banco/departure/Return/cuerpo nuevo, conservación del dueño y pilas, guardado canónico, rechazo de reemplazos con CRC válido, OOM directo exhaustivo y Session muestreado, fallosIO antes de publicar. Compara tick base y pagado sobre el mismo estado cargado; en el caso de piedra observado69/46pasos=.01s, mismo bloque/botín. Regresiones literales69/98/120; no corpus antiguo inventado. SDL: compra real desde vuelo/estación/banco, CR ganados, dos compras, falta de CR, favoritos, foco/held-release, redibujado puro, máximo, salida física, F5/recarga/nuevoHost; regresión120 con ratón/teclado/mando virtual/resize/viaje natural. LSanCPU activo; LSanSDL desactivado sólo por teardown de bibliotecasGL externas, ASan/UBSan activos. El cierre de herramienta y sus logs determinan qué terminó PASS, no este listado de alcance.

No probado: hardwareAtomN270/GMA950/2GB, FPS, audio/mando físicos, kernel32 físico, paridadglobal137, guardadosWeb, bancoDEBUG/libro de equipo137, perfilesK/A y campaña restante. Mesa/Xvfb no acredita el hardware objetivo. Sin compilación/distribución nueva del juego completo.

## Planificación orientativa

Se conserva hasta la próxima revisión por bloques la estimación140: **~70% (65–75%),14–22rondas** del portPC autorizado completo. No se suma un porcentaje por esta ronda ni se resta una unidad a una cuenta atrás. Se ha resuelto esta frontera minera; siguen compras/otras diferencias de economía137, perfiles/navegación/campaña normal, UI/libro/banco, mundo/vegetación/luz restante y consolidación. Fortalezas/oleadas/F0/multijugador/táctil quedan fuera. Próxima selección tras inspección, con unidad coherente y QA proporcional.
