#130 — materiales hacia el saco, guía1.7.37 parcial

Fuentes0.130.0. Unidad coherente integrada: feedback visual de minería y recolección manual de plantas, completando el bloque de fragmentos/tala129. No es migración completa1.7.37. Fortalezas/oleadas/F0/asociados siguen excluidos por orden; normales/S0 intactos.

## Frontera

Controller conserva su operación del dueño intacta: sólo publica `plantRemoved{x,y,item}` después de `out.tool.loot.changed && out.tool.harvest && !tree`, con coordenadas de la planta realmente retirada. Reutiliza `brokenTile` y tokens efímeros129 para minería. No añade comandos, inventarios paralelos, campos persistentes, derechos de viaje o privilegios de edición. World/SurfaceRuntime/Ecology/Journey/State/Strata/App/guardado/economía NO se modifican. El evento significa RETIRADA, no acredita cantidad ganada.

Esto importa con mochila llena: el original137 retira plantas y dibuja un flyer aunque no quepa fibra/cristal; el kernel nativo ya tenía esa semántica.130 la respeta SIN otorgar recursos. Minería denegada por mochila llena NO rompe ni genera flyer. Tala manual no genera flyer en SceneGame137 y130 tampoco lo inventa; la animación de árbol129 continúa. Los premios no se infieren al dibujar ni de comparar inventarios. El color es el catálogo nativo vigente del material real; no se migra el catálogo completo137.

`JourneyMaterialFX` tiene24entradas fijas, expulsión más antigua si desborda (cota nativa explícita; original usa array sin esa cota). Captura el origen en coordenadas lógicas de pantalla usandoGroundView del dueño actual, centro de tile y una fila sobre la planta como original. Duración.42s; salto22+10r con PRNG EXCLUSIVAMENTE visual/local, nunca floraRandom, nunca Math.random en runtime. Avanza después del evento en el mismo tick aplicado, sin dibujar. Pausa/foco/modal/fences no aplicados congelan la cola; Reload/failure/salida de superficie la descartan. Tokensgen/seq rechazan dobleentrega o resultado anterior al fence. No persiste ni reproduce retirada histórica al cargar.

## Render real

Trayectoria y tamaño originales: smoothstep cúbico, arco senoidal, redondeoJS, tamaño5→2, sombra35%, material opaco y brillo45%. El destino se consulta en cada dibujo de forma pura, sin reescribirx1/y1 como hacía el original. Se añade un pequeño punto de saco al HUDnativo en(404,156), junto a indicadores existentes; no se copia el layout táctilWeb. La cola se dibuja encima del tinte/exposición/HUD, antes del libro y diálogo de salida; se oculta en mochila, confirmación o modal. Clip0..674×0..445, sin contaminar panel lateral/footer; proyección/letterbox comunes al resto delHUD. Sólo quads coloreadosGL1.4, sin texturas/shaders/FBO/JSruntime. Dibujo/retarget no modifica edad, semilla, cámara ni dueños.

No se añade sonido de llegada al saco: el tono880Hz que el original hace enupdateFlyers queda explícitamente pendiente para no introducir un segundo dueño/repetición de cues. Tampoco se incluyen flyers/tala por socavar, canopydinámico, biome_music, Rig/Alcaudón ni perfiles estelares.

## Oráculo y QA

Nuevo `tools/oracle-material130.cjs`: extrae y ejecuta TRES métodos VERBATIM deSceneGame137 (`soltarFlyer`, `updateFlyers`, `renderFlyers`), sin reescribir sus expresiones. No instancia ni pretende ejecutar todoSceneGame. Usa los módulosutil/harvest_fx originales, stub de HUD/audio, Math.random controlado y contextoVM de compilación. El cuerpo exacto extraído y los tres archivos transitivos se fijan conSHA256; fuentes inmutables ypackageoriginal en `reference/material137-source130`, contrastadas con inventario126. Corpus nuevo `reference/material137-130`:12nacimientos,720comandos,240vidas. Incluye wrap/seam/cámara negativa, límites.42s, leapextremos, cuatro destinos y retarget. Regeneración sólo en scratch nuevo y byteexacta, nunca reemplaza corpus históricos ni usa resultadosC++ para generarse.

CPU130: diferencial anterior, límite24/evicción/orden/retirada, dibujo sin PRNG/mutación, pares de escenas con idénticos inputs y bytes completos iguales con/sin observarFX. Herramienta real: minería inicial y Returnpagado desembarcado, planta real generada semilla41/P2 con/sin mochila llena, tala sinflyer, bloqueo de minería lleno sin edit/botín; dobleentrega/stale/freeze/reload/failure y roundtrip de archivo. Fixture busca planta y píxel realmente seleccionables con el Tooloriginalnativo, sin falsificar feedback ni quitar colisiones.

SDL130: quads con color exacto y huella sombra/material/brillo; Hostreal C, clic sobre planta, RBmapeado y planta conmochila llena; arco visible, pausa/redrawpíxelexacto/bytesintactos, resize/letterbox, F5, ReloadUI/nuevoHost sinreplay. Reutiliza funciones129 de tala,128 de sol/luz y123 de ambiente/controles/Return sin relajar asserts;129 sólo añade guardaopt-inNO_MAIN. CPU129/128/126 ySDL118literal conservan regresiones. Humo separado minería+planta con F5/carga. Runner común128 parametrizado130 con plan/baseline y allowlists distintos.

## Cierre y capacidad

Plan `rounds/000130-flyers.json` creado ANTES de editar fuentes; cierreúnico≤15líneas porround_close. QA enfocada por render privado + feedbackefímero, no mecánicas/formatos/dueños compartidos. No hito, ZIP, Drive o jugable nuevo. Nuevos planes protegen las entregas todavía locales y los índices de recuperación de la limpieza: no obligan a restaurar ZIP128/108/119/original comprimido ya archivados enDrive. Los manifiestos históricos cerrados permanecen byteintactos. Compilados/capturas/perfiles grandes en.cache(excluida del snapshot); conservar logs y una capturaPNG compacta fuera de ella, sin añadir archivos generados al proyecto durante QA. Mantener archivos persistentes<128MB.

No probado: Appcompleto, i686/sanitizadores, hardwareAtom/GMA950/FPS/audio/mando físicos, paridadglobal137/partidasWeb137, tonos de llegada, flyers por socavar/canopydinámico y fortalezas aplazadas. MesaGL1.4 no acredita hardware objetivo.
