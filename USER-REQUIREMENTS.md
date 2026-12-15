## Proximidad216 — atraque y restauración de jardines

Bloque55: ocupación efímera por columna para las2254consultas de obstáculos de cada búsqueda de atraque y para restaurar lotes de árboles plantados. Una máscara de1bit/columna (máximo128KiB, sin estado retenido) conserva las reglas distintas de floor delatraque y truncado dela siembra, sin envolver coordenadas externas. La búsqueda conserva orden, reservas, coste y desempates215. El jardín se valida y prepara antes de publicar; su máscara se actualiza sólo en ese lote. Ante falta de memoria o cota excedida, recorrido completo exacto sin asignaciones opcionales. La siembra directa, semilla, crecimiento, talas, RNG, arte, simulación y formatos no cambian. Contrato `reference/COLUMN-PROXIMITY-216.md`; QA ylímites en `cierres/RONDA-216.md` al cerrar. No mejoraFPSglobal prometida, ni nuevosíndices paraaves/atraquevuelo continuo; solar56App yartearco52 siguen pendientes. Sinjugable/ZIP/Drive rutinarios.

# Continuación215 — escala y adaptación de App clásico

## Render clásico215 — escala del mundo y adaptación opcional

F2 → Gráficos → Render mundo: escala50–400%, adaptaciónOFF por defecto, dimensiones/estado efectivos, reset100/OFF y reintento. Reutiliza FBOEXT/política212 intactos y `render-presentation.txt` global separado de partidas. Mundo realmente rasterizado a otra resolución, HUD a la resolución interna elegida sin esa escala extra; zoom/ventana/cámara/entrada no cambian. FaltaEXT/recursos: fallback nativo explícito. 100% conserva imagen214 y no crea recursos opcionales. Adaptación aprende sólo del CPUrender+present+Swap elegible, sin promesaFPS ni cambio de simulación/RNG. Portada configura el mundo, pero su arte y la intro no se escalan. Contrato `reference/CLASSIC-RESOLUTION-215.md`; resultados efectivos en `cierres/RONDA-215.md` al cerrar. Solar56App/otros55/arco52 pendientes. El jugable214i686 entregado no incluye215; sin nuevo jugable/ZIP/Drive rutinario.

# Continuación214 — efectos gráficos clásicos

Implementado el acceso F2 → Gráficos → Efectos en App clásico, con nueve controles independientes y perfil210 global separado de partidas. Deben preservarse los píxeles213 sin excepciones, presets y tres resoluciones, simulación/RNG/STEP y guardados. Portada sólo configura efectos del mundo; no cambia el arte Canvas de portada/intro. Escala/adaptativoApp y solar56 quedan separados. No selectorSDL ni cambio de renderizador. Continúa la prioridad gráfica y el ritmo alto hasta límite prudente; no jugable/ZIP/Drive rutinarios. Contrato `reference/CLASSIC-EFFECTS-214.md`.

# Orden posterior205 — optimizaciones gráficas como prioridad inmediata

El usuario confirma que quiere localizar e implementar ya como prioridad las optimizaciones gráficas de las últimas versiones base. Esta orden SUSTITUYE la prioridad anterior de contenido antes de optimización. Empezar por mejoras equivalentes sin pérdida visual: cachés/contextos1752 e índices1753/1755; instrumentación1754 y opciones1751 según necesidad/alcance. Inventario persistente: `reference/GRAPHICS-OPTIMIZATIONS-1757.md`. No afirmar implementadas por estar localizadas. Preservar tres resoluciones aprobadas, simulación, entrada, guardados, calidad por defecto y exclusionesF0/fortalezas/oleadas. Preguntar dudas concretas de diseño/lógica, no volver a pedir autorización general para optimizar. No nuevojugable/ZIP/Drive por rutina.

## Historial anterior

# Orden vigente205 — base1.7.57, referencias mínimas e implementaciones

El usuario pide «actualiza a1.7.57, elimina las referencias antiguas innecesarias delworkspace y continúa con la siguiente ronda de implementaciones». Esta orden autoriza actualizar fuentes/metadatos y retirar referencias redundantes, no borrar historiaGit/Drive o corpus todavía necesarios. Conservar restauración offline y regresiones. Integrar lema bilingüe1757 y nombre visibleOriginal sin modificar la lógica del preset. No asumir autorización para activar calidad adaptativa ni cambiar las tres resoluciones/bancos aprobados. Contenido antes deoptimización, F0/fortalezas/oleadas siguen excluidos. No nuevojugable/ZIP/Drive por rutina.

## Historial anterior

# Orden vigente204 — actualizar base1.7.56

El usuario pidió actualizar a base1.7.56 y confirmó que acababa de subir el proyecto aDrive. Usar esa fuente verificada, no sustituirla por1.7.55. Actualizar referencia/identidad/planificación de la migración sin afirmar port global ni revertir las decisiones203(resoluciones),202(pausa/bancos) o anteriores de exclusiónF0/fortalezas/oleadas. Conservar partidas/originales/QA/entregas y consultar nuevas dudas de diseño. No nueva compilación/ZIP/subida ni limpieza solicitadas por esta orden; la entrega20364 solicitada antes ya está terminada y se conserva.

## Historial anterior

# Orden vigente203 — quitar640×360 y continuar implementaciones

Retirar únicamente la opción de resolución interna640×360 y dejar480×272/800×450/960×540; conservar IDs previos y resto de preferencias/partidas. Continuar implementaciones autorizadas de pausa/UI original a ritmo alto seguro: metadatos reales de guardado, filaAUTO original y navegaciónAudio. Sin nueva entrega/ZIP/Drive implícitos; preservar bancos/históricos/QA. Consultar dudas nuevas de diseño o lógica, no pedir autorización archivo a archivo.

## Historial anterior

# Orden vigente202: interfaz original prioritaria

El usuario pide corregir menús de Tab/Esc para usar pausa normalVoyager y mandar los diagnósticos nativos a la terminalLinux donde ejecuta jugar.sh, NO a una consola dentro del juego. Eligió preservar avisos/pistas originales y funciónTaboriginal (inventario). Ante consulta eligió integrar Ajustes+Radar reales, Experimental como submenú secundario y selector de ranuras de guardar/cargar, no placeholders ni sólo partidaactual. Consulta adicional APROBADA: banco normal NUEVO de tres manuales+autoguardado separado, conservar seis expediciones previas en Experimental sin mover ni sobrescribir. Conectar título y pausa con ese banco. Consultar dudas de diseño/lógica. Esta orden supera UIgeneralpausada para este bloque; mantener protección de guardados, historiaGit, QA, originales y entregas. No nuevo paquete/Drive solicitado aquí; no repetir201 ni limpieza global.

## Historial anterior

# Vigente201 — contenido amplio y jugable64 solicitado

El usuario pide continuar una ronda con ritmo alto hasta el límite prudente de errores y esta vez compilar64bits para probarla. Autoriza jugable Linux x86_64 al cerrar las fuentes nuevas201, no repetir la entrega196 ni sustituir partidas/ejecutables previos; no solicita subidaDrive. Bloque coherente: Selene original en su luna G00 real, extracción de cristal y activación persistente con consumo de recursos actuales. Contenido antes de optimización/huellas cosméticas; QA completa por persistencia/economía/dueños. Conservar históricos/QA/originales/partidas/entregas y experimental. UI general pausada, accesibilidad descartada, fortalezas/oleadas/F0 aplazadas y S0 ordinaria incluida. No afirmar campaña ni hardware completos.

## Historial previo

# Vigente200 — ritmo alto y contenido jugable primero

El usuario reitera continuar la siguiente ronda con ritmo alto hasta el límite prudente de errores, y confirma prioridad de mecánicas/objetivos/progresión sobre huellas decorativas u optimización. Bloque200: red de rastros entre emplazamientos existentesL07/D12/B03, partes consultables y lecturas persistentes, enlace físico real sin inventar objetivos ni premios. QA completa por Native41 y estado compartido; proteger partidas, históricos y entregas. No paquete/Drive rutinario. UI general pausada, accesibilidad descartada, fortalezas/oleadas/F0 aplazadas; S0 ordinaria y acceso experimental conservados. Roadmap orientativo, no porcentaje ni compromiso de campaña completa.

## Historial previo

# Vigente199 — bloque máximo coherente de contenido

El usuario confirma198 satisfactoria y pide la siguiente ronda con la máxima cantidad de implementaciones posible. Alcance199: B03 nieve persistente, vuelo bajo, parte físico/modal L07 con rumbo, feedback y arte del sensor/cable; integridad y compatibilidad antes de añadir otro bloque desconectado. QA completa por Native40/estado compartido. Conservar históricos, partidas, entregas y acceso experimental. Contenido antes de optimización; UIgeneral pausada/accesibilidad descartada. Fortalezas/oleadas/F0 aplazadas, S0 ordinaria incluida. Sin paquete ni Drive rutinario; no afirmar campaña completa ni hardware probado.

## Historial previo

# Vigente198 — continuidad de contenido jugable

Se mantiene la prioridad expresa de contenido antes de optimización y la autorización para editar fuentes normales sin volver a pedir permiso. B03 físico/per-world en nuevas superficies heladas ampliadas, sin adoptar partidas antiguas; avisos globales nieve y rumbo L07 siguen pendientes. Conservar geometría/recursos/historia/entregas/QA. Validación completa por estado y Native39; cierre único≤15líneas. No paquete198, backup completo ni subidaDrive implícitos. Último jugable196 ya entregado/verificado, sin repetir. UIgeneral pausada, accesibilidad descartada; fortalezas/oleadas/F0 aplazadas, S0 ordinaria incluida, accesoexperimental conservado. No afirmar B03/Sol/Selene/campaña completos ni hardware/FPS probado.

## Historial previo

# Orden vigente posterior196 — contenido primero y entrega i686 solicitada

El usuario prioriza contenido jugable y pospone optimización hasta integrar los sistemas. Pedido: compilar la última cerrada196 a i686, guardar enDrive y continuar implementaciones. Entrega196 completada y cotejada (tamaño/MD5 remoto); no repetir subida ni borrar entregas previas. No implica compilar197 automáticamente. Conservar simulación, arte y partidas; corregir bloqueos o fallos de integridad durante contenido. UI general sigue pausada, accesibilidad descartada; fortalezas/oleadas/F0 aplazadas y S0 normal incluida.

Bloque197: anfitriones de vestigiosL07/D12 para primeras visitasG00, sobre reservas nativas de ancho base y con sustitutos deterministas. Versionar receta de geometría; nunca alterar mundos históricos al cargar. Reutilizar interiores/stock/CR autorizados, sin bases especiales ni obsequios nuevos. Matriz completa por geometría persistente y compatibilidad; cierre único ligero. No declarar Sol completo, paridad global ni hardware probado.

## Órdenes anteriores — las prioridades posteriores prevalecen

# Orden vigente196 — siguiente ronda y contadorFPS sin solapamientos

El usuario pide seguir implementando bloques amplios hasta el límite seguro y añadir contadorFPS alHUD sin cubrir elementos existentes. Excepción concreta a la interfaz general pausada: placa superior central propia y reservada, cadencia real de presentación, muestreo estable, formato legible incluso<10FPS y reinicio alvolver del foco. Sin alterar simulación/partidas ni ocultar controles; se oculta junto alHUD tras paneles. No atribuir mejora de rendimiento al mero contador. Mantener prioridad EM250 y sin nueva distribución rutinaria.

# Orden vigente195 — siguiente lote amplio hasta el límite seguro

Continuar implementaciones con rendimiento primero y UI pausada. No aceptar cambios visibles para ganar velocidad: scissor195 se descartó tras fallar RGBA exacto. Se integra optimizaciónCPU de alfa uniforme/identidad y descarte previo, con límites de rendimiento explícitos; el fallo físicoEM250 sigue abierto, no basta una operaciónCPU más rápida. Mantener partidas, modelos, calidad y acceso experimental; sin nuevo jugable/ZIP/subida rutinaria. Limpieza y respaldo193+194 previos ya completados, no reabrirlos.

# Orden vigente — limpieza respaldada y continuación194

El usuario autoriza retirar lo no imprescindible del workspace, respaldar el resto en Drive y continuar con bloques de implementación amplios pero seguros. Antes de borrar material único, respaldo remoto cotejado. Conservar historia, referencias/oráculos necesarios, partidas y entregas; preservar dependencias de pruebas aunque vivan bajo `qa/`.194 continúa rendimiento del terreno, **no reanuda interfaz** ni accesibilidad. No afirmar rendimiento físico del EM250 sin prueba allí. Entrega193 i686 solicitada y producida; no se crea otro jugable por rutina.

# Prioridad vigente posterior192 — rendimiento antes de retomar interfaz

El usuario pausa explícitamente la interfaz y ordena **resolver el mal rendimiento**, no entregar sólo un análisis. El reporte es del **juego principal169 en EM250, menos de10FPS**, no de Expediciones; no atribuir causa al hardware, HUD o driver sin evidencia. Accesibilidad descartada por el usuario: no usarla como bloqueo ni siguiente tarea. Conservar acceso experimental y partidas.193 optimiza el renderer compartido por Jugar/Nueva partida sin alterar mecánicas ni formatos ni reducir calidad; prueba local no equivale a validación Atom/GMA950. Sin nuevo jugable/ZIP/Drive rutinario. Los órdenes anteriores «interfaz primero» quedan sustituidos por éste.

## Órdenes e integración anteriores — alcance histórico

# Siguiente objetivo tras terminar la interfaz — confirmado después174

El usuario ordena continuar la interfaz y, cuando esté terminada, resolver el mal rendimiento. Mantener ese orden y el informe169 del juego principalEM250<10FPS como problema abierto, sin declarar la UI completa prematuramente.

# Prioridad confirmada después de probar169 en EM250

El usuario reporta **menos de10FPS en el juego principal169**, NO en Expediciones, y confirma que desea **continuar la interfaz** antes de priorizar rendimiento. Registrar como fallo físico reportado, sin inventar causa, ajustes o corrección y sin extrapolar las pruebas Mesa a esa máquina. No distribuir otro jugable por rutina.

# Interfaz original — alcance aprobado

El usuario pide reemplazar la presentación actual de Expediciones por la del original1.7.50 y eligió expresamente **también menús y paneles**, no sólo HUD. Conservar modo Expediciones, partidas, acciones y exclusiones; la presentación experimental no está protegida como requisito. Integración por bloques funcionales verificados:171 inicia marco/HUD/controles superpuestos; 172 añade la composición original del inventario con operaciones PC existentes; aún pendientes servicios y gestor. No declarar terminada toda la interfaz por cambiar colores.

# Ronda164 — fundación persistente N-01

Fuentes **0.167.0 / base1.7.50 parcial**. En Expediciones, sobre suelo libre,
abre **Replanteo N-01 / fundar con kit**, elige una pila EVA no favorita y revisa
la confirmación separada. **Verde sólo valida el terreno; no funda por sí solo**.
Confirmar revalida el footprint actual y consume exactamente un maletín de esa
pila. Cancelar, consultar sin kit y F5 sobre el plano no reservan ni gastan stock.
Sólo se admite un puesto por mundo. El kit se compra en ORBE por20iolitas con el
servicio ya existente; no hay regalo, bodega remota ni cobro adicional.
El exterior se despliega en3.1s de ticks aceptados. Se protegen los apoyos contra
perforación y el puesto reserva el aterrizaje de Alondra. La silueta nativa es
funcional, no una declaración de paridad gráfica con el original. **Interiores,
renombrado y armario del hábitat NO están habilitados todavía**.
Native35 guarda identidad de sistema/cuerpo, posición, cuatro pies, acceso y
progreso como entorno de ese mundo. Envuelve una carga completa25..34 sin anidar35;
longitud, checksum y campos tipados se validan. Los archivos anteriores siguen
sin adoptar hábitats ni cambiar de formato. Lectores anteriores a164 no leen35.
El puesto permanece en su mundo en viajes locales, parking Gxx y visitas S0;
el kit sólo existe en el stock actual. Se usan candidatos SurfaceFlight/ReturnFlight
y el recibo Session existentes para publicar entorno+consumo sin estado parcial.
Esto **no** activa `part::Sources.habitation` ni abre un locker regional provisional.
Foco, pausa, neutral, selección explícita y stamps cercan la confirmación. El plano
no avanza el mundo; F5 conserva su vista efímera y recargar la cierra. La demo legacy
rechaza35 antes de instalar mundo/GL: importar y continuar desde Expediciones.
QA prevista y reproducible en `tools/check-foundation164.py`: originales1750,
compatibilidad congelada163, CPU64/i68632/ASan+UBSan+LSan, fallosOOM/IO/CAS,
viajes reales/locales/Gxx/S0 y Host SDL/GL14 con teclado/ratón/mando virtual.
El cierre oficial `cierres/RONDA-164.md` es la autoridad de pruebas terminadas.
No probado: App completo, SDL sanitizado, hardware/FPS/audio/mando físicos,
partidasWeb ni paridad global. Fortalezas/oleadas/F0 siguen aplazados; Expediciones
se conserva. Sin nuevo jugable/ZIP/Drive por rutina.

