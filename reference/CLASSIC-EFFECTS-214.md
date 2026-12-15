# Efectos independientes en App clásico214

## Frontera y consumidor real

Adaptación parcial del bloque51: reutiliza `JourneyGraphics210` sin modificarlo. Un perfil global por Frontend, cargado desde `graphics-effects.txt` junto a las preferencias de presentación. No se incorpora a Config, Native, Journey, snapshot ni codecs. Host y App leen/escriben el mismo esquema `VOYAGER_GRAPHICS_EFFECTS 1`; no hay sincronización externa en caliente. No selectorSDL ni cambio de renderizador: sigue SDL2/OpenGL1.4.

`App::background/worldDraw` consumen la Quality derivada de ese perfil: estrellas, nubes, capas de horizonte, variantes de atlas, halo solar, viento visual en nubes/vegetación. Dos booleanos controlan resplandor de lava y mezcla de las capas del horizonte. Con mezcla apagada sólo se elimina la interpolación del panorama: no la mezcla de bioma de terreno/cielo/clima.

Sin excepciones, los seis presets conservan los valores e imagen213. Se preservan peculiaridades nativas: App hereda `q.wind` (OFF en ultrabajo), no `canopyWind` heredado de Host; lava y mezcla del horizonte siguen ON incluso si otros campos históricos del preset son falsos. El primer ajuste de viento invierte el valor efectivo App, sin cambiar la política Host210.

## Meteorología: sólo techo de dibujo

PRESET envía literalmente `-1` al parámetro ya existente de `Field::draw`. Un valor explícito envía `q.maxParticles`. No modifica `Field::step`, count, intensidad, RNG, spawn, viento mecánico ni generación; no copia otro propietario meteorológico. La preferencia admite0..220 por compatibilidad210, pero el array real tiene160 entradas y el dibujo sigue limitado por count, intensidad y partículas vivas. No garantiza220 partículas ni aumenta la densidad simulada. Todas las nueve opciones son visuales, no calidad adaptativa ni ahorroFPS garantizado.

## Interfaz y persistencia

F2 → Gráficos → Efectos, desde portada o partida. Portada permite editar las preferencias que consumirá el mundo; no cambia el arte Canvasportada/intro. Se añade Graphics11 en la zona libre326,187,132,20, al final del orden de controles, preservando hitboxes previos y Tab zoom→resolución→FPS→portada. Effects contiene opciones1..9, reset10 y volver0. Volver retorna a Graphics con foco11. Flechas/tab/Enter, ratón y mando recorren/activan; F2 cierra y el modal bloquea simulación. Idiomas ES/EN y foco de ventana conservados.

Izquierda/derecha ajustan contadores (estrellas de10 en10; partículas de20 en20) o invierten booleanos; Enter/clic/A incrementan/invierten. Cada opción conserva PRESET hasta su primer ajuste. Restablecer y seleccionar un preset (botones o1–6) limpian todas las excepciones. Zoom, resolución, límite de presentación y audio no las limpian.

Guardar es inmediato y atómico mediante el escritor210. Un fallo mantiene el perfil efectivo de sesión, no corrompe el anterior, muestra estado en ajustes y emite `GRAPHICS_PREFS_ERROR`. El modo diagnóstico puede ajustar memoria pero no escribe el perfil. Carga limitada a8192 bytes; encabezados/filas inválidos conservan el contrato210 de recuperación. Una edición posterior o reset reintenta guardar, sin bucle de IO.

## Validación reproducible

`python3 tools/round_close.py completa --plan rounds/000214-classic-effects.json` ejecuta seis grupos declarados, necesarios por tocar App/Frontend compartidos. `tools/check-effects214.py` congela inputs y verifica frontera main: fuera de background/worldDraw sólo cambia el reset de excepciones del atajo de preset; STEP, stepGame, install/snapshot/modelo permanecen literales213. Todas las fuentes/tests/assets213 no declaradas deben seguir byteexactas, incluido JourneyGraphics210, quality, weather y los oráculos históricos.

- CPU64 optimizado, i686Atom/SSE2 y ASan/UBSan/LSan64: política, nueve opciones independientes, herencia nativa, cache fija sin heap, IO/errores/parseo limitado y geometría/foco/bilingüismo. Regresión literal UI203 CPU en las tres; settings/audio histórico CPU64 normal/SAN con vectores originales1750 regenerados en scratch por el oráculo185 literal. SDL32 no instalado ni declarado probado.
- SDL64GL1.4 software: los nueve cambios deben alterar los píxeles de App real en fixtures visibles y reset recuperarlos exactamente; render no cambia modelo, variantes invalidan atlas y techo meteorológico no muta Field. F2/teclado/ratón/mando virtual muestreado/foco/cierre, persistencia fría, no escritura diagnóstico, falloIO con estado, botones/atajos de preset, F5/recarga fría y edición desde portada. Regresión literal Host UI203.
- Humo:18 pares de capturas completas213/214 (6presets×3resolucionesIDs3/5/6), más portada e intro congeladas. Baseline usa TODOsrc213 literal salvo identidad de presentación214 aplicada a ambos; no normaliza gráficos. Regresiones interactivas211 y resoluciones203 sin modificar.

Resultados ejecutados y logs efectivos sólo en el cierre214 y su evidenciaQA; este contrato describe aserciones, no sustituye una ejecución.

## No probado / pendiente

Escala/adaptativoApp, opciones de arte Canvasportada/intro, solar56App con identidad real, otros55 y arco52 completo. No GPU físicaEM250/GMA950, FPS físicos, musl, SDL32/SAN32, audio/mando físicos ni campañaWeb. Conservadas exclusiones F0/fortalezas/oleadas, tres resoluciones y partidas. No nuevo jugable, ZIP ni subidaDrive.
