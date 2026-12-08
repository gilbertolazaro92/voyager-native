# Ronda126 — inicio de migración1.7.37 y destinos excluidos

Fuentes0.126.0, guía1.7.37, implementación heredada1.6.14 donde no se ha migrado. Plan vigente `PLAN-1x1-1.7.37.md`. Adopción parcial explícita, NO juego completo1.7.37 ni nuevo formato de guardado.

## Cambios reales

- Nuevo JourneyDestinationScope clasifica fortalezas igual al `isFortress` original: sólo kind=planeta y fortress=true; las lunas del mismo planeta no se excluyen por herencia inventada. Station.fortress distingueF0 de la estaciónsolar ordinaria.
- JourneyPanel sigue ofreciendo los destinos naturales pacíficos yS0 por las mismas vías. Añade las fortalezas que antes ocultaba como filas informativas «Fortaleza: no porteado», separadas de BeginTransit. En Flight inicial y Return pagado, elegirlas genera mensaje «No porteado / En construccion» y explica la exclusión de oleadas/estaciónfortaleza. No hay confirmación, comando/serial nuevo, transacción, consumo, progreso ni sustitución accidentalporS0.
- El rechazo autoritativo del dueño a destinos hostiles/fortaleza/F0 ya existía y NO se modifica. La políticaUI no otorga autoridad nueva ni cambia semillas, identidades, clasificación ni mundos. Pruebas atacan directamente esa frontera y comparan bytes completos.
- La nueva propiedad `hasAtmosphere = !moon` de orbital_climate1.7.37 se conecta a una ficha visible de destino natural con tipo/zona/temperatura del catálogo actual. Sólo información; no modifica física atmosférica ni genera terreno de nuevo. Cancelar sigue siendo la selección predeterminada; el flujo original de confirmación y viaje seguro se mantiene.
- Semántica de foco, stamps, liberación de entrada y menús existente. El mensaje puro también es consultable en pausa y no dispara lógica económica. Nada nuevo en Controller/Journey/State/App/Strata/guardado/recursos.

## Procedencia y comparación

ZIPoriginal `VOYAGER_1.7.37_proyecto.zip`, DriveID194p_B_wAqtF7dQTEObYfsitWVmfqKvAL,6663059B,MD5 `6a613437e34b464f899f39a63359627a`,SHA256 `953733a32eeab48b397bebc414b1ab71f00f5969e5eac9815d075d5f63b5c517`. MD5/tamaño cotejados al obtenerlo; CRC762entradas/package.version1.7.37 verificados. No nueva descarga o subida por rutina.

Inventario completo con hashes viejo/nuevo en `BASE-137-DELTA-126.json`:623archivos iguales,59modificados,57nuevos. Fuentes originales completas preservadas aparte; `base137-source126` contiene sólo el cierre transitivo no modificado del oráculo de catálogo ypackage.json. Algunas dependencias importadas sonfortaleza porque el original las importa; son REFERENCIA/build-time, no implementaciones nativas conectadas al juego. C++ no carga JavaScript al jugar.

Oráculo nuevo `navigation137-126`: nodeVM ejecuta la funciónoriginalmakeSystem sin usar resultadosC++ para fabricarlo,175sistemas/1575cuerpos. Incluye clasificaciónfortaleza/identidades/clima/atmósfera/ancho/padres/S0; no compara tipo/color de estrella nuevo, geología completa, combates, F0 ni comportamiento/guardados nuevos. La regeneración de QA va a scratch nuevo y compara los bytes con este corpus; nunca reescribe corpus históricos.

## Pruebas y límite

Plan `rounds/000126-base137.json`, `tools/check-navigation126.py`, cierreautomatizadoenfocado mediante tools/round_close.py. CPU: oráculo1.7.37 + selección escena inicial/Return pagado, ataqueBeginTransitfort/F0, bytesowner/disco/serial intactos, stamps/foco, ficha atmosférica y cancelación. SDLreal: teclado/ratón con letterbox/mando virtual/heldA; mensaje visible sin consumo ni viaje; ficha y cancelación normales; F5 y reanudación exacta. RegresiónSDL118 literal conserva viaje natural real, llegada y reanudaciónJourney6; humo separado de126.

Infraestructura: round_close reconoce archivos nuevos de corpus/referencia anidados sólo si están explícitos en el plan; no importa el resto del histórico no versionado, y sigue rechazando entradas ya versionadas sin cambios. Dos regresiones nuevas en repositoriosfalsos cubren ambas fronteras, además de la batería existente.

Corrección del arnés de desarrollo: navegación repetidaDown necesitaba un frame de soltar entre pulsaciones, pues sólo mover selección no activa el fence de transacción. Se añadió esa liberación real; no se relajaron comparaciones ni se cambió input del juego para acomodar el test.

No probado: resto de cambios1.7.37, fortalezas/oleadas/F0 aplazados, importación de partidasWeb1.7.37, App/título completo, matriz i686/sanitizadores, oráculos históricos ausentes y hardware/FPS/audio/mando físicos. Esta ronda esUI/política informativa, no cambia dueños compartidos; por eso se usa QA proporcional enfocada y SDL por entrada/render, no matriz completa rutinaria. Entrega122dual y originales/partidas/históricos protegidos. Sin ZIP/Drive/jugable nuevos. Autoridad final única `cierres/RONDA-126.md`≤15líneas.