# Ronda163 — replanteo N-01 consultivo

Fuentes **0.163.0 / base1.7.50 parcial**. En EVA, sobre la superficie, el panel
ofrece **Replanteo N-01 / solo consulta**. Flechas o stick desplazan el plano;
los botones laterales lo mueven16unidades, dentro del rango original76..174.
Se proyectan cuatro apoyos y el acceso sobre el terreno actual, con los motivos
originales de rechazo: pendiente, suelo hueco, nave, EVA, estructuras, flora y filón.
La consulta nativa funciona incluso sin maletín. Muestra kits EVA libres/protegidos
pero NO los reserva ni consume: no es todavía `beginPlan/found` del original.
**Verde no funda**. Fundación persistente, hábitat, interiores y armario siguen
pendientes de la autoridad de almacenamiento por mundo y sus traspasos.
El plano es efímero y no tiene colisión. Mientras está abierto no avanzan mundo,
arma, clima ni recursos; foco, pausa y liberación de controles aíslan su entrada.
F5 guarda la partida y conserva la vista; recargar la cierra. Enter predeterminado
cancela. No se introduce ningún formato, saldo ni inventario alternativo.
Las reservas son sólo las entidades nativas existentes: no se regenera fieldLayout
ni se fingen edificios Web ausentes. Expediciones se conserva; fortalezas/oleadas/F0
siguen aplazados. Sin promesa de paridad global o hardware/FPS físicos.
QA declarada:771casos originales1750, ambos propietarios inicial/Return byteexactos,
sanitizadores focales de geometría, SDL/GL con regresión162/161 y humo de guardado.
Resultado oficial en `cierres/RONDA-163.md` al cerrar. Sin ZIP/Drive/jugable nuevo.

# Ronda162 — respuesta audiovisual de interiores

Fuentes **0.162.0 / base1.7.50 parcial**. L-07 y D-12 incorporan ambiente
interior, pasos metálicos alternados y sonidos de servo, escudo, traje, impacto y
herramienta que ya emitía el combate. Los avisos de carga, pulsos/proyectiles,
estallido, escudo, caída de restos y recibo de recogida leen el runtime existente;
no crean daño, recursos ni tiempo de juego desde el render.
El bucle ambiental caduca si deja de recibir ticks; foco, pausa, paneles, mute y
recarga cortan/reinician su presentación sin reproducir historia. Se amplía el
banco/counters de audio a96 plazas comprobadas (69 cues), manteniendo familias,
prioridad de alarma y overlay explícito. No cambia ningún formato de guardado,
cuenta, mochila ni propietario de mundo. El audio no necesita campos persistentes.
Locker aplazado: requiere hábitat/bunk y almacenamiento legítimo por mundo; no
se habilita un almacén remoto provisional. Expediciones se conserva. Fortalezas,
oleadas y F0 siguen fuera; no se afirma paridad global ni audio/FPS/hardware físicos.
QA declarada: original1750 (288 filas/16 PCM, estallido y pasos), regresión150,
callback/observer con ASan+UBSan+LSan, Host SDL/GL y regresión161 literal, más humo
real de carga/guardado/recarga. Resultado oficial en `cierres/RONDA-162.md` al cerrar.
Sin ZIP, subida Drive ni jugable nuevo en esta ronda ordinaria.

# Ronda161 — canal de custodios L-07 / D-12

Fuentes **0.161.0 / base1.7.50 parcial**. Al entrar en una cámara con custodio
activo y sin respuesta se abre su canal de contraseña: tres códigos deterministas,
una sola oportunidad, espera de sincronización y liberación de controles.
PC: 1/2/3, ratón o flechas/mando + Enter/A; Esc pausa, F5 guarda. No se puede
cancelar para combatir sin resolver el canal. Aceptada: custodio desactivado y
restos de chatarra ×3 + Fe/Cu; denegada: sigue la defensa, sin segundo intento.
Los restos se recogen físicamente con la mochila existente; no se abonan CR.
`answer` y `drop` usan el guardado previo; el modal no se persiste ni cambia los
códigos al recargar. La cuenta portable160 sigue única y «VACÍO» aparece primero.
Expediciones se conserva. Locker, fortalezas/oleadas/F0 y paridad global siguen
fuera; tampoco se acredita hardware/FPS/audio/mando físicos. Resultado oficial
en `cierres/RONDA-161.md` al cerrar; sin ZIP/Drive/jugable por rutina.

# Ronda160 — saldo portátil y créditos L-07

Fuentes **0.160.0 / base1.7.50 parcial**. Cofres físicos L-07 y saldo inicial único,
transferible a Session/S0 y consumible por servicios existentes. Native34 es un
envoltorio acotado de Native25–33 literal con cuenta y remanentesCR: no genera
contenido al cargar históricos ni adapta automáticamente guardadosWeb. En el retorno,
Session conserva la autoridad y Surface sólo es su proyección transaccional; los
mundos aparcados y entornos de retorno llevan saldo cero, nunca otra cuenta.
PC: E/X junto al cofre (≤25), tomar1/todos por teclado/ratón/mando; F5 guarda
saldo y remanente juntos. Bolsa llena/favoritas no bloquean CR; sin depósito.
La demo antigua rechaza34 y orienta a **Expediciones**, que se conserva.
Dialogo/locker/fortalezas/oleadas/F0 siguen fuera. Ver `cierres/RONDA-160.md`
para el resultado oficial y lo no probado; sin ZIP/Drive/jugable rutinarios.

# Petición vigente159 — implementar al mayor ritmo prudente

Continuar un bloque funcional integrado y verificable por ronda. Bloque159: cofres D-12 de materiales con stock Surface/Session único y persistencia transaccional; no inventar una cuenta CR portátil. Conservar interiores/LR, cargas, mundos y Expediciones, sin fortalezas/oleadas/F0. Matriz por economía/guardado y escena; un cierre≤15líneas con commit/tag, sin distribución rutinaria.

# Petición vigente156 — mayor bloque funcional prudente

LR-01 entre mundos con claves nativas inequívocas, consulta galáctica y guía/recogida local autoritativa. Probar cargas sin duplicación/resurrección tras viajes y S0, guardar/cargar, controles PC y límites de recuperación; no afirmar ledger global Web. Matriz por dueño compartido, cierre único≤15líneas con commit/tag. Sin retirar Expediciones ni portar fortalezas/oleadas/F0; sin distribución rutinaria.

## Histórico154

Completar acceso legítimo a S0 remotas, servicios pagados, salida/regreso y memoria regional sin duplicar dueños ni perder mundos/recursos. Confirmación distingue cuerpo de llegada y perfil consultado. Matriz por guardado/economía/identidad; cierre único≤15líneas con commit/tag. Mantener Expediciones, fortalezas/oleadas/F0 aplazadas y sin distribución rutinaria.

---

# Petición vigente153 — continuar con el mayor bloque prudente

Primer cruce real de expedición perfilada: débitoRI01 y llegada atómica, conservación de mundos/recursos y regreso. Matriz completa por dueños/codec/economía. S0 remota requiere traspaso propio y permanece bloqueada explícitamente; S0 de origen preservada. No inventar permisos por consultar. Mantener Expediciones, no fortalezas/oleadas/F0, un cierre≤15líneas con commit/tag y sin distribución rutinaria.

---

# Petición vigente152 — siguiente bloque integrado al mayor ritmo prudente

Navegación desde procedencia151 y cotización real1750 en la interfaz jugada; datos de dueño actual, sin adoptar ubicación para legacy ni convertir consulta en viaje. Cruce interestelar persistente pendiente: no fingirlo con cambio de escenario. QA proporcionalCPU/SDL+humo por lectura/presentación privadas, único cierre≤15líneas/commit/tag; sin fortalezas/oleadas/F0, retirar Expediciones ni distribución rutinaria.

---

# Petición vigente151 — continuar al mayor ritmo prudente

- Bloque coherente con consumidor real: perfiles de estrella en expediciones NUEVAS con procedencia explícita y validación de identidad/persistencia. No presentar un selector consultivo como campaña ni adoptar la ubicación de partidas existentes.
- Compatibilidad histórica, recursos actuales y funcionalidades preservados. Matriz completa por frontera de codec/dueños; un cierre≤15líneas/commit/tag. Sin fortalezas/oleadas/F0, sin retirar Expediciones y sin ZIP/Drive/jugable rutinarios.

---

# Petición vigente150 — continuar al mayor ritmo prudente

- Integrar un bloque funcional coherente con consumidor real, con plan anterior al producto. Ambiente acústico normal en Expediciones: clima real, fauna observada y chorro EVA aplicado; sin dueños/guardado/economía nuevos ni fortalezas.
- QA proporcionalCPU/oráculo+SDL/humo, un cierre≤15líneas/commit/tag. Sin informes auxiliares, ZIP/Drive/jugable rutinarios. Conservar originales/historia/partidas y Expediciones; perfiles/campaña normal continúan pendientes.

---

# Petición vigente149 — continuar al mayor ritmo prudente

- Carta orbital local interactiva sobre órbita y permisos existentes; sin iniciar campaña interestelar ni fortalezas. Plan previo/QA proporcional y humo real, un cierre≤15líneas/commit/tag.
- Mantener originales, historia, partidas y Expediciones; sin informes auxiliares, ZIP/Drive/jugable por rutina.

---

# Petición vigente148 — siguiente ronda, ritmo alto prudente

- Bloque coherente de paneles RC-08/astillero/Sistemas RI-01, sin modificar economía/guardado ni habilitar campaña/fortalezas.
- QA enfocada+humo real por presentación privada; cierre único≤15líneas, commit+tag vía script; no informes auxiliares/ZIP/Drive/jugables por rutina. Conservación de originales/historia/partidas y Expediciones.

---

# Petición vigente147 — implementación y cierre realmente ligero

- Reiteración explícita: pruebas enfocadas+humo para cambios acotados; matriz completa sólo hito o dueñoscompartidos/Strata/App/guardado/economía. No rebajar comparaciones ni afirmar pruebas no ejecutadas.
- Un único cierre≤15líneas con cambió/probado/no probado/riesgos/siguiente; commit+tag. ZIP/Drive sólo hitos y una consulta tamañoMD5 tras subir. Ningún jugable salvo petición. Scriptúnico `tools/round_close.py` ya existente.
- No crear informes/actas/verificaciones/recibos/archivosSHA/manifiestos o TAR de evidencias como cierre paralelo. Los logs del arnés son diagnóstico local; no empaquetarlos ni subirlos por rutina.
- Implementación147: compras normalesORBE (TX20/10CR,Cu1/1CR,Fe1/2CR) con matriz justificada por economía. Mantener ritmo alto prudente, plan previo, fortalezas/oleadas/F0 aplazadas y Expediciones conservado.

---

# Petición vigente146 — continuar a ritmo alto prudente

- Cerrar frontera normal1750: oro libreORBE1:1CR, tabla/cotización/UI/nombre/descripcionesES/EN/guía, UNO/TODOS/resto/favoritos/cargo excluido/tope seguro/pagoatómico/guardado/recarga/retorno. Pruebas independientes originales y matriz completa por economía, sin fingir validación con Mesa del hardware objetivo.
- Fortalezas/oleadas/F0 siguen aplazadas. MantenerExpediciones hasta integrar y validar acceso a funciones/partidas en Nueva/Continuar/Cargar; no autorizado retirarlo ahora. Sin nuevo jugable/Drive por rutina, ni repetir limpiezaPOST142.
- Plan antes de producto, bloque coherente máximo prudente y cierreúnico≤15líneas/commit/tag. Conservar historia/oráculos originales137; oro1750 documentado y probado como diferencia explícita, no parchear corpus antiguos.

---

# Petición vigente145 — adoptar base1.7.50; fortalezas aún aplazadas

- Usuario: «actualiza a versión base1.7.50, aunque no implementaremos aún las fortalezas como te había especificado». Adoptar referencia original verificada/identidad/plan; no inventar paridad funcional ni portar F0/oleadas/guarniciones/cofres/silueta/bancosfortaleza mezclados en archivos comunes. CanjeoroORBE1:1 normal detectado y pendiente de implementación económica con matriz.
- Pregunta del usuario: si se eliminará el botónExpediciones al acabar. Respuesta/propuesta: unificar sus funciones enNueva/Continuar/Cargar y retirar la entrada experimental separada sólo tras validación y confirmación del diseño final. **La pregunta no autoriza retirarlo ahora; se conserva y no se elimina funcionalidad ni acceso a partidas.**
- Mantener alto ritmo prudente/cierreligero≤15líneas/commit+tag/planprevio. QA proporcional para esta adopciónsin economía/dueños/formatos; no nueva distribución/subidaDrive por rutina.145noesjugable1750completo. Preservar historia/original137+delta1750/corpus/QA/partidas/última entrega142; no repetir limpiezaPOST142. Operativos externos fueraZIP/Drive.

---

# Petición vigente144 — continuar al mayor ritmo prudente

- Siguiente ronda autorizada. Bloque144 anunciado: integrar carta estelar de consulta enJourney, mapa/rutas/puertos/códigos y catálogo remoto con teclado/ratón/mando. Referencia sin viajes ni consumo; no desbloquear fortalezas/F0 ni afirmar campaña/perfiles137 integrados. Plan antes de producto, no crear dueño/estado de navegación nuevo.
- Fuentes0.144.0/guía137PARCIAL, cierreligero≤15líneas mediante herramienta/commit/tag. QA enfocadaoriginal137/CPU/SDLreal/regresiones/humo. No petición de jugable,32bits,ZIP o subidaDrive.142última entrega,143 cerrada, limpiezaPOST142 completada y no se repite por rutina.
- Preservar fuentes/historia/originales/corpus/partidas/QA/entregas necesarias; operativos externos fueraDrive/ZIP. S0 ordinaria incluida, fortalezas/oleadas/F0 aplazados. Estimación~70%(65–75%)/14–22rondas retenida para revisión por bloques, no restar1porronda.

---

# Petición vigente143 — continuar a ritmo alto hasta límite prudente

- Usuario pide la siguiente ronda de implementaciones. Unidad anunciada: cuaderno de equipo EVA readonly de diez fichas, siete mejoras/tres protecciones, estado/efectos/costes/rutas y navegación PC/mando; pruebas de ausencia de mutación, guardado/recarga y regresión del libro de campo. No cambiar economía ni añadir nave/RI/AC, lectura climática inventada o sistemas excluidos.
- Fuentes0.143.0/guía137PARCIAL, plan previo, cierreligero≤15líneas mediante herramienta+commit/tag. QA enfocadaCPU/SDLGL/humoHost; no nueva entrega/jugable/compilación32/subidaDrive por rutina. Petición de entrega142 ya cumplida y no renovada.
- LimpiezaPOST142 completada por orden: última entrega142 y necesarios vigentes, fuentes/historia/originales/QA/partidas preservados; no repetir limpieza ni restaurar copias antiguas sólo por documentos históricos. Protocolos operativos fuera de ZIP/Drive. Fortalezas/oleadas/F0 aplazados, S0 ordinaria incluida. Estimación70%(65–75%)/14–22rondas retenida hasta revisión por bloques.

---

# Petición vigente142 — alto ritmo + SOLO64bits + proyecto y jugable enDrive

