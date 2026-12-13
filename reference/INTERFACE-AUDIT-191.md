# Interfaz191 — revisión integrada de capas, dispositivos y transiciones

Base1.7.50 parcial, fuentes0.191.0. Esta auditoría actualiza el inventario185–190: **la revisión integrada ya se ejecuta aquí**, no queda toda ella aplazada por costumbre. No es una certificación de igualdadWeb ni de campaña completa.

## Hallazgos y correcciones

1. **AvisoLR por encima de la guía.** `App.render` pinta el indicador de llaves nuevamente después de las capas de ayuda/ajustes cuando la mochila sigue abierta. En190, F1 desde la mochila permite ver `L: LLAVES` brillante sobre la atenuación de la guía. Se reprodujo con AppSDL/OpenGL real **antes de cambiar producto**: la prueba volvió a invocar ese dibujante tardío sobre la capa frontal y detectó modificación del framebuffer. CapturaRED y log conservados fuera delrepo. `ClassicHUD::recoveryLayer` exige Game sin ayuda ni ajustes; sólo se sustituye la condición de salida de `drawReturnHUD`. Es una condición de pintura, no cancela LR, mochila, rescate, selección ni carga.
2. **Pie de portada/Jugar obsoleto con mando.** `flight_console`1750 consume `controls.usingPad`; la portada nativa seguía diciendoFLECHAS/ENTER/ESC. El pie utiliza ahora las cadenasoriginales `menuKeys/menuPad` con el sufijo nativo de volverESC/B. Se conserva la geometría del pie, las siete/seis acciones y su acceso experimental. Ningún botón nuevo ni comando nuevo.
3. **Dispositivo visual y barridoFilm.** Movimiento de ratón con delta0 ya no cambia una leyenda de mando: App tampoco lo considera actividad. Al quedar sin mandos registrados, el tick limpia la leyendaB, sin esperar otra pulsación. El menú congelado tras el barridoFilm incluye ahora ese estado visual en su clave de caché; de lo contrario el pie podía quedar almacenado con otro dispositivo. Se compruebaRGBA completo del menúcacheado frente a `title(true)` antes/después de desconectar durante31.8s, sin que dibujar termine la introducción.

El guard de ajustes es también defensivo, pero **F2 desde mochila es consumido por el modal**: no se inventó una ruta que abra ajustes encima. El recorrido real cierra mochila, abre ajustes desdeGame y vuelve a abrir el mismo inventario. La guía sí se abre de verdad sobre mochila retenida. ESC en atlas cierra la consulta directamente; no se cambió para imponer una falsa páginaanidada.

## Inventario actual de consumidores

| Consumidor real | Composición y frontera |
|---|---|
| Choose/Ready/Film | Auditado190; cabinas20/logoRGBA exactos1750; montaje/actores/texto/música preservados, teclasdinámicas;191 sólo coherencia delpiecacheado/dispositivo. |
| Title/Play y creación normal | Consola185 dinámica siete/seis acciones, Nativelegacy y fullslots distintos; conservar publicación secuencial de solicitud, nunca un segundo mundo enApp. Pie corregido191. |
| Ajustes, controles, créditos, origenexperimental, formularios | Bloques185/188 preservados; guíaPC es consumidor distinto con paleta/siluetaoriginalpadHelp, no un panel olvidado por no usar esmalte. Conserva bindingsnativos, no anuncia vueloWeb en laboratorio. |
| AppclásicoGame | HUD/pausa186, mochila/cuaderno/LR187, carta local/remota/plano/atlas189. LR sólo pintado si la capa frontal lo permite; handlers y datos originales de cada módulo intactos. |
| Hostnormal de Expediciones | Familia172–184: inventario/comercio/ingeniería/gestor/pausa/cuadernos/cartas/navegación/interiores/replanteo/consola/HUD. No se sustituyen ni se atribuye a191 haber repetido todas sus suites. Se ejecuta aquí el consumidor normal182 para rutas, aceptación, cancelación, overlays, checkpoint/reload y falloreal deIO. |
| Modelos no existentes/excluidos | No inventar exploración persistente/visitas remotas/multijugador/táctil. S0normal permanece, fortalezas/oleadas/F0 aplazadas. Portar una placa no autoriza esos modelos ni equivale a portar el guardadoWeb. |

## Protección verificable

`check-interface191.py` revierte **una sustitución exacta** de la condición de pintura enmain y compara main entero con190. Simulación, eventos, pad sampling, acciones, F5/F9/F10, guardado, economía y todos los propietarios quedan literales. `classic_hud` sólo añade la funciónbooleana pura; `startup_console` sólo añade `menuHint`; Frontend sólo tiene los cambios declarados de leyenda/pie/clavecache. Se comparan archivos completos tras revertir las sustituciones exactas, no se ocultan funcionesenteras mediante unmask amplio. Resto de archivospreviossrc/tests y recursosbinariosSHA literales190.

