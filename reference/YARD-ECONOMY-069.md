#069 — economía ordinaria de cubierta1.6.11, preparación Linux

## Implementación

- `src/workshop.hpp`: workshopRecordv3 tolerante por valor; seis ramas/rangos0–3, saldo entero seguro, tres filtros estrictos sólo v3. Cotizaciones y capacidades del traje, cargador8+2/rango, exposición instrumental por perfil/cobertura/clima. No daño, clima ni geografía nueva.
- `src/yard_economy.hpp`: cotización y compra N-01 por20iolitas EVA libres, consumo primero pilas pequeñas; favorito no gastable ni destino de un add protegido, exactamente como Inventory original. Canje scrap1/iron1/copper2/iolite3/termoxita4 porCR, lote one/all, orden de índice (distinto del orden del reactor), preparativo atómico y protección de MAX_SAFE_INTEGER. No mezcla materiales ni toca bodega.
- Mejoras3/6/9CR por rango; actualizan capacidades/factores **sin curar ni rellenar** salud/escudo/jet. Cargador emite petición fit(cap) sólo si hay herramienta, **no ejecuta ni simula la herramienta de App**. El oráculo observa el mismo límite de llamada; no certifica calor/lock/disparo.
- FR-01/CT-01/RD-01:6/9/12CR, duplicado no vuelve a cobrar. Instrumento muestra75% de reducción del canal adquirido; sin mitigación de daño ni afirmación sobre clima vivo.
- Prensa:8dirt/stone libres en mezcla explícita, selección menor-pila como original, resultado protegido1termoxita/iolita según RNG/seed/serial. Quote y fallo sin efectos; commit inventario+serial+millTime. Rollover serial4294967295→0. Original no usa millTime como guarda ni exige saldo, y la operación de bajo nivel acepta cualquier nodo si el fixture próximo es millHopper; reproducido, sin endurecimiento oculto.
- `src/yard_workshop.hpp`: nuevo dueño por valor WorkshopVisit (Visit privada/estado privado/modal privado). Acepta EVA16/bodega32/saldo/rangos válidos y copia stocks al comenzar. Sólo step físico abre panel; alternancia shop/recycle y modules/env sólo sobre panel ya abierto. Cerrar revoca; modal congela visita como el original. Sin restore privilegiado ni acceso al servicio desde atlas. Las capacidades mejoradas se reflejan en EVA mecánica y movimiento posterior. Salida conserva estado adquirido pero revoca permisos. Reactor067 reutilizado para comprarRI-01 con créditos obtenidos de materiales, no saldo inventado. No instala el núcleo.

## Autoridad y límites de acceso

Las funciones puras/low-level reciben contexto explícito para reproducir pruebas, **no son autenticación ni permiso orbital de App**. Preservan incluso asimetrías originales: vendKit no comprueba pause/mapa pero recycle y fitLiner sí; fitUpgrade no tiene esas guardas; millTrade original sólo consulta walk/near. El dueño ordinario crea el contexto desde Visit real y bloquea mutaciones exteriores. No se añadieron fuentes universales de créditos.

## Pruebas reproducibles

`node --no-warnings --experimental-vm-modules tools/export_supply69.cjs`

`sh tools/check-supply69.sh`

`sh tools/check-supply69-sanitizers.sh`

`sh tools/supply-regression69.sh`

Oráculo ejecuta archivos originales sin modificarlos: supply_logic/eva_upgrades/env_gear/mill/reactor_model/Inventory/yard_plan/util/gear_storage. Dependencias de mundo/generación/clima vivo no se evalúan y están denegadas con excepción si se invocan. Tool.fit se observa como petición; no se reemplaza algoritmo dentro del contrato. Manifest fija hashes fuentes/corpus, conteos y cobertura de resultados.

19016filas:4096normalización workshop,2560exposición y12360escenarios transaccionales. Cada escenario compara quotes, retorno y estado completo para6operaciones independientes (kit/canje/mejora/filtro/prensa/core). Incluye éxito, precio insuficiente, favoritos, capacidad, branches/ids inválidos, duplicados/final de rango, guardas, seriales y atomicidad de rechazos. No tolerancia numérica, comparación exacta. Pruebas nativas adicionales: overflow de saldo, orden de débito, cotización obsoleta tras marcar favorita y32recorridos reales con BFS de puertas de planos generados, sin teleport: saldo0→65por64scrap+1iron; N-01−20IO; seis mejoras−18CR; filtros−27CR; prensa−8unidades; RI-01−20CR−30IO; saldo final0 y pieza no instalada. Se comprueban embarque/salida, revocación, copias del dueño, favoritos/bodega intactos, no curación y freeze modal.

CPU64, ASanUBSan, CPUi686 y regresiones reactor067/yard068. Corpus histórico catálogo048 sigue ausente, no se ejecuta ni declaraPASS. Regresión068 ya incluye128planos completos1.6.11. Extracción limpia recompila/ejecutaCPU069. No juego completo32 ni plataformaVoid/musl/hardware/FPS.

## Exclusiones y siguiente frontera

Preparación mecánica **sin cambios a App066, ejecutables048/paquetejugable058 ni codecs nativos24–29**. Sin escena/raster/sonido/controlesSDL de astillero, llegada, salto, fábrica de cuerpos, persistencia de workshop/visita/reactor/prensa, propietario de herramienta ni reset/transacción completa de expedición. Sin fortalezas, armería, compras restantes ORBE, daño ambiental o acceso atlas→servicio. Recordv3/estados por valor no son formato nuevo de guardado.

Antes de activar hay que enlazar todos los dueños/guardar-restaurar/reset/snapshot/staging de forma conjunta; no introducir Native30 parcial ni fieldLayout fresco sobre excavaciones existentes. Llegada debe derivarse de presencia real, no del Sol de referencia de la consola.
