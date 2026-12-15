# Plan vigente — fuentes216 / referencia1.7.57 PARCIAL

Este archivo sustituye el plan acumulativo con pendientes ya resueltos. Estado y evidencia: [reporte216](ESTADO-IMPLEMENTACION-Y-CONTINUIDAD-216.md). No hay ronda217 iniciada ni cambio de producto pendiente de completar.

## Prioridad: auditoría de rendimiento EM250

Vigente: `documentacion/REPORTE-MEDIDAS-PENDIENTES-VOYAGER-EM250-0.215.0.md`, que sustituye al informe anterior. Está anotado contra216: sistemas base y diagnóstico YA IMPLEMENTADOS; partes reutilizables PARCIALES; nuevas solucionesP0/P1 PENDIENTES. No regresar al ZIP215 por su título. Esta sustitución documental no implementa las medidas.

1. Fijar baseline de código216 y revisión documental posterior. Leer el apartado8 del reporte y el adjunto antes de elegir alcance.
2. Auditar los candidatos P0/P1 sobre los consumidores reales. Reutilizar `hardware::Report` y `JourneyDiagnostics`; separar actualización, envíoCPU y Swap. Obtener datos físicos EM250 si hay acceso, o declarar esa medición pendiente.
3. Elegir un único bloque coherente según coste observado. Los cambiosP0/P1 requieren una implementación explícita futura con oráculo y pruebas, no sólo dar por suficiente la infraestructura existente.
4. Preservar animaciones, imagen, defaults y formatos. Registrar invalidez completa, límites/OOM y medición con coste de mantenimiento incluido.
5. Crear plan217 antes de una implementación nueva; QA proporcional con comparación independiente, cierre ligero nuevo y commit/tag propios. No repetir216 ni sus runners pre-cierre.

## Pendientes previos que siguen abiertos

- Solar56App con identidad celeste real y fallback neutral legacy; Journey ya tiene el haz diurno en baja luz.
- Otros consumidores55: auditoría de aves/invalidaciones/orden/duplicados y consultas no cubiertas. Aves ya funcionan;216 sólo cubrió atraque/restauración de jardines.
- Arco52 sin consumidor/arte nativo equivalente. No añadir una caché sin consumidor para llamarlo terminado.
- Miniaturas manuales, auditoría funcional ordinaria/Sol/progreso y validación transversal final, fuera de la prioridad inmediata salvo decisión expresa.

## Condiciones permanentes

SDL2/OpenGL1.4, sin selector/cambio de renderer. Calidad y fases de animación intactas. Resoluciones480×272/800×450/960×540, IDs3/5/6; no640×360. Defaults100%/adaptaciónOFF. Simulación y RNG independientes del framerate; conservar bancos/partidas y ausencia histórica de emplazamientos. S0 normal incluida; F0/fortalezas/oleadas aplazados.

No estimación numérica de rondas restantes ni promesa de FPS. No nuevo jugable/ZIP/Drive rutinario: la actualización de proyecto de esta petición es expresa y documental, no una nueva ronda de juego.