- Usuario: continuar siguiente ronda al mayor ritmo prudente, además compilar64bits solamente y guardar proyecto y versión jugable enDrive. Autoriza estas dos entregas esta vez; no extender el permiso a otras subidas/borrados/permisos/32bits. Mantener fuentes/historia/partidas/originales/QA/122dual.
- Unidad142: proyecciónreadonly de servicios:7mejorasEVA/rangos/efectos/costes/MAX, páginasmódulos/entorno separadas, filtros cotizados, kit20IO y canjes conlibres/lotes/resto/cooldown. Sin modificar economía/formatos/dueños. Plan previo; QAoriginal137/CPU/SDLreal y humo del juego64nuevo/menú normal.
- Cierreúnico≤15líneas porherramienta/commit/tag. Después ZIPfuentes conhistoria/referencias+ZIPjugable64conassets/lanzador/README, cotejar todosmiembros y probar extracción, una consulta remota tamañoMD5 porupload. Operativos externos fuera de ambos. No considerar paridadglobal137/partidasWeb/hardware; fortalezas/oleadas/F0 aplazados. Estimación70%(65–75)/14–22orientativa vigente, no cuenta atrás.

---

# Petición vigente141 — siguiente implementación a ritmo alto hasta límite prudente

- Unidad coherente completa: mejora minera137 con dos rangos y costesCR/Cu/Fe, materiales libres/favoritos, transacción, equipo/dueño actual, excavación real, UI y guardado/retorno/cuerpos naturales. Plan141 previo a producto. No mezclar bancoDEBUG, libro de equipo o perfiles en la misma ampliación de economía/codec.
- Matriz proporcional por riesgo compartido: oráculo137+CPUprincipal+i686+ASanUBSan+SDLGLnormal/instrumentado+humo; fallosOOM/IO/candidatos corruptos y regresiones69/98/120. Cierre≤15líneas exclusivamente mediante herramienta/commit/tag. Sin ZIP/Drive/jugable por rutina.
- Conservar originales/corpus/QA/partidas/historia/122dual. Fuentes0.141.0/guía137PARCIAL, no guardadosWeb ni paridadglobal/hardware. Fortalezas/oleadas/F0 excluidos; S0 normales incluidas. Estimación70%(65–75%)/14–22rondas orientativa retenida hasta revisión por bloques, no cuenta atrás por cada ronda.

---

# Petición vigente140 — ritmo alto y estimación de avance/restante

- Usuario pide continuar implementaciones hasta límite prudente y comunicar porcentaje y rondas restantes. Unidad elegida tras inspección: los cinco muebles/animaciones de servicios S0 originales137 desde Visit real. Plan140 ANTESproducto; sin economía/formatos nuevos.
- QA original137+CPU y SDLGL sobre cinco servicios, compra/reciclaje pagados, controles/foco/pausa/resize/F5reload/nuevoHost; regresión139/84/114/118 y humo. Cierreúnico≤15líneas mediante herramienta/commit/tag; no ZIP/Drive/jugable por rutina.
- Estimación de ingeniería explícitamente provisional por familias/riesgo, no rondas/tests/archivos ni paridadcertificada: ~70% (65–75%) del portPC autorizado;14–22rondas. Incluye pendientes heredados, no sólo delta137. Fortalezas/oleadas/F0/multijugador/táctil fuera; conservar originales/corpus/QA/partidas/historia/122dual y capacidad128MB.

---

# Petición vigente139 — siguiente ronda a ritmo alto hasta límite prudente

- Unidad139: arquitectura de cubiertas normales S0, cámara nave/EVA y puertas/luces/motas, integrada a Visit real. Plan139 antes de producto; no mezclar muebles especializados o mejoras137 con economía/persistencia. Los muebles se señalan explícitamente como arte pendiente.
- QA original137 de comandos/cámara + CPU + SDLGL sobre recorrido/controles/foco/pausa/modal/resize/F5/recarga y humo; regresiones de exterior138/audio84/libro114/viajes118. Cierreúnico≤15líneas con No probado, commit/tag por herramienta. Sin ZIP/Drive/jugable por rutina.
- Conservar originales/corpus/partidas/historia/122dual y capacidad128MB. Fortalezas/oleadas/F0 aplazados, S0 normal incluida. Fuentes autorizadas sin preguntas reiteradas; no inferir hardware/FPS de softwareGL.

---

# Petición vigente138 — siguiente ronda a ritmo alto hasta límite prudente

- Bloque138 tras inspección: exterior de estación S0 normal integrado a Visit vigente: casco/cielo, maniobra visual, balizas y transición de cámara a cubierta técnica. Plan138 previo a producto, sin tocar dueños compartidos/economía/formatos. No presentar arte interior técnico como paridad original.
- QA original137+CPU y SDLGL real sobre escena/controles/pausa/foco/panel/resize/F5/recarga; humo y regresiones afectadas. Cierreúnico≤15líneas con No probado y commit/tag por herramienta. No matriz por costumbre ni ZIP/Drive/jugable ordinario.
- Preservar originales/corpus/historia/partidas/122dual/índicesremotos. Fortalezas/oleadas/F0 aplazados y normales/S0 incluidos; no inferir hardware/FPS de Mesa. Fuentes autorizadas sin preguntas reiteradas.

---

# Petición vigente137 — siguiente ronda a ritmo alto hasta límite prudente

- Bloque137 elegido tras inspección: completar transitorios privados de presentación al paso físico: tono de llegada de materiales al saco y skyAlt137 para sol/cuerpos/nubes. Plan137 ANTESproducto. No cambiar dueños compartidos, economía, formatos ni recursos.
- QA original137+CPU, SDLdummy/GL real, teclado/ratón/mando virtual, pausa/foco/panel/mute/resize/recarga y vuelo/regreso físicos. Regresiones afectadas y humo arranca/carga/F5/reload. Cierreúnico≤15líneas, No probado, commit/tag por herramienta.
- Mantener originales/corpus/partidas/122dual/índicesremotos y capacidad128MB; fuentes autorizadas sin preguntas reiteradas. No ZIP/Drive/jugable ordinario. Fortalezas/oleadas/F0 aplazados y normales/S0 incluidos; no afirmar hardware/audiofísico/FPS con Mesa/SDLdummy.

---

# Petición vigente136 — siguiente ronda a ritmo alto hasta límite prudente

- Unidad136 tras inspección: iluminación de nave137 integrada (Rig preparado, soportes/haces articulados, servo espacial) y confirmación de casco. Plan136 ANTESproducto; dueños/formatos/economía intactos. Audioflyer/vuelo/perfiles/servicios se mantienen como pendientes, no se simula avance por renombrar.
- QA original137+CPU, SDLdummy/GL real/controles/fences y humo arranca/carga/F5/recarga, con regresiones afectadas. Cierreúnico≤15líneas con No probado y commit/tag por herramienta. Sin ZIP/Drive/jugable ordinario.
- Fuentes autorizadas sin preguntar reiteradamente; proteger originales/corpus/partidas/122dual/índicesremotos y capacidad128MB. Fortalezas/oleadas/F0 aplazados; normales/S0 incluidos. No audiofísico/hardware/FPS por SDLdummy/Mesa.

---

# Petición vigente135 — siguiente ronda a ritmo alto hasta límite prudente

- Unidad135 tras inspección: copas dinámicas137 integradas en árboles vivos y caídas manuales/socavado; reloj/weather actuales, también Return. Plan135 previo a producto. Caché binaria acotada; máscaras, economía, formatos y simulación intactos.
- QA original137+CPU, SDLGL por render privado y humo arranca/carga/F5; regresiones de consumidores. Matriz completa sólo por hito o cambios a dueños compartidos. Un cierre≤15líneas con No probado, commit/tag por herramienta.
- Mantener originales/corpus/partidas/122dual/índicesremotos y capacidad128MB. Sin ZIP/Drive/jugable ordinario. Fuentes autorizadas sin consultas reiteradas; objetivo137 parcial, fortalezas/oleadas/F0 aplazados y normales/S0 incluidos.

---

# Petición vigente134 — alto ritmo hasta límite prudente

- Usuario: continuar la siguiente ronda de implementaciones, con ritmo alto sin elevar errores. Unidad elegida tras inspección: biome_music137 completo integrado a JourneyAudio, no módulo preparatorio. Plan134 antes de producto.
- Perfiles/secuenciador independiente, siete timbres nativos, cuevas naturales versus excavadas, fundidos y canal musical/fences existentes. No tocar dueños mecánicos, guardados ni economía; fortalezas/oleadas/F0 fuera, normales/S0 incluidos.
- QA enfocada original137+CPU, SDLaudio/GL/Hostreal+regresiones84/114/118 y humo cargar/F5/reanudar; cierreúnico≤15líneas con No probado y commit/tag. Sin ZIP/Drive/jugable ordinario ni consultas reiteradas de edición.
- Mantener originales/corpus/partidas/122dual/índicesremotos/capacidad128MB. No prometer PCMWebAudio/hardware por pruebasSDLdummy.

---

# Petición vigente133 — continuar implementaciones

- Unidad elegida: cerrar socavado137 de árboles/plantas con hechos confirmados del tick y consumidores reales de caída/flyers. No tocar premios, kernelcompartido ni formatos; snapshotprivado preparatorio del Controller y lotes acotados. Plan133 antes de producto.
- QA enfocadaCPU/oráculo137, SDLGL por render y humo cargar/F5/reanudar; un cierre≤15líneas con No probado, commit/tag mediante herramienta. Casos capacidadllena, galería profunda, precortados y Returnpagado.
- Mantener capacidad128MB, originales/corpus/partidas/122dual/índices remotos. Sin nuevo ZIP/Drive/jugable. Objetivo137 parcial; fortalezas/oleadas/F0 aplazados, normales/S0 incluidos. Fuentes autorizadas sin consultas reiteradas.

---

# Petición vigente132 — alto ritmo hasta límite prudente

- Unidad elegida: atmósfera137 completa de nubes, spriteoriginal+tintebioma+climareal+calidad/lunas/vacío/fade/cacheGL. Presentación privada; sin abrir guardados/economía ni caza-fortaleza. Plan132 antes de producto.
- QA enfocadaCPU/oráculo137, SDLGL por render y humo de cargar/F5/reanudar; un cierre≤15líneas con No probado, commit/tag mediante herramienta. Sin nueva distribución/ZIP/Drive.
- Mantener capacidad128MB, conservar originales/corpus/partidas/122dual e índices remotos. Objetivo137 parcial, fortalezas/oleadas/F0 excluidos; S0/normales siguen en alcance. Fuentes autorizadas sin consultas reiteradas.

---

# Petición vigente131 — implementar y estimar lo que queda

- Bloque coherente: cielo137 con sol por distancia y lunas/padre reales; render privado sin tocar dueños compartidos ni migrar catálogo a medias. Plan131 previo a producto.
- Estimación provisional15–25rondas del delta137 autorizado, base histórica ya portada aparte y fortalezas excluidas. No convertir rondas ni inventario de archivos en porcentaje; revisar horquilla según hallazgos.
- QA enfocadaCPU/SDLGL y humo, cierreúnico≤15líneas con No probado y commit/tag. Sin ZIP/Drive/jugable nuevo; mantener capacidad y originales/corpus/122dual/índices remotos. Fuentes necesarias autorizadas.

---

# Petición vigente130 — siguiente ronda de implementaciones

- Continuar a ritmo alto hasta límite prudente. Unidad elegida: completar feedback de minería/recolección con flyers137 y destinoHUD nativo, sin abrir economía/guardados/fortalezas.
- Conservar QA enfocadaCPU/SDLGL por render y humo cargar–F5–reanudar, un cierre≤15líneas con No probado, commit/tag mediante herramienta. Plan130 previo a edición.
- Mantener workspace por debajo de capacidad: compilados/capturas grandes en.cache excluida, logs/captura compactos persistentes. No restaurarZIPsarchivados por rutina; proteger índice remoto y122dual. No nuevo ZIP/Drive/jugable pedido.
- Objetivo1.7.37 parcial; fortalezas/oleadas/F0/asociados siguen aplazados, normales/S0 intactos. Fuentes necesarias autorizadas sin preguntas reiteradas.

---

# Petición vigente129 — implementar a ritmo alto hasta límite prudente

- Bloque coherente elegido: FX de minería/rotura y tala manual desde resultados reales1.7.37; no limitarse a etiqueta de versión. Sin cambios de guardado, economía, kernel ni fortalezas.
- Mantener QA proporcional, SDLGL por render y humo cargar–F5–reanudar, un cierre≤15líneas con No probado y commit/tag mediante herramienta. Conservar partidas, corpus, originales, respaldo128 y entrega122dual.
- No repetir subidaDrive128 ya completada ni extender esa petición a129. No ZIP/Drive/jugable nuevo en esta ronda ordinaria.
- Siguen exclusiones de fortalezas/oleadas/F0/asociados, selección informativa sin consumo; normales/S0 intactos. Objetivo1.7.37 parcial; fuentes necesarias autorizadas sin preguntas reiteradas.

---

# Petición vigente128 — continuar a ritmo alto y subir esta versión aDrive

- Continuar la siguiente ronda hasta límite prudente; se elige bloque coherente de luz solar/baja luminosidad/linterna/focos1.7.37. Objetivo1.7.37 parcial, no volver a1.6.14 como objetivo ni afirmar migración completa.
- **Esta vez sí subir la versión aDrive:** respaldo de fuentes cerrado y verificado con una consulta remota tamaño+MD5; excepción expresa a no subir por rutina. No equivale a petición de nuevo jugable ni de hito/matrizcompleta. No borrar respaldos ni cambiar permisos.
- Mantener exclusión de planetasfortaleza/oleadas/F0/asociados y mensaje sin viaje/consumo. Destinosnormales yS0 siguen en alcance.
- Fuentes necesarias modificables sin otra consulta; proteger originales/corpus/partidas/entrega122dual y cierres previos. Cierreúnico≤15líneas con No probado, commit+tag vía herramienta.
- QA proporcional por riesgo: enfocadasCPU, SDLreal por render/input y humo cargar–F5–reanudar. Matrizcompleta sólo por hito o dueños compartidos, no por empaquetar fuentes para el respaldo pedido. Linuxi686/SDL2/GL1.4/AtomN270/2GB/GMA950 siguen; sin JSruntime/navegador/shaders/FBO/multijugador/táctil.

---

# Petición vigente126 — Nueva base1.7.37 con exclusión de fortalezas

- Orden explícita posterior: subir la base objetivo a **1.7.37**. Sustituye la antigua exigencia de mantener1.6.14. Migración por bloques verificables; no declarar paridad por cambiar una etiqueta.
- **Excluir de momento planetas fortaleza, combatesporoleadas, estaciónfortalezaF0 y sistemas asociados**: el autor debe corregir sus bugs. Seleccionar esos destinos mostrará «No porteado / En construcción», sin viaje ni consumo; conservar estaciones solares y destinos normales.
- Fuente nueva obtenida y verificada enDrive. No aplicar como orden el documento1.7.29 retirado; eso no bloquea portar la fuente1.7.37 ahora autorizada. Plan vigente `PLAN-1x1-1.7.37.md`.
- Continuar a ritmo alto hasta límite prudente. Ronda126: navegación/política visible y ficha atmosférica, sin cambiosApp/Strata/State/economía/guardado. Fuentes modificables sin otra consulta, preservando originales/partidas/históricos/entrega122dual.
- Mantener QA proporcional, comparaciones intactas, SDL real por UI y humo cargar–F5–reanudar; matriz completa por hito o cambios compartidos. Un cierre≤15líneas con «No probado», commit+etiqueta vía tools/round_close.py/plan nuevo. Sin ZIP/Drive/jugable por rutina.
- SiguenLinuxi686,SDL2/OpenGL1.4/AtomN270/2GB/GMA950, sin navegador/runtimeJS/shaders/FBO/multijugador/táctil. No hardware/FPS acreditados por Mesa.

---

# Petición vigente125 — traje/herramienta y cierre ligero

- Continuar implementaciones a ritmo alto hasta límite prudente, base1.6.14. Unidad coherente: quemaduras/brasas/llamas y tintes de traje/herramienta desde el medio/contacto/marcas actuales, sin abrir estación/campaña a la vez.
- Editar fuentes necesarias sin nueva consulta, proteger históricos/partidas/originales/entregas. No cambiar App/Strata/State/economía/guardado para añadir presentación.
- EnfocadasCPU + SDLHost real/diferencial nativo, regresiones123/124 sin relajar comparaciones y humo cargar–F5–reanudar. Matriz completa sólo hito o cambios compartidos, no por rutina.
- Cierre único≤15líneas con «No probado», commit+etiqueta vía nuevo plan125 y tools/round_close.py. Sin ZIP/Drive/jugable rutinario; conservar entrega122dual.

