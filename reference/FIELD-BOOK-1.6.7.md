# Ronda034 — cuaderno de campo de Alondra

## Alcance trasladado

Datos y reglas de `cabinet.js`, panel, fichas y HUD de `cabinet_ui.js`, piezas necesarias de `panel_ink.js` y botón original de `supply_ui.js`. Catálogo de18materiales, textos es/en originales de uso, iconos12→30px. TecladoK/Enter/flechas/Escape y ratón. En034 sin mando;035 añade accesoL3 y navegaciónA/B (atajo nativo, ver PC-CONTROLS-1.6.7.md). Resto de consolas de suministro pendiente. Táctil excluido del portPC, no pendiente. El cuaderno sólo se abre a bordo de Alondra con acceso terrestre estable, sin otra pantalla modal. Desplazamiento, minería, siembra, reloj, clima, fauna y crecimiento no avanzan dentro de esta consulta.

El catálogo describe el juego original: menciona reactor, ORBE, RC-08, módulos, combate y otros sistemas **todavía no portados**. Esas fichas no instalan módulos, no crean recursos y no cuentan como implementación de aquellos sistemas. No se altera el texto original para inventar recetas nativas.

## Semántica

- Descubrir requiere stock positivo en mochila/bodega, nunca mirar una ficha o un objeto del mundo. Se recorre mochila y después bodega, en orden de hueco; se conserva el orden de descubrimiento de esa tanda.
- Cada adición aceptada aumenta un contador de observación del inventario; cero aceptado no lo cambia. Es un contador nativo sin punteros a la escena/callbacks de propietario: evita referencias colgantes al copiar inventarios para transacciones. El contador no interviene en reglas, igualdad ni guardado de las pilas.
- `capture` ordena/filtra como `indexBook` y muestrea stock pendiente sobre una copia, sin cambiar el libro vivo ni emitir avisos. Se pueden guardar recursos obtenidos antes del siguiente paso sin perder su estado sin leer.
- `bind` normaliza la ficha persistida y siembra los recursos ya presentes como leídos. Conserva los sin leer persistidos. No produce mensaje ni ping en carga/nueva partida.
- `step` se ejecuta después de la simulación, incluso si ésta retorna por un modal; el muestreo sigue funcionando pero la notificación no envejece ni suena bajo pausa, mochila, consulta, ayuda/ajustes o foco oculto. El aviso dura4.8s visibles; una nueva tanda reemplaza el anterior, con su cantidad. Se limpia al abrir el libro.
- Sólo abrir una ficha conocida la marca leída. Las desconocidas muestran `???` y rechazan la apertura. Flechas verticales mueven1, horizontales una página; módulo18,7filas a480×270. Ficha abierta no navega; Escape/Índice vuelve al catálogo y después cierra. Los demás atajos de juego no atraviesan el modal; salida global/pantalla completa siguen disponibles.

## Audio

`logEntry` .68, `pageTurn` .64; apertura `panel` .60 y rechazo `deny` .4 del banco033. Dos nuevas especificaciones originales,6175samplesFloat32, banco total55≤64. SonInterfaz y scopeUI; se pueden oír con mundo detenido, pero no ocultos/silenciados. Misma capacidad fija16vocesPCM+8tonos. No se lee/sintetiza/asigna desde el callbackSDL. No se promete identidad de mezclaWebAudio.

## Persistencia

Formato nativo15 añade `BOOK15 1 nKnown nUnread`, seguido de identificadores por índice del catálogo, después de SAILS14 y antes de META2. Longitudes0..18, IDs0..17 únicos y `unread⊆known`, carga/serialización estrictas. El checksum existente cubre el bloque. Se usa el mismo contenedor de ranuras/autoguardado/banco/exportación; sin sidecar del cuaderno.

Se mantienen lectores1–14 bajo sus restricciones anteriores: si no hay libro, los recursos de ese registro pasan a conocidos/leídos sin avisos, conforme al bind original. No se reconstruye una historia de recursos ya consumidos. Las ausencias históricas de relieve/fauna/aves siguen intactas después de escribir15. Las versiones anteriores del ejecutable no leen15. Son formatos tempranos, sin garantía nueva de migración.

Se valida el libro antes de sustituir mundo/inventarios/GL en `installPlanet`; un registro manipulado (incluso con checksum recalculado) o un SaveRecord directo inválido no sustituye la partida activa. Cargar o empezar otra partida cierra la consulta y elimina mensajes transitorios.

## Evidencia y límites

`tools/export_field_book.cjs` ejecuta fuentes originales sin modificarlas. Se aísla el botón original de suministro; `inCabin` se adapta en el oráculo al contexto terrestre estable, sin importar reactor ni fingir que existe. Canvas de exportación es `@napi-rs/canvas`, fuente original conservada; no se confunde con una comparación de navegador completo.

-3000pasos diferenciales de bind/adición/captura/lectura/discovery/ping/mensajes y suspensiones.
-60paneles originales es/en, incluidas páginas desconocidas y fichas conocidas; rectángulos de interacción y RGBA comparados byte a byte.
-2Foley,6175samples originales comparados, error máximo0 en32/64.
-AppGL1.4 con SDLdummy comprueba embarque real, alcance de apertura, bloqueo de atajos/simulación, audio, lectura, captura pendiente, carga silenciosa, banco, corrupción y ausencia histórica.
-Interacción SDLi686 real con teclado/ratón y reinicio en proceso independiente; dos capturas de índice/ficha conservadas en el paquete.

Resultados y regresiones de cierre en `qa/targeted34.log`, `qa/internal-notes34.json` y `qa/closure34.json` (este último posterior al ZIP). Batería enfocada `sh tools/check-field-book.sh`; no afirma todo validate.sh ni mediciones físicasAtom/GMA950.
