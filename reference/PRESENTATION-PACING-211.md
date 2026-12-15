# Presentación211 — límites de dibujo y actualización independiente

> Contrato técnico de la implementación indicada, conservado por sus reglas e invariantes. Estado global y pendientes vigentes: [reporte216](../ESTADO-IMPLEMENTACION-Y-CONTINUIDAD-216.md). Las listas de QA y pendientes originales se consultan en Git `ronda-216:reference/PRESENTATION-PACING-211.md`, no son instrucciones de ejecución sobre HEAD.

## Alcance1751
Se admiten **30,45,60 y SIN LÍMITE** en ajustes de portada/App, F6 de App y pausaHost. El gestor delega al límite del Host cuando hay partida; su escritorio conserva30. `fps 0` significa sólo «sin límite de software», nunca dividir por cero ni dejar de actualizar. Config sigue siendo settings.txt, separado de Native/Journey. Predeterminado30, calidad y tres resoluciones intactos.

El ciclo de avance es **30 → 60 → 45 → SIN LÍMITE → 30**: conserva la primera acción histórica30→60 y añade los nuevos destinos, sin renombrar controles ni alterar índices de filas. En pausa izquierda recorre el ciclo inverso. Ratón/Enter/F6 avanzan. Etiquetas SIN LÍMITE/UNLIMITED, no «0 FPS». Valores finitos desconocidos conservan fallback30 del lector anterior; filas no numéricas/no finitas siguen ignoradas. No se cambia el formato de una partida.

## Separación de relojes
`PresentationPacer` sólo decide cuándo dibujar; clave por tasa, cambio de límite inmediato, discontinuidad de reloj reinicia deadline y nunca hay ráfaga para recuperar dibujos atrasados. Usa tiempo monotónico de SDL, no persiste nada. Cero permite dibujar en cada vuelta y puede consumir más CPU/GPU.

App ya tenía `STEP=1/60`, acumulador, cap.1s y máximo6 actualizaciones por vuelta. **Ese bloque permanece literal210**, incluido frame-budget2STEP. Sólo su deadline y accesosFPS utilizan el helper nuevo. App ya solicitaba swap interval0 y lo conserva.

Los entry loops de Host y gestor antes llamaban a frame(min(dt,.05)) una vez por dibujo: el dt era variable y estaba acoplado a la presentación. Ahora `PresentationTicks` acumula tiempo real, añade como máximo.05s y entrega como máximo3 llamadas de **STEP=1/60**, independientemente de que se dibuje esa vuelta. La APIHost::frame y su cuerpo, Controller/owners, físicas, RNG, recursos y codecs no cambian. Es una corrección explícita del scheduling de entrada, no una promesa de trayectoria idéntica al viejo dt variable bajo jitter. Se coteja el mismo modelo completo para el mismo número y secuencia de pasos con diferentes frecuencias de dibujo.

No se recupera el exceso de una parada larga: se mantiene el límite temporal.05s por vuelta que ya tenían estos entry loops. Un equipo muy lento todavía puede avanzar más despacio que el reloj real; no se saltan pasos de una cola acumulada infinita ni se acelera después de foco/pausa. Input se bombea cada vuelta. Los fences de foco/modal/dispositivo siguen en los mismos dueños. Las rutas `--journey-frames` y `--probe-seconds` de Host/gestor permanecen **render-only**; no llaman a frame ni take, no crean progreso oculto para luego salir sin guardar.

Host/gestor mantienen solicitudvsync1 en30/60;45 e ilimitado solicitan0 para no forzar45→30 por sincronización a60Hz. Un driver puede rechazar/forzarvsync: el límite es un máximo solicitado, no FPS garantizados. No hay temporizadorGPU ni promesasEM250. El informehardware acumula tiempoCPU de todas las vueltas entre presentaciones, no sólo la última. Su swap_interval describe la observación inicial; enHost se aplica la preferencia inicial antes de crear el informe. Cambios de driver/vsync durante una sesión no se registran como serie temporal.

El gestor ahora transmite al contadorFPS del Host las presentaciones realmente completadas trasSwap; antes faltaba ese consumidor. Contar presentaciones nunca avanza el modelo. El frame-budget no publica mediciónFPS.

## Corrección de mando encontrada al probar
La pausa usaba `buttons[14]` (cruceta izquierda) como derecha y `buttons[11]` (R3) como izquierda. Se corrige al mapa común: derecha15, izquierda14. No se cambia sdl_pad ni se remapea el juego. SDL comprueba ambos sentidos y queR3 ya no ajuste preferencias.

## Evidencia y alcance vigente

Evidencia histórica de esta implementación: `cierres/RONDA-211.md` y QA preservada cuando esté disponible. El contrato no sustituye los resultados ejecutados ni certifica hardware físico. No repetir cierres ni sus runners pre-cierre sobre el árbol actual. Estado acumulado hasta216 y exclusiones: reporte principal.
