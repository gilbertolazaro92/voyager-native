# Gestor de expediciones085 — contrato

Unidad integrada: seis ranuras propias + explorador de archivos de sólo lectura + previsualización/confirmación de importación + reanudación SDL del dueño existente + regreso al gestor después de cerrar el host. Entrada `--journey-menu`, distribuida también con lanzador `gestor-expediciones.sh`. No es un reemplazo del menú/slots habituales; éstos siguen separados. No se cambian codecs, física ni Journey.

## Almacenamiento

Por defecto `${XDG_DATA_HOME}/voyager-native-expeditions`, o `${HOME}/.local/share/voyager-native-expeditions`. `--journey-slots DIR` elige otra raíz; su padre debe existir. Seis directorios fijos `slot-01`…`slot-06`, cada uno con el mismo `journey.vyjourney` del repositorio078. No índice mutable ni copia lateral de inventario. Escaneo de seis snapshots acotados, validación completa del codec, sin crear locks/reescribir registros al listar. Lo corrupto, vacío-reservado, enlazado o ilegible se muestra OCUPADO/NO ABRIR, no VACÍO.

Importación deliberada de archivo **Native24–29 crudo compatible**, no banco `.vysave` multientrada ni guardado web/Native30. El explorador muestra archivos regulares y carpetas sin enlaces, hasta256entradas/4096nombres visitados; navegar/seleccionar no escribe el original. No es un sandbox de seguridad ni un navegador de todo el disco automático. También admite arrastrar un archivo o `--journey-import ARCHIVO`: ambas rutas abren confirmación, nunca importan automáticamente.

Preflight aplica parse y reconstrucción nativos existentes preservando la superficie excavada; no nueva generación sustitutiva ni fieldLayout sobre terreno restaurado. Si EVA está libre debe poder iniciar acceso a nave: se rechaza una importación remota para no dejarla varada en un host sin movimiento libre. No teletransporte. Se retienen bytes y ruta absoluta; al confirmar se exige que la fuente siga idéntica y válida. La copia crea otra rama explícita, no mueve ni elimina el original; no es atomicidad entre dos partidas diferentes.

Commit: lock cooperativo propio → staging exclusivo0700 → repositorioJourney existente con token vacío/create-only y fsync → cierre del dueño temporal → `renameat2(RENAME_NOREPLACE)` de directorio → fsync de raíz. Mensajes/resultado preparados antes de publicación. Nunca `rename` con reemplazo ni fallback destructivo. Fallo anterior retira sólo staging propio conocido. Fallo de fsync posterior es **publicado/incierto**, conserva ranura visible y prohíbe repetir la copia como si estuviera vacía. Reanudar confirma raíz y abre el repositorio existente; éste mantiene su recuperación/checkpoint/revisión exacta. La raíz recién creada también sincroniza su padre.

Se usan descriptores anclados Linux, `openat/O_NOFOLLOW`, límites de tamaño, archivo regular y un solo enlace; raíz/ranuras/registros/fuentes enlazados se rechazan. Flock y no-replace coordinan procesos cooperativos; no se promete defensa contra un usuario hostil capaz de manipular el mismo directorio. Cortes eléctricos exhaustivos, FS sin renameat2 y fallos arbitrarios de allocator no se certifican. Restos ocultos de staging por crash real no se borran automáticamente.

## Interfaz y vida útil

Teclado arriba/abajo/W/S + Enter/Espacio, ratón y mandoSDL mapeado (dpad/eje, A/B/Y). Esc/B vuelve; F5/Y refresca. Cada acción requiere liberación neutral: no repite una importación por mantener confirmación, ni filtra la entrada a través de cambio de pantalla, foco, resize o hotplug. Cancelar es predeterminado en confirmación. Render/hit-test comparten letterbox960x540, soporte de Unicode y texto acotado del host.

Un único `JourneyHost` vive mientras se juega. El gestor no conserva otro Journey ni escena cargada: lista sólo resúmenes derivados. Una ranura válida se reabre del disco al activarla, no de una caché antigua. Cierre del host usa guardar/volver/descarte ya probado; al completarlo destruye host/audio/escena y regresa a lista actualizada. No abandona silenciosamente una sesión viva por arrastrar un archivo, Esc del gestor o cambiar slot. No autosave nuevo, ni borrado/sobrescritura, ni migración implícita a slots normales.

## Reproducción y límites

`python3 -B tools/check-journey85.py native|i686|sanitizers|sanitizers-i686|extracted`. Pruebas de cinco fallos de publicación, corrupción/aliases/IDs/cambio de fuente/concurrencia, seis versiones de preflight, recorrido082 sin editar, teclado/clic/drop/mando virtual/foco/resize, importación→reanudación→descarte→regreso. CPU LSan64/32 separado; SDL/Mesa con LSanOFF externo. Pruebas gráficas y eventos reales SDL, no hardware físico.

La nueva función no tiene equivalente de UI en el original web: se prueba con codec/modelo ya contrastados, invariantes de bytes/IO y consumidor real, no con un supuesto oráculo nativo regenerado. Cuerpo habitualApp permanece idéntico retirando sólo includes y dispatch explícitos. Nuevo paquete contiene Native25 de laboratorio junto a nave, etiquetado como demo, no partida personal.

Siguen pendientes EVA libre/minería en Journey con daños/líquidos/recursos/persistencia conjuntos, integración con menú/slots habituales, retorno estación→planeta, nuevas rutas, Native30 y autosave. Audio/arte siguen parciales; no FPS/ABIobjetivo/AtomGMA950/mando físico certificados.
