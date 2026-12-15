# Controles independientes210 — adaptación parcial1751/1752

> Contrato técnico de la implementación indicada, conservado por sus reglas e invariantes. Estado global y pendientes vigentes: [reporte216](../ESTADO-IMPLEMENTACION-Y-CONTINUIDAD-216.md). Las listas de QA y pendientes originales se consultan en Git `ronda-216:reference/GRAPHICS-EFFECTS-210.md`, no son instrucciones de ejecución sobre HEAD.

## Uso y contrato
**Pausa → Ajustes → Gráficos → Efectos independientes**, en JourneyHost (incluido el gestor que lo utiliza). Teclado izquierda/derecha, Enter, ratón y mando; nueve opciones en dos páginas. La fila «Volver» anterior conserva su índice3; el nuevo acceso está en4. «Calidad: personalizada» identifica ajustes explícitos. La adaptación App/portada se documenta en CLASSIC-EFFECTS-214.md.

| Opción | Valores | Consumidor real |
|---|---|---|
|Nubes|0–3 capas|JourneyCloudsGL;0 no emite quads|
|Horizonte|0–3 capas|JourneyBackground/panorama;0 omite bandas|
|Estrellas|0–150, pasos10|atmosphere::Field::starRects|
|Partículas meteo|0–220, pasos20|JourneyEnvironment limita sólo el dibujo; Field tiene160 partículas físicas máximas|
|Variantes terreno|1–3|JourneyTerrain invalida páginas y vuelve a hornear detalle, atlasGL actualiza revisiones|
|Halo solar|sí/no|JourneySky o background::sun|
|Viento visual|sí/no|desplazamiento de nubes y raster de copas vivas/en caída|
|Resplandor lava|sí/no|segunda pasada de halos; nunca oculta las baldosas de lava|
|Mezcla horizonte|sí/no|mezcla de las dos familias de panorama, con clave de caché correcta|

Cada opción empieza en **PRESET**: hereda el comportamiento nativo209. PRESET no supone activar ahora bits antes ignorados: viento de copas, resplandor de lava y mezcla de horizonte ya estaban habilitados nativamente con independencia del preset. Se conserva exactamente esa imagen, incluso en calidad baja. Desactivarlos es optativo. Cambiar de preset **desde esta pausa** o pulsar «Restablecer a PRESET» elimina las excepciones. El reset de las excepciones desde App/portada queda descrito en CLASSIC-EFFECTS-214.md.

`JourneyGraphics` mantiene valores acotados y un perfil efectivo por valor/preset en almacenamiento fijo. No asigna memoria ni retiene punteros del mundo; los consumidores reciben un puntero prestado sólo durante el draw síncrono. Las firmas previas sin perfil siguen válidas. No cambia tablas constexpr, step, RNG, ecología, stock, físicas, cámara, zoom o resolución.

## Meteorología y persistencia
Cero partículas NO se traduce en `Field::count=0` sin más: ese valor significaba históricamente usar80. Se añade un límite opcional de dibujo, predeterminado-1 (recorrido literal anterior). Con límite0 se emite el velo y se omiten sólo partículas; no se llama a step ni se altera el Field original. La API anterior mantiene su semántica.

Preferencias separadas en `userDir(true)/graphics-effects.txt`, cabecera `VOYAGER_GRAPHICS_EFFECTS 1`. Valores-1 heredan; parser máximo8192bytes, claves/enteros/rangos validados, líneas desconocidas o inválidas ignoradas, cabecera/tamaño inválidos vuelven a PRESET. Escritura mediante atomicWrite existente (temporal exclusivo+fsync+rename), sin formato nuevo de partida ni garantía de transacción conjunta con settings.txt. Ante falloIO se aplica en sesión, se informa terminal y estado de pausa; el fichero previo queda intacto ante fallo antes de publicar. No se promete recuperación frente a OOM global o fallo de disco tras rename.

## Evidencia y alcance vigente

Evidencia histórica de esta implementación: `cierres/RONDA-210.md` y QA preservada cuando esté disponible. El contrato no sustituye los resultados ejecutados ni certifica hardware físico. No repetir cierres ni sus runners pre-cierre sobre el árbol actual. Estado acumulado hasta216 y exclusiones: reporte principal.