---

# Petición vigente124 — superficie y cierre ligero

- Continuar con ritmo alto hasta límite prudente, base1.6.14, integrando agua/lava/hielo/huellas existentes sobre el mismo terreno/reloj, sin abrir estación/campaña a la vez.
- Fuentes necesarias modificables sin otra consulta; históricos/partidas/originales/entregas protegidos. Sin tocar dueñosApp/Strata/State/economía/guardado.
- QA proporcional enfocadasCPU/SDLHost y humo cargar–F5–reanudar; regresión123 sin relajar aserciones. No matriz completa rutinaria, ni hardware acreditado por Mesa.
- Cierre único≤15líneas con «No probado», commit+etiqueta vía plan nuevo y tools/round_close.py. Sin ZIP/Drive/jugable salvo petición/hito correspondiente; distribución122dual conservada.

---

# Petición vigente123 y cierre ligero

- Continuar implementaciones con ritmo alto hasta límite prudente, base1.6.14. Integrar ambiente/luz del dueño actual sin duplicar simulación ni modificar recursos/formatos.
- Aclaración expresa: modificar fuentes necesarias para implementar SIN volver a pedir confirmación. Proteger históricos, originales, partidas y entregas; conservar versionesGit.
- QA proporcional: enfocadas + humo (arranca/carga/guarda); matriz completa sólo hito pedido o dueños compartidos(Strata/App/guardado/economía). Esta ronda cambia presentación privadaHost, no esos dueños; SDL real enfocado sí procede.
- UN cierre por ronda, máximo15líneas, siempre «No probado», commit+etiqueta. ZIP/subidaDrive sólo hitos; una consulta tamaño/MD5 tras subir. No nuevos jugables sin petición explícita. Usar tools/round_close.py y un plan nuevo.

---

# Petición vigente122

- Continuar implementaciones con ritmo alto y límite prudente desde121cerrada, manteniendo base1.6.14.
- Unidad elegida: unir terreno/estratos nativos con la expedición actual y excavaciones guardadas, sin reconstruir fieldLayout ni mundo/inventario paralelos. Reutilizar el rasterizador existente y comprobar el atlas/cachés, clipping y lifecycleGL.
- QA nativa/i686/sanitizadores por memoria y caché; SDL/App reales por cambios de escena y recursosGL, preservando controles y navegación vigentes. Oráculo nuevo separado1.6.14, sin regenerar históricos ausentes. Sin jugable implícito, podaDrive ni informe global rutinario.
- Proteger originales/partidas/corpus/entregas119x86_64/108i686 y cierres anteriores. Respaldar y cotejar antes de retirar temporales propios; no repetir121/120 por ZIP/cachéausentes deliberadamente.

---

# Petición vigente121

- Continuar desde fuentes120 cerradas con la mayor integración coherente y prudente, manteniendo base1.6.14 y ritmo alto.
- Bloque anunciado121 tras la consulta visual: unir fondos existentes con el mismo dueño de expedición, reloj/biomas reales, sin duplicar simulación/inventario ni declarar acabado final. No implementar cambios de lógica orbital por adornar el render.
- QA por riesgo: regresión del compositor compartido y consumidores App/Journey, redraw/guardado/foco/calidad/cambio de cuerpo, i686/sanitizadores para cachés y SDL real. Sin jugable de distribución automático.
- Las limpiezas explícitas posteriores120 archivaron históricos y entregas antiguas con cotejo. Conservar los archivos actuales y resolver las rutas históricas mediante sus índices externos, sin repetir cierres/subidas por ausencia intencional. No nueva podaDrive ni estimación global rutinaria.

---

# Petición vigente120

- Continuar con la siguiente ronda de implementaciones a ritmo alto hasta el límite prudente, manteniendo base1.6.14.
- Bloque anunciado: navegación local pacífica desde Return con equipo comprado, mismo recibo/Session vigente, retención íntegra de entornos, cancelación/guardado/control PC. No hostiles, combate, fortalezas ni interestelar.
- QA principal/i686/sanitizadores por ownership/persistencia y SDL real por interfaz; no fullgamebuild/jugable rutinario. Los paquetes119x86_64/108i686 ya entregados se preservan.
- Proteger fuentes/originales/partidas/terrenos/corpus y respaldos; cierre y respaldo verificados, sin nueva podaDrive ni porcentaje global.

---

# Petición vigente119

- Continuar implementaciones a ritmo alto hasta límite prudente, manteniendo base1.6.14. Tras aclarar al usuario que Nueva partida normal no habilitaba vuelo, priorizar integración de esa entrada con el dueño completo de Alondra ya existente, no otro módulo aislado.
- Nueva/Cargar/Continuar desde el menú normal, mismo registro completo/ranuras, creación explícita exclusiva y desmontaje secuencial de App antes del host. Preservar Native antiguos sin migración/sobrescritura automática ni duplicar recursos.
- QA por ownership/persistencia y UI: principal/i686/sanitizadores más App/SDL reales PC, foco/confirmación/guardado/reanudación y regresiones afectadas. Sin cambiar codecs ni prometer combate/interstellar/Return-equipment navigation.
- Fuente119 no cambia el jugable118x86_64 recién entregado ni108i686. No fullgamebuild/distribución rutinarios, podaDrive o nuevo porcentaje global. Proteger entregas/fuentes/originales/partidas/terrenos/corpus.

---

# Petición vigente118

- Continuar implementaciones a ritmo alto hasta límite prudente; se mantiene base1.6.14, sin adopción de1.7.12.
- Unidad elegida y anunciada: navegación local inicial entre planetas/lunas pacíficos desde órbita física, conservación íntegra de superficies visitadas y recursos únicos, confirmación/tránsito/cancelación/llegada/host y guardado conjunto. Equipo comprado/hostiles/interstellar quedan excluidos explícitamente si requieren otra conciliación; no presentar ese límite como campaña completa.
- QA por riesgo ownership/persistencia: arquitectura principal+i686+sanitizadores y SDL real con regresión de consumidores afectados. Oráculo independiente original114 sin reescribir corpus. Fuentes/originales/saves/terrenos/entregas protegidos.
- No podaDrive ni restauración/regeneración histórica por rutina. No porcentaje global, fullgamebuild o nuevo jugable sin corresponder. Últimos paquetes115x86_64/108i686 intactos.

---

# Petición vigente117

- El usuario decide continuar con la versión base actual **1.6.14**, sin adoptar1.7.12. Pide siguiente ronda con ritmo alto hasta límite prudente para evitar errores.
- Unidad elegida: crear una expedición nueva desde el gestor con semilla/origen natural explícitos, generador compartido con App, dueño completo antes de la primera publicación y entrada real al host/guardado/reanudación. Sin exigir Native externo, inventar stock histórico ni disfrazar esa creación de viaje multisuperficie.
- QA por riesgo: principal/i686/sanitizadores, SDL real PC/gestor y App por extracción del generador; negativos/IO/concurrencia/OOM/preservación y oracle original1.6.14 nuevo sin reescribir los históricos.
- Fuentes/originales/partidas/terrenos/corpus/entregas actuales protegidos; no podaDrive ni limpieza histórica repetida. No nuevo porcentaje global, fullgamebuild o distribución rutinaria. Jugables115x86_64/108i686 intactos.

---

# Petición vigente116

- Continuar la siguiente ronda con ritmo alto hasta el límite prudente; integrar lo ya preparado antes de abrir módulos independientes.
- Bloque elegido: importación Native24–30 del gestor con dueño inicial completo desde el primer guardado, incluso EVA lejos de nave, acceso PC de sólo lectura a partidas locales y copia exacta de Journey1–5. Sin teletransporte, inventarios históricos adicionales o nuevos formatos parciales.
- QA por riesgo principal/i686/sanitizadores y gestor/host SDL real; preservar fuentes originales, corpus, partidas, entregas actuales y el índice del historial archivado. No repetir cierres históricos ni reponer archivos retirados por la limpieza autorizada para simular que siguen locales.
- Sin nuevo porcentaje/informe global, poda de Drive o compilación/distribución jugable rutinaria. Últimos jugables pedidos: x86_64 0.115.0 e i686 0.108.0.

---

# Petición vigente115

- Continuar la siguiente ronda con ritmo alto hasta el límite prudente. Bloque integrado elegido: Vesperita natural, extracción/presentación y persistencia completa de identidad/excavaciones en App y Journey, sin resiembras en legado ni terreno editado.
- Native30 sólo completo: conservar todos los bloques persistentes existentes, incluidas modalidades pradera/sondas; no fieldLayout fresco ni stock histórico gastable. QA por riesgo principal/i686/sanitizadores y SDL/App real, referencia original1.6.14 independiente.
- Preservar fuentes/guardados/terrenos/originales/corpus/entregas. Sólo compactación de duplicados propios cotejados; no podaDrive nueva, porcentaje/informe global o compilación/distribución completa rutinarios.

---

# Petición vigente114

- Continuar la siguiente ronda con ritmo alto hasta el límite prudente; integrar preparado antes de añadir mecánicas aisladas. Bloque elegido: libro de campo completo dentro de la expedición vigente, autoridad de cabina, modal PC y lecturas persistentes inicial/regreso, no otra wiki independiente.
- QA por riesgo: principal/i686/sanitizadores para lectura y persistencia; SDL real para teclado/ratón/mando/foco/modal/audio. Original1.6.14 ejecutado en herramientas de prueba, sin JavaScript en runtime del juego.
- Guardados, terrenos, corpus, originales y entregas protegidos; limpieza sólo de representaciones propias cotejadas. No podaDrive nueva, porcentaje/informe global ni compilación/distribución completa rutinarios.

---

# Petición vigente113

- Continuar la siguiente ronda con ritmo alto hasta el límite prudente. Bloque elegido: EVA inicial completa integrada, controles PC y continuidad de recursos/terreno en el primer viaje real, no quitar una barrera sobre un tick parcial.
- QA por riesgo: i686 y sanitizadores por ownership/persistencia; SDL real por escena/input. Mantener recorridos y formatos anteriores, preservar originales/partidas/terrenos/respaldos y limpiar sólo temporales propios cotejados.
- Sin nuevo informe/porcentaje global ni fullgamebuild/jugable rutinario; no nueva autorización de podaDrive.

---

# Petición vigente112

- Eliminar lo no imprescindible del workspace: retirar temporales y duplicados cotejados, compactar evidencias restaurables; preservar fuentes/originales/corpus/partidas/rollback/terrenos/respaldos únicos/entregas protegidas.
- Continuar la siguiente ronda con ritmo alto hasta límite prudente. Bloque elegido: ciclo de carga terrestre del regreso integrado con el State/Session actual, controles PC y persistencia conjunta.
- QA por riesgo, sin fullgamebuild/distribución rutinaria ni informe global solicitado; no autoriza nueva podaDrive.

---

# Petición vigente111

- Continuar la siguiente ronda con ritmo alto hasta límite prudente: integrar escena/input/feedback del suelo ya preparado en110, no añadir módulos aislados.
- Mismo dueño/recursos actuales, desembarco físico, caminar/minar/reembarcar y guardado/carga; mouse/teclado/mando, foco/modales y QA SDL real.
- QA por riesgo; no nueva distribución rutinaria ni porcentaje/informe global solicitado. Preservación y respaldo cotejado; no podaDrive nueva.

---

# Petición vigente109

- Continuar con el mayor bloque coherente y prudente; ritmo alto sin recortar controles críticos.
- Limpiar temporales/duplicados comprobados, con preservación byte exacta de los históricos necesarios.
- La excepción de compilar sóloi686 fue cumplida en108.109vuelve a QA por riesgo: principal, i686 y sanitizadores por ownership; no fullgamebuild ni nueva distribución jugable implícita.
- Prioridad funcional: continuidad terrestre–viaje.109cierra el staging privado integrado de los dueños actuales, sin reconstrucción procedural durante transiciones. EVA libre/archivo ambiental completo siguen pendientes; no Native30/Journey4parcial.
- No nuevo informe/porcentaje global solicitado.

---

# Petición vigente108

- Continuar con la mayor unidad coherente y prudente, ritmo alto sin recortar controles críticos.
- **Compilar un jugable sóloi686 esta vez**, para probar en el hardware objetivo; nox86_64nuevo. Se conservan binarios/entregas anteriores.
- Excepción explícita a la cadencia normal sin fullgamebuild: entregar acumulado actual con QA de la compilación y prueba aislada de hardware, sin afirmar que el sandbox sea el Atom/GMA950.
- El plan vigente es `PLAN-1x1-1.6.14.md`; las menciones anteriores a1.6.11 o a no distribuir implícitamente son históricas. No nuevo informe/porcentaje global solicitado.

---

# Actualización vigente solicitada después de106

- Guía activa: **original1.6.14**, fuente verificada en `reference/original-1.6.14/`; plan `PLAN-1x1-1.6.14.md`. Se conservan1.6.7/1.6.11 y sus pruebas como historia, no se renombran como114.
- Limpieza solicitada: retirar temporales/duplicados prescindibles con cotejo previo; conservar fuentes, pruebas, corpus, partidas, originales, respaldos únicos y entregas protegidas. No es una nueva autorización de podaDrive.
- El cambio de guía no acredita paridad completa. Esta ronda no autoriza otro informe comparativo/porcentaje ni una distribución jugable implícita.

---

# Requisitos explícitos persistentes

- Port exclusivo para PC Linuxi686/SDL2/OpenGL1.4, AtomN270/2GB/GMA950; sin navegador/JS de ejecución/shaders/FBO/multijugador.
- **Sólo controles de mouse, teclado y mando. No implementar controles táctiles ni seguir contándolos como deuda o trabajo pendiente.** Instrucción reafirmada por el usuario al iniciar ronda035. Las fuentes originales táctiles se conservan intactas, sólo como referencia histórica.
- Mantener ritmo alto por ronda, hasta un límite coherente que evite errores; cerrar con QA real, respaldo propio verificado y limpieza autorizada de temporales.
- Demás restricciones y contrato: PLAN-1x1-1.6.14.md (vigente;1.6.11/1.6.7quedan históricos). No extrapolar controles de sistemas todavía no jugables a implementación de esos sistemas.

- Desde049, aprobado por el usuario: rondas rápidas con compilación/pruebas enfocadas de lo afectado, normalmente una arquitectura; no reconstruir juego, ambas arquitecturas, regresión completa ni entrega jugable en cada ronda. Versiones de control al completar sistemas importantes o varias rondas; adelantar pruebas críticas de i686/guardado/renderizado cuando corresponda. Mantener respaldo propio cotejado; distinguir versión de fuentes y binarios anteriores.

- Cambio de guía solicitado: original1.6.11 desde el cierre064; conservar1.6.7 como referencia histórica. Limpiar el workspace de temporales y duplicados prescindibles al terminar, sin eliminar fuentes, pruebas, partidas ni respaldos necesarios.

- Mantenimiento posterior a090: el usuario recompila/prueba el juego en Debian13. Script de recompilación dual i686/x86_64 desde host32/64, dependencias diagnosticadas sin instalación automática. No recompilar el juego aquí por rutina. QA mínima dirigida en rondas normales; amplia por hito/riesgo.
- RetenciónDrive autorizada y aplicada una vez:089+090+último jugable086 y referencias originales; antiguos a papelera recuperable, nunca vaciarla. No interpretar como permiso continuo para futuras podas.


# Continuidad110 de la petición de ritmo alto

- Se trabaja el bloque coherente de modelo terrestre completo, conciliación de recursos actuales y archivo conjunto del regreso. No se interpreta el cierre109 como permiso para habilitar EVA sin persistencia.
- La excepción «sóloi686 esta vez»108 ya terminó;110 usa i686/sanitizadores por riesgo de ownership y archivo, sin reconstrucción rutinaria del juego.
- El siguiente consumidor pendiente es la escena/control real. No se añade soporte táctil, no se altera la guía1.6.14 ni se recalcula el informe global106.

