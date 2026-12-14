# Fallback exacto del índice opcional209

## Hallazgo de integración y corrección
Revisión posterior207/208: surface::tool excava el tile antes de llamar aecology::undermine. Preparar las dos consultas del índice antes de cortar árboles/premiar evita una mutación parcial dentro deundermine, pero NO hace rollback del terreno ya excavado por el llamador. Un bad_alloc nuevo enelíndice no debe interrumpir el trabajo original después decortar terreno. No se reescriben cierres207/208 paraocultar ese límite.

`FloraSpatialIndex::tryCandidates` captura EXCLUSIVAMENTE std::bad_alloc al preparar la consulta ydevuelve nullptr. Los consumidores interpretan nullptr como recorrer la colección completa enelorden original. Se integra enrender deárboles/plantas, point deherramienta (ordeninverso) ysocavación (ordenascendente). El camino estricto candidates sigue existiendo paraQA/llamadores que quieran elerror. Límites/validacionesmalformadas siguen rechazándose, no se silencian.

La consulta acaba ANTES deemitir elprimercomando/cortar/premiar. No se captura ninguna excepción de lossinks después deempezar salida; por tanto no se duplica un sprite, elbotín ni un fragmento si elcallback lanza bad_alloc. El fallback no reserva memoria, no aproxima geometría, no reduce calidad, no cambia filtros/empates ni modifica cantidades. Puede volver al coste lineal antiguo bajo presión dememoria; la caché se reconstruye yrecupera alvolver adisponer deella.

Stats añaden fallbacks yreflejan candidatos=total dela colección actual durante elfallback, no lacolección anterior retenida. Elprofiler208 conserva así sus gauges correctos. No se toca GL, State, Strata, App, archivos deguardado, simulación, configuración oinput. No se promete tolerancia alOOM de otras rutas dearte originales o deldriver.

## QA
`tools/check-flora209.py focused DESTINO_NUEVO` usaCPU64/i686AtomSSE2/ASanUBSanLSan. Reutiliza SINMODIFICAR las funciones completasindex207 yrender207: geometría, inclusión, costuras, límites, recuperación decaché trasOOM y72secuencias decomandos. Los oráculos depoint/loot/habitatImage sonliterales206, connamespace/tipo renombrado yhelpers dearte intactos.

Contrato209 nuevo: render completo conambosíndices fríos yTODAS lasasignaciones rechazadas, conarte calentado; igualdad deconteo/digest delos11420comandos delaescena deQA. Selección400consultas conasignadorbloqueado coincide conelrecorrido original. Socavación en24posiciones defallo delasreservas delosíndices, conmochila normal/llena ytileyaexcavado, conserva exactamente loot, inventario ybanderas originales. Se comprueba recuperación posterior yque un bad_alloc delsink escapa después deunsolocomando sinreplay.

La funciónharvest207 completa NO se presenta como regresión aprobada de209: contiene uncontrato deexcepciónanteOOM que ahorase sustituye intencionalmente porelfallbackexitoso. No se edita ni relaja esaprueba histórica. Los demáscontratosdehit/loot se comparan denuevo contra206 en209.

SDL reutiliza elarnés208 contraelHost208literal, compartiendo loshelpersactuales dearte: diagnósticooff/on/paused,18framesRGBA,tresresoluciones, gauges ymuestras. No se fuerza fallo delmalloc deMesa/driver, ni se llama aeso prueba deOOMGPU. La equivalenciadelrecorridodevegetación anterior se demuestra independientemente enCPU206. Humo reutiliza elmismo binariocotejado: F5real,cargafría completa,241redraw,informesperiódicosysinmutación deestado/disco. Resultados: `cierres/RONDA-209.md`; evidencia persistida posterior en `/home/user/qa209`.

## Pendientes sin cambios
La protección dememoria de209 no completa opciones51,arco52sinartenativo,otrosconsumidores55,Appclásico53/56. Elprofiler54Host quedaoperativo208 yelrender53/hit-soporte55 de207 se conserva. No hardware/FPS/GPU/audio-mando físicos,SDL32SAN,campañaWeb ni jugable/ZIP/Drive nuevo. El objetivo deacabar todas continúa pendiente delosbloquesdeintegración explícitos restantes, no se convierte enunclaimdeparidad.
