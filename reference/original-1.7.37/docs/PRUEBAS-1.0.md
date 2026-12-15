# Voyager 1.0 · Acta de verificación

**Artefacto ensayado:** `voyager-1.0.0.xdc`, manifiesto `1.0.0`, 648 400 bytes. SHA-256 `dc61dfdbb25626a091475e0f4b46a3321efb8bf7eaa89e256f44ae96bd2aaa7b`. La distribución jugable contiene sólo `index.html`, `icon.png` y `manifest.toml`.

## El caso que faltaba en Alfa 6

`test/animaciones_web.py` abre el HTML del XDC en perfiles aislados. El arnés entrega las tramas binarias que salió a enviar un piloto al receptor del otro; no coloca el brazo, el haz ni la nave en la vista del observador. Prepara posiciones junto a una veta y junto a la rampa, no el progreso de minería ni las fases de vuelo. Los relojes y la entrega son controlados. Las figuras del [manual](ANIMACIONES-1.0.md) son capturas de la pantalla **del otro piloto**.

| Caso | Resultado observado |
|---|---|
| Mar mina; Iria observa (Chromium → WebKit) | El brazo lleva la herramienta, el haz se ve y termina en la veta; la cobertura en píxeles de la fisura crece entre dos muestras. Soltar o abrir Pausa apaga el efecto. Una muestra anterior entregada después de la parada no lo reactiva. |
| Los dos minando a la vez | Una broca se acciona con el ratón y otra con el gesto táctil sobre otro bloque. En cada pantalla se comprueba el haz del otro **mientras la propia broca está trabajando**. Soltar en el táctil no interrumpe al compañero. |
| Ausencia de muestras | A los 499 ms la roca muestra el último progreso recibido, no uno calculado por el observador. A los 500 ms ya no hay haz ni marca; la última posición no avanza y el avatar no se declara desconectado por ello. |
| Separación entre animación y excavación | Reteniendo la actualización duradera, la roca sigue físicamente intacta en el observador. Al entregarla dos veces se abre un hueco. El minero gana cinco termoxitas y el observador cero. Un tercer perfil sin radio reabre el terreno desde el historial sin mostrar avatares ni repetir el golpe. |
| Iria usa la mochila (WebKit táctil → Chromium) | El stick mueve a la EVA real: la postura y la llama aparecen en la réplica. Al soltar se extinguen los chorros; al cortar la entrega también se apagan a los 500 ms. |
| Alondra | Ignición con el tren extendido; en vuelo el tren se recoge y se ven inclinación, motores asimétricos y corrección lateral. Al aterrizar se registran valores intermedios de tren y compresión antes del reposo. Pausar detiene el gasto local; la vista ajena no consume combustible. |
| Muelle y tránsito | La cámara de cubierta de D0 ve salida, aproximación y atraque. Un segundo piloto en el exterior ve la maniobra desde allí. El salto no produce una nave en el espacio del observador. |

**Otros seis ensayos de lógica sobre la radio del bundle** comprueban también la costura horizontal del planeta, el caso de un bloque ya vacío, alcances y límites de las muestras, la no transmisión de un simple cursor o una planta, la compatibilidad con poses sin animación y la renovación del haz incluso sin moverse. Ninguna animación se envía mediante `sendUpdate` ni altera la física de otra EVA.

## Regresión de la edición

Pasaron la validación de sintaxis y las **483 comprobaciones de lógica**. Los 12 ensayos de navegador terminaron sin fallo. En navegador se recorren doce suites: animaciones, franjas e identificación, transición de partidas, muelle y acuerdo del origen, Travesía, radio y presencia, avisos, conversaciones personales, iconos de Pausa, cifrado, interfaz de equipo y tres visitas individuales. **Once cargan el XDC; el ensayo de cifrado es una prueba de la capa fuente.** Navegadores: Chromium 159.0.8154.6 y WebKit 27.2. El inventario de resultados y los registros por suite se conservan en `docs/archivo/desarrollo-1.0.zip` del respaldo editable.

El comparador usa el XDC publicado de **Alfa 6**. Comprueba seis dibujos clásicos por motor y la ficha de dos pilotos cuando el origen de almacenamiento se conserva. El ensayo de Individual comprueba la advertencia al entrar con una versión anterior, la exportación y reimportación de tres partidas sin ocupar las ranuras locales, y el rechazo de datos más recientes desde el cliente viejo. Esto **no** implica que dos adjuntos diferentes compartan automáticamente fichas, permisos del chat o expedición.

## Reproducir

Con Python 3/Pillow, Node.js y Playwright para Python con sus motores instalados:

```sh
python3 make.py
npm run multi:animaciones -- --shots /tmp/voyager-fotos
# Ensayos completos en serie: no hacen falta servidores ni cuentas del mensajero.
python3 scripts/verificar_1_0.py --anterior /ruta/voyager-1.0.0-alpha.6.xdc --resultados /tmp/voyager-qa-nuevo
# La carpeta de entrega debe estar fuera del proyecto.
python3 scripts/release.py /tmp/voyager-1.0-entrega
```

Para probar la reconstrucción, extraer el ZIP editable en otra carpeta, quitar de esa **copia** `index.html`, `icon.png` y `voyager.xdc`, repetir el empaquetado y comparar tanto el XDC como el ZIP. No se necesita red para construir el juego.

## Prueba que queda fuera del laboratorio

**No se ha probado el directo con dos clientes físicos de Delta Chat.** Enviad la 1.0 en un solo mensaje, abrid ese mismo adjunto en ambos dispositivos, reuníos en la misma superficie y comprobad que os veis caminar. Probad una extracción interrumpida y otra terminada, invertid los papeles con la mochila y observad desde D0 cómo despega y regresa la Alondra. Cortad el enlace del emisor durante el efecto. Quien abra más tarde debe ver sólo los cambios duraderos, sin reproducir las animaciones. «Sin directo» y «pendientes de compartir» son estados distintos.
