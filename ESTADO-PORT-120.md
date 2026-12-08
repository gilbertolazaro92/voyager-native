# Ronda120 — continuidad local con equipo comprado

**Fuentes0.120.0 · base original1.6.14.** Implementación y QA completadas. El cierre y respaldo definitivo se acreditan en los recibos posteriores `qa/backup120.json` y `qa/closure120.json`. No cambia el informe global106 ni se genera otro jugable.

## Qué queda integrado

- Viajes entre cuerpos naturales **pacíficos del mismo sistema** también desde Return, con el equipo comprado y el mismo Session/recibo vigente. Se exige órbita física y cabina sellada, sin rescate, servicio o tránsito simultáneo.
- Mismo panelPC y confirmación con cancelar predeterminado; tránsito1,7s cancelable antes de llegar, aceptación explícita y descenso/EVA/minería/reascenso reales en destino. No otro gestor ni receta de partida independiente.
- Todo el entorno persistente de cada cuerpo visitado permanece suspendido sin mochila/bodega/libro gastables duplicados. El dueño actual conserva recursos, favoritos, capacidades, herramienta, RI-01, créditos/almacenamiento y conocimiento portátil. No se recarga combustible por cambiar de cuerpo.
- Historia del destino enlazada mediante fábrica privada del dueño retenido, sin cobrar otra visita ni reiniciar Session. La próxima llegada legítima al astillero incrementa su contador y retiene el cuerpo actual para volver desde allí.
- Se bloquean las llamadas directas de física/suelo/cargo/RI-01/libro durante un tramo, no sólo los botones. Toda preparación susceptible de fallar precede al commit por swaps.

## Caso de persistencia encontrado y resuelto

La prueba adicional compró realmente seis mejoras y un núcleo, lo instaló y cargó60 unidades antes del primer desembarco. El viejo Return2/3 reconstruía el libro desde historia e inventario actual: como el núcleo ya estaba consumido, podía perderse su descubrimiento al clonar/cargar el registro. Recursos/carga/equipo no se perdían; sí el conocimiento portátil.

Journey7 conserva `{base,worlds,leg,book}`: el libro BOOK15 canónico del dueño actual, además del tramo pagado pendiente. También se selecciona sin tramo cuando un Return inactivo tiene conocimiento que no puede reconstruirse. Se validan IDs, canonicalidad y conocimientos derivados; un libro redundante en Return activo debe coincidir con su entorno completo. No nuevo inventario, flag de activación, setter de pose ni formato Native parcial.

En la llegada de vuelta al astillero se congela también el entorno/libro actual antes de la validación estricta de revisita, incluso si aún no hubo EVA. La regresión sigue el núcleo consumido a través de guardado/cancelación/viaje natural/copia/astillero y siguiente regreso. Se conservan lectores Journey1–6, Native1–30 y Station1; código antiguo no interpreta7.

## QA elegida por riesgo

| Control final | Resultado |
|---|---|
| Principal, O1 | PASS338 comprobaciones; OOM9 puntos de47783asignaciones; incluye regresión118 |
| i686/SSE2/Atom, O1 | PASS338 comprobaciones; OOM9 puntos de47790asignaciones |
| ASan+UBSan+LSan64, O0 | PASS338 comprobaciones; OOM9 puntos de47516asignaciones |
| SDL/OpenGL1.4 normal | PASS162 navegación +876 App119 |
| SDL/OpenGL1.4 ASan+UBSan | PASS162 navegación +876 App119 |
| Herramienta de cierre, árboles falsos | PASS37; sin tocar entregas reales |

La batería principal cubre compras y recibo completo, terreno editado/minería/revisitas, aterrizaje/EVA/reascenso, corrupción con CRC válido (también libro), cancelación exacta, reanudación y copias7, IO fallida, durabilidad incierta, token obsoleto y próxima salida de astillero. Los oráculos117/118 se cotejan contra sus originales1.6.14 inmutables, sin regenerarlos.

SDL usa host y App reales, ratón/teclado/mando virtual mapeado, foco/soltar entradas, confirmación segura, F5/modal, temporizador, llegada, cambio de tamaño y reanudación; GL sin errores. Mesa/Xvfb y audio dummy **no acreditan** FPS/GMA950/Atom ni sonido o mando físicos. LSan activo en CPU; desactivado sólo en SDL por teardown externo del driver.

El último cambio es únicamente comprobar el estado del stream al serializar BOOK15, rechazando una escritura parcial en vez de usarla para elegir formato. CPU principal/i686/sanitizadores se recompiló y repitió después de ese guard; SDL/App se conserva de la batería completa inmediatamente anterior porque ningún camino normal, UI, entrada o render cambia. La diferencia exacta queda en `qa/streamguard120.patch` y el cotejo de manifiestos, sin afirmar que esos binarios SDL tengan el último hash de cabecera.

Intentos de desarrollo separados: saturación al lanzar cuatro compiladores sobre2GiB (recuperada; ejecución secuencial posterior), i686O0 interrumpido por coste antes de repetirO1, fixture antigua hostil correctamente rechazada, alias exclusivo de arnés SDL corregido y pruebas pre-fix del libro. Ninguno sustituye al resultado final. Ver `qa/evidence120/`, `qa/book-discovery-fix120.json` y `qa/validation-records120.json`.

## Conservación y límite prudente

Baseline4904 archivos:4891 sin cambios y13 originales exactos en `qa/before120/`;1847 referencias y32 archivos de entregas protegidos cotejados. Sin borrar partidas/terrenos/originales/corpus ni podar Drive. El cierre común vuelve a comprobarlo antes del respaldo y de retirar sólo temporales propios.

**Últimos jugables distribuidos:119x86_64 /108i686**, intactos. Esta ronda cambia fuentes y compila arneses de QA, no otro paquete del juego. Para usar120 hace falta recompilar estas fuentes.

Siguen fuera encuentros/bloqueos orbitales, hostiles/fortalezas, saltos a otros sistemas, campaña completa y banco de portada completo. Ésta es la frontera de la ronda: navegación del dueño pagado, persistencia y consumidorPC, sin abrir esas otras mecánicas.
