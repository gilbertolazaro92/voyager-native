# Controles independientes210 — adaptación parcial1751/1752

## Uso y contrato
**Pausa → Ajustes → Gráficos → Efectos independientes**, en JourneyHost (incluido el gestor que lo utiliza). Teclado izquierda/derecha, Enter, ratón y mando; nueve opciones en dos páginas. La fila «Volver» anterior conserva su índice3; el nuevo acceso está en4. «Calidad: personalizada» identifica ajustes explícitos. No es todavía la pantalla de ajustes de portada ni Appclásico.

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

Cada opción empieza en **PRESET**: hereda el comportamiento nativo209. PRESET no supone activar ahora bits antes ignorados: viento de copas, resplandor de lava y mezcla de horizonte ya estaban habilitados nativamente con independencia del preset. Se conserva exactamente esa imagen, incluso en calidad baja. Desactivarlos es optativo. Cambiar de preset **desde esta pausa** o pulsar «Restablecer a PRESET» elimina las excepciones. Los presets de portada siguen siendo la configuración heredada, pero esta ronda no cambia sus controles ni les añade una acción sobre el archivo de excepciones.

`JourneyGraphics` mantiene valores acotados y un perfil efectivo por valor/preset en almacenamiento fijo. No asigna memoria ni retiene punteros del mundo; los consumidores reciben un puntero prestado sólo durante el draw síncrono. Las firmas previas sin perfil siguen válidas. No cambia tablas constexpr, step, RNG, ecología, stock, físicas, cámara, zoom o resolución.

## Meteorología y persistencia
Cero partículas NO se traduce en `Field::count=0` sin más: ese valor significaba históricamente usar80. Se añade un límite opcional de dibujo, predeterminado-1 (recorrido literal anterior). Con límite0 se emite el velo y se omiten sólo partículas; no se llama a step ni se altera el Field original. La API anterior mantiene su semántica.

Preferencias separadas en `userDir(true)/graphics-effects.txt`, cabecera `VOYAGER_GRAPHICS_EFFECTS 1`. Valores-1 heredan; parser máximo8192bytes, claves/enteros/rangos validados, líneas desconocidas o inválidas ignoradas, cabecera/tamaño inválidos vuelven a PRESET. Escritura mediante atomicWrite existente (temporal exclusivo+fsync+rename), sin formato nuevo de partida ni garantía de transacción conjunta con settings.txt. Ante falloIO se aplica en sesión, se informa terminal y estado de pausa; el fichero previo queda intacto ante fallo antes de publicar. No se promete recuperación frente a OOM global o fallo de disco tras rename.

## QA y límites
Plan previo `rounds/000210-graphics-effects.json`; resultados definitivos sólo en `cierres/RONDA-210.md` cuando exista. `tools/check-graphics210.py` genera oráculos desde Git209 fijado, renombrando clases/namespace, no adaptando sus algoritmos. Compara comandos de fondo/clima y píxeles de terreno; verifica controles, límites, parser/IO, caché/perfil sin heap. CPU64/i686/ASan+UBSan+LSan por preferencias y memoria; SDL/GL1.4 por consumidores/input, seis presets y tres tamaños frío/caliente. Host referencia utiliza fondo/terreno/nubes209 literales; draw meteorológico por defecto se coteja además contra Field209 en CPU. Humo reutiliza UI203 inmutable: F5, AUTO, manuales/legacy y recorridoSelene. Main sólo sintaxis, no Appreal.

No prometer FPS: son opciones de coste/calidad optativas, no un benchmark ni activación automática de menor calidad. Pendientes1751:45/ilimitado, escala interna real0.5–4 y adaptativo optativo; falta probar desacople de presentación y simulación en tres bucles. También Appclásico53/56, otros consumidores55 y arco52 sin arte nativo. No hardwareEM250/GMA950, SDL32/SAN, audio/mando físicos o campañaWeb completa. Sin jugable, ZIP o Drive.