## Ronda155 — horizontes de primera visita (base1.7.50 parcial)
Nuevas superficies perfiladas del gestor y primeras visitas naturales/interestelares fijan ancho según política1750. `CATALOG26 4` guarda procedencia estelar y sello v1/semilla/ancho; recetas2 y envolturas Native26–30/Journey1–9 siguen sus dueños. Lectores anteriores rechazan los nuevos sellos: requieren155. Mundos existentes sin sello conservan ancho/terreno/receta; no hay ampliación ni regeneración al cargar o revisitar. `baseWidth` sigue el catálogo bruto; iolita/geodas/calor usan cuotas escaladas existentes sin entregar minerales a inventario. Cartas por estrella muestran ancho guardado o propuesta de primera visita sin crear Planet ni mutar PRNG/recursos.
Validación/resultado único: `cierres/RONDA-155.md`. Matriz exigida: oráculo original1750 (1728 resoluciones/23 superficies/firma completa, cuotas y sellos históricos/comprometidos), baselines Native literales del tag154, CPU64/i686AtomSSE2/ASanUBSanCPU, SDL/GL1.4 real y humo. Fallos IO/OOM/CRC válido y persistencia de terreno editado/ancho; circuitos locales, saltos, S0 remota y retorno pagado sin duplicar cargas. Sin atribuir PASS fuera del cierre oficial. SDL sanitizado no previsto: CPU sanitizado y SDL real separados. NO probado juego principal completo, hardwareAtom/GMA950/FPS/audio/mando físico, partidasWeb ni paridad/campaña global. Sin ZIP/Drive/jugable ni cierre auxiliar.
Límites: fortalezas/oleadas/F0 aplazadas; contenidos/vestigios extra por horizonte y retornos galácticos aún pendientes. Expediciones no se retira.

## Ronda156 — LR-01 entre mundos, con cargas locales únicas
Índice consultivo de cajas del mundo actual, los mundos locales aparcados y las estrellas visitadas: resumen de cantidad/pilas/favoritas, anclaje y profundidad con clave nativa `(semilla de sistema, raíz/estrella opcional, cuerpo, id local)`. **No se renumeran cajas antiguas ni se adopta el ledger central/ids globales Web**: las cargas siguen en su único entorno Native autoritativo. Historias/recibos duplicados y candidatos de tránsito no se suman al índice. La consulta lee sólo procedencia/RETURN19 de entornos inertes ya validados; no regenera Planet ni guarda materiales en otra autoridad.
Panel LR con páginas PC, guía local exacta guardable y recogida física existente (selección, alcance y capacidad completos; no parcial), enlace a carta estelar preseleccionada o cuerpo orbital local. Consultar no viaja, paga ni recoge a distancia. La selección visual es privada; guiar modifica sólo la selección Recovery del dueño actual, revalidando estrella/cuerpo/id y contexto. Recogida usa el plan original de pilas/favoritas, el mismo dueño de mochila/Session, y no puede resucitar una caja al volver de otro mundo/S0. Sin nuevo formato Native/Journey ni migración silenciosa.
Validación y resultado únicos: `cierres/RONDA-156.md`. Oráculo1750 independiente de `returnPlan/unsealLoad` y cuerpo exacto `localReturns`; baselines byteexact del tag155; matriz CPU64/i686AtomSSE2/ASanUBSanCPU + SDL/GL1.4 y humo, fallos IO/OOM/CRC válido/selección caducada, guardado/recarga y circuitos locales/estelares/S0. Corpus archivales explícitos de cajas y recursos no se afirman obtenidos jugando; regresión113 añade caída fatal y recuperación reales. No se declara PASS fuera del cierre oficial. SDL sanitizado no previsto: CPU instrumentada y SDL real separados.
NO probado juego principal completo ni hardware Atom/GMA950/FPS/audio/mando físicos, partidasWeb, campaña/paridad global. Interiores LR, ledger central Web/ids globales, vestigios extra por horizonte, fortalezas/oleadas/F0 fuera de este bloque. Expediciones se conserva. Sin jugable/ZIP/Drive ni cierres auxiliares.

El circuito156 de recogida pagada y retorno estelar valida combustible de traje mejorado distinto del centinela Native100. El lector MobileReturn instala primero el frame guardado validado antes de proyectar Session; conserva formato e igualdad estricta de recursos, y rechaza discrepancias y exceso de capacidad sin reemplazar la partida viva.

Petición posterior156: continuar siguiente ronda a ritmo alto hasta límite prudente para evitar errores. Implementación normal autorizada; cierre ligero único y QA proporcional al riesgo, sin distribución rutinaria.

## Ronda157 — exteriores de vestigios en primeras visitas
Primeras visitas **perfiladas** del gestor y destinos naturales/interestelares nuevos conservan presencia explícita de exteriores L-07/D-12, incluso cuando no cabe ningún sitio. `Native31` compone geología30 y ecología27–29 sin cambiar Journey1–9. Coordenadas, apoyos y cortes de cúpula (máximo seis por sitio) pertenecen al único entorno del mundo; no se generan al cargar/revisitar ni se añaden a Native1–30. Requiere lector157 para los nuevos31.
El algoritmo1750 de colocación consume una instantánea de reservas **nativas** inmutables: terreno natural/geología actual, nave, flora/fauna y bases de encuentros existentes. No se importa otro fieldLayout ni Selene ausente, ni se afirma paridad global con Web. Los cortes se aplican sin minería ni recompensa y sus apoyos se protegen antes de progresar la herramienta. Superficie GL1.4 con siluetas simplificadas celadón/ámbar y aviso de puerta: **interior aún no porteado**. Sin acción de entrar falsa, cofres, guardias, créditos ni segundo dueño de recursos.
QA exigida: oráculo independiente1750 `placeVestiges/fixedFoot/ruinNear` sobre instantáneas explícitas planas/con caverna y cortes reales; integración nativa/Native31/importación/Manager/guardado/recarga, recorridos natural/Gxx/S0 sin regenerar o duplicar recursos, baseline literal156, rechazoCRC/OOM/IO y minería de apoyo con control negativo. Matriz CPU64/i686AtomSSE2/ASanUBSanCPU + SDL/GL1.4 y humo. Resultado único: `cierres/RONDA-157.md`; no se atribuye PASS fuera del cierre oficial.
NO probado juego principal completo, hardware Atom/GMA950/FPS/audio/mando físicos, SDL sanitizado, partidasWeb/campaña/paridad global. Interiores/cofres/guardias de vestigios, Sol/homeHosts/beacon y fortalezas/oleadas/F0 fuera del bloque. Expediciones se conserva. Sin ZIP/Drive/jugable ni cierre auxiliar.

## Ronda158 — interiores L-07/D-12 y custodios
`Native32` se activa al entrar por primera vez en un exterior31 existente. Conserva visita/posición interior, custodio por sitio (vida, pose y materiales pendientes) y localizadores de cargas interiores. No cambia colocación/apoyos/cortes ni añade vestigios o habitantes al cargar históricos1–31. Journey1–9 mantiene su envoltorio; los nuevos32 requieren lector158.
Entrada E/X desde umbral válido, recorrido100×factor de traje y salida física al mismo umbral (también bajo tierra). Física/ambiente exterior suspendidos en sala; custodios originales1750, tiro de3, pulsos, daño de traje y chatarra/hierro/cobre recuperables según capacidad/favoritas. Se reutiliza `watch_pc` sobre el único Surface/Session transaccional: sin saldo CR, equipo ni mochila alternativos. Perder señal sella la carga mediante Recovery existente con proxy físico en la puerta y localizador `(id local, sitio, x interior)`; sólo la misma cámara a24unidades permite abrir. LR/HUD lo indican como interior, no como baliza exterior; rescate sale de la visita y conserva guardia/carga. No se adopta el ledger central/ids globales Web.
Host SDL/GL1.4 muestra sala y custodio mediante geometría simplificada (no paridad artística Web), EVA/herramienta, avisos de ataque, proyectiles y materiales. Teclado/ratón/mando virtual, cambio de modo por actividad, focos/pausa/modales/generación y audio efímero tras tick aceptado. Proyectiles/aim/temporizadores de ataque no se archivan; recargar reinicia esos transitorios, no la vida ni los materiales del custodio. Cofres dibujados PEND. no interactúan: créditos/cofres y diálogo se dejan para integración posterior del saldo portátil.
QA exigida: oráculo1750 independiente33módulos con3200pasos de combate PC y1440de `walkHab`, baseline literal del tag157 para Native históricos26/30/31 y Journey8/9, integración inicial y retorno con mejoras pagadas/S0, rescate/recuperación de cámara, corrupciónCRC/tipos/OOM/IO/DirectorySync incierto. Matriz CPU64/i686AtomSSE2/ASanUBSanCPU+LSan y SDL/GL1.4/humo. Resultado único: `cierres/RONDA-158.md`; no atribuir PASS antes del cierre oficial.
No juego principal completo/hardware Atom-GMA950/FPS/audio-mando físicos/SDLsan/partidasWeb/campaña o paridad global. Sin cofres/CR/diálogo interior, Sol/homeHosts/beacon ni fortalezas/oleadas/F0. Expediciones se conserva. Sin ZIP/Drive/jugable rutinarios ni cierre auxiliar.

La demo App antigua rechaza Native32 antes de instalar mundo/GL y orienta a importar desde **Expediciones**, donde sí existe el dueño completo y la escena de interiores. Su guarda se prueba contra App real; no equivale a validar o distribuir el juego principal completo.

## Ronda159 — cofres físicos D-12 y remanentes Native33
Sólo abrir un cofre D-12 activa Native33 sobre el mundo31/32 existente; cargar Native1–32 no genera cofres ni modifica sus bytes. `CHESTS33` conserva dos bolsas de ocho huecos por sitio (L-07 vacías, sin autoridad CR), validadas como remanentes por hueco/id/cantidad contra la generación1750 con semilla del cuerpo y tx. Sin depósito, protección de cofres, armario personal ni reroll. El wrapper Journey1–9 no cambia; los nuevos33 requieren lector159. La demo antigua los rechaza antes de instalar mundo/GL: usar Expediciones.
Apertura E/X con EVA libre dentro del mismo D-12 a≤25 del cofre; teclado/ratón/mando eligen tomar1 o la pila (máximo64). El panel congela la simulación y revalida alcance al retirar; respeta mochila llena y pilas favoritas, se cierra con E/X/Tab y al recargar, sin reponer contenido. Save F5/Y conserva incluso la retirada parcial. Los materiales se publican por `commitGround` o `commitSurface` + Session/S0 existentes, no mediante punteros a copias ni una segunda mochila/cuenta. La proximidad no exige matar al custodio: reproduce ese contrato1750.
QA exigida: original1750 independiente180casos/29módulos de generación/traslado, límites25/capacidad/favoritas, Native33/CRC/corrupción tipada/OOM/IO/CAS/DirectorySync incierto, baseline literal158 para Native32 y regresión158, viaje natural/revisita y retorno pagado/S0. Los recorridos de prueba emplean posiciones de vista guardada explícitas junto a puerta y nave; no acreditan transitabilidad continua de kilómetros hasta la cúpula. CPU64/i686AtomSSE2/ASanUBSanCPU+LSan y SDL/GL1.4/humo. Resultado oficial únicamente en `cierres/RONDA-159.md`; no atribuir PASS antes del cierre.
CR de cofres L-07 aplazados: la expedición inicial no transporta una cuenta económica representable; requiere resolver esa autoridad y todos sus traspasos con Session/S0 antes de habilitar cobros. Diálogo, locker, Sol/homeHosts/beacon y fortalezas/oleadas/F0 fuera de159. Sin juego principal completo, hardware/FPS/audio/mando físicos, SDLsan ni paridad global/Web. Expediciones y entregas anteriores se conservan; sin ZIP/Drive/jugable nuevo.


## Ronda165 — interior N01, base1.7.50 parcial
Acceso E / X (o ratón derecho) al N01 terminado, EVA libre en suelo a menos de25 del umbral. Esclusa266 y camarote340: recorrido100×factor de traje, puertas36/229, clamps14 y antirrebote. Salida física al terreno en la escotilla, no a la nave. Dentro se enfrían marcas; NO se ejecutan minería, tiro, física/clima exterior, recarga de combustible ni curación automática. Guardado de sala/x/dirección, con animación reiniciada al cargar como1750. Render nativo GL1.4 simplificado; armario y placa se muestran pendientes, sin inventario alternativo ni acceso al locker regional.
Native36 contiene una visita actual sobre Native35; checksums/longitudes/tipos e identidad ambiental estrictos. Sin visita, Native1–35 y Journey1–9 conservan sus formatos/bytes. El Native ambiental de la visita actual viaja junto al frame físico validado y el único recibo Session; sólo el aparcado inerte elimina visita. No se porta habitation regional ni stock a otros mundos. State y ambos dueños publican candidato completo; controles/UI/audio distinguen hábitat de vestigio. Expediciones se mantiene y la demo antigua rechaza el nuevo Native antes de instalar mundo/GL.
QA requerida por dueños/guardado: original1750 independiente662filas/1280pasos de caminar, corpus164/163 y regresiones literales164/163/161, Native35 y Journey frozen164, Native36 tipado/CRC/recursión/inyecciones, OOM/IO/CAS y DirectorySync incierto, inicial y retorno con kit ORBE pagado; SDL teclado/ratón/mando virtual, foco/pausa/F5/reload y humo. Resultado oficial sólo en `cierres/RONDA-165.md`, sin anticipar PASS. Los fixtures usan vistas físicas archivadas explícitas junto a escotilla; no acreditan travesía continua de kilómetros.
No probado: juego principal completo, SDLsan, hardware/FPS/audio/mando físicos, paridad artística/global, partidasWeb, multiplayer, armario/renombrado. Fortalezas/oleadas/F0 aplazadas. Limpieza de regenerables y respaldo de fuentes en Drive autorizados expresamente en esta ronda; no distribución de jugable ni podas futuras/Drive autorizadas. Preservar fuentes/Git, logs/evidencia comprimida, referencias originales reconstruibles, históricos, entregas, partidas y protocolos externos; estos últimos fuera del respaldo.

## Ronda 166 — Armario N01 por mundo

Expediciones conserva un armario ambiental de ocho huecos junto a x186 del camarote (E/X a distancia ≤25, construcción terminada y EVA libre). Ofrece depósito/retirada de una unidad o pila y protección explícita de favoritas EVA/armario; respeta capacidad y pilas receptoras protegidas. No es el armario regional, no viaja como recurso portable y no concede acceso remoto en S0. Native37 envuelve exactamente Native35/36 con longitud/checksum FNV-1a64 y validación tipada; cargando se cierra el modal sin tocar su contenido. Ambos dueños preparan stock y recibo antes de publicar. Fuentes0.167.0; base1.7.50 parcial. Renombrado/placa, fortalezas/oleadas/F0 siguen pendientes. Sin distribución, nueva limpieza ni respaldo Drive en esta ronda.

## Ronda 167 — Placa y renombrado N01

Placa del camarote en x247±25: E/X abre editor local, sin mover stock ni consumir recursos. Texto SDL/UTF8 y teclado virtual de letras/números/acentos, ratón y mando; Enter firma, Tab/X/B cancela. NFC Unicode15.1 → mayúsculas → A-Z/ÁÉÍÓÚÜÑ/0-9/espacio/punto/guion, recorta espacios y limita a18 como1.7.50. Entrada PC/paste acotada256bytes, sin ICU ni JS en ejecución. El borrador vive solo en Scene: F5 guarda únicamente nombre firmado y conserva borrador, recargar lo descarta. Native38 opt-in sobre35/36/37, checksum FNV64/longitud/validación tipada; nombre propio por mundo conservado en parking/local/Gxx/S0 junto al armario ambiental, nunca título global ni permiso regional. UnicodeData15.1 y licencia en reference/name1750-167; generación reproducible. Fuentes0.167.0/base1.7.50 parcial; sin reclamar paridad global ni multiplayer/claim/fortalezas/oleadas/F0. Sin nuevo jugable, ZIP, Drive ni limpieza. Escalado de texto640 preexistente pendiente.


## Ronda168 — mínimo de resolución y jugable i686 solicitado
Selector: **480×272, 640×360, 800×450 y 960×540**. Se retiran240×135,320×180,400×225 y480×270; las preferencias antiguas inferiores migran al mínimo y las superiores conservan su tamaño. IDs del archivo de ajustes estables; no cambia Native/Journey ni partidas. Fuentes0.168.0/base1.7.50 parcial, Expediciones preservado. Build i686 y limpieza solicitadas expresamente: paquete y verificación aparte después del cierre, sin subida/podaDrive. Conservar originales, partidas, historia, evidencias y respaldos únicos. No se atribuye corrección global de texto640 ni hardware/FPS.


