# 0.12 · presentación/nave y resolución

## Motivo y cambio

El usuario probó0.11 enEM250: menú principal/escena fluidos, presentación/nave lentas. El compositor anterior hacía divisiones, muestreo y redondeos por cada canal/píxel, incluso con transparencias u opacidad completa. En i686 genérico los redondeos son especialmente costosos; no se requiere SSE4 ni se cambia el objetivoAtom/SSE2.

- `Canvas::image`: coordenadas X por columna/Y por fila con la misma fórmula double y los mismos empates; texel transparente omitido y opaco copiado.
- `Canvas::pixel`: mezcla sobre destino opaco sin denominador (alfa de salida1); conversión positiva después de+.5 equivalente al redondeo original. Resto de composición no cambia.
- `Canvas::rect`: ruta rápida sólo para rectángulo de coordenadas/dimensiones enteras con alfa opaco. Cobertura fraccional mantiene el camino anterior.
- Barrido30–32s: copia por segmento de fila en lugar de4bytes por píxel. Mismas filas/bordes/pose/nave y reloj de32s. No se saltan capas ni se cambia música, duración o arte.

## Evidencia y límites

`make test` en32/64 añade1 000 000mezclas aleatorias (incluye destino opaco/transparente),2 000operaciones de imagen/rectángulo con clipping, escalado y fracciones; comparaRGBA exacto conCanvas0.11 conservado sólo como oráculo. ASan/UBSan64 tambiénPASS.

Corpus de322fotogramas:161instantes×2idiomas,0..32s en pasos de.2, variando botón/mute/progreso de salto. Todos sus hashesFNV1a64RGBA coinciden con0.11 en32/64. Se mantienen19instantes intro y10menú/cabina comparados con1.6.7 y los umbrales anteriores. No afirmar identidadRGBA conJavaScript por conservar la de0.11.

Medición de una pasada por compilación en hostx86_64, renderCPU exclusivamente, incluyendo decodificación diferida; hash después del intervalo cronometrado. NoSDLventana/audio, noGPU. Mismos `-O2 -std=c++17 -ffp-contract=off`; i686 añade `-m32 -march=i686 -mtune=atom -msse2 -mfpmath=sse`. Sin `-march=native`, sin fast-math. Base:fuentes delZIP0.11 verificado (SHA256 enRESPALDO-0.11.0.json), no una imitación lenta escrita para comparar.

|Compositor|0.11 media ms|0.12 media ms|Cociente observado|
|---|---:|---:|---:|
|64bits,322fotogramas|10,576|3,092|3,42×|
|i686,322fotogramas|83,580|2,568|32,55×|
|64bits,nave30–32s(22muestras)|11,491|3,199|3,59×|
|i686,nave30–32s(22muestras)|110,422|2,499|44,19×|

La gran diferencia entre builds32/64 anteriores pertenece a este host/compilador/libc y camino de redondeo; **no extrapolar estos cocientes ni FPS alAtom**. Tampoco invertir estas cifras para afirmarFPS de juego: falta el resto del bucle/driver/audio/transferenciaGL. Reproducir:

```
python3 tools/benchmark_startup.py /ruta/al/voyager-native-0.11.0.zip
```

El ZIP histórico se obtiene deDrive (ID1tfF5r83yuKj8REsZQRmSvPEvHalC_2qT); no se duplica dentro de la entrega actual. Resultados crudos enqa/startup-{baseline,optimized}12-{native,i686}.txt y resumen enqa/startup-performance12.json. La prueba habitual del corpus no necesita elZIP anterior: `make test`.

## Selector de ventana

Ajustes→Gráficos:480×270/640×360/800×450/960×540/1024×576/1024×600/1280×720. Preferencia `resolution`0..6; por defecto3 para no alterar usuarios previos. Archivo antiguo migra sin perder zoom/calidad/audio; valores fuera de rango/fraccionarios/no numéricos no se aplican. Guardado atómico existente.

Clic/Enter/A avanza, izquierda/derecha cambia en ambos sentidos. Tab/arriba/abajo y mando permiten enfocarlo. Ventana SDL cambia sin recrear contextoGL ni escena. Vista480×270 con escalado entero y bandas conserva píxeles; zoom sólo afecta al mundo. Ratón aplica inversa delviewport y tamaño drawable.

F11 conserva modo de escritorio: no es selección de resolución exclusiva del monitor. DuranteF11 se guarda el tamaño elegido, se aplica al salir; SDLno conservaba por sí solo el tamaño cambiado en fullscreen y se añadió restauración explícita. El redimensionado manual no cambia la preferencia elegida. Tamaños grandes pueden exceder la pantalla delEM250: volver con teclado oF11.

`tests/resolution_interactive.py`:7tamaños, wrap, teclado/ratón con bandas, preferencias previas, reapertura, independencia de zoom y fullscreen/restauración;SDL i686 GL1.4 PASS. Sin inicializar mundo ni tocar partidas. Regresiones completas conservadas; no hay cambios de formato de guardado.

## Pendiente

Prueba real0.12 enEM250, FPS/latencias/memoria y libc exacta. SigueOpenGL1.4; binarioDebian puede requerir `make ARCH=i686` nativo enVoid. Alcance del juego sigueparcial10–15%; clima/ecología/galaxia/persistencia multiplaneta y grandes sistemas pendientes. Esta ronda no suma porcentaje jugable.

## Entrega verificada

La entrega0.12 fue extraída en una carpeta limpia, restaurando permisos delZIP; `make clean`, reconstrucción y suite completa `make test`32/64 PASS. Desde esa copia tambiénPASS835checksSDLGL1.4, comparación19+10pantallas de arranque con los umbralesprevios y prueba interactiva de resoluciones. `qa/package-build12.log` registra `PACKAGE_REBUILD_EXIT=0`; validación integrada enproyecto registra `VALIDATION_EXIT=0`.


Nota de mantenimiento0.13: el script de benchmark etiqueta nuevos resultados con la versión actual de package.json, para no sobrescribir las mediciones históricas0.12. Las cifras de este documento son las originales0.12; no nuevas mediciones delEM250.
