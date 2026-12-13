# Interfaz192 — movimiento de portada y límites de la adaptación PC

Fuentes0.192.0, referencia1.7.50 parcial. Continúa la revisión integrada **ya realizada en191**, sin repetirla como bloque pendiente. Esta ronda no certifica accesibilidad global, campaña ni rendimiento.

## Preferencia funcional, no un interruptor decorativo

En **Ajustes → Gráficos → Portada: animada/reducida** (EN: Title motion) se puede elegir el modo de portada. Conserva calidad, resolución, FPS, volumen y zoom, y todos sus controles. Sustituye una nota redundante de resolución por un botón; la indicación de resolución interna y la nota de ventana siguen visibles. El objetivo10 usa la misma caja para navegación y ratón; está después de FPS en el orden de Tab y admite Enter/A. El valor predeterminado sigue siendo animado.

La preferencia se guarda atómicamente en `presentation.txt`, al lado de `opening.txt`, con clave `reduced_title 0/1`. No se añade campo a Config, Opening, Journey, formatos de partidas ni slots. Ausencia o valor no válido mantienen el predeterminado. Si falla la escritura, el efecto sigue aplicado a la sesión y aparece un error de guardado; el archivo anterior permanece intacto. No hay escritura durante el dibujo. El modo diagnóstico conserva su política de no persistir preferencias de Frontend.

**Consumidor real:** `Frontend::title`, tanto Title como Play. En reducido se suprimen el despliegue de alas, las franjas de interferencia y el desplazamiento vertical. Se mantienen los cambios discretos de identidad VT-02/AC-01 en el reloj editorial original: no se oculta una opción, no se desbloquea una nave, no se concede equipo y no se inicia combate. Los relojes de navegación y señal no se reinician al elegir el modo.

Correspondencia1750 comprobada contra la reconstrucción de755archivos del inventario145:
- `src/game/title_signal.js`, funciones `titleSignal` y `signalCard(..., true)`: modelo original durante deploy; nave desplegada/original según `ac` durante show/glitch. El oráculo ejecuta esas funciones originales, no una copia C++.
- `src/game/flight_console.js`, `reduced` y `shipY`: sin vaivén cuando se reduce movimiento.
- `src/game/settings_panel.js` y `src/core/effects.js`: el original ofrece portalMotion system/full/reduce. PC192 **no copia esa etiqueta global**: tiene un booleano explícito de portada, porque no se ha integrado un detector OS ni un consumidor global de portal.

**Fuera del efecto:** Choose/Ready, el montaje Film, sus tiempos/audio/salto, el barrido final, juego, guardianes y transiciones de interiores/portal. El menú congelado de Film ya usa señal/tiempo0: es idéntico con ambos valores; no necesita invalidación nueva de caché. El ajuste no se vende como solución a los FPS de EM250.

## Qué significa accesibilidad aquí

| Aspecto | Situación real al cerrar192 | Límite pendiente |
|---|---|---|
| Navegación visual PC | Menús y ajuste por teclado, ratón y mando; foco y etiquetas ES/EN | No implica árbol semántico del sistema |
| Movimiento de portada | Preferencia explícita persistente y consumidor probado | No es reducción global de animaciones ni detección OS |
| Alternativa semántica1750 | `title_access.js` crea botonesDOM con nombre, foco, aria-disabled y avisos vivos; reutiliza options/activate de la escena | SDL dibujado no publica esos nodos a AT-SPI/UIA; **no está implementado un equivalente accesible a lector de pantalla** |
| Textos y zoom | AcotaciónUTF8 y zoom de mundo ya existentes | Zoom del mundo no es escala tipográfica de toda la interfaz |

No se sustituye el soporte semántico por una línea en stdout, un archivo estático, un modo que sólo cambia el aspecto o una opción sin consumidor. Un puente PC deberá tomar nombres/estado/acciones de las mismas operaciones reales y respetar foco, diálogos y bloqueo modal. Sigue siendo un pendiente concreto, no una declaración de que falta rehacer todos los menús.

## Diferencias editoriales y de arte delimitadas