## Ronda169 — ajuste de imagen al tamaño de ventana
El render clásico usa ajuste continuo16:9 al área dibujable, también al maximizar: no espera al siguiente múltiplo entero. Por ejemplo,1024×600 presenta1024×576 centrado, no960×540. No estira ni recorta; conserva solo las franjas necesarias por proporción. El raster interno480×272/640×360/800×450/960×540 no aumenta automáticamente. Ratón e inventario usan el mismo viewport; no se cambian partidas ni economía. Fuentes0.169.0/base1.7.50 parcial; Expediciones y exclusiones se mantienen. Corrección de entrega i686168 reportada en EM250 y limpieza explícita del workspace, sin borrar originales/historia/partidas ni Drive. Hardware físico pendiente de confirmación.


## Ronda170 — legibilidad vectorial en ventanas pequeñas
HUD y etiquetas del panel/gestor de Expediciones usan fuente compacta3×5 de píxeles físicos enteros si la fuente original quedaría por debajo de1px por celda. Avance mínimo4px, acentos españoles y fallback, truncación visible y ajuste de párrafos por ancho disponible. En tamaño nativo o mayor se conserva la fuente original5×7. No cambia geometría de botones, ratón, mandos, estado, economía ni guardados. Fuentes0.170.0/base1.7.50 parcial. Textos ya rasterizados en Canvas/libros no se rediseñan en este bloque; no se afirma legibilidad global. Escalado169/selector168/Expediciones y exclusiones se conservan. Sin nuevo jugable, ZIP, Drive ni nueva poda rutinaria.


## Ronda171 — visor original1750, primer bloque de interfaz

Se retiran el encabezado «VISTA EXPERIMENTAL», las bandas técnicas y la columna permanente. El mundo ocupa el ancho completo con zoom uniforme y recorte vertical centrado; no hay estiramiento ni framebuffer nuevo. Puntería y límites de ratón usan la inversa del mismo encuadre. El visor480×270 superpuesto presenta ubicación/reloj, vida/escudo, propulsión, herramienta, bolsa y rumbo con placas, indicadores e iconos de1.7.50. Tab/Back o MENU abre las acciones; I o la bolsa abre inventario; Esc/Start mantiene pausa, L/LB luz, M/R3 silencio y F5/Y guardado. Los controles consumen el clic antes de usar herramientas. Los voladores de materiales confirmados siguen llegando a la bolsa.

Los paneles de acciones y cierre incorporan las piezas de esmalte originales. **Esto inicia, no termina, la sustitución completa de menús**: inventario, servicios y cuadernos conservan sus operaciones y composiciones nativas previas; falta portar sus distribuciones originales, iconografía completa y gestor. No se presenta un recolor como paridad global. No cambian partidas, economía ni exclusiones de fortalezas/oleadas/F0. Fuentes0.171.0/base1.7.50 parcial; sin nuevo jugable, ZIP ni Drive. Última distribución169 no incluye170/171.


## Ronda172 — inventario original integrado en Expediciones

La lista de carga y su columna de acciones se sustituyen por la ventana de inventario412×214 del original1.7.50, sobre lienzo480×270: rejilla4×4, selección, iconos originales de los19objetos, cantidades/favoritas, detalle y pestañas EVA/ALONDRA. La bodega de32huecos tiene dos páginas reales; el clic sólo selecciona huecos de la página visible. Ratón y render usan los mismos rectángulos. Flechas/stick recorren la rejilla; F/X o Enter/A pasan a acciones; I/Tab/B o X de la ventana cierran sin usar la herramienta del mundo. F5 y los controles de guardar/recargar/descarte/pausa siguen accesibles en una franja PC.

Se mantienen los comandos existentes de enviar/retirar/proteger/coincidencias e instalación RI-01 cuando corresponde, las cantidades nativas1/10/64 y las restricciones reales de cabina, enlace y favoritas. Ver la bodega no concede permiso de retirada. **Adaptación de presentación, no implementación completa de pack_ops**: no se ofrecen mover/ordenar/mitad ni cantidad exacta arbitraria, que requieren otro bloque funcional. Servicios, gestor y otros menús aún conservan composiciones anteriores. No cambian dueños, formatos ni economía. Fuentes0.172.0/base1.7.50 parcial; sin jugable/ZIP/Drive nuevo.

**Informe físico del usuario:** la169 da menos de10FPS en el **juego principal** de una EM250. No es una medición de Expediciones171/172 ni diagnóstico de la causa. El usuario eligió continuar la interfaz antes de investigar rendimiento. El problema queda abierto, no corregido ni atribuido al nuevo HUD; no se conocen aún resolución, ajustes ni perfil de tiempos de esa prueba.


## Ronda173 — cuatro paneles comerciales ORBE originales

En Expediciones, ORBE A-01 sustituye la columna comercial por las cuatro ventanas originales1750 sobre480×270: tienda348×173 con maletínN-01, canje354×180 con las siete filas, loteTX345×155 y metales348×166. Filas, botones y puntero comparten los rectángulos del original; se conservan esmalte e iconos. Seleccionar una fila **no compra ni vende**: la confirmación separada opera sólo sobre el material elegido. Canje ofrece UN LOTE/TODOS; metales compra UNA unidad (Cu1CR, Fe2CR); el lote entrega20TX por10CR con recibo por apertura; N-01 sigue costando20iolitas libres. No se implementa economía nueva ni una segunda cuenta.

Flechas/stick recorren controles; Enter/A selecciona o confirma el control enfocado. Ratón usa los objetivos visibles. Tab/E/Q/B vuelve a tienda o cierra el servicio; Esc/Start conserva pausa. Una franjaPC mantiene guardarF5, recargar, descarte con confirmación y pausa. Eventos de modal, clic vacío, controles deshabilitados y confirmación mantenida no llegan a herramientas ni movimiento. Los límites reales de saldo/espacio/favoritas/bodega/demora se conservan. La selección, los paneles y el recibo de vista son efímeros: cargar conserva los recursos pagados, cierra la vista y exige reabrir físicamente el servicio; no se cambia el formato de partida.

Alcance de esta unidad: presentación e input de esos cuatro paneles, no toda laUI ni nuevas compras. TallerEVA, ingeniería/molino, pausa, gestor y otros cuadernos aún requieren composición original. Sin investigar ni declarar corregido el informe169<10FPS del juego principalEM250; continúa la prioridadUI indicada por el usuario. Fuentes0.173.0/base1.7.50 parcial; sin nuevo jugable/ZIP/Drive.

## Ronda174 — cinco vistas originales de taller e ingeniería

Se amplía la unidad de interfaz a **cinco vistas**: taller EVA (siete ramas, incluida minería), protección ambiental (tres filtros), adquisición RI-01, sistemas RI-01 (vacío/instalado) y recicladora RC-08. Geometría480×270 de1750 y diez sprites de mejora/filtro generados del original; bobina/molino reutilizan el arte nativo original. Ratón, flechas/Enter y stick/A comparten selección y confirmación separadas. Elegir fila o mezcla no consume recursos. El recibo de reciclado exige «OTRO LOTE» antes de confirmar de nuevo.

Los comandos existentes conservan saldo, precios, favoritas, capacidad, cabina y demora: adquirir el núcleo entrega una pieza, no lo instala ni recarga; la instalación sigue en inventario de cabina y la recarga usa sólo termoxita EVA libre. Persisten recursos pagados y mejoras, no selección/mezcla/recibo ni modal. FranjaPC conserva F5, recarga, descarte confirmado y pausa. Alcaudón figura pendiente y **no tiene acción**. Sin cambios de economía, dueños o formatos; no es toda laUI original terminada.

Fuentes0.174.0/base1.7.50 parcial. Pausa, gestor y otros cuadernos quedan para las siguientes unidades. El informe169 de menos de10FPS en el juego principalEM250 sigue pendiente, por prioridadUI explícita; ninguna afirmación de mejora de rendimiento. Sin jugable/ZIP/subidaDrive de esta ronda.

## Ronda175 — gestor/bitácora original adaptado a PC

Diez páginas del gestor usan composición de bitácora1750: ranuras, exploración de archivos, entradas de banco, confirmación de importación, destino de exportación, confirmación de copia, semilla, cuerpos, confirmación de creación y estrellas. Paleta extraída del CSS original `SaveDesk` y estructura cabecera/cuerpo/estado/pie; **adaptación nativa, no copia píxel a píxel del diálogo web**. Se conserva el flujo PC de seis ranuras, los objetivos existentes y el acceso a Expediciones: no se sustituye por los bancos ni el formatoWeb1750.

Proyección de presentación de solo lectura; renderer separado de operaciones. Filas, barra de acciones y ratón comparten geometría. Fuente original a480×270, selección visible y rutas largas abreviadas mostrando también el final en el detalle. Teclado/mando, semilla editable, F5/F6/F7/F8, cancelar predeterminado, rechazo de corruptos, copiar sin reemplazar y apertura del Host mantienen sus operaciones anteriores. No cambia JourneySlots, archivos, guardado, recursos ni el juego principal.

**Orden vigente confirmado:** terminar la interfaz y **después diagnosticar y resolver el mal rendimiento del juego principal en EM250** (informe169: menos de10FPS). Rendimiento todavía pendiente; no atribuir causa ni corrección a esta ronda. Pausa y cuadernos restantes aún no terminados. Fuentes0.175.0/base1.7.50 parcial; sin nuevo jugable/ZIP/subidaDrive.

## Ronda176 — pausa VT-02, recuperación y salida

Pausa centrada con esmalte, tipografía y composición de `hud.renderPause`1750; confirmación de recarga con el marco y los dos botones de `renderSlotConfirm`. AdaptaciónPC: la pausa usa lienzo480×236 y reserva34px inferiores para acción seleccionada, controles y resultado; hasta diez operaciones nativas por página, sin reordenarlas ni suprimir las deshabilitadas. Dibujo y ratón usan los mismos rectángulos; Cancelar sigue siendo la opción predeterminada del descarte, a la izquierda. La recarga confirmada descarta sólo memoria: **no elimina la partida del disco**.

El diálogo de salida conserva sus tres opciones: guardar y salir sólo con durabilidad confirmada, volver por defecto y descartar cambios locales sin borrar disco. Se conservan los comandos, autosave y cercas de generación/foco/soltar controles. Pausa consume el lienzo completo en juego, vuelo, tránsito, S0, inventario y servicios; continuar restaura el contexto subyacente, sin transacciones mientras esté pausado. Placa, armario, cofre, custodio, replanteo y cuadernos/mapas mantienen sus contextos de entrada anteriores; no se añaden opciones web inexistentes de ajustes/radar/multijugador.

Fuentes0.176.0/base1.7.50 parcial. QA y resultado oficial: `cierres/RONDA-176.md`; no confundir Mesa/Xvfb con hardware. **Otros cuadernos y paneles siguen pendientes: la interfaz global aún no está terminada. Después se diagnosticará y resolverá el mal rendimiento del juego principal en EM250**, todavía sin causa identificada ni corrección acreditada. Sin nuevo jugable, ZIP o subidaDrive rutinaria; el jugable169 se conserva.

## Ronda177 — libro de campo y cuaderno EVA a lienzo completo

En Expediciones, el libro de campo conserva el render original ya existente (índice, fichas, iconos, conocidos y sin leer), ahora sobre480×270 completos, sin columna lateral. Ratón y dibujo aplican la misma escala; el pie Índice/Cerrar y K/Enter/flechas/B/Escape mantienen sus acciones. Se añade X explícita en el margenPC. La lectura usa el `BookRead` existente y sólo se persiste al guardar; consultar o dibujar no descubre materiales.

El cuaderno EVA adopta el índice original `gear_panel`1750: siete módulos y tres filtros, iconos originales reutilizados174, niveles y estados del propietario actual, incluidos los no instalados. Las fichas se amplían a456×258 como adaptaciónPC para **conservar íntegros los textos, doce líneas y páginas nativas previas**; no es copia píxel a píxel. Volver, anterior/siguiente y X comparten rectángulos con el ratón. Se permite altura de texto suficiente para no recortar trazos de líneas con acentos. No se añade compra, instalación, medición ambiental ni sistema Alcaudón; `JourneyGearBook` y los comandos de `JourneyScene` permanecen sin cambios.

Fuentes0.177.0/base1.7.50 parcial. Resultado QA oficial en `cierres/RONDA-177.md`. Las pruebas SDL114/143 antiguas presuponen la columna y no se declaran compatibles; se prueban los mismos límites en el Host actual y se conserva la regresión CPU143 literal. **Cartas, mapas y otros paneles siguen pendientes; después de terminar la interfaz se diagnosticará y resolverá el rendimiento del juego principal en EM250**, aún sin corrección acreditada. Mesa/Xvfb no prueba FPS del equipo. Sin ZIP, nuevo jugable ni subidaDrive rutinaria.

## Ronda178 — carta orbital local y ficha LR-01

Carta orbital sobre480×270 completos, sin columna lateral: cabecera y botones originales1750 Cerrar/anterior/siguiente/Viajar, junto al diagrama nativo de época fija. Dibujo y ratón comparten rectángulos; selección, cancelación, confirmación natural y ruta S0 conservan comandos y permisos anteriores. No se añaden colonia, flota o controles web sin operación nativa. El diagrama sigue siendo el nativo, no una reproducción píxel a píxel del original.

LR-01 adopta la ficha centrada376×192 y la llave original `return_art.keyIcon`, con los resúmenes reales de carga sellada, mundo, clave local, protegidas, caída y anclaje. Se mantienen anterior/siguiente, Guiar, Recoger y Cerrar; los enlaces consultivos de estrella/cuerpo pasan a la franjaPC inferior. No hay recogida remota, carga duplicada ni nuevo propietario; capacidad y cámara interior se revalidan como antes. Controles deshabilitados siguen visibles con el motivo del rechazo. El clip local incluye el avance del último carácter y los acentos; las flechas son trazos explícitos para no depender de glifos ausentes.

Fuentes0.178.0/base1.7.50 parcial; QA oficial: `cierres/RONDA-178.md`. Scene, Controller, propietarios, formatos, Atlas y originales/históricos permanecen intactos. SDL149/156 históricos presuponen la columna y no se declaran PASS; QA178 usa el Host actual. **Atlas, confirmación de viaje y otros paneles siguen pendientes: la interfaz global no está terminada. Después se diagnosticará y resolverá el mal rendimiento del juego principal en EM250**; Mesa/Xvfb no acredita FPS del equipo. Sin ZIP, subidaDrive ni nuevo jugable rutinarios.

## Ronda179 — bloque de navegación: cuatro vistas relacionadas

Por petición del usuario se agrupan más implementaciones por ronda: **carta estelar, ficha de sistema, confirmación del salto y confirmación del viaje local**. Las cuatro usan lienzo480×270 y rectángulos compartidos por dibujo/ratón; se conserva la proyección, catálogo y trazado nativo de rutas. No se inventan sistemas visitados, estimaciones minerales, flotas, colonias ni recursos disponibles. La carta distingue el origen guardado de la referencia sin procedencia; Origen, primera Escala, Puerto, Ruta, Código y SOL siguen siendo consultas sin viaje ni cobro. Código muestra coordenadas, no copia partidas.

La ficha de rumbo toma composición, paleta y geometría382×185 de `galaxy_ui.sheet`1750: reserva RI-01, ida y llegada, stock TX libre EVA/bodega, mineral local sin sondear, disponibilidad y S0 ordinaria. AdaptaciónPC: los cuerpos del catálogo se inspeccionan uno a uno en el pie, con nombre, clase, riesgo, inicio, fortaleza aplazada, clima, tamaño y atmósfera; inspeccionar no cambia el arribo fijo del salto. La confirmación explícita nativa permanece, aunque el original no tiene esa segunda decisión; Cancelar predeterminado, guardado y descuento único permanecen en los mismos comandos/propietarios.

La confirmación local adopta la placa380×207 de `atlas_chart.dossier`, con el resumen orbital real y dos botones explícitos. No se muestran las entradas genéricas de libro/EVA/Atlas mientras se confirma: el despachador ya rechazaba abrirlas en ese estado. Fuera de la confirmación se conserva su acceso. La ficha no genera terreno ni estima mineral; solo la confirmación inicia el viaje real. Textos locales admiten el avance del último carácter y acentos completos.

