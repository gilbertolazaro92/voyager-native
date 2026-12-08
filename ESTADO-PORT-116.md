# Ronda116 — Del Native al suelo completo, desde la primera copia

**Fuentes0.116.0 · guía1.6.14 · sin nuevo ejecutable distribuido.**

## Implementado

- El gestor importa Native24–30 con el dueño de suelo inicial completo113 **antes de publicar el primer registro**. La nueva ranura contiene Journey5 activa desde su primera escritura durable, sin una activación posterior sólo en memoria.
- Se retira la barrera heredada que exigía EVA junto a la nave. Se puede continuar desde una cueva o una posición distante válida: conserva el frame físico, excavaciones, inventarios, libro y presencia/ausencia geológica. No teletransporta ni siembra de nuevo sobre terreno editado.
- **F7, LB o botón PARTIDAS LOCALES** localiza las partidas Native del port. Exploración de sólo lectura; no crea su carpeta si falta, no modifica bancos, no elige ni confirma una importación sola. Conserva una ranura vacía elegida o busca otra sin sobrescribir.
- Native crudo y bancos mantienen selección explícita, cancelar predeterminado y comprobación del token del contenedor entero. Se revalida la entrada elegida antes del staging.
- Journey1–5 de origen se copian byte-exactas, sin activar legado ni recuperar stock de la historia. Su versión visible se obtiene ahora del payload validado;4/5 ya no se anuncian erróneamente como1.
- La misma publicación segura del repositorio se aplica a ambos tipos de fuente: staging exclusivo, comparación completa, no-replace y fsync. Publicación incierta queda visible y ocupada, no repetible como vacía.

Contrato detallado: `reference/INITIAL-IMPORT-116.md`. No cambia ningún codec ni las APIs históricas de creación técnica/restauración. El State completo ya preparado se consume; no se introduce otro propietario de recursos.

## Verificación realizada

Cinco matrices PASS con **idénticos inputsSHA**: CPU principal, i686, ASan/UBSan/LSan64, SDL/OpenGL1.4 y SDL con ASan/UBSan64. Autoridad: `qa/validation-records116.json` y `qa/evidence116/`.

- CPU116: **245comprobaciones principal**,219i686 y219instrumentadas. Native24–30, frame completo sin teletransporte, terreno y stock, Native30 lejano con minería natural4/guardado/reanudación, Journey1–5 exactas, bancos/índices/token entero, fuente enlazada/corrupta/obsoleta, no sobrescritura, cuatro fallos previos a publicación y fsync posterior incierto. Carrera de dos importadores: exactamente un ganador.
- **22fallos de asignación muestreados**, todos rechazados sin exponer dueño parcial;10986sitios observados en la preparación completa. No se anuncia cobertura exhaustiva de OOM ni de cortes eléctricos.
- Regresión115CPU: **8393checks en cada arquitectura/matriz CPU**, incluyendo el oráculo existente128recetas/12streams de arte del original, sin regenerarlo. Regresión085CPU107checks.
- SDL116: **138checks por matriz normal/instrumentada**: teclado, ratón, LB del mando virtual, foco/hold, bancos/drop/confirmación, arranque del host ya activo, minería real por ratón, F5 y salida explícita al gestor. Hit-test con letterbox/resize y directorio Native ausente sin crearlo. GL0.
- Regresión115SDL118checks por matriz. Regresión085SDL1923checks en principal, que incluye0821850checks y085CPU107. Una copia generada del test085 cambia sólo la expectativa que rechazaba EVA distante; el archivo original permanece intacto.
- Sintaxis de App completa compilada con los nuevos includes; `src/main.cpp`, simulación de suelo y codecs se mantienen byte-idénticos. No se repite una batería App funcional no afectada ni se compila otra distribución del juego.
- Herramienta común de cierre:25checks de rama compilada y37acumulados con rama estática en árboles falsos. Nueva configuración usa el inventario de protegidos actuales y respaldo115, en vez de exigir la entrega058 archivada por petición del usuario. Configuraciones históricas conservan su política anterior.

CPU LSanON. En SDL se desactiva sólo LSan del teardown externo Mesa/DBus; no se atribuye limpieza completa a ese teardown. Render por software: sin afirmaciones de FPS o hardware/periféricos físicos.

## Preservación y cierre

Baseline **3764archivos**:3751sin cambios y13modificados con copia previa exacta. **19protegidos externos/binarios actuales** y **1839referencias originales/corpus** cotejados. La limpieza anterior ya estaba aplicada: no se recrean archivos históricos retirados ni se reescriben actas viejas. Sus referencias se resuelven con el índice del historial archivado.

27capturasBMP propias finales:51877942bytes→88836bytes en `qa/evidence116/screens-raw.tar.xz`, lectura de vuelta y SHA de todos los miembros antes de retirar los raws. PNG finales directos. Fallos de fixtures y diagnósticos de desarrollo preservados; se corrigieron espera de recarga de combustible en un segundo vuelo y timestamp del banco de prueba, no errores del producto ocultados.

Empaquetado de fuentes con CRC, comparación de todos los miembros y recompilación/ejecución enfocada desde extracción; respaldo ZIP/SHA/acta/verificación y sus GET independientes según `qa/backup116.json`/`qa/closure116.json`. No se modifica ningún archivo de Drive anterior. El ZIP temporal de fuentes y los compilados/caches propios se retiran sólo después del respaldo cotejado.

## Límite prudente

Unidad cerrada: restauración completa→primera publicación→gestor/host→checkpoint/copia. La importación abre otra rama explícita; no transfiere atómicamente recursos entre dos partidas. El Native interno conserva la normalización de pose113 y un frame real separado; los transitorios siguen su contrato de carga, no un snapshot exacto de todo runtime.

No nuevos cuerpos visitables, campaña, banco de mejoras de portada, formato parcial o controles táctiles. Últimos jugables intactos: **x86_640.115.0 e i6860.108.0**, ninguno incluye116. No nuevo porcentaje/informe global. Próxima unidad deberá resolver contenido/navegación o banco completo con dueño/archivo/consumidor coherentes; no añadir paneles aislados ni activar117 automáticamente.
