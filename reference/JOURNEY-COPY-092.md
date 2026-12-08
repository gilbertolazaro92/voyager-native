#092 — Copia portátil de Journey completo

## Alcance

El gestor puede exportar el último registro publicado de una ranura a un archivo
`.vyjourney`, y reconocer ese archivo al importar a una ranura VACÍA. No se
convierten recursos al Native histórico, ni se vuelven a generar terrenos o
recompensas. Se conserva el registro canónico completo byte a byte, incluyendo
estado Flight/Transit/Arrival/Station/Return, recursos, frame físico y progreso.
Journey1 y Journey2 usan sus codecs existentes: no nuevo formato, no Native30.

Una copia importada es una **rama independiente**: no comparte ficheros ni
inventarios mutables con el original, no sincroniza cambios entre ambas y no
fusiona recursos. Hacer/restaurar copias no es una transferencia de propiedad
entre partidas. El gestor no exporta cambios vivos sin guardar: sólo opera
fuera del host sobre lo que está publicado en disco.

## Uso y confirmación

En el gestor, seleccionar una ranura válida y usar F6, X del mando o el botón
COPIAR. Elegir carpeta → GUARDAR AQUI → confirmar EXPORTAR JOURNEY COMPLETO.
Cancelar es predeterminado en ambos pasos. El nombre generado identifica ranura,
proceso y secuencia; si ya existe, se rechaza sin reemplazo ni renombrado silencioso.
No escribe desde draw ni al navegar; mantener una tecla no confirma dos veces.

Para importar, abrir una ranura vacía y elegir el `.vyjourney`, o arrastrarlo al
gestor para preparar la primera ranura vacía. La confirmación sigue siendo
explícita. Native24–29 y bancos nativos conservan su selección por entrada; no
se aceptan JSON web ni formatos Journey futuros desconocidos. Un Journey válido
pero no canónico se rechaza indicando que debe guardarse con versión compatible.

## Fronteras de seguridad y publicación

- `JourneySlots::exportPreview` abre sólo directorio de ranura y archivo regular,
  no enlaces finales/special files/hardlinks, con lectura acotada y validación
  completa. No crea locks ni modifica el registro origen.
- `exportCopy` vuelve a leer/validar el origen y exige los mismos bytes de la
  previsualización antes de publicar. La última observación define el snapshot;
  no hay transacción entre origen y destino ni garantía de que otro escritor no
  avance el origen DESPUÉS de ese instante. La copia conserva los bytes vistos.
- `RecordCopy` sólo recibe bytes/nombre/directorio, sin callbacks de modelos.
  Directorio final real existente, nombre de hoja limitado, temporal exclusivo
  0600, write completo + fsync + renameat2(RENAME_NOREPLACE) + fsync de carpeta.
  El límite es12MiB, igual al máximo actual Journey. No crea carpetas recursivas.
- El chequeo previo de destino no sustituye la publicación exclusiva: una carrera
  real entre procesos tampoco puede reemplazar el ganador. Se rechazan también
  nombres existentes que sean enlaces o directorios.
- Fallos previos a publicación retiran sólo el temporal propio. Fallo postsync
  informa `published=true,durable=false`, conserva el nuevo archivo y muestra su
  nombre; no pide repetir la exportación como si no hubiera ocurrido.
- Importación Journey usa staging de ranura existente, guarda el candidato con
  revisión vacía y verifica bytes exactos antes del rename exclusivo de ranura.
  Comparación de fuente completa y tipo de preview, sin sobrescritura ni fallback
  a otro índice/tipo. Los fallos dejan ocupadas/inválidas las ranuras que ya lo eran.

Los no-follow descritos se aplican a los componentes finales abiertos, no son una
garantía de sandbox contra todos los enlaces en directorios antecesores. CRC es
validación de corrupción, no autenticación. No se certifican todos los fallos de
hardware, corte eléctrico, permisos adversarios o agotamiento de memoria.

## QA por frontera

- Helper de publicación:50checks por configuración native64, i686, ASan/UBSan/
  LSan64 y ASan/UBSan/LSan32. Cinco fallos previos, incertidumbre postsync, carrera
  real de dos procesos, no reemplazo, enlaces, nombres/tamaños y limpieza propia.
- Integración completa normal64/32:52checks por modo, Journey2 real de regreso
  exportado/importado exacto; independencia de copia, preview Journey1 y Native/
  banco, fuente cambiada, tipo adulterado, corrupción, versión futura, staging
  parcial y ranura ocupada. Subconjunto san64:21checks del camino Journey2.
- SDL/OpenGL1.4 normal64/san64:93checks, teclado/ratón/mando virtual, foco/release,
  carpeta/confirmación con cancel predeterminado, drop de Journey, refresh inerte,
  una sola publicación con confirmación sostenida y rechazo de ranura vacía.

LSan activo en CPU, desactivado en procesos gráficos por dependencias externas.
San32 cubre la NUEVA publicación de bytes, no vuelve a recorrer los grandes
modelos/IO históricos. Los timeouts090/091 permanecen incompletos; no se presentan
como resueltos por este PASS más acotado. No se compila juego/App ni suite global.