Fuentes0.179.0/base1.7.50 parcial; QA y cierre oficial: `cierres/RONDA-179.md`. Scene, Controller, Chart, propietarios, formatos y economía permanecen literales178. Los SDL152/153/178 históricos con coordenadas laterales no se declaran PASS: QA179 retiene sus casos relevantes y adapta el manejo a los targets actuales. **La interfaz global aún no está terminada; faltan otros paneles. Después se diagnosticará y resolverá el mal rendimiento del juego principal en EM250.** No probado en hardware ni acreditados FPS con Mesa/Xvfb. Sin nuevo jugable, ZIP o subidaDrive rutinarios.

## Ronda180 — interiores: placa, armario, cofres y custodios

Bloque de cuatro familias de interfaz sobre lienzo480×270: **editor de placa N-01, armario local, cofres de materiales D-12 y créditos L-07, canal privado del custodio Lab/Dome**. Placa y cofre conservan medidas/paletas originales1750; el canal reproduce túnel, tres respuestas y cuatro retratos originales (Lab/Dome dormido/despierto), cotejados píxel a píxel. No muestra pistas ni selecciona la respuesta correcta. AdaptaciónPC: armario8+EVA16 en tres columnas, cofre4×2 y acciones directas1/Pila/Protección existentes; no se añaden transferencias ni inventarios propietarios.

Dibujo y ratón comparten rectángulos; se mantienen teclado, mando, pausa, foco, F5 y recarga. El editor muestra la previsualización normalizada y contador del borrador: F5 guarda únicamente la placa firmada. Inventarios protegidos, capacidad, sobrante y pago único siguen gobernados por los comandos originales. Scene, Controller, propietarios, economía y formatos permanecen literales179. La proyección de datos es efímera, no autoridad ni nueva serialización. Ingeniería ya se portó en174 y no se duplica.

Fuentes0.180.0/base1.7.50 parcial; cierre y QA oficial: `cierres/RONDA-180.md`. QA específica incluye oráculoJS original, CPU de mecánicas seleccionadas166/167/159/161 y sus recorridos SDL adaptados al nuevo lienzo (no se declaran PASS los antiguos SDL laterales); regresiones179 (sólo identidad esperada adaptada en scratch),177 y176. Se inspeccionan capturas960×540/640×480. **La interfaz global sigue pendiente, incluido replanteo; después corresponde diagnosticar y resolver el mal rendimiento EM250.** No probado hardware/FPS, audio o mando físicos, i686, sanitizadores ni App clásico completo. Retratos estáticos por estado, no animaciónWeb completa. Sin ZIP, Drive ni nuevo jugable rutinarios.

## Ronda181 — replanteo N-01: terreno, kits y confirmación

La interfaz de replanteo adopta la **placa superior dinámica y los cuatro controles inferiores de `supplyPanel(kind=plan)`1750**, manteniendo el mundo y el plano sin construir visibles. El motivo de terreno válido/rechazado proviene del mismo cálculo nativo; no se vuelve a generar terreno ni se cambian apoyos, accesos o reservas. Se retira la antigua columna y la ayuda obsoleta «placa pendiente».

Se agrupan las vistas de **selección de kit, validación del emplazamiento y confirmación de fundación**. AdaptaciónPC: hasta16 huecos EVA simultáneos en dos filas, cantidades reales, marca geométrica del kit elegido y totales libres/protegidos. No se ofrecen como libres los kits protegidos ni los de bodega. Los controles comparten rectángulos con dibujo/ratón; se mantienen movimiento continuoA-D/stick, desplazamiento16, teclado/mando, pausa, foco, F5 y recarga. El segundo paso conserva Cancelar predeterminado; mover el plano revoca la confirmación. Ni consulta ni selección reservan o consumen stock; sólo el comando existente de confirmación consume un kit EVA. F5 no serializa el plano y recargar lo cierra.

Fuentes0.181.0/base1.7.50 parcial; QA y cierre: `cierres/RONDA-181.md`. OráculoJS original ejecutado para geometría/paleta; corpus y pruebas de mecánicas163/164 seleccionadas, recorridoSDL adaptado de replanteo/fundación y regresiones180 (sólo identidad esperada adaptada en scratch) y176. Casos16kits, sin kits, sólo protegidos, selección del último hueco, rechazo/deshabilitado, no repetición, construcción y persistencia; capturas960×540/640×480 inspeccionadas. Scene, Controller, dueños, simulación, economía, formatos y pruebas históricas permanecen literales180. **No se declara terminada la interfaz global**: quedan otras vistas, avisos de navegación y pulidoHUD; después se diagnosticará y resolverá el rendimiento EM250. No probado hardware/FPS, i686, sanitizadores, App clásico completo ni audio/mando físicos. Sin ZIP, Drive ni nuevo jugable rutinarios.

## Ronda182 — consola de expedición y vistas de recorrido

Bloque agrupado: **menú general de acciones en superficie/vuelo y estación, tránsito local, llegada pendiente y regreso al planeta**. El menú contextual abandona la columna antigua y reutiliza la composición original `hud.renderPause`1750 ya validada en176, sin volver a implementar la pausa. Se conserva el orden de operaciones, diez filas por página, selección, comandos y permisos; dibujo y ratón usan los mismos rectángulos. El encabezado distingue ACCIONES de RECUPERAR ante un fallo de guardado. Las etiquetas largas se abrevian, con detalle ampliado en el pie y estado de almacenamiento separado. Abrir Tab no ejecuta el comando de pausa.

Las tarjetas de recorrido son **adaptacionesPC con esmalte/medidor originales**, no una réplica de una pantallaWeb ni una nueva autoridad. Muestran origen/destino y tiempo transcurrido/restante del modelo real. Llegar al100% no acepta ni entrega automáticamente: se mantiene el guardado previo y la aceptación explícita. Cancelar, aceptar y regresar conservan sus condiciones y recursos; la tarjeta de regreso desaparece sólo al alcanzar la órbita real. Con acciones fijadas por Tab el modelo conserva su comportamiento previo; al soltarlas avanza el viaje. Pausa, foco, inventario, recuperación de fallos y servicios dedicados mantienen prioridad y aislamiento.

Fuentes0.182.0/base1.7.50 parcial; cierre/QA: `cierres/RONDA-182.md`. Scene, Controller, input, dueños, economía, formatos y pruebas históricas permanecen literales181. QA: oráculoJS original de menús reejecutado; CPU de ocho estados reales, páginas, geometría, datos y pureza; SDL teclado/ratón/mando virtual, foco, fallo real de escritura/reintento, cancelación exacta, tránsito natural/S0, llegada guardada, regreso y recarga. Regresiones179/181 con sólo identidad esperada adaptada en scratch y176 literal; capturas960×540/640×480 inspeccionadas. **La interfaz global todavía no se declara completa:** siguen detalles del HUD y revisión de paneles restantes; después corresponde diagnosticar y resolver rendimiento EM250. No probado hardware/FPS, i686, sanitizadores, App clásico completo ni audio/mando físicos. Sin ZIP, subidaDrive ni nuevo jugable rutinarios.

## Ronda183 — detalles del visor y preparación de respaldo

El HUD muestra el **nombre del mundo del catálogo** (no el ID), cacheado para un solo origen, y el **bioma real** bajo el pasajero o la nave. El resumen EVA adopta `Hud.samples`1750: totales por material, orden original, iconos y cola `+N` de tipos ocultos; las pilas favoritas siguen separadas e intactas en el inventario. El botón I conserva su destino. El selector usa el raster nativo original de la herramienta, recortado29×21, con bandas de calor finitas y sin texturas nuevas. Los avisos largos admiten dos filas y no tapan la recuperación. No se añade temporización ni cola de toasts todavía.

Auditoría estática de despachos actuales: inventario172, comercio173, ingeniería174, gestor175, pausa176, cuadernos177, carta/LR178, navegación179, interiores180, replanteo181 y consola/rutas182 ya tienen compositor dedicado. **Esto no acredita paridad global:** siguen pendientes indicadores ambientales del HUD, ayudas multilínea/exploración, colocación y caducidad originales de avisos, y comprobación transversal de pantallas/entrada del App clásico. No repetir estos paneles como si aún no estuvieran implementados. El rendimiento del juego principalEM250 (<10FPS informado en169) se abordará después de completar la interfaz; aún sin diagnóstico ni mejora acreditada.

Fuentes0.183.0/base1.7.50 parcial; cierre/QA oficial en `cierres/RONDA-183.md`: oráculo original1750 ejecutado para1292 resúmenes y diez nombres de bioma, CPU de proyección/pureza/límites, Host SDL real con teclado/ratón/mando virtual/foco/resize/guardado y regresión182 (sólo identidad adaptada en scratch). Se preservan dueños, Scene, Controller, entrada, formatos y economía literales182. Mesa/Xvfb no acredita hardware/FPS; i686/sanitizadores/Appclásico/audio-mando físicos no probados.

**Excepción explícita de esta entrega:** el usuario solicita salvar proyecto y auxiliares en Drive, y limpiar sólo después de verificar los respaldos. El empaquetador toma ahora la versión autoritativa de `build_identity.hpp`, rechaza discrepancias con `active-version.json` y exige commit/tag exactos; no confunde el `package.json` histórico de herramientas167 con la versión del port. Incluye historiaGit, referencias y QA, sin jugable nuevo ni protocolos operativos externos. Inventario, enlaces, verificaciones y resultado de limpieza se registran fuera del proyecto una vez realizadas; no se afirma aquí que una operación futura haya terminado. No se borra contenido remoto.

## Ronda184 — exposición, ayuda completa y avisos del visor

Se agrupan tres mejoras del HUD de Expediciones: **Expuesto / A cubierto / Sellado**, **ayudas multilínea completas** y **cola de tres avisos** con duración2.6s/desvanecido final0.55s. El indicador consulta el techo actual de toda la anchura del traje, incluidos costura e hielo colisionable; apertura/cierre es cubierta, N-01 y estación son estancos y las cámaras Lab/Dome sólo cubiertas. No se inventan porcentajes ambientales, inmunidad, daño ni progreso de exploración.

Ayudas y mensajes usan el ajuste de palabras y búsqueda de huecos del original1750: las placas, controles, saco, indicador, recuperación y ayuda inferior son obstáculos. Se priorizan los avisos nuevos; si un texto no cabe, no invade otro control. La ayuda ya no pierde su final por un truncado de una sola línea. Se retira únicamente el antiguo textoHP/ESC duplicado que asomaba detrás del visor en N-01 y cámaras; salud/escudo siguen en el HUD y la ayuda recuerda que N-01 no cura.

La cola es presentación efímera, no un nuevo registro: envejece sólo con frames válidos del Host, nunca al dibujar. **AdaptaciónPC explícita:** el reloj se detiene sin foco o con el HUD oculto por un menú/diálogo, para no perder avisos sin verlos. La última explicación de `notice()` se conserva en menús y errores aunque caduque la tarjeta; no desaparece un bloqueo de guardado. Repetir un guardado real con el mismo texto crea otro aviso, mantener F5 no lo repite; un guardado sin cambios no inventa éxito nuevo. Recargar descarta la cola anterior y un Host nuevo no recupera toasts guardados. Autoguardado produce sólo el mensaje final, no dos tarjetas.

Fuentes0.184.0/base1.7.50 parcial; cierre/QA oficial `cierres/RONDA-184.md`. Oráculo fresco con1377 casos ejecuta `words`, `notice`, `exposureAt`, `exposureBadge` y `Hud.toast/update` originales; CPU de ajuste/geometría/colisiones/pureza y Host SDL real con F5, autoguardado, fallo real de escritura/reintento, menú/foco/mando virtual, recarga e interiores. Regresiones183/182 conservan sus aserciones y sólo adaptan la identidad esperada en scratch. Capturas960×540 y640×480 inspeccionadas. Scene, Controller, entrada, propietarios, formatos, economía y tests históricos permanecen literales183; `exposure.hpp` se reutiliza sin cambios.

**No se declara aún paridad global de interfaz.** Falta revisión transversal del App clásico y de pantallas/indicadores restantes; no se ha añadido exploración persistente por un cambio visual. Después corresponde diagnosticar y resolver el informe169<10FPS del juego principalEM250. Sin medición de hardware/FPS, i686/sanitizadores/App clásico completo ni audio/mando físicos. Cierre ligero, sin nuevo ZIP, jugable, subidaDrive ni poda de históricos; el respaldoDrive verificado sigue siendo183 y el último jugable169.

## Ronda185 — entrada dinámica, partidas y ajustes

La portada y Jugar ya no dependen de un raster de seis filas parcheado para mostrar una séptima. `Frontend::title/rect` utiliza la geometría original1750 de consola y teclas de esmalte, con **siete acciones nativas de raíz y seis de Jugar**, selección y ratón en los mismos rectángulos, y etiquetasES/EN. Se conservan los accesos experimentales, el orden/semántica de acciones y los recursos de fondo/nave anteriores; no se habilita tripulación multijugador ni fortalezas.

Las ranuras normales y su confirmación usan el mismo esmalte con detalle/diagnóstico acotado por palabras y glifosUTF8, sin perder Cancelar predeterminado ni permitir reemplazar ocupadas/corruptas. Los erroresPending ya no desbordan con una palabra larga. Ajustes mantiene sus tres páginas y todos los controles nativos: textos acotados, identidad vigente y retirada del rótulo genérico obsoleto de efectos pendientes. No se añaden opcionesPortal sin consumidor.

Fuentes0.185.0/base1.7.50 parcial; cierre/QA oficial `cierres/RONDA-185.md`. Oráculo1750 fresco1599casos; pruebaApprealSDL con teclado/ratón/mando virtual/foco/640×480y960×540, estados/config y disco, crear/cancelar/continuar; regresión119 completa con órbita física/F5/Cargar/Nativeantiguo/rechazo de fuente cambiada, regresión184HUD sólo identidad adaptada y aserciones históricas de ajustes con vectores1750 frescos (golden167 ausentes, no fingir restauración). Se preservan `main.cpp`, acciones/eventos/IO deFrontend, controles/valores deSettingsUI y todos los dueños/economía/formatos/entrada, además de assets y tests históricos.

**Auditoría real y siguientes pasos:** `reference/INTERFACE-AUDIT-185.md` distingue consumidores ya compuestos de vistas todavía heredadas: HUD/pausa/mochila/cuaderno/recuperación del App clásico, ayuda y páginas secundarias, selección experimental y funcionesPortal/exploración pendientes. No se declara paridadglobal ni interfaz finalizada. Después corresponde diagnosticar/resolver el mal rendimientoEM250; sin hardware/FPS, audio/mando físicos, i686/sanitizadores o recorrido jugable completo del App clásico acreditados aquí. SinZIP/subidaDrive/jugable/limpieza rutinarios; respaldoDrive183 y último jugable169 conservados.

## Ronda186 — visor y pausa del App clásico

El laboratorio terrestre conserva su acceso y su estado nativo, pero sustituye las bandas técnicas por placas de ubicación/bioma/reloj, vida/escudo habilitados, propulsión real, muestras EVA, herramienta, exposición, ayuda contextual completa y aviso ajustado. El dibujo consulta `surface::State` por referencia constante: no crea un Journey ni otro propietario, ni inventa exploración o medidores deshabilitados. Se reutilizan las piezas visuales1750 con adaptaciónPC para respetar los hotspots existentes de herramienta, lámpara, libro, catálogo y LR. La leyenda de mochila es informativa; no simula un botón de ratón.

La pausa usa las seis acciones nativas en geometría compartida por dibujo/ratón: continuar, guardar, cargar, ajustes, ayuda y título/autoguardado. Se preservan literalmente los manejadores, simulación, formatos, repositorios, economía y entrada. Las ayudas emplean glifosUTF8 originales en vez del emisorASCII antiguo; si aparece la notificación del cuaderno, se sitúan encima sin taparla. Avisos conservan su temporizador previo, sin nueva cola o persistencia.

QA de186 en `cierres/RONDA-186.md`: oráculo fresco1750 para44 casos de lectura y pausa; CPU de límites, conservación, sistemas deshabilitados y glifos; ABIi686 y ASan/UBSan CPU; AppSDL/OpenGL1.4 real con seis acciones, guardado/carga/autoguardado, ratón/teclado/mando virtual y640×480/960×540. Regresiones de entrada185, título119 y guíaApp conservan aserciones; sólo se adaptan identidad esperada y símbolo de entrada en scratch. No equivale a matriz jugable global ni SDL32/sanitizado.