No se retira la última distribución169, ni se toca Drive o fuentesoriginales. El hecho de tocar `main.cpp` obliga al cerrador a los seisgrupos aunque la diferencia sea una condiciónread-only: CPU64, CPUi686Atom/SSE2 y CPUASan/UBSan/LSan, SDL/OpenGLApp+Host y humo. **No implica AppSDL32 ni AppSDLsanitizado**, ni rendimiento físico.

## QA y límites de evidencia

- Oráculo1750 independiente: cuatro leyendas desde `texts.js`; se reutiliza el ejecutororiginal186 para44 vectores de readout/pausa. Árboloriginal1750 completo cotejado contraSHA145 antes de ejecutarNode. No se generan goldens históricos enrepo ni se reexportan assets.
- CPU en cadaABI/instrumentación: `classic186_tests.cpp` incluido literalmente con mainrenombrado, sus35 591comprobaciones; wrapper verifica136contextos/máscaras y las cuatroleyendas con límitesbitmap. El contador histórico delwrapper incluye una comprobación adicional de retorno. No prueba un dueñonuevo ni cambios de IO.
- App191: mochila→F1guía→volver con modal intacto; rechazoF2cubierto; cerrar→ajustes→volver→mochila; LR→volver; carta→atlas→cerrar→pausa; guardarF5→cargarF9 mismo estado y bytes→F10/autoguardado→Title; coldboot con guardado prevalece sobrependingIntro. ES/EN,960×540 y640×480. La comparación del framebuffer exige que una llamada tardíaLR no cambie **ningúnbyte** de la capa deayuda/ajustes. Redibujar no cambia contexto, recursos, reloj, modo de entrada ni vida delaviso.
- Mando virtual real muestreado: selección de menú, leyendaB, evento ratón0sinactividad, desconexiónsincomando y vuelta aESC; framebuffer delpie estable y cacheFilm actualizado. No se sustituye App.event por inyecciónrawdoble.
- RegresionesApp190→185+119/188, guíaPC,187 y punterohistórico, todas con aserciones anteriores. Adaptadoresfuera delrepo: mainrenombrados, retorno0 explícito donde elmainoriginal lo tenía implícito y sólo identidad185/190→191. No se cambia una comparación ni un fixturehistórico.
- Host182: menús de superficie yórbita, salidaS0/natural, cancelación/restauración, tránsitofraccional, llegada sin aceptar antes decheckpoint, retorno y reload conservando existencias, foco/mando/640/960, fallodeescriturayreintento. Sólo identidadesperada182→191 en scratch; consumidor/owners/pruebas originales sineditar.

Desarrollo conservado: primer fixtureLR vacío fue rechazado correctamente por validación; se usó la cargaselladaválida14×7favorita deltest187. El primer recorrido supuso F2conmochila y ESCanidadoenatlas: se corrigieron **suposiciones del arnés**, no los handlers ni las asercioneshistóricas. La pruebaRED delindicador quedó aislada sobre190 tras corregir el fixture y antes de editar producto. Matrizpreliminar completa pasó; resultados oficiales, no contadores mezclados entre suites, están en loslogs del cierre. CapturasRED/guía/ajustes640/portadaB revisadas legibles.

## Cierre del bloque y pendientes delimitados

La revisión integrada de los recorridos anteriores queda realizada, incluidos los fallos encontrados; no volver a listar «revisiónintegrada final» entera como trabajo futuro. La interfaz nativa tiene todavía **diferencias explícitas de arte y adaptaciónPC**: mapas/cuerposconsultivos no reproducen `drawBody` completo, arteinterior/HUD no todo es capturaWebexacta y la UI principal posee flujos deguardadoPC y accesoexperimental propios. No convertir estas limitaciones en funcionalidades de viaje/estado ficticias.

Antes de una declaración global de interfaz terminada queda delimitar la presentación accesiblePC —movimientoreducido/señaleditorial y alternativa noDOM con consumidor real— y decidir qué diferenciaseditoriales son adaptaciónaceptada frente a faltantes. No se inventan interruptores inertes ni se cambia el diseño final de acceso sin el consentimiento exigido por el plan. No repetir185–190 como familiaspendientes completas ni actualizar porcentajes por contar rondas.

EM250<10FPS sigue después deUI y **sin causa ni mejora medidas**; Mesa/Xvfb y CPUi686 no certifican suGMA950/Atom ni FPS. Sin audio/mando físicos, AppSDL32/sanitizado, campaña completa ni paridadvisualglobal. Sin nuevojugable/ZIP/Drive/limpieza; cierreúnico en `cierres/RONDA-191.md`.
