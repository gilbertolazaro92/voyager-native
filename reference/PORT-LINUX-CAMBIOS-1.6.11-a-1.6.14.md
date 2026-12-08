# Guía de referencia: Voyager1.6.14 frente a1.6.11

## Fuente y adopción

Proyecto proporcionado por el usuario en Drive: `voyager-1.6.14-proyecto.zip`, id `1SiE3NqJp2d5AUtF5EllZEVVfv2q033hY`.

-4751866bytes; MD5 `648901e0f6376c60ee72fbba2cf50ac2`, coincidente con la metadata de Drive.
- SHA256 calculado al descargar: `5457d8cc015b77faa90139ca2fac9fb6d76a48959a6f6553687b4c7866d961cd`.
- ZIP684miembros, CRC íntegro; `package.json` declara1.6.14.
- Referencia fuente conservada en `reference/original-1.6.14/`. Se omiten sólo `index.html` y `voyager.xdc`, productos generados presentes en el ZIP remoto. No se ejecutó el contenido descargado para instalar dependencias o modificar el entorno.
- Los originales1.6.7/1.6.11 y los corpus históricos no se sustituyen ni regeneran. La nueva guía no convierte sus resultados históricos en pruebas ejecutadas contra1.6.14.

El inventario completo por miembro y hashes está en `qa/reference-import107.json`; el diff textual está en `qa/original-111-to114107.patch`. No hay fuentes intermedias1.6.12/1.6.13 en este conjunto: la comparación es directa111→114, no una reconstrucción supuesta de esas versiones.

## Diferencias funcionales verificadas en código

### Vesperita

Nuevo módulo `src/game/vesperite.js` y prueba `test/vesperita.js`. Geodas en paredes de cuevas naturales de planetas/lunas, cuota estándar1 ampliable según extensión, profundidad mínima12 y margen inferior4. Semilla por cuerpo/anchura; separación respecto al nacimiento y otras geodas. Sólo matrices de piedra/arenisca/hielo/ceniza contiguas a aire natural. La faceta y el arte dejan de mostrarse al desaparecer el tile.

- Nuevo tile **VESPERITE=16**; es distinto del índice del objeto en inventario.
- Rendimiento: **4fragmentos por geoda**. Nuevo caso en minería/estratos y sonido de cristal.
- Objeto `vesperita`, nombre español/inglés, categoría mineral y color `#50c5b3`; icono de inventario12×12 en tonos petróleo/turquesa con un punto ámbar.
- Libro de campo: ficha y descripción; no hay un halo global para revelar vetas.
- ORBE: **4unidades libres por1crédito**, misma tarifa máxima que termoxita. No se incluyen en el canje las pilas favoritas ni la bodega automáticamente.
- Panel de canje: ajustes de altura para que quepan seis materiales, incluida Vesperita.
- `field_layout` siembra el módulo antes de aplicar las excavaciones guardadas del original. **No copiar esa llamada sin más sobre un terreno nativo restaurado:** el port necesita una identidad/ausencia persistente y completa antes de instalar nueva geología.

### Banco de pruebas del original

Se sustituye mantener el logotipo por cinco clics/toques en la nave de portada en tres segundos, sólo en raíz. El render guarda el rectángulo real de la nave. El pie del banco usa `actionIndex` explícito y la versión mostrada se obtiene de la identidad vigente. La parte táctil sigue fuera del alcance del port; mouse/teclado/mando permanecen como únicos controles objetivo.

### Fuentes auxiliares

Cambian catálogo, iconos, libro, textos, sonido, ORBE, generación/estratos/minería, escenas y ficheros de construcción/pruebas. `Player.service` y `ScrewUnit` no cambian: los archivos completos `player.js` y `field_combat.js` conservan sus hashes111. Esto justifica la continuidad del contrato de servicio106, pero no acredita por sí solo todos los consumidores del juego114.

## Adopción nativa de esta ronda

La ronda107 adopta1.6.14 como guía e integra **Vesperita como recurso nominal en los dueños existentes**: mochila/bodega, organización, favoritos, libro, ORBE, recibo Session/Station/Journey y regreso con State actual. Es un recorrido económico persistente real, no sólo una constante sin consumidor.

**No equivale a portar las geodas.** No hay siembra de Vesperita, tile16 minable/renderizado en el mundo, faceta de geoda ni extracción de cuatro en la App. Tampoco se modifica el gesto del banco nativo en esta ronda. Se anotan como diferencias abiertas, no como funcionalidades aprobadas.

Los18índices nativos anteriores se conservan exactamente. Vesperita se añade como **índice nativo18**; el orden nuevo de `ITEM_IDS` del original NO se aplica sobre las partidas existentes. El índice nativo18 NO es el tile16. Las pruebas diferenciales comparan los nombres, nunca ordinales incompatibles.

Se mantienen Native1–29, Session1, Station1 y Journey1–3 sin nuevos campos ni una versión parcial30/4. El catálogo aceptado crece: un archivo nuevo que contenga Vesperita o su ficha no tiene compatibilidad inversa garantizada con binarios anteriores. Conservar/exportar copias antes de usar un ejecutable antiguo; los archivos originales no se migran ni reescriben al leer.

## Prioridades conservadas

1. EVAJourney completa con recursos/capacidades actuales, terreno editado y candidato/publicación/archivo ambientales conjuntos; no habilitar sólo caminar/minar.
2. Integrar la geología de Vesperita únicamente con un contrato de presencia/ausencia y excavación completo. No resembrar guardados ni llamar paridad1.6.14 a la mera adopción de su guía.
3. Cambios de banco/portada restantes y demás contenido sin equivalencia actual, por riesgo y sin desplazar indefinidamente la integración principal.

Sin navegador, JavaScript de ejecución, shaders/FBO, táctil ni multijugador. No se recompila una distribución jugable por el mero cambio de guía. El informe comparativo106 permanece como corte histórico111/106; no se actualiza ni recalcula su porcentaje sin otra petición expresa.