**Pendiente:** mochila/cuaderno/LR/carta del App clásico y páginas secundarias/selección experimental; véase `reference/INTERFACE-AUDIT-186.md`. No se declara interfaz completa ni paridadglobal. Después corresponde diagnosticar y resolver EM250<10FPS: esta ronda no mide hardware ni acredita mejora de rendimiento. Sin nuevo jugable/ZIP/Drive/limpieza; entregas169 y respaldo183 preservados.

## Ronda187 — paneles clásicos de carga, cuaderno y recuperación

Se conserva la composición ya existente de mochila/bodega y biblioteca, comprobada de nuevo contra el original1.7.50, en lugar de sustituirla sólo por estética. Mochila acota botones, nombre/cantidad y notas por glifosUTF8 sin recortar el diagnóstico almacenado; el enlace de una esclusa en movimiento ya no se rotula «Sin enlace». Biblioteca conserva sus19 fichas bilingües, lectura explícita y botones originales; el ajuste de palabras largas respeta los límitesUTF8 y los nombres no invaden la marcaNUEVO. **Adaptación compatible:** los IDs nativos mantienen su orden histórico (vesperita18), no se reinterpretan según el ordinalWeb.

La fichaLR del App clásico adopta el marco376×192 y la geometría original de acciones/paginadores, con arte de llave1750 reutilizado y caja física ampliada. Muestra índice/total, señal consultada frente a señal guiada, caída, columna/profundidad del anclaje y resumen de carga; los paginadores ahora son visibles y emplean los mismos botones que el ratón. Guiar/Apagar no recogen ni viajan. En la caja física, el diagnóstico de huecos faltantes y la recogida local siguen en sus propietarios anteriores. No se inventan nombres de mundo/estrella: este laboratorio sólo posee registros locales, indicados expresamente como tales.

Fuentes0.187.0/base1.7.50 parcial. QA y cierre en `cierres/RONDA-187.md`: oráculo1750 fresco84casos (geometría y textos por IDs estables, arteLR), CPU de conservación/ajuste y AppSDL/OpenGL1.4 con arrastre, cantidades, accionesLR, caja llena/reintento/recogida única, lectura explícita, foco, mando virtual, redimensionado y guardado/cargaNative byte a byte. Regresión histórica de punteroApp intacta, regresión186 sólo identidad esperada adaptada en scratch y regresión177Host literal por el consumidor compartido de biblioteca/guías. `main.cpp`, manejadores, dueños, formatos, economía, datos y tests históricos permanecen literales186.

**Pendiente de interfaz:** carta/consola clásica y pantallas secundarias (apertura/intro, controles, créditos, semilla experimental, ranurasNative y transferencias). No se declara paridadglobal ni App clásico completo. Después se diagnosticará/resolverá EM250<10FPS, aún sin causa medida; esta ronda no acredita hardware/FPS, audio/mando físicos, i686 ni sanitizadores. Sin nuevo jugable/ZIP/Drive/limpieza; respaldo183 y entregas169 preservados.

## Ronda188 — páginas secundarias de entrada y gestión

Fuentes0.188.0/base1.7.50 parcial: controles y créditos dinámicos con marcos/botones1750 compartidos por dibujo/ratón; título de créditosescala2. El origen experimental conserva sus nueveacciones y borrador, ahora con esmalte y etiquetas acotadas; no sustituye la creación normal ni elimina acceso experimental. Slots/ConfirmNative ya compuestos como1750 conservan su diseño y acotan metadatosUTF8/miniaturasmalformadas. Selección/ruta/revisión de transferencias usan placas/actionKey1750, cursorUnicode visible y errores acotados sin alterar el dato almacenado.

`reference/INTERFACE-AUDIT-188.md` documenta la frontera y QA. `main.cpp`, manejadores/IO deFrontend, modelos, formatos y propietarios siguen literales187; el helper compartido sólo añade los signos originalescontact/resume. QA enfocada contraoriginal1750 fresco, AppSDL/GL14, flujoreal guardar→exportar→importar→cargar, no-clobber/cancelaciones y regresiones185/119/187/puntero más exchange histórico con fixtures1750 aislados; resultados oficiales en `cierres/RONDA-188.md`.

**PendienteUI:** carta/consola clásica y auditoría dedicada deapertura/intro; no son pendientes completoslos paneles186/187 ni FullSlots/FullConfirm/Settings185. No se declara paridadglobal, i686/sanitizadores, hardware/FPS ni audio/mando físicos. EM250<10FPS sigue despuésdeUI, sin mejora acreditada. Sin ZIP/Drive/jugable/limpieza; respaldo183 y entregas169 preservados.

## Ronda189 — carta consultiva clásica y vistas relacionadas

Fuentes0.189.0/base1.7.50 parcial: carta local/remota, plano de salas y atlas del App clásico comparten ahora el tratamiento original1750 de carta/botones, conservando proyección, controles y acciones nativas. Fondo determinista90estrellas, órbitas/selección/anillos, información real acotada por glifosUTF8 y planos con puertas reales. S0ordinaria y fortalezas aplazadas se distinguen expresamente. El atlas no altera elrender compartido conJourney: sólo se adaptan aquí sus etiquetas/teclas; C/X es leyenda de copia por teclado/mando, no botónratón inerte.

`reference/INTERFACE-AUDIT-189.md` detalla adaptaciónPC y límites. `main.cpp`, Frontend, `stellar::Chart`, propietarios, modelos, entrada/acciones/hit y formatos permanecen literales188; sólo cambia el dibujo deConsole mediante compositor sin estado. QA original1750, CPU64semillas, regresiones59/66, AppSDL/GL14 y Host179, guardado/cargaNative real y consulta local→plano→atlas→sistema→volver; resultados oficiales en `cierres/RONDA-189.md`.

**PendienteUI:** auditoría de apertura/introChoose/Ready/Film, arte editorial y correcciones de revisión integrada. La estimación comunicada de10–15% restante era aproximada **antes de189**, por bloques, no una certificación deparidadglobal. No se afirma pixelperfect de cuerpos/mapas ni modelo deexploración inexistente. EM250<10FPS sigue después deUI, sin causa ni mejora medida. Sin i686/sanitizadores, hardware/FPS ni audio/mando físicos, ZIP/Drive/jugable/poda; respaldo183 y entregas169 preservados.

## Ronda190 — apertura e introducción auditadas

Fuentes0.190.0/base1.7.50 parcial. `reference/INTERFACE-AUDIT-190.md` registra el cotejo original1750:20variantes completas de cabina ylogoRGBA exactos, fuentes de introducción/arte/música sin diferencias funcionales desde167. No se reexporta arte que ya coincide. NuevoOpeningUI comparte las geometrías de apertura y compone las teclasFilm por primitivas: leyendaB con mando,ESC con teclado/ratón, mismacaja para dibujo/hit y opacidad0.81/0.94 segúnhold. No cambia el flujo originalChoose→Film, interrupciónpending→Ready, done→Title, replay ni las operacionesexperimentales.

Todos los propietarios/modelos/formatos y `main.cpp` literales189. Frontend sólo incorpora estado efímero de leyenda y usa targetscompartidos; resto deacciones/eventos/IO literal189. Film sólo sustituyeFilmKeys, preserva dibujos/montaje/máscara/menúposterior; activosbinarios y pruebasanteriores intactos. QA incluye oráculofresco, CPU, startuphistórico con vectores1750 etiquetados enscratch, AppSDL/GL14 real conES/EN/coldresume/mando/foco/640960, NativeF5/F9byteexacto y regresiones185+119/188. Resultados oficiales: `cierres/RONDA-190.md`.

**PendienteUIactual:** revisiónintegrada final de menús/paneles/transiciones, correcciones que descubra y límites dearteeditorial/adaptaciónPC. Apertura ya no es bloqueentero pendiente, tampoco185–189. No se declara UIcompleta ni paridadglobal; estimación10–15%eraorientativaantes189, no se recalcula mecánicamente. Reducciónmovimiento/alternativasemántica necesitan consumidorPCfuncional, sin controlesinertes. DespuésUI: diagnosticar yresolverEM250<10FPS, aún sin causa ni mejoramedida. Sin i686/sanitizadores, hardware/FPS/audio-mando físicos/campañacompleta, nuevojugable/ZIP/Drive/poda; entregas169/respaldo183 conservados.

## Ronda191 — revisión integrada de capas y transiciones

Fuentes0.191.0/base1.7.50 parcial. La revisión integrada ya se ejecutó: **no queda pendiente entera por repetición del inventario anterior**. `reference/INTERFACE-AUDIT-191.md` distingue los consumidoresAppclásico/Hostnormal y los límites reales. Se reprodujoRED el avisoL:LLAVES que volvía a pintarse encima de la guía abierta sobre mochila; un guardread-only evita la pinturaLR con ayuda/ajustes delante. El pieTitle/Play usa las cadenas1750 de teclado/mando con vueltaESC/B; ignora mousemotion0, elimina leyendaB aldesconectar y actualiza lacaché tras elbarridoFilm por dispositivo. Acciones, guardado, simulación, formatos y propietarios literales190; enmain sólo cambia esa condición de pintura.

QA oficial en `cierres/RONDA-191.md`: seis grupos por gate de main, CPU64/i686AtomSSE2/ASanUBSanLSan conregresiónCPU186literal, AppSDL/GL14 real ES/EN640960 y ruta mochila→guía→ajustes→LR→carta/atlas→pausa→F5/F9byteexacto→F10→Title/coldboot. Regresiones190/185/119/188/guíaPC/187/puntero y Host182 normal(rutas/arribos/checkpoint/reload/falloIO) preservan aserciones; adaptaciones de identidad/main sólo en scratch. No AppSDL32/sanitizado ni hardware/FPS por compilarCPU32.

**Pendientes delimitados:** presentaciónaccesiblePC (movimientoreducido/señaleditorial y equivalente noDOM con consumidorreal), delimitación de diferenciaseditoriales/adaptacionesPC antes de afirmarUIglobalterminada. No controlesinertes ni unificaciónfinal que retireelaccesoexperimentalsinconsentimiento. No repetirfamilias185–190 ni la revisiónintegrada como bloquesenteros pendientes. Laestimación10–15%eraorientativaantes189, sinporcentajenuevo. EM250<10FPSdespuésUI, aún sincausa/mejoramedida; fortalezas/oleadas/F0aplazadas,S0ordinariaconservada. Sinjugable/ZIP/Drive/poda;entregas169yrespaldo183intactos.

## Ronda192 — movimiento reducido de portada, alcance explícito

Fuentes0.192.0/base1.7.50 parcial. En **Ajustes → Gráficos → Portada** se alterna animada/reducida; preferencia persistente independiente de partidas/config/opening. Reduce despliegue, franjas y vaivén enTitle/Play según1750, conservando el reloj editorial y todos los accesos. No alteraFilm, sus tiempos, audio o salto, ni juego/portal. ErrorIO visible, efecto de sesión conservado. No se presenta como modo global ni como soluciónFPS.

QA y límites: `cierres/RONDA-192.md` y `reference/INTERFACE-AUDIT-192.md`. Oráculo12929tiempos, CPU26007, settings histórico literal790 con vectores1750 frescos, AppSDL177+reg190130 y humo85, GL0; teclado/ratón/mando virtual, ES/EN640960, coldboot/IO, conservación de estado y discoF5/F9. Sin i686/sanitizadores/hardwareFPS/audio-mando físicos/campaña completa/lectores de pantalla/detectorOS. NoZIP/Drive/jugable/poda.

**Pendiente concreto:** alternativa semánticaPC para asistencia real (AT-SPI/UIA u otro consumidor funcional), no satisfecha por dibujar foco o imprimir texto. La auditoría delimita las diferencias de arte/flujoPC; no declara UIglobal terminada. Revisiones185–190 y transversal191 ya hechas, no repetirlas enteras. EM250<10FPS sigue después deUI, sin causa ni mejora medidas. Accesoexperimental conservado; no unificación final sin consentimiento; fortalezas/oleadas/F0aplazadas, S0ordinaria incluida.

## Ronda206 — primera adaptación gráfica prioritaria
Contextos de biomas y112filasRGBA del cielo integrados enJourneyBackground, con mezcla estática sinheap usada también porclima. Claves porcontenido completo/ancho/foco ymezcla/luz/space exactos; memoria acotada, sin cambiar calidad/simulación/resoluciones/guardados. Contrato `reference/BACKGROUND-CACHE-206.md`; cierre206 ylogs identifican resultados reales. No completar por declaración bloques52/53/55; prioridad siguiente índices53/55. Sinjugable/Drive ni afirmacionesFPS físico.

## Ronda207 — vegetación indexada
Orden expresa: continuar e intentar terminar todas las optimizaciones gráficas. Bloque207 aplica buckets circulares al render53 yselección/socavación nativas55, manteniendoorden, costuras, reglas dehit nativas, talados/replantados yloot. No confundir APIWebnearest con elhitinverso nativo. ContratoFLORA-INDEX-207 y cierre207 delimitan pruebas. Restantes51/52/54/56 yotros consumidores55 deben revisarse, no declararse hechos por terminar207.

## Ronda208 — diagnóstico opcional y pendientes honestos
Host expone 240muestras/6timersCPU/p95p99 ycontadoresreales aterminal medianteVOYAGER_DIAGNOSTICS=1, sinHUD/persistencia/defaultscambiados. Consultar contratoGRAPHICS-DIAGNOSTICS-208 ycierre208. Auditoría52:perfilconstexpr ycontextosCanvasinexistentes; arcoWebaúnsinarte.56JourneycubiertoperoAppclásiconoadaptado. Intentar acabartodo NOautoriza llamar terminados51/55global/52arco/56global sinintegrarlos niprobarlos. No escala inerte ni calidadadaptativa automática.

## Ronda209 — optimización opcional sin fallos nuevos de cosecha
Elíndice es una optimización:no reservarmemoria no debe interrumpir la socavación después deexcavar. Antebad_alloc alconsultarlo, recorrercoleccióncompleta conreglasoriginales, sinaproximar ni repetircalls/loot. ContratoFLORA-FALLBACK-209 yQApropia; noalterarpruebashistóricas207 paraocultarelcontratoOOMsustituido. Siguenpendientes51/52arco/55otros/56Appclásico.

## Ronda210 — opciones gráficas sin degradación por defecto
Controles independientes de efectos integrados en pausaHost con consumidores reales y persistencia separada; PRESET conserva incluso diferencias nativas históricas de viento/blend/glow. Cero partículas debe conservar velo y no cambiar simulación. Elegir preset desde pausa restablece herencia. Contrato GRAPHICS-EFFECTS-210 delimita alcance. Todavía no45/ilimitado, escala interna real/adaptativo ni pantallaAppclásico/portada; intentar completar conjunto no equivale a declarar todas las optimizaciones terminadas.

## Ronda211 — límite de presentación sin acelerar simulación
30/45/60/ilimitado enApp/Host; configuración separada de partidas. AcumuladorApp intacto, entryHost/gestor pasan de dt variable porframe aSTEP60Hz existente/cap.05/max3 para desacoplar dibujo. QA render-only debe seguir con0updates ysinmutación de registros. No afirmar trayectoria idéntica a integración anterior variable niFPS físicos. Escala interna real/adaptativo y rutas restantes siguen pendientes. Contrato PRESENTATION-PACING-211.

## Ronda212 — escala interna real y adaptación opcional
Host/gestor:50–400% por25, HUDnativo, techo manual y adaptaciónOFF de fábrica;100%bypassGL. FBOEXTdetectado/noasumirsoporte, memoriaacotada/fallbacknativo/estadoefectivoyreintento. Preferencias aparte, nozoom/nuevasresoluciones/guardados/simulación. Usuario rechazó propuestas de selectorbackendSDL: mantenerOpenGLsinselector. No afirmarAppclásico/portada ni todo51 terminado. Contrato WORLD-RESOLUTION-212.

## Ronda213 — contextos gráficos clásicos sin reducir calidad
Prioridadgráfica: completar consumidoresreales. SceneArtcielo/vegetaciónvisible optimizados porvalores, salidaexacta212 yfallbackOOMsinreplay; no cambiar main/State ni presets/simulacion/input/partidas/resoluciones. Noequiparar53nativoconportglobal51–56;nocachedearcohuérfana,noselectorSDL descartado. Contrato CLASSIC-RENDER-CONTEXT-213.
