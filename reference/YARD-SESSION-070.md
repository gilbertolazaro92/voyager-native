#070 — continuidad transaccional en memoria de astillero ordinario

## Alcance implementado

`src/screw_unit.hpp` porta ScrewUnit/shotLimit del original1.6.11: normalización de modo/capacidad8–64/calor/bloqueo/retardo, save originalv1, fit sin enfriar/recargar, interrupt/toggle, step y lecturas appearance/bars. release representa la confirmación externa que en JS escribe waitRelease=false: **step no la hace implícitamente**. No proyectiles, daño, puntería/padAim ni asignaciónSDL. Los ticks nativos rechazan dt no finito/negativo/>3600 antes de mutar; dt0 válido como original. El combate histórico `src/combat.hpp` y sus codecs permanecen intactos.

`src/yard_session.hpp` introduce Session sobre WorkshopVisit069:

- Posee visita, EVA/bodega/cuenta/mejoras/filtros/reactor/prensa/almacén/registros remotos y herramienta opcional por valor. La copia inicial no altera al llamante. Valida inventarios/dimensiones/saldo/rangos, reactor canónico, serial de prensa0..4294967294 y ausencia de peticionesfit heredadas. Contexto del llamante no abre paneles ni otorga presencia. G00 de defecto de un modelo no se transforma en posición orbital.
- La compra charger consume las peticionesfit de069 dentro del mismo candidato y llama al ScrewUnit real. Publica cuenta+rango+capacidad+calor+visita conjuntamente. Si no hay herramienta, sigue la semántica original sin inventarla. No deja una cola pendiente. Los paneles interrumpen la herramienta; **no se dispara ni se enfría el arma en la estación**.
- Cada operación mutante prepara un Frame independiente antes de publicar con swap de unique_ptr, sin asignaciones que puedan fallar tras empezar a publicar. Excepciones no cambian el dueño vivo. El mecanismo también abarca puertas/etapas, transacciones económicas, close, páginas y restore/reset. Coste CPU/memoria no medido como rendimiento deApp.
- Checkpoint es un valor C++ opaco copiable, fabricado sólo por el dueño. Captura toda la visita exacta (incluidos doorFlash, phase/walk y millTime omitidos por el snapshot original), recursos y herramienta viva, sin normalizar por save/reconstructor. Tiene token de linaje en memoria y época: ni la misma semilla ni otra Session legitiman restaurarlo. No hay constructor JSON, fichero ni API de importación.
- restore copia/prepara y después publica. Cierra panel/página e interrumpe entrada de herramienta, conservando calor/bloqueo/retardo; no restaura permisos de mostrador ni un gatillo activo. Preserva pose/cooldowns/RNG serial/recursos. La siguiente interacción debe aproximarse realmente al fixture. No se pretende replay exacto de un modal abierto: su revocación es explícita.
- reset antes de la entrega repone la copia inicial conjunta e invalida todos los checkpoints anteriores cambiando época. Es rollback local anterior a publicar recursos fuera, no una operación para recuperar el inventario inicial tras entregarlo.
- takeDeparture sólo produce un objeto de entrega después del recorrido temporal real hold→capture→...→release→hold, sin modal abierto. Ni hold inicial, ni berth, ni release incompleto cumplen. El objeto no copiable lleva recursos+herramienta viva+combustible+semilla de estación, sin contexto/paneles/peticionesfit. Se construye antes de marcar settled: error al construir no pierde recursos.
- Una vez entregado, no se permiten más pasos, compras, checkpoints, restore ni reset; takeDeparture posterior devuelve vacío. Así ningún checkpoint anterior revive inventario para una segunda entrega. Session no es copiable ni movible, y un checkpoint sobreviviente no apunta a sus recursos. Esto es prevención de doble publicación de la instancia mecánica, **no autenticación ni inmunidad a edición de memoria**.

## Diferencia delicada de calor

Con calor8/bloqueo1.75/capacidad8, fit(10) deja calor8 y bloqueo1.75 en vivo. El constructor original sobre save()+capacidad10 interpreta un bloqueo activo como calor10. Un checkpoint transaccional NO puede pasar por ese codec tolerante sin alterar el estado. La implementación conserva la copia viva; las16combinaciones8/10/12/14 comparan por separado ambas semánticas contra el original. La salida entrega el Unit vivo, no un falso roundtrip de disco.

## Oráculos y pruebas

`node --no-warnings --experimental-vm-modules tools/export_screw70.cjs`

`sh tools/check-session70.sh`

`sh tools/check-session70-sanitizers.sh`

`sh tools/session-regression70.sh`

Oráculo independiente: evalúa field_combat.js completo sin modificar y util.js originales1.6.11. Los demás imports se sustituyen por funciones que fallan si se llaman, excepto TILE16 requerido por una constante ZONE fuera del contrato. No se ha stubbeado ScrewUnit. Manifest fija hashes de fuentes/corpus.8464filas:8192construcciones,256trazas×320operaciones,16fitSave;76288ticks,1536fit,12303eventos de disparo abstractos. Comparación exacta de retornos/save/cap/heat/lock/delay/appearance/bars/flash/waitRelease/angle/padAim(null), sin tolerancia numérica. No balística ni daño certificados.

Pruebas nativas adicionales:64visitas económicas completas por puertas reales, con herramienta presente/ausente, reactor instalado37/carga o sin instalar, seriales al límite, favoritos/bodega/locker/registros remotos. Rollback durante captura/desembarco/embarco, páginas/canje/N-01/mejoras/filtros/prensa/RI-01 y salida.2218replays muestreados exactos y1280rechazos con estado sin cambios; estas cifras pueden cambiar si se amplía el arnés. Se comprueban linaje, invalidación por reset, cooldown/millTime exactos, ausencia de curación, consumo de fit, repetición determinista de prensa y cierre irreversible tras una única entrega. Simulación sólo local, sin borrar o generar terrenos remotos.

QA:CPU64/ASanUBSan/CPUi686; supply069+yard068+reactor067CPU adyacentes. Catálogo048 histórico con corpus podado NO ejecutado ni declaradoPASS; no corpus antiguo regenerado. Extracción limpia del paquete recompila/ejecutaCPU070. No suite global histórica ni juego completo32/hardware/Voidmusl/FPS.

## Compatibilidad y siguiente frontera

Fuentes0.70.0; Appsrc066, ejecutables048, jugable058 y recetas/guardados24–29 no cambian. Único cambio de código preexistente: declaraciónfriend Session en WorkshopVisit069, sin alterar su comportamiento/API pública ni oráculos previos.

**No persistencia en disco ni nuevo Native30**, no escena/render/controles/sonido de astillero, no llegada orbital ni salto, no owner global de expedición ni commit sobre App. Checkpoint C++ es efímero y no debe presentarse como partida guardada. La entrega no autoriza viaje/posición ni copia una superficie nueva. Faltan integrar estos dueños en staging/reset/snapshot de la expedición real y especificar un codec completo con límites/corrupción/migración/atomicidad a disco antes de activar la escena. No usar fieldLayout fresco sobre excavaciones restauradas. Otros mostradores de armas/ORBE siguen fuera.
