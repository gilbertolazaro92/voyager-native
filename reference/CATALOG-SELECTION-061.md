# Ronda061 — nueva partida en un cuerpo elegido y patrullas catalogadas

## Integración en App, no módulo aislado

El menú existente LOCAL/CATÁLOGO ahora permite elegir cualquier cuerpo natural del sistema SOL: planetas y lunas, no el astillero. La primera opción vacía representa explícitamente el inicio recomendado060; el resto sigue el orden de los cuerpos del catálogo048, sin duplicar el inicio. Teclado/ratón/mandoPC recorren la lista con vuelta en ambos sentidos. Se muestran ID, planeta/luna, nombre, tipo, anchura base y riesgo0/1/2. Si corresponde fortaleza, se advierte **FORT: NO VISITABLE**. El botón inferior restablece el inicio recomendado. Cambiar la semilla por tecleo, borrado u otra semilla descarta el destino anterior; volver al menú restaura las preferencias guardadas. Una preferencia de cuerpo desconocida se restablece visiblemente al abrir el menú, no se oculta con resolve().

Aplicar sólo guarda ajustes; no altera la sesión activa. Nueva partida usa `selectedOrigin` y el `catalog::makeSurface`048 existente para el cuerpo exacto. La identidad de terreno sigue siendo independiente de la semilla de sistema. Nombre/ID en HUD y consola AQUÍ/HERE heredados060 funcionan para el cuerpo elegido, no para el inicio por defecto. Cargas dependen del origen guardado, nunca del menú actual. LOCAL y sus opciones de tipo/horizonte se conservan y no se convierten en catálogo.

## Patrullas de superficie realmente conectadas

`catalog_surface_game::surfaceRoster` llama al generador existente `field::createRoster`050 sobre el terreno crudo, con el acceso terrestre nativo como reserva y sin puesto. Usa peligro del cuerpo, no deducción del tipo; riesgo0 queda vacío. Riesgo1/2 generan drones/ruedas de cueva/superficie según cuotas originales; en fortalezas `fortQuota` puede elevar la guarnición hasta40 (15+15+5+5). App genera, simula, dibuja, valida emplazamiento al cargar y guarda esas instancias por valor; el sistema de combate/daño/escudo y botín previo se reutiliza.

Esto **no** es `fieldLayout` completo: no coloca Selene, iolita original, vigilante especial de jardín, vestigios ni puesto de sonda (la política de puestos dormidos aún no está integrada). Las posiciones corresponden al terreno/acceso de la receta de superficie nativa, no se afirma igualdad integral con una llegada original. Una fortaleza catalogada no introduce edificio, interiores, guardias de salas ni cofres058 en la superficie. Se mantienen los líquidos/biomas/relieve/recuperación ya integrados. Sin ampliación automática de horizontes.

## Continuación native26 y límites

- Origen receta1: inicio recomendado060, **native25 y `CATALOG25 1`** sin cambio de bytes/reglas. Local: native24, sin adopción.
- Origen receta2: cuerpo natural explícito, **native26 y `CATALOG26 2 <uint32 systemSeed> <bodyId>`** antes de META2, cubierto por checksum. Se comprueban ID natural real, receta soportada y coincidencia con PLANET3 (semilla/tipo/anchura/base/aire/suelo); huella con regeneración normal. Sin fallback a inicio ante ID inválido.
- Header26 admite hasta40robots y160filas de botín de patrulla, con ownership/HP/estado/geometría finitos validados. Límite total164 mantiene cuatro filas potenciales del puesto, aunque esta receta no crea ninguno. No asignaciones sin cota.
- `Field::validate` y `readPatrol` mantienen por defecto ocho robots y32filas de botín de patrulla. Sólo consumidor26 o receta2 del escritor/App pide explícitamente40; sólo se permiten capacidades8/40. Las versiones1–25 no ganan capacidad por accidente.
- App coteja roster inicial/IDs/tipo/base/floor/phase contra el generador de ese cuerpo antes del commit. El estado dinámico/HP/loot permitido continúa; ID de robot ajeno o sello de cuerpo/receta inválido no cambia la sesión activa.
- Guardado manual, intercambio nativo e import/export del repositorio comprobados. Se conservan excavaciones/inventario, muertos y botín de múltiples dueños. Native26 requiere código061 o posterior; ejecutables048/paquete058 y código060 no lo leen.

## QA específico

`sh tools/check-selection61.sh`:

- CPU128semillas: **1209cuerpos /24571checks**,570lunas,191fortalezas,8209robots generados en total, tres riesgos y cuatro tipos. Cada opción cotejada con makeSurface/field::createRoster existentes; identidad/base/codec, restitución de botín de todas las patrullas, rechazo legacy de más de8 y límites41/161/capacidad inválida.
- App64 SDL/OpenGL1.4: **246checks /30frames /28cuerpos /GL0** en sistemas0/11/UINT32_MAX. Menú real por teclado/ratón/mando muestreado; nueva partida real y consola sólo lectura90pasos; las cuatro clases de terreno y tres riesgos, lunas/fortalezas, cuota superior a8 y botín superior a32 conservado,24pasos mixtos30/60Hz repetibles por cuerpo, terreno excavado/inventario y recargas26 exactas, manual/banco/import/export, corrupción con checksum recalculado, rechazo atómico e identidad24/25 exacta.
- La excavación de prueba llama a `art.edit` igual que minería real para invalidar la caché: comparar una miniatura de caché obsoleta con la regenerada no sería un test válido del guardado.

`sh tools/check-selection61-sanitizers.sh`: CPU ASan/UBSan. `sh tools/selection-regression61.sh`: origen060 CPU/App y controlesPC, patrullas App legacy (sin restaurar corpus históricos). Resultados finales en qa/*61.log; sólo declarar PASS si lo dicen esos registros. ZIP verificado por CRC/igualdad de miembros y recompilación/ejecución CPU/App desde extracción.

Ronda de fuentes integradas, no nuevo ejecutable distribuido. No compila juego completo32 ni batería histórica global. No prueba física/medicionesFPS/RAM y no se extrapola la validación0.46 del usuario. SóloPC, sin táctil/JSruntime/shaders/FBO/multijugador. Binarios048/paquete058/originales y partidas preservados. Cierre remoto060 completado antes de modificar061; cierre propio061 sólo después de cuatro GET independientes de metadatos. Contrato no pretende medir avance global.
