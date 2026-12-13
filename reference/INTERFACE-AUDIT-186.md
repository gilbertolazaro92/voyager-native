# Interfaz — actualización186

Complementa la auditoría185 sin reescribirla. Fuentes0.186.0/base1.7.50 parcial.

## Bloque implementado
- Visor de superficie `App::render` / `ClassicHUD`: estado nativo real, placas1750, vida/escudo sólo habilitados, Jet/nave, muestras/herramienta, exposición, ayuda y aviso existente. Sin crear Journey ni persistencia explorada.
- PausaGame: seis acciones nativas, composición1750 y misma geometría por dibujo/clic. Se amplía la placaoriginal a la altura necesaria para seis filas (480×270); no se porta menú táctil.
- TextoUTF8 emitido con los spansUI originales; no se modifica el renderizadorASCII general ni las pantallas heredadas. Se conserva el temporizador de avisos del App, no se replica la colaHost184.
- AdaptaciónPC deliberada de posiciones: reserva los hotspots heredados de herramienta/lámpara/libro/catálogo/LR y la notificación del cuaderno. Ayuda se desplaza cuando ésta aparece; la ruta no añade exploración inventada. Etiquetas de laboratorio/identidad no fingen juego final.

## Protección y QA
`check-classic186.py` exige literalidad185 de todos los src/tests anteriores salvo identidad y regiones de dibujo/pauseBox declaradas de main.cpp; conserva handlers, simulación, configuración, dueños, formatos y assets. Por tocar main.cpp el cerrador exige seis grupos: oráculo/auditoría, CPU64, CPUi686, CPUASanUBSan, AppSDL y humo real. No se compila un ejecutable distribuible. Las regresiones185/119/guíaApp se ejecutan con aserciones previas; adaptaciones de identidad/símbolo en scratch se documentan en el checker.

Oráculo44:32readouts (8valores×2sistemas×2idiomas) y12pausas (6selecciones×2idiomas), ejecutando funciones originales1750, no goldens generados por C++. No acredita igualdad de todas las placas o todos los píxeles de la pantalla. QA compara primitivas y textos de ese subconjunto y comprueba límites/pureza/layout del compositor.

## Pendientes reales (sin afirmar paridadglobal)
- AppGame: mochila/bodega, cuaderno, recuperaciónLR/carta siguen compositores anteriores. Se comprueban sus accesos, no se declaran recién portados.
- App y Frontend: Choose/Ready/Film, Controls, Credits, Seed experimental, Slots/Confirm Native y transferencias requieren revisión/portado específico. Ajustes y FullSlots/FullConfirm compuestos185 no vuelven a marcarse como pendientes completos.
- Host: módulos172–184 ya compuestos según auditoría185; no se reejecuta toda su matriz por costumbre186.
- PreferenciasPortal/táctil/multijugador/exploración sin modelo nativo no se simulan. Fortalezas/oleadas/F0 siguen aplazados; S0 normal no queda excluida.
- Tras terminar la interfaz: diagnosticar y resolver EM250<10FPS, aún sin causa medida. Mesa/Xvfb no es prueba de FPS/hardware; ni audio/mando físicos, SDL32/sanitizado o App clásico completo acreditados.

Sin nuevo ZIP/subidaDrive/jugable/limpieza. Backup183 y entregas169 conservados.
