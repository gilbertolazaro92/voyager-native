# Presentación211 — límites de dibujo y actualización independiente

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

## QA declarada
Plan/baseline previos contra210. `tools/check-pacing211.py` ejecuta seis grupos porque cambia Config/App compartidos. Oráculo temporal independiente con fractions de Python:28800 muestras exactas, cuatro tasas y paradas. CPU64/i686/SAN compara cada tick/deadline, límites/cambios/retroceso de reloj y persistencia; regresiónUI203 literal y registros201 congelados. Verifica hashes de consumidores/modelos no afectados y literalidad del acumuladorApp y cuerpoHost::frame.

SDL/GL1.4: comparaciónRGBA210 fría/caliente en las tres resoluciones; mismo modelo completo y píxel final tras120 pasos reales de Host bajo cuatro cadencias de dibujo; teclado/ratón/mando virtual, reinicio de preferencias, F5/carga fría, contador del gestor. El escenario de240 iteraciones a120Hz no pretende medir45FPS exactos: una cuadrícula de120Hz sólo puede espaciar ese límite en múltiplos de8.33ms; se demuestra independencia del modelo. La pruebaCPU a7200Hz sí es divisible por30/45/60. UI203SDL conserva F5/AUTO/manuales/legacy/Selene sin modificar aserciones.

Humo: ejecuta los entry pointsApp reales, ajustes/ratón/F6/título/juego/reinicio, ocho rutasHost (4tasas×framebudget/probe) con contadorUpdate0 y fichero de mundo intacto, dos rutasgestor render-only, regresión de las tres resoluciones203 y frame-budgetApp. Resultados definitivos en cierre211 cuando exista; no inferir PASS por esta lista.

**No probado/completado:** escala interna real0.5–4 y adaptativo optativo, controles de efectos210 equivalentes enApp/portada, restantes55/App53/56/arco52, SDL32/SAN, audio/mando físicos, musl, EM250/GMA950/FPS físicos o campañaWeb completa. No nuevo jugable distribuido, ZIP o Drive.
