# Ronda118 — Primer viaje natural con superficies visitadas completas

**Fuentes0.118.0 · guía1.6.14 mantenida.** Implementación y cinco matrices de QA aprobadas. El respaldo/cierre definitivo se acredita por `qa/backup118.json` y `qa/closure118.json` cuando estén presentes. No nuevo ejecutable distribuido; siguen115x86_64/108i686.

## Implementado e integrado

Una expedición inicial completa puede salir de su **órbita física**, viajar a un planeta/luna pacífico del mismo sistema y regresar conservando el entorno visitado. No se crea otra partida independiente como en117: la misma mochila, bodega, favoritas, libro, salud, escudo, jet y combustible acompañan al único dueño actual, sin rellenos de llegada.

El host ofrece destinos naturales válidos y marca los visitados. Selección→confirmación con **cancelar predeterminado**→tránsito de **1,7s**→aceptación explícita→órbita del destino→descenso y EVA con los controles físicos existentes. Puede cancelarse antes de terminar; foco, entradas mantenidas, cambio de dispositivo y resize no convierten una selección en otra acción. F5 y herramientas no atraviesan el modal de confirmación.

**Límite deliberado:** ambos extremos deben ser riesgo0 y sin fortaleza. La salida necesita dueño inicial completo/equipo base, cabina sellada y presencia orbital real. Desde el astillero o el regreso con equipo comprado no se habilita todavía cambiar de planeta. Sus estados y el mapa visitado sí se conservan al recorrer el circuito anterior. No se omiten combates orbitales para abrir destinos hostiles.

## Archivo completo, recursos únicos

**Journey6** guarda conjuntamente el payload anterior1–5 del dueño actual, los entornos Native completos estacionados y el tramo pendiente. No añade Native31, un diff parcial de tiles ni otro archivo de campaña.

Los mundos estacionados conservan el contrato ambiental persistente existente: terreno natural y excavaciones, vegetación/ecología, líquidos, térmica/lava, patrullas, geología y su presencia/ausencia, variantes de pradera/sondas, relojes y recuperación/cargas perdidas locales. Mochila/bodega/libro portátiles se vacían como sentinela; la tripulación real está sólo en el dueño actual. Al revisitar no se toma stock de la receta ni de la historia congelada de la estación, y no se vuelve a sembrar la superficie editada. El origen recomendado conserva su ausencia geológica histórica.

Todo el candidato y el siguiente mapa se preparan antes de publicar. El repositorio común escribe/valida el registro entero antes de intercambiar el dueño vivo; token obsoleto o fallo anterior al rename conservan el estado previo completo. Un fsync incierto deja el registro completo publicado con su advertencia. Se mantiene el ancla física del Native. Límite de24mundos estacionados,4MiB por Native y12MiB por archivo conjunto. El gestor reconoce/importa/exporta Journey6 como copia exacta.

## QA ejecutada

| Matriz | Comprobaciones aprobadas | Tiempo |
|---|---|---:|
| CPU64 | Navegación118 + regresión117/116: **501**; escena/recursos actuales111: **113** | 162,809s |
| CPU i686/Atom | **491 +113**, puntero32bits | 196,418s |
| CPU ASan/UBSan/LSan64 | **491 +113**, sin diagnósticos | 389,369s |
| SDL/OpenGL1.4 | Navegación118 **110**, gestor117 **206**, escena111 **275** (incluye servicio106 **112**) | 119,703s |
| SDL con ASan/UBSan | Los mismos **110/206/275**, GL0 | 266,413s |

Cinco matrices con los mismos inputs SHA256:
`72613b9027e8ce69ab3155b881d7c60dde39c9e34f03d905a1f6ad8671cca19a`.

Total de compilación/ejecución de matrices: **1134,712s**, serial por memoria. CPU LSan habilitado; SDL LSan deshabilitado sólo por teardown externo Mesa/DBus. Sintaxis final de `main.cpp` PASS; su cuerpo no cambió. Herramienta común de cierre:37checks acumulados en árbol falso PASS.

Cobertura principal:

- Método local del **original1.6.14 sin editar**, ejecutado en seis contextos: gates, duración1.7, conservación del progreso y ausencia de recarga de salida. No se anuncia paridad del sistema original de encuentros/tickets hostiles.
- Fuente generada→embarque/ascenso físico→luna elegida→descenso/desembarco/EVA→reascenso→vuelta al mundo editado. **Sin fijar poses de vuelo.** La edición profunda y el stock inicial de las fixtures son explícitos, no mineral supuesto ganado en juego.
- Cancelación exacta sin visita falsa, suspensión, carga a mitad de tránsito, recursos/favoritas únicos, restauración del terreno y ausencia geológica histórica, copias y reanudación del host.
- Corrupciones estructuradas con CRC recalculado: sobre recursivo, identidad de mundo actual duplicada, recursos portátiles inyectados y entrada duplicada.
- Tres fallos IO anteriores al rename, conflicto de token y fsync incierto. **Nueve fallos reales de asignación muestreados**, todos rechazados sin mutación, sobre20002sitios observados; no exhaustivo.
- Conservación del mapa al entrar realmente al astillero y al preparar/guardar/reabrir su regreso pagado. Regresión vigente111 de movimiento/minería/cabina/guardado/recursos y regresiones117/116 de creación e importación.
- SDL real: ratón/teclado, cancelación por B de mando virtual mapeado, foco/held/modal/F5/resize, tiempo, llegada y recarga. GL sin errores; no hardware físico.

### Retrabajo registrado

Se corrigieron APIs presumidas sólo en pruebas (JSON de lectura, nombre de fault, constructor de host y directorio propio). Se intentó también el main histórico110, que aún esperaba la barrera de UI anterior a111: falló esa aserción obsoleta. **No se modificó el histórico ni se reintrodujo la barrera**; se ejecutó la regresión vigente111, con sus helpers110. El casoCPU118 ya aprobado se reutilizó únicamente tras cotejar inputs y SHA del binario. Logs y perfil fallido propio archivados conservan ese historial.

## Preservación, límites y siguiente dependencia

**4137archivos de baseline:4123intactos y14modificados con copia previa exacta.** Veinticinco artefactos actuales protegidos y1843referencias cotejados. Originales, corpus históricos, partidas/terrenos y entregas anteriores preservados; sin regeneración histórica, repetición de cierres previos ni poda de Drive. BMP propios compactados con lectura completa y SHA; PNG finales directos.

Se cierra la unidad **órbita real→tránsito cancelable→mundo destino completo→revisita/recursos únicos→archivo/host**. Sigue pendiente extenderla al dueño de equipo comprado del regreso y a encuentros/bloqueos orbitales. No se declara campaña completa, viaje interestelar/RI-01, fortalezas/interiores, banco de portada, paridad total de `fieldLayout`, snapshot exacto de transitorios Native o FPS/hardware Atom/GMA950. No SDL32/San32, mando/audio físico ni nuevo jugable.

Contrato: [LOCAL-NAVIGATION-118](reference/LOCAL-NAVIGATION-118.md). Resultados: `qa/validation-records118.json`, `qa/evidence118/`, `qa/preservation118.json`. Verificación del paquete fuente desde extracción limpia y cotejo remoto: recibos118 de empaquetado, respaldo y cierre.
