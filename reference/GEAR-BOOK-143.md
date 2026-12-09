# 143 — Cuaderno de equipo EVA: consulta sin compra

Fuentes0.143.0, guía1.7.37 **parcial**. Una frontera de presentación privada: `JourneyGearBook`, proyección `JourneyPanel`, navegación `JourneyScene`, lámina `JourneyHost` y suspensión de audio/efectos de mundo. No cambia ningún dueño, precio, débito, codec, permiso de descubrimiento o formato de partida.

## Alcance integrado

- Diez fichas siempre consultables, incluidas las pendientes: Vida, Escudo, Marcha, Vuelo, Autonomía, Cargador, Perforación; FR-01/frío, CT-01/calor, RD-01/radiación. Nada de nave/RI-01/AC-02 ni bancos de depuración.
- Índice con rango/instalado/pendiente; guías con estado/efecto actual y siguiente, CR, materiales Cu/Fe de minería, ubicación B-01, instalación y obtención de créditos ORBE/A-01. Los precios y rangos vienen de `workshop::upgradeQuote/linerQuote`, no de otro dueño económico. Las seis ramas históricas siguen en su array; minería continúa separada con máximo2.
- Estado autoritativo: `Station.session().yard().state().work` en estación, `Return.resources().state().work` en retorno, capacidades base en primer Flight. No se consulta un stock histórico después de comprar. El cuaderno no retiene un Record entre fotogramas.
- Guías españolas originales137 verificadas mediante ejecución independiente de `gearRows/gearGuide`; 128 combinaciones/1280 fichas, hash de fuentes contra inventario126, regeneración en scratch byteidéntica. Traducción generada limitada a las claves usadas. Dos correcciones de etiqueta explícitas: Cargador muestra **disparos**, no porcentaje; Perforación al máximo dice **dos** niveles, no el texto genérico de tres. Economía y valores no cambian.
- Protección nominal75% explicada como atenuación: 100% de entrada equivale a25% con filtro. **No es un medidor del clima actual, ni una integración nueva de daño.** Se omite el bloque original `eqGauge`: no hay autoridad nativa equivalente a `suitReading` en esta frontera. No atribuir a esta ronda paridad ambiental137.

## Interfaz y seguridad

Acción «Cuaderno EVA / solo consulta» en el panel ordinario; no reutiliza K/L3, que conserva el libro de campo y su lectura con descubrimientos. Selección por arriba/abajo, Enter/A y clic; rueda para índice/páginas; izquierda/derecha o botones para paginar. Escape/B/Tab vuelve de ficha al índice y luego cierra. Al salir se exige soltar entradas antes de reactivar el mundo. En el índice el panel derecho tiene once acciones y usa la paginación habitual; ninguna ficha pendiente se deshabilita.

Cada guía se ajusta por glifos UTF8 a422px y se divide en páginas de12líneas espaciadas. Los controles viven en el panel derecho, fuera de la lámina480×270. F5, herramientas, contexto, K/L3 y clic fuera de controles se consumen dentro del modal: no se emiten comandos del juego, no se compra, no se cambia el libro de materiales, no se avanza el mundo. La navegación es efímera y no entra en el archivo; recargar abre con el cuaderno cerrado. Los fences de entrada cambian generación incluso sin cambiar de dueño: **no deben cerrar la consulta**; sólo una recarga o pérdida real de disponibilidad la invalida.

## QA proporcional y límites

Plan previo `rounds/000143-gear-book.json`; resultados definitivos exclusivamente en `cierres/RONDA-143.md` y sus logs. `tools/check-gear143.py`: oráculo137+CPU/owners Station y Return, toda guía/coste/valor, ausencia de escritura/serial, escena modal/foco/F5/recarga; HostSDL/OpenGL1.4 real con ratón/teclado/mando virtual, todas las fichas base y pagadas, resize/archivo completo/recarga/nuevoHost, regresión del libro114 y servicios142; humo Host64 de carga/compra/guardado/recarga con el mismo ELF de prueba. No se genera un jugable de distribución.

No probado ni declarado: matriz completa, i686, sanitizadores, App/main distribuido, mando/audio físicos, AtomN270/GMA950/FPS, paridadCanvas/global137, compatibilidad de partidasWeb o perfiles estelares completos. Fortalezas/oleadas/F0 siguen aplazados; S0 ordinaria incluida. No ZIP/subidaDrive en143. Estimación orientativa~70%(65–75%)/14–22rondas retenida, no cuenta atrás basada en número de pruebas o rondas.
