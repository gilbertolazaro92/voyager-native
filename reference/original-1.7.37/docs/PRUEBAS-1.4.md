# Voyager 1.4 · Verificación de activos, radar y relevo

**Paquete:** `voyager-1.4.0.xdc`. Manifiesto `1.4.0`, nombre de adjunto **Voyager: 1.4**. El jugable sólo contiene `manifest.toml`, `icon.png` e `index.html`. No hay cambios en el esquema de los guardados ni en el formato de las partidas: la 1.1.0 las sigue leyendo.

## Lo que se añadió

| Entrega | Decisión cerrada | Prueba que la respalda |
|---|---|---|
| **1.2.0 · Jugadores activos** | Sólo en **Pausa**. Cada piloto ofrece **Mensaje**, que abre su hilo de Personal con la solicitud y el bloqueo de siempre. Sin tarjeta nueva en Canales y sin filtro en Personal. | `test/activos_web.py`: lista vacía, lista con un piloto, ficha → Personal, y desaparición al perder la señal. |
| **1.3.0 · Radar** | Estrella y cuerpo en la carta del sistema y en el atlas; **sin trayectoria** durante el salto. Tocar una marca centra la vista sin viajar ni gastar. El **bloqueo no cambia el radar** (decisión del autor). | `test/radar_pilotos_web.py`: atlas, carta, «Ver en el mapa» y tránsito sin cuerpo. |
| **1.4.0 · Relevo** | Un piloto, un aparato. **Sin confirmación del aparato anterior no hay segundo control**: se avisa y el progreso local se conserva. | `test/relevo_web.py`: tres perfiles (PC con teclado, móvil táctil, otra cuenta), denegación, confirmación, «Continuar aquí» y relevo ajeno ignorado. |

Las tres pruebas usan **dos motores** (Chromium 159.0.8154.6 y WebKit 27.2), perfiles sin almacenamiento compartido y un **puente de mensajería simulado**. El relevo se ensaya con dos almacenamientos locales distintos, que es lo que exige el caso: dos pestañas del mismo almacenamiento no prueban nada.

| Caso del relevo | Resultado |
|---|---|
| El aparato anterior no contesta | Aviso explícito; el segundo aparato **no** recibe el mando y su partida no cambia. |
| Confirma | Llega el avance completo; gasto, carga, mejoras y ubicación quedan como en el aparato que cedió, **sin sumarse**. |
| Otra cuenta del mismo grupo pide el relevo | Se ignora sin tocar el estado. |
| Aviso sin expedición abierta (mensaje viejo o de otro adjunto) | Se descarta y no rompe el bucle de recepción. |
| Caducidad | A los 4 minutos la petición vuelve a reposo sin conceder nada. |

## Regresión

`python3 scripts/verificar_1_4.py` repite, uno cada vez y comprobando que el XDC no cambia entre suites: **14 suites de navegador** (activos, radar, relevo, iconos de Pausa, radio, Personal, avisos, colonias, partidas, franjas, muelle y acuerdo de origen, travesía, animaciones, cifrado), **sintaxis** y **503 comprobaciones de lógica**.

- **Partidas:** una ficha guardada por 1.1.0 se reabre en 1.4.0 y otra guardada por 1.0.0 se reabre y migra; las partidas nuevas no heredan estado viejo.
- **Franjas y colonias:** reapertura desde una instalación **1.0.0** real, con el dibujo clásico idéntico.
- **Individual:** sin cambios en el dibujo del jugador, la nave ni el piso; los censos de pintura siguen dando las mismas cifras.
- **Cifrado y Personal:** mismas reglas de sobre, verificación bilateral y bloqueo. El relevo no transporta tarjetas, claves ni hilos.

Los censos de esta ejecución están en `docs/archivo/` dentro del respaldo editable y las capturas en `docs/capturas/activos14/`.

## Límites que no se superan con esta entrega

- No hay prueba en dos **teléfonos físicos** ni con el mensajero real: el transporte es simulado.
- El **bloqueo de Personal no oculta** una posición que la radio de presencia ya difundió al grupo. Se acordó así para el radar; no se promete invisibilidad en el mundo, en el chat de Grupo ni en los registros de colonias.
- El relevo es **progreso de juego**. La mensajería privada, las tarjetas y los permisos se quedan donde estaban.
- Un XDC enviado en **otro mensaje** es otra instancia: no hay relevo entre adjuntos distintos.

## Repetir

```sh
python3 make.py
npm run check && npm test
npm run multi:activos -- --xdc voyager.xdc --shots /tmp/activos-fotos
npm run multi:radar -- --xdc voyager.xdc --shots /tmp/radar-fotos
npm run multi:relevo -- --xdc voyager.xdc --shots /tmp/relevo-fotos
python3 scripts/verificar_1_4.py \
  --anterior /ruta/voyager-1.1.0.xdc \
  --base-1-0 /ruta/voyager-1.0.0.xdc \
  --resultados /tmp/pruebas-1.4
python3 scripts/release.py /tmp/entrega-1.4
```