| Familia | Lo integrado y verificado previamente | Adaptación/diferencia que no debe confundirse con modelo ausente |
|---|---|---|
| Portada/Jugar | Composición y acciones nativas185; pie de dispositivo191; señal editorial y preferencia192 | Orden nativo y siete accesos; Expediciones/experimental se conserva. AC-01 es editorial, no pilotable por ver su estampa |
| Apertura/intro | Cabinas, logo, arte y fuentes cotejados190; clavesFilm dinámicas | No hay prueba de igualdad del montajeWeb completo por cada píxel/tiempo; el ajuste192 no altera Film |
| HUD, pausa, menús y paneles | Familias171–190 integradas; recorrido/capas integrado191 | Geometría y operaciones PC donde se declararon, no CSS/DOM ni controles táctiles ficticios; guía azul procede de padHelp original y no es un defecto de paleta |
| Mapas/cartas | Carta clásica189 y consultas normales previas con selección/datos existentes | Transformaciones consultivas PC, épocas y siluetas simplificadas; no drawBodyWeb completo ni viaje nuevo desde una consulta |
| Gestores/transferencias | Operaciones y formatos nativos preservados, composición1750 adaptada | No compatibilidad automática con todas las partidasWeb; no reordenar identidades de materiales por ordinalesWeb |
| Hábitat/interiores | Funciones nativas existentes y paneles de sus propietarios | Arte interior PC simplificado; esta ronda no añade modelos, economía ni combate |

No se han regenerado ni sustituido assets que190 ya encontró idénticos. No se retiran accesos; la propuesta de unificación final sigue requiriendo consentimiento antes de eliminar el acceso experimental. Fortalezas/oleadas/F0 siguen aplazadas y S0 ordinaria permanece incluida.

## Validación y límites de la evidencia

Plan previo `rounds/000192-title-motion.json`; QA oficial y evidencia en `cierres/RONDA-192.md`. El checker revierte sustituciones exactas de Frontend/SettingsUI/identidad y compara archivos completos con191, además de exigir que el resto de src/tests/assets previo sea literal191. OráculoJS1750 fresco con12929tiempos; CPU26007 comprobaciones sobre señal, preferencias, IO, navegación, cajas y pintura elegida. `settings_tests.cpp` histórico literal:790 comprobaciones, mixer/zoom y41895muestras de viento con error0, usando vectores1750 frescos en scratch, **no el golden167 ausente**. El generador185 también emite1599filas de consola;192 no las revalida ni las cuenta como cobertura adicional.

AppSDL/OpenGL14 real: teclaEnter sin repetición, Tab, ratón a960×540/640×480 ES/EN, mando virtual muestreado, reinicio real, errorIO visible, píxeles de nave con ambos modos y distintas fases, relojes/slots/preferencias sin mutación por redibujar, Film idéntico, F5/F9 con estado y disco byteexactos y alternancia del ajuste sobre partida guardada sin cambiar mundo/disco.177comprobaciones propias; apertura190 mantiene130 comprobaciones originales (sólo adaptación de identidad y nombre de entry en scratch). Humo85 comprobaciones propias con arranque, guardado, carga y reinicio. GL_ERRORS=0. Se inspeccionaron capturasES960, EN640 y portada reducida; texto y objetivos dentro del panel.

No probado: i686, sanitizadores, Hostnormal completo otra vez, mando/audio físicos, lectores de pantalla/AT-SPI/UIA, detectorOS, campaña completa, rendimiento/hardwareEM250, paridad visual global ni reducción global de Film/portal/juego. QA proporcional: CPU ySDL están incluidos en el grupo enfocado; no se afirma matriz completa por tener SDL dentro de ese grupo.

## Siguiente alcance

Resolver el equivalente semánticoPC con un consumidor de asistencia real, no simularlo; mantener delimitadas las adaptaciones anteriores. No volver a listar185–190 o la revisión191 como bloques enteros pendientes. UIglobal permanece parcial. Después deUI, diagnosticar y resolver el informeEM250<10FPS del juego principal: causa y mejora aún desconocidas, sin extrapolar Mesa/Xvfb a hardware real.
