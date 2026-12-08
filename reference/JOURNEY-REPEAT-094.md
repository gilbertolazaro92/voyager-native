#094 — Ciclo local repetible con recursos actuales

## Frontera funcional

Primera salida local ya existente → visita de astillero → regreso al planeta de origen → órbita física actual → mismo astillero ordinario → nueva visita. No habilita otros cuerpos, estrellas, fortalezas ni EVA libre. Es integración en Journey/Controller/escena/gestor, no otro dueño aislado.

El retorno conserva un solo dueño de recursos extendidos y una trayectoria de geometría física. Mientras el retorno ya llegó y la nave está realmente en órbita del cuerpo original, `beginTransit` permite únicamente el astillero ordinario del mismo sistema que figura en la salida anterior. El contador de visitas no puede desbordar.

## Tránsito repetido y commit

- Un temporizador opcional en ReturnFlight representa el nuevo paso local; no copia inventarios ni habilita vuelo/carga durante el tránsito.
- Suspensión/foco/modal conservan las barreras existentes. Cancelar antes de la llegada elimina sólo ese temporizador: el Journey2 de retorno coincide exactamente con el anterior a comenzar. Después de llegar, cancelar está bloqueado.
- `StationArchive::stageRevisit` prepara una visita nueva antes de publicarla. Exige dueño anterior asentado/sin modal, órbita física y superficie histórica coincidentes. Reutiliza Session::revisit, conserva recursos actuales, mejoras, favoritos, herramienta y estado extendido; rebasa combustible de llegada desde la nave física actual tanto en estado vivo como en baseline.
- La nueva visita conserva el terreno y la historia originales, incrementa visitNumber y sustituye al retorno sólo después del staging completo. No se convierte el stock Native histórico en recursos actuales ni se aplica un fieldLayout fresco.
- Controller conserva publicación por registro único, revisión exacta, rechazo sin mutación y recuperación explícita de publicación incierta. No se promete transacción entre varios ficheros.

## Formatos y compatibilidad

`VY-JOURNEY-3` únicamente para tránsito/llegada repetidos. Contiene departure/frame/elapsed/outboundElapsed; versión, fase, esquema y temporizador se validan estrictamente. El lector exige que el retorno previo realmente haya llegado y que su trayectoria esté en órbita válida.

Journey1/2 anteriores siguen leyéndose y codificándose sin migración automática. Cancelar restaura Journey2. Aceptar la nueva visita vuelve al Journey1 de estación ya existente, con historia acotada: ni anidamiento de viajes ni crecimiento recursivo. La prueba recorre hasta visitNumber3.

Repository, Panel, visual y Controller consultan una lectura común de órbita/pasaje; el gestor identifica/importa/exporta Journey3 canónico completo mediante los mismos permisos create-only. Native1–29 no cambian; no se crea Native30.

## Identidad visible

`src/build_identity.hpp` centraliza versión de fuentes0.94.0 y base1.6.11. Título de ventana del juego/expedición/gestor, HUD, ayuda y presentación inicial usan esa identidad. Se cubren etiquetas horneadas sólo al dibujar: los assets y fuentes originales permanecen byte a byte. El ZIP jugable093 histórico no se modifica: sus etiquetas antiguas permanecen históricas, no se afirma que haya sido corregido retroactivamente.

## QA y límites

CPU64/i68665 comprobaciones cada uno; ASan/UBSan/LSan64 65; subconjunto32san29. SDL/OpenGL1.4 real64 normal y ASan/UBSan124 cada uno, teclado/ratón/mando virtual. Regresiones inmediatas093 carga56CPU+192SDL;092 copia52CPU+gestor93SDL;086 App→gestor→App29, y repetición de este último tras corregir únicamente el label horneado del título. Matriz secuencial por límite de memoria del host.

Corrupción/esquema/versión, cancelación exacta, combustible físico, materiales pagados, visitas2/3, conservación de terreno/herramienta/favoritos, guardado/reanudación del temporizador y llegada, fallos BeforeRename/DirectorySync, copia portable3 y barreras de foco/confirmación cubiertos. Hashes de fuentes y logs en qa/validation-records94.json.

No se genera paquete jugable nuevo; el usuario recompila en Debian13 con scripts duales conservados. Último jugable64=093, últimoi686=086. No SDL32 ni batería histórica completa, prueba física Atom/GMA950/FPS/ABI, mando físico, corte eléctrico ni agotamiento exhaustivo de memoria. Los timeouts de codec/IO32san090/091 siguen INCOMPLETE; el subconjunto94 no los resuelve.
