# Contrato de intercambio nativo — actualizado a 0.15

Este contrato NO es `Voyager/save-bank` JSON de la edición web 1.6.7. No es un contenedor ZIP ni ejecuta código. El JSON original y sus estados de nave/galaxia requieren una conversión futura; no se importan ni convierten. Desde 0.7 se valida el JSON para dar un diagnóstico preciso, sin modificar el archivo ni ocupar banco; véase `WEB-SAVE-CONTRACT.md`. La prueba `web-save-valid.json` es sintética y fue generada con `writeSaveFile` original sólo para verificar ese rechazo honesto.

## Archivos del usuario

- `.vyn`: partida nativa individual (escritura actual v4; lectores v1/v2 existentes sin garantía de migración). Se puede importar sin reescribirla; v1 no contiene una fecha embebida y puede aparecer sin fecha al importarla directamente.
- `.vnbank` exportado: copia de 1–3 partidas, locales o importadas. El auto no se incluye. El formato se reconoce por contenido, no sólo por extensión.
- Las exportaciones nunca reemplazan un archivo existente. Se solicita un nombre nuevo. Carpeta predeterminada: `$XDG_DATA_HOME/voyager-native-dev-0.15/exchange/` (o equivalente bajo HOME).
- El panel de ruta es nativo SDL, con texto UTF-8, Ctrl+A, Ctrl+V, cursor y borrado. Permite espacios. No es el diálogo de navegador ni un explorador completo de carpetas. Se admite soltar un archivo sobre el menú; ese gesto sólo prepara la ruta, no confirma la importación. El gesto desde un gestor de archivos físico no se ha verificado en esta QA.
- Ruta relativa: se resuelve dentro de `exchange/`; `~/` se expande a HOME. La confirmación muestra la ruta revisada. Sólo se leen archivos regulares, sin seguir enlaces simbólicos de archivo; no se leen FIFO/dispositivos.

## Estructura de intercambio, versión 1

```
VOYAGER-NATIVE-EXCHANGE 1\n
<count 1..3>\n
ENTRY <timestamp_ms> 0 <longitud_en_bytes>\n
<bytes exactos de una partida nativa v4 (o formato legado reconocido)>\n
...repetido count veces...
CHECKSUM <entero decimal uint64>\n
```

La suma es FNV-1a de 64 bits sobre todos los bytes anteriores a `CHECKSUM`, incluidos saltos de línea. Sirve para detectar corrupción accidental, NO es una firma ni autenticación. Además se verifica el checksum interior v2/v3/v4, si existe. No se aceptan bytes finales adicionales. Máximo de archivo: 8 MiB; máximo por partida: 4 MiB. Se mantienen los límites y validadores de coordenadas, inventario, cambios únicos, metadata, miniaturas y colocación de EVA.

## Banco persistente interno

`imported-bank.vnbank` usa la cabecera `VOYAGER-NATIVE-BANK 1`, exactamente tres entradas y la misma envoltura/checksum. Las filas vacías tienen tamaño, timestamp e historial cero. La segunda cifra de `ENTRY` es `played`, sello de uso guardado: al importar vale 0, al guardar encima de una importada adopta su nueva fecha. Límite total: 16 MiB.

Es un archivo interno, NO el archivo de intercambio para enviar. Para mover partidas se utiliza Exportar. Se publica el banco entero mediante temporal exclusivo, fsync y rename: un fallo no deja sólo la primera partida de una importación múltiple. Los datos en memoria se refrescan después del commit. Se intenta fsync del directorio; no se promete supervivencia absoluta a todos los cortes eléctricos/sistemas de archivos.

La escritura usa un bloqueo asesor `.repository.lock` y detección de banco/registro cambiado desde la revisión/confirmación. Dos instancias 0.6 cooperantes no escriben a la vez. Esto no bloquea editores externos ni versiones antiguas que no respeten ese bloqueo. Un banco inválido, futuro, vacío corrupto o inaccesible no se sustituye automáticamente; locales y auto se mantienen disponibles. Recuperación mediante un respaldo con el programa cerrado.

La exportación escribe un temporal en el destino y lo publica con `renameat2(RENAME_NOREPLACE)` en Linux; usa enlace duro sin reemplazo si el núcleo no ofrece esa operación. Si el sistema de archivos no permite ninguna, falla sin borrar el archivo existente. Se solicita modo 0600 (propiedades efectivas dependen del sistema de archivos).

## Índices y continuación

- Nativo 0..2: locales; 3: auto; 4..6: importadas.
- Web 1.6.7 0..2: locales; 3..5: importadas; 6: auto.

No se reutilizan índices web sin conversión. Continuar elige primero el más reciente entre locales y auto; después una importada cuyo `played` sea estrictamente mayor. Importadas nunca jugadas no desplazan las locales por una fecha de origen futura; si sólo existen importadas, se usa la primera válida. La política se compara con diez vectores ejecutados en `SaveSystem.resumeRecord` original, además de los siete previos de locales/auto.

Desde0.14 las ranuras pueden contener semillas/recetas distintas: cada v3 se regenera y valida contra su propia identidad antes de importar. La interfaz de Nueva partida permite otras semillas normales256×234 de prueba. No son una galaxia, viaje ni estados completos de nave. El contenedor de intercambio siguev1; el registro de partida actual esv4 con cinemáticaEVA4. Detalles en PLANET-SAVE-0.14.md. No se descartan silenciosamente campos web para hacerlos parecer compatibles.


0.15: se añade EVA4 para continuidad cinemática seca; el contenedor de banco/intercambio siguev1. Detalles y límites en EVA-1.6.7.md. No se garantiza migración entre etapas; los datos anteriores no se borran.
