# Lava local — contrato042 / Voyager Native0.42.0

## Alcance y autoridad

Port parcial del original individual1.6.7 a C++17/SDL2/OpenGL1.4 fijo. Autoridad intacta: `water_flow.js`, `water_field.js`, `liquid_suit.js`, `player.js` (heatStep), `lava_art.js`, `liquid_suit_art.js`, `return_anchor.js`. El JavaScript sólo genera el oráculo de desarrollo; no se enlaza, distribuye como intérprete ni ejecuta dentro del juego.

Se habilita lava natural **sólo al crear una expedición con la receta local abrasada/scorched**. No se pretende haber portado catálogo orbital, zona estelar, viajes ni cuevas de lava. No se regenera al cargar. Una continuación histórica sin lava sigue seca; un volumen explícito vacío sigue vacío. No se inventan reacciones agua/lava, fuentes infinitas, basalto, salpicaduras ni daño térmico de catálogo.

## Caudal finito

- Agua conserva periodo4; lava24. Presupuesto conjunto máximo48 visitas por paso: reserva hasta24 para lava al vencer su periodo; el agua usa el resto y lava recibe el presupuesto no utilizado.
- Lava mueve como máximo4 unidades hacia abajo y2 lateralmente/presión. Cada celda contiene1..16 unidades. Conservación separada de las dos masas; ninguna puede ocupar ni una película de la otra.
- Colas en orden de inserción y fase continúan en guardado. Despertar al excavar, vaciar un canal o liberar una celda notifica el otro medio según las filas relevantes.
- Enlaces entre flujos son préstamos delimitados por `PairScope`; nunca sobreviven un paso, copia de guardado o cambio de planeta.
- Cubetas y extensión de orilla usan los algoritmos originales y bioma HOT_WASTE. Exclusiones reales: inicio y Alondra14 casillas, fauna9 cuando existe, termoxita2 y árboles vivos. No hay hábitats, puestos, ruinas ni robots jugables que requieran exclusiones ficticias.

## EVA y retorno

Muestreo separado agua/lava del rectángulo de EVA, incluida suela exactamente sobre la película: contacto térmico puede ser verdadero con área sumergida0. Se suman las fracciones para inmersión; profundidad es el máximo y braceo profundo comienza en48px. Viscosidad térmica altera avance, velocidad vertical, resistencia y ritmo de brazada con las curvas originales. El trayecto de agua sin lava conserva su comportamiento.

Después del movimiento y caudal, se aplica una vez al entrar1 punto y continuamente `(1.5 + 2.5 * fracciónLava) * dt`; salud directa, sin escudos inventados. La gracia de retorno impide el daño y estar a bordo limpia el contacto. Aviso bilingüe y tono triangular178Hz/.11s/.26 al entrar. No hay daño diferido por tizne.

Llegar a salud0 activa el retorno041: sellado único de mochila, causa `lava`, ancla fuera de agua/lava, señal1.3s + sincronía.8s, salud/JET100 y gracia3s. La nave no se teletransporta, no se duplica carga y la bodega queda intacta. La recarga normal de combustible terrestre sigue vigente antes de la pérdida; el retorno no añade combustible.

## Presentación

Atlas nativo128×144, cuatro fases a1.6Hz, color/escorias/filamentos/labio de hasta4px recortado al líquido real. El oráculo compara todos los18,432 píxeles y las coordenadas fuente/destino del dibujo. Tinte naranja limitado a la silueta alfa de EVA/herramienta; no se tiñe ni se lee la pantalla. Halo radial64×64 acotado a las caras expuestas, con luz<.44 y compuesto después del tinte nocturno. Sólo dos texturas pequeñas POT, sin shader/FBO.

**Diferencias/pedientes explícitos:** rasterización nativa del gradiente radial no declarada idéntica a Canvas; no se trasladan en042 las memorias de tizne por placa, juntas incandescentes ni lenguas de llama de `scorch.js/scorch_art.js`. Son presentación pendiente, no una razón para inventar daño adicional o marcar el módulo visual completo. Tampoco se reclama equivalencia general de antialiasing.

## Guardado20

Conserva todos los bloques previos e incorpora `LAVA20` (identidad, habilitación, fase, masa, celdas, cola) y `HEAT20` (contacto de la pasada previa). El contacto persistido evita cobrar otra entrada por reiniciar dentro del líquido. Rechaza fases fuera de0..23, tipos cruzados, identidad/masa/cola inválidas, solapamiento de medios, lava con hielo, contacto imposible a bordo o sin volumen, y lava habilitada sin retorno/salud habilitados. Validación y carga de recursos ocurren antes del intercambio de estado activo. No hay nuevas garantías de migración; no modificar las partidas originales.

## QA reproducible

- `node --experimental-vm-modules tools/export_lava.cjs`: originales sin editar, VM sólo en construcción; produce corpus y manifiesto SHA256.
- `tools/check-lava.sh`: pruebas042 y cadena041..034 en32/64bits, más SDL i686 real con teclado/guardado/reinicio. No equivale a ejecutar todo `validate.sh` histórico.
- `tools/check-lava-sanitizers.sh`: ASan/UBSan64 CPU y App; detección de fugas de la CPU habilitada, fugas del controlador GL excluidas como en041.
- `tools/verify-package42.py`: CRC, comparación íntegra con fuentes congeladas, reconstrucción i686 desde extracción y diez arranques32/64.

Consultar resultados efectivos en `qa/final42.log`, `qa/package-final42.json` y acta de entrega; este contrato no sustituye esos resultados. Sin medición real AtomN270/GMA950/EM250, ni garantía de rendimiento o ABI de Void desde los binarios Debian13. Controles sólo mouse/teclado/mando PC; táctil y multijugador excluidos.
