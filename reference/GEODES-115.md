# Vesperita natural — contrato115

Fuentes0.115.0, guía1.6.14. Linux/C++17/SDL2/OpenGL1.4; sólo ratón, teclado y mando. Este bloque integra geología, extracción, presentación y continuidad en los dueños reales existentes. No es una nueva campaña ni un archivo parcial de EVA.

## Primera creación, identidad y límites de receta

La creación explícita de una partida de cuerpo natural de catálogo con receta2 y `catalogIolite=1` añade la geología de Vesperita después de las capas nativas actuales. Es el camino experimental de catálogo ya existente, no un ajuste nuevo de carga. Las recetas locales y los modos sin esa geología conservan su ausencia. `catalogWatch` y `catalogProbe` mantienen sus respectivas políticas excluyentes.

La función de siembra del original1.6.14 se traslada con su PRNG/semilla, cuota, 2400 intentos por unidad, matrices3/5/7/8, profundidad mínima12, margen inferior4, pared adyacente a aire, distancia envuelta180px respecto al spawn y separación22tiles. Conserva coordenadas, cara, variante y matriz previa; cero hallazgos también es representable sin inferir ausencia del modo. No se cambia la identidad procedural base ni se reserva mineral por inventario.

**Frontera de equivalencia:** el algoritmo de Vesperita y sus comandos gráficos son contrastados contra funciones originales ejecutadas independientemente. La entrada es el terreno natural del port más sus capas existentes. El orden histórico nativo calor→iolite no se sustituye por el orden completo del `fieldLayout` original iolite→calor; el resto del layout tampoco se declara portado por añadir esta capa. No se promete igualdad de todas las posiciones finales con una partida completa del navegador.

## Native30 completo, no regeneración al cargar

Native30 conserva TODOS los campos persistentes de la familia Native actual: identidad base, ledger de celdas rotas, bolsas actuales, pose compatible, ancla, flora/jardín/huellas/relieve/fauna/libro, geología térmica/iolite, líquidos/hielo, recuperación/vitales, tizne, combate/patrullas y origen. Añade `GEODES30 1 layout count` inmediatamente tras IOLITE27 y las filas `tx ty face variant matrix`.

`layout` es explícitamente27,28 o29: sin política adicional, con pradera, o con sondas. Se conservan sus bloques y sus validaciones completas; no se deduce falsamente que todos los Native30 llevan ambos ni se pierde alguno por dejar de ser28/29. Pradera y sondas siguen excluyentes. El checksum cubre el registro añadido.

El lector valida forma, límites, identidad y receta sobre una copia natural de comprobación. Sólo instala las capas declaradas y después aplica el ledger de excavación. No llama a `fieldLayout`, no siembra el mundo restaurado y no reconstruye las paredes desde los túneles actuales. Una geoda extraída conserva su identidad en el registro, pero su tile queda en aire y no se dibuja ni se apunta. Native1–29 no contienen el campo: abrirlos, guardarlos o cambiar la configuración no los actualiza ni les añade geodas.

Se mantiene el ancla original del Native; esta extensión **no** habilita mover el ancla ni aterrizajes en cuerpos nuevos. No cambia los esquemas Journey: inicial activo5 y regreso activo4 ya encapsulan el Native persistente completo. El contraste de identidad/presencias del entorno regresado incluye ahora las geodas; no se acepta sustituir esa modalidad por una ausencia histórica con CRC válido. Historia retenida no se convierte en un segundo stock gastable.

Sigue vigente el contrato de transitorios de Native/110: no es una instantánea exacta del runtime sin interrupciones. Clima transitorio, partículas, proyectiles, progreso de herramienta, input/feedback y cachés mantienen los reinicios documentados; no se reclasifican como continuidad exacta.

## Minería y presentación

Tile16→ID nativo18, `vesperita`, sin renumerar los19 materiales. Rendimiento indivisible4; dureza original0.82 (tiempo nativo1.64s, más0.5 en cadena). Si no caben las4 unidades, ni se modifica el terreno ni se entrega un rendimiento parcial. La faceta sobresaliente respeta la caja original inclusiva x±10, y−14…+7 y la envuelta cilíndrica, además del alcance/autoridad de la herramienta existente.

Se comparten la herramienta y los consumidores reales de App y Journey inicial/regresado. El arte original tiene tres puntas, facetas turquesa y ápice ámbar; conserva12 combinaciones de cara/variante y sus operaciones raster. La matriz y sus inclusiones usan el apéndice de paleta16; no se sobrescribe el corpus visual1.6.7. La desaparición del overlay se deriva del tile vivo. Sonido `mineCrystal` por el item real y descubrimiento de libro mediante el tick vigente, sin un segundo catálogo ni un permiso de stock nominal.

## QA y alcance de fixtures

`tools/oracle-geodes115.cjs` ejecuta originales inalterados:128 entradas sintéticas deterministas de pared, resultados de siembra y límites de facetas,12 secuencias completas de rectángulos del arte. Referencia/procedencia en `reference/geodes-115/`; nunca se regenera un corpus histórico.

Las pruebas nativas cubren Native30 con las tres modalidades, terreno original inmutable, excavación/resave, corrupción con checksums recalculados y rechazo sin publicación, mochila con sólo3 plazas, minería4 real y libro, primer viaje/cancelación/estación/ORBE4→1CR/regreso con stock gastado. Para aislar minería se usa una colocación física de prueba y, cuando la grieta natural no admite el traje, un túnel legal previamente excavado: se registra DESPUÉS de sembrar la capa natural, nunca se genera sobre ese túnel. El tramo cave→puerta usa otra fixture de pose, no afirma haber recorrido físicamente todo el túnel ni añade teletransporte al juego.

App prueba su `newGame` real con las tres políticas, herramienta/restore/render. Journey SDL prueba ratón sobre el ápice y RB del mando virtual, descubrimiento, foco, F5 y reanudación. Se ejecutan además las regresiones afectadas del libro/EVA/carga/escena y trazas canónicas. ASan/UBSan/LSan CPU e i686 por persistencia/ownership; ASan/UBSan SDL con LSan desactivado únicamente por teardown externo Mesa/DBus. Autoridad final: `qa/validation-records115.json`.

Sin nuevo juego completo distribuido, SDL32/San32, hardware Atom/GMA950/FPS, mando físico ni nueva comprobación exhaustiva del audio histórico. Banco de portada, navegación multisuperficie y campaña quedan fuera de esta unidad.

El generador histórico `tools/build_visual.py` tiene preparado el apéndice17, pero su ejecución completa queda **NOT_RUN**: la entrada histórica `reference/visual.json` ya no estaba en el baseline. No se reconstruye esa referencia. `qa/palette-generation115.json` coteja directamente que los16elementos previos de las tres tablas son idénticos en valor; App normal/instrumentada ejercita los elementos añadidos.
