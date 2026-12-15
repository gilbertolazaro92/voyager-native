# Voyager 1.1 · Verificación del mapa de colonias

**Paquete:** `voyager-1.1.0.xdc` (652 828 bytes). SHA-256: `cf145c44bd49dd5e5a4cde1f69bfc321cdac12b3e2adf2a48b0fd38646aa6ecf`. Manifiesto `1.1.0`. El jugable sólo contiene `manifest.toml`, `icon.png` e `index.html`. El protocolo de reclamaciones, placas y votos sigue siendo el de 1.0; no hay otro registro de nombres ni una actualización de red por cada rótulo dibujado.

## Ensayo de juego

Se usaron **Chromium 159.0.8154.6 y WebKit 27.2**, perfiles sin almacenamiento compartido y un puente de mensajería de prueba. El arnés lee el HTML del XDC, aporta los kits y prepara las posiciones para la instalación y la lectura de la placa. Luego se usa la instalación del juego, el teclado físico simulado y el teclado táctil de la placa. No se escribe directamente el nombre en el modelo del visitante ni se sustituye el dibujado. Se observan también las llamadas de pintura del texto, los rectángulos reales de toque, la selección y el resultado en pantalla. Las [capturas del mapa](COLONIAS-1.1.md) son de los observadores.

| Caso | Resultado |
|---|---|
| Fundar sin nombre | **Fundó: Iria** sobre `G00/P0`, antes de grabar una placa. Un puesto es válido aunque su nombre esté vacío. |
| Grabar y renombrar | Iria graba `AURORA` y lo cambia a `COSTA NORTE` con teclado. Mar graba `LUNA AZUL` en `G00/P0L0` con las teclas en pantalla. Un eco de `AURORA` que llega tarde no revierte el nombre nuevo. |
| Ver ambos mundos sin directo | La observadora Vega lee **COSTA NORTE / Fundó: Iria** y **LUNA AZUL / Fundó: Mar** desde órbita sin haber aterrizado. Tocar el rótulo lunar selecciona la luna; abrir Ficha y después el Atlas muestra el mismo nombre y fundador. |
| Propiedad | Mar visita el puesto planetario de Iria: la interacción con la placa no abre el editor. Las reclamaciones de un planeta y su luna no se confunden. |
| Instalaciones simultáneas | Una segunda instalación recibida sustituye la placa lunar por **En disputa** sin un ganador provisional. Un solo voto no la resuelve. Con unanimidad reaparecen la placa y Mar como fundadora. |
| Historial parcial y fundadores ausentes | Tras cerrar los perfiles anteriores, un cuarto piloto entra sin canal en vivo y en inglés. Un voto con antecedentes incompletos muestra **Disputed**. Las reclamaciones, votos y placas válidos, desordenados y repetidos, reconstruyen ambos rótulos. |
| Leer no pilota ni funda | Al terminar, la observadora sigue en la misma posición orbital lógica (estrella y cuerpo), sin viaje, visita nueva, cambios en los inventarios, crédito, combustible, energía, marca o ruta, ni cambios en las claves de Individual. No envía un evento de flota por mirar o seleccionar. |
| Reabrir un registro de 1.0.0 | **Mismo origen de almacenamiento de prueba**, no otro mensaje. El código 1.0 recibe ambas colonias y guarda en H0. La 1.1 recupera la ficha en H0 con la misma posición y combustible. El arnés sólo le reenvía el origen de expedición; las dos placas se dibujan desde el registro conservado. Comprobado en ambos motores. |
| Individual | Ocho cartas del sistema con cuatro tamaños y dos tiempos orbitales por motor se comparan con la **1.0.0 oficial**. Resultado: **16 comparaciones RGBA idénticas**. Sin rótulos ni campos de presencia nuevos. |

## Tamaño, legibilidad y regresión

- La lógica del XDC se ejercita con textos largos, cuentas y cuerpos distintos, reclamaciones incompletas, duplicados, placas ajenas y el mismo ID de planeta en otro sistema. La maquetación desplaza nombres, protege las zonas de acción y, si se satura, usa filas compactas. No cambia la posición de un astro para hacer sitio al texto.
- Censo con geometría real y **registros de colonia sintéticos**: 30 semillas, tres momentos de la órbita y cuatro vistas (320×170, 417×170, 480×258 y 320×450 píxeles lógicos). Se maquetaron **3 300 rótulos en 360 cartas**. En esas muestras hubo **cero cajas perdidas, superpuestas o sobre los controles reservados**. Se probó además un grupo artificial de 18 colonias con cada una de ellas seleccionada por turno. El censo usa métricas de texto controladas; no es una medición de rendimiento en móvil. En la vista real, los nombres más largos pueden abreviarse; la ficha del Atlas conserva el texto completo.
- El ensayo nuevo está en `test/colonias.js` y `test/colonias_web.py`. El nuevo mapa no cambia los controles de viaje, el esquema de los guardados, la generación del sistema, los permisos de Personal ni los acuerdos del registro común. El lector local de Multijugador reconoce explícitamente la ficha 1.0.0 además de las ediciones que ya admitía.

## Cierre de la entrega

Pasaron la **sintaxis**, las **489 comprobaciones de lógica** y **13 suites de navegador**: colonias, animaciones en directo, franjas, transición de partidas 1.0 → 1.1, muelle y acuerdo de origen, travesía y colonización, radio, avisos, Personal, iconos de Pausa, cifrado, equipo y visitas individuales. Doce cargan el XDC; la de cifrado prueba la capa fuente. Las tres visitas antiguas siguen importándose por separado. Se mantiene aparte la aceptación en clientes reales.

Los registros de esta ejecución, en orden por suite, están en `docs/archivo/verificacion-1.1.zip` dentro del respaldo editable. Las capturas de las pruebas de 1.1 están en `docs/capturas/colonias11/`. El proyecto se empaqueta sin cachés ni datos personales de los perfiles de navegador.

## Repetir

```sh
python3 make.py
npm run check && npm test
npm run multi:colonias -- --base /ruta/voyager-1.0.0.xdc --shots /tmp/colonias-fotos
python3 scripts/verificar_1_1.py --anterior /ruta/voyager-1.0.0.xdc --resultados /tmp/colonias-pruebas-nuevas
python3 scripts/release.py /tmp/entrega-1.1
```

Node, Python/Pillow y Playwright con ambos motores instalados. La validación se ejecuta en serie. Para comprobar el respaldo, extraer su ZIP aparte, quitar `index.html`, `icon.png` y `voyager.xdc` de esa copia, repetir `release.py` y comparar los dos archivos con los publicados.

**Aceptación física pendiente:** abrir el mismo mensaje XDC en dos clientes de Delta Chat, fundar y renombrar en uno, leer el mapa en el otro y repetir con la fundadora desconectada. El puente simulado comprueba la lógica de Voyager, **no** la entrega real del mensajero. Aquí no se implementa ni se ensaya el relevo del progreso personal entre dispositivos.
