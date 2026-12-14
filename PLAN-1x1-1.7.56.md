# Plan activo — base1.7.56 / fuentes0.204.0 (migración parcial)

## Orden vigente

Actualizar la base original de1.7.50 a1.7.56, procedenciaDrive verificada. Esta orden no cambia las prioridades anteriores: contenido jugable antes de optimización; bloque de UI original autorizado; consultar nuevas dudas de diseño/lógica. Fortalezas, oleadas y F0 aplazados; S0 ordinaria incluida. Accesibilidad descartada. Sin paquete204, subidaDrive, limpieza o repetición de entregas implícitos.

## Hecho204 — referencia, no port global

- ZIP original1.7.56 verificado por tamaño/MD5/SHA256/CRC/package.version. Notas de implementación y pruebas cotejadas con las separadas deDrive.
- Inventario completo762archivos,728iguales/23modificados/11nuevos/4retirados frente1750. Original1750, archivos retirados e históricos conservados.
- Delta34archivos exactos y subset32; reconstrucción762archivos offline desde1750 o cadena137→1750→1756, sin ejecutar código del original.
- Identidad nativa0.204.0/base1.7.56. No cambia código funcional, modelos, precios, terreno, preferencias ni esquema de guardado.
- Ver contrato `reference/BASE-MIGRATION-1756-204.md`; certificación ejecutada sólo en `cierres/RONDA-204.md` cuando exista.

## Próximos bloques autorizados y dependencias

1. Continuar interfaz original y contenido ordinario pendientes, sin presentar porcentaje global ni suponer campaña completa. Selector de partidas: miniaturas reales todavía pendientes; no introducir borrado/importaciónWeb sin consultar su diseño y seguridad.
2. Auditar la equivalencia del haz1.7.56: el renderJourney nativo ya admiteLowLightSurface. Comparar salida/área/oclusión en día tenue, día luminoso, noche, cueva e interiores antes de afirmar que falta el parche o modificar ambas rutasApp/Journey.
3. Analizar opciones gráficas personalizadas1.7.51 de forma nativa, no copiarDOM/motorWeb. Consultar el alcance antes de agregar controles nuevos/adaptativos/FPS45/ilimitado. Mantener simulación y entrada independientes del dibujo.
4. Registrar caches1.7.52 e índices1.7.53/55 como optimización posterior al contenido. Exigir equivalencia de orden de dibujo/empates/envoltura/tala/plantación/colecciones reemplazadas y medir tiempo real en entorno objetivo antes de prometerFPS.
5. Perfilador1.7.54 sólo si se solicita/prioriza: optativo, ventana acotada, sin persistencia, salida a terminalLinux; no consola dentro del juego ni instrumentación activa por defecto.

## Decisiones nativas que no se revierten al copiar la referencia

- Resoluciones internas:480×272,800×450,960×540.640×360 retirada por orden203; ID4migra5, IDs3/5/6estables. Redimensionar ventana física sigue permitido.
- PausaEsc/P/Start e inventarioTab/I/Select; mapaM/Y. Ajustes/radar reales. Diagnósticos en terminalLinux y pistas/avisos originales en pantalla.
- Banco nuevo normal3manuales+AUTO, título conectado. Las seis expediciones anteriores siguen enExperimental sin moverse ni sobrescribirse; AUTO/legacy se cargan en copia de trabajo.
- Preservar historiaGit, originales, QA, guardados y entregas. Native42/Journey mantienen compatibilidad203 literal; no adoptar contenido ausente al cargar históricos.
- Último jugable local:0.203.0/Linuxx86_64, base1.7.50. Su ZIP no se sustituye al cambiar la referencia de las fuentes.

## Historial

El plan1750 y todas sus decisiones históricas permanecen en `PLAN-1x1-1.7.50.md`. No ejecutar planes antiguos como si fueran el alcance vigente. El nuevo original se conserva por comportamiento/familia; un conteo de archivos no es un porcentaje de implementación.
