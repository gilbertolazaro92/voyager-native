# Vestigios 0.51.4 · De la ruina al mostrador

**Actualización 0.52.5:** cada guardián deja también 1 hierro y 1 cobre. La descripción siguiente corresponde a la 0.51.4. [Reglas actuales](ALCAUDON-METALES.md).

**Desde 0.52.7:** para gastar créditos y recibir cobre o hierro, entra en **Comprar materiales**, no en Canje. [Tarifas en ambos sentidos](ORBE-MATERIALES.md).

## Recoger chatarra

El Agrimensor de L-07 y la Lapa de D-12 dejan **2 piezas de chatarra cada uno** al ser desactivados. En Nácar, el Husillo y el Custodio dejan **3 cada uno**. No dan créditos, hierro, cobre ni iolita al caer. La chatarra aterriza junto al guardián: basta con caminar sobre ella. Si sólo cabe parte, EVA recoge esa parte y el resto queda en el suelo. No se rellena una pila marcada como favorita.

No hace falta luchar para abrir los cofres. Sus contenidos y cantidades siguen siendo los mismos: L-07 conserva sus créditos; D-12, sus piezas y metales; el cofre del registrador de Nácar sigue sorteando sus propios materiales, entre ellos cristal o iolita. Dejar chatarra en el suelo no la mete en el cofre. Salir y volver no repone el botín. Una partida de 0.51.3 con un guardián ya inactivo no recibe un segundo premio. Para conservar el progreso al cerrar, usa **Pausa → Guardar**.

[La Lapa y sus restos](capturas/canje/01-restos-d12.png) · [Recogida en D-12](capturas/canje/02-recogida.png).

## Canjear por créditos de taller

En el astillero, entra en **A-01 → mostrador de ORBE → Canje**. No hay venta remota. Cada una de estas filas indica un lote que paga **1 CR**; las cantidades no se suman entre filas.

| Material de la mochila | Unidades por 1 CR |
|---|---:|
| Chatarra | 1 |
| Hierro (metal resistente) | 1 |
| Cobre (metal conductor) | 2 |
| Esquirla de iolita (mineral morado) | 3 |

Elige una fila para ver las unidades disponibles y lo que pagarían todos los lotes. **Vender 1 lote** consume sólo el mínimo; **Vender todos** se refiere sólo al material seleccionado. Con 5 cobres puedes vender 4 por 2 CR y conservar el quinto. Con 2 esquirlas de iolita no hay lote ni cargo. El cristal es otro objeto y no se acepta. No se venden favoritos ni nada de la bodega, del almacén personal o de un cofre. Los créditos son los de taller de la partida: no hay una moneda nueva. Puedes quedarte con la iolita para el puesto N-01 o el núcleo del reactor.

- **Táctil / ratón:** toca la fila y luego el botón de venta. **Catálogo** vuelve al mostrador.
- **Teclado / mando:** ↑ y ↓ cambian de material; ← y → eligen la acción; Enter o A del mando confirman. El foco de una fila recién elegida apunta a vender **un** lote.

[Canje en español](capturas/canje/03-orbe-es.png) · [Recibo de 2 cobres por 1 CR](capturas/canje/04-cobre-es.png) · [Pantalla en inglés](capturas/canje/03-orbe-en.png).

## Repetir el ejemplo

La visita `canje.html?idioma=es` arranca frente al mostrador con la partida `vestigios/mesa-orbe.json`. No toca las ranuras del juego completo. No es una mochila inventada para la tienda: en la semilla **82**, EVA salió de D-12 con dos hierros del cofre y dos chatarras de la Lapa. En superficie extrajo cuatro esquirlas de una veta. En Nácar recuperó tres chatarras del Custodio y tomó tres cobres y dos cristales del cofre. Voló al astillero con esos objetos y los cuatro créditos que ya tenía. La prueba vende los lotes y vuelve a cargar la ranura en A-01:

| Operación | Saldo | Sobrante |
|---|---:|---|
| Llegada | 4 CR | Ninguna venta |
| 2 cobres | 5 CR | 1 cobre |
| 3 esquirlas de iolita | 6 CR | 1 esquirla |
| 2 hierros | 8 CR | 0 hierros |
| 5 chatarras | 13 CR | Ambos cristales siguen en la mochila |

```sh
python3 make.py
npm run check && npm test
python3 test/canje_web.py --xdc voyager.xdc --base /ruta/externa/voyager-0.51.3.xdc
python3 test/nacar_visitas.py --xdc voyager.xdc
python3 scripts/probar_nacar.py --xdc voyager.xdc --port 8118
```

`test/canje.js` comprueba las cuatro bajas, la recogida parcial, la mochila llena, los favoritos, los lotes entre pilas y los límites del saldo. `test/canje_web.py` recorre los lugares mediante controles sobre el XDC sin red, comprueba los recibos, guarda y recarga, y coteja una ranura escrita por 0.51.3. Acepta `--motor chromium` o `--motor webkit`, `--shots CARPETA` para las capturas y `--visita ARCHIVO.json` para exportar la llegada de Chromium. El recorrido continuo de D-12 a ORBE se ejecuta en Chromium. WebKit repite el encuentro del registrador desde su umbral y las ventas desde la visita guardada en A-01. Ambos motores comprueban la migración. Son pruebas de navegador, no de un teléfono físico.
