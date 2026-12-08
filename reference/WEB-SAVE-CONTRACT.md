# Validación nativa de intercambio web — 0.7.0

## Alcance (sin conversión jugable)

Individual → Importar partidas → indicar un `.json` → Revisar. El panel distingue:

- JSON web válido: número de partidas, edición exportadora y aviso **conversión jugable pendiente; no se ha importado nada**.
- Edición o formato futuro.
- CRC32 incorrecto.
- Cantidad distinta de 1–3 partidas.
- JSON inválido o fuera de límites.

Los mensajes están en español e inglés. No se crean entradas importadas, no se hace autosave y no se reescribe ni el archivo revisado ni las partidas existentes. Que un JSON sea válido para el contrato de intercambio no significa que todos sus estados sean restaurables, ni siquiera que todos sus campos de juego tengan significado para este port. No hay una opción que descarte campos desconocidos para simular compatibilidad. La importación/exportación **nativa** `.vyn`/`.vnbank` de 0.6 sigue funcionando.

## Implementación

- `src/web_json.hpp`: lector JSON de datos C++17, sin evaluación de código, navegador, motor JS, descargas, almacenamiento implícito ni nueva biblioteca de ejecución. Valida UTF-8, representa cadenas como UTF-16 para contar como JS, admite pares sustitutos escapados y serializa sustitutos aislados escapados. Rechaza codificaciones UTF-8 malformadas.
- Los objetos mantienen el orden de primera inserción y el último valor de una clave repetida, como `JSON.parse`; la serialización ordena las claves de índice uint32 canónico antes del resto, como `JSON.stringify`. El parser no trata `__proto__` como una instrucción ni propiedad de prototipo. Inserción mediante mapa para evitar búsqueda cuadrática en objetos grandes.
- Números como `double`, parseo independiente de la configuración regional, serialización decimal con los umbrales fijos/exponenciales JS, cero negativo normalizado y escapes JSON canónicos. GCC/libstdc++ debe admitir `from_chars`/`to_chars` de coma flotante; se recomienda GCC 11 o posterior.
- `src/web_save.hpp`: cabecera `Voyager/save-bank`, formato 1, 1–3 registros, edición exportadora y ediciones de origen/escritora. Comparación entera, no alfabética ni coma flotante: `0.x.y < pre-1.0 < pre-1.0.n < 1.0.0-alpha.n < 1.0.0`. Las ediciones futuras no se aceptan.
- Árbol de partidas: máximo 600 000 nodos y profundidad 48, números finitos dentro de ±MAX_SAFE_INTEGER, claves de hasta 160 unidades UTF-16, prohibición de `__proto__`, `prototype` y `constructor` en el árbol revisado.
- Valida semilla de hasta ±0xffffffff, objetos player/ship y coordenadas opcionales hasta ±1e7, tipos de progreso/galaxia/equipo, textos cortos, estructura del registro de retornos LR-01, identificadores de carga, 16 huecos y pilas de 1–64. El catálogo de 18 IDs procede de `inventory.js`; esto NO implementa inventario ni LR-01 jugables.
- Miniaturas: reproduce el chequeo de prefijo base64/PNG/IHDR y dimensiones 1–512 del contrato original. **No es un decodificador ni verificador completo de PNG**; no se renderizan esas imágenes web.
- CRC32 IEEE sobre la reconstrucción canónica del cuerpo `{game,format,exportedWith,saves}`, no sobre el texto original formateado. BOM inicial y espacios de formato se admiten. El checksum no es firma ni prueba de autenticidad.

## Límites de endurecimiento y equivalencia declarada

Se comprueba un máximo de 8 MiB antes del parseo. Además del límite del árbol de partidas, el parser nativo impone un techo global de 600 128 valores y profundidad 64 a **todo** el documento, incluidos campos extra del sobre que la implementación web no recorre con `validateTree`. Son límites de endurecimiento deliberados para un equipo de 2 GiB: ciertos sobres artificiales enormes/profundos que web ignoraría pueden rechazarse aquí. No se declara equivalencia universal para cualquier JSON imaginable.

La equivalencia de validación se comprueba sobre el corpus diferencial, no se demuestra matemáticamente para todas las cadenas y todos los doubles. El parser se ejecuta sólo sobre bytes limitados; `newlocale` crea una configuración C para el caso de subdesbordamiento/desbordamiento numérico. Datos web desconocidos sólo se mantienen transitoriamente en la revisión: no se guardan ni convierten.

## Evidencia reproducible

`node --experimental-vm-modules tools/export_web_contract.cjs` ejecuta **sin modificar** `save_file.js`, `edition.js`, `return_ledger.js` e `inventory.js` originales en una VM de herramientas de desarrollo; no se usa JS durante el juego. Exporta:

- `web-contract-golden.tsv`: 754 casos del lector original: válidos, daño, ediciones, CRC, campos, coordenadas, Unicode, claves peligrosas/repetidas/numéricas, profundidad, miniaturas, LR-01, todos los IDs de carga y 400 números deterministas.
- `web-editions-golden.tsv`: 225 comparaciones originales.
- `web-limits-golden.tsv`: cuatro recetas compactas para comprobar el umbral de nodos sin guardar megabytes repetidos.
- `web-save-bad-crc.json`, `web-save-future.json`: ejemplos sintéticos de diagnóstico, NO partidas de usuario.
- `src/web_items.hpp`: catálogo derivado para validar cargas LR-01.

`tests/web_save_tests.cpp` pasa **2 649 comprobaciones/entradas de robustez por arquitectura**: corpus anterior, CRC conocido, UTF-8 inválido, profundidad, objeto de 30 000 claves, truncados y 600 mutaciones binarias, aceptación en el límite exacto de 8 MiB y rechazo al excederlo. Pasa en 32/64 bits y con AddressSanitizer/UBSan en 64 bits.

`tests/web_save_interactive.py` pulsa teclas reales en SDL i686 y captura ocho pantallas: válido/CRC/futuro/inválido ES/EN. Comprueba hashes/bytes antes y después de la revisión: banco importado, locales, auto y archivos de origen quedan intactos. GL 1.4 de Mesa/llvmpipe sin errores; esto no verifica rendimiento ni compatibilidad en GMA950 física.

## Siguiente dependencia

Pasar de validación a conversión requiere generación/persistencia de mundo y traslado de estados de galaxia, naves, progresión, inventario, retornos y demás sistemas individuales. Este hito prepara el contrato; no da por trasladados esos sistemas. Desde 0.8 se ha conectado generación inicial nativa para el planeta actual; faltan arte/persistencia por planeta y los otros sistemas antes de convertir partidas web.
