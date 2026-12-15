# Equipo de expedición · Voyager 0.54.4

**En [El ajuste final · pre-1.0](EL-AJUSTE-FINAL.md)**, cada una de las ocho mejoras del traje y las dos de Alondra muestra la misma pieza en tienda, lista y ficha. Se mantienen los controles, precios y requisitos que se describen aquí.

**Desde 0.54.7:** la [Llave de retorno LR-01](SENAL-DE-RETORNO.md) aparece fuera de los 16 huecos si hay carga de EVA pendiente de recuperar. Se consulta en la pestaña EVA; las piezas de nave sin instalar pueden estar en esa carga.

**El banco monta; el inventario explica.** El banco de mejoras EVA del astillero tiene una sección de **Protección ambiental**. Desde las dos pestañas del inventario puedes saber qué llevas instalado y cómo conseguir lo que falta. Consultar una guía no efectúa compras ni mueve piezas.

## Probarlo en un minuto

Puedes usar tu expedición o la [visita opcional al banco con 27 CR](ruta/BANCO-EVA-27.voyager.json), incluida en el ZIP editable. Para la visita, extrae el archivo `.voyager.json`; en el juego abre **Jugar → Importar partidas** y después **Cargar partida → Importadas**. Usa un hueco importado libre. La campaña de muestra nació en una edición anterior, de modo que el aviso de versión es normal. No hace falta reemplazar una ranura local.

1. Ante el banco de **B-01**, pulsa **E**, **B táctil** o **X del mando**. Abre **Protección ambiental**. Elegir una fila sólo cambia la selección; **Instalar / … CR** paga y monta el módulo en el traje. No hay que volver a la cabina.
2. Con los 27 CR de la visita puedes instalar los tres. La secuencia frío → calor → radiación deja **21 → 12 → 0 CR**. Cada uno se paga una vez, en cualquier orden. Los niveles de Vida, Escudo, Marcha, Vuelo y Autonomía siguen costando **3, 6 y 9 CR** por nivel. No se regalan filtros al cargar una partida antigua.
3. Abre la mochila con **I** o su icono. En la pestaña **EVA** pulsa **Estado EVA**; en **Alondra**, **Estado Alondra**. Atajos dentro del inventario: **T** o **R3**. En el banco, izquierda/derecha elige sección, salida u orden; arriba/abajo cambia la fila. En las fichas, las flechas o la cruceta navegan y **Esc/B del mando** retrocede un nivel.

[El banco de B-01](capturas/equipo/banco.png) · [Estado de EVA con Vida I y tres filtros pendientes](capturas/equipo/estado-eva.png) · [Tutorial de una mejora pendiente](capturas/equipo/guia.png)

## Los tres módulos

| Módulo | Pago único | Por qué ese precio en este balance |
|---|---:|---|
| **FR-01 · Frío** | **6 CR** | Primer escalón: la ventisca llega por frentes y un techo interrumpe la exposición. Cuesta lo mismo que un nivel II del traje. |
| **CT-01 · Calor** | **9 CR** | Para los yermos abrasadores. En algunas órbitas calientes hay dos riesgos: CT-01 filtra la tormenta pero no la radiación. Cuesta lo mismo que un nivel III. |
| **RD-01 · Radiación** | **12 CR** | El canal es continuo en los mundos señalados, incluso de noche y bajo roca; sólo un interior sellado lo lleva a cero sin filtro. Un escalón por encima del nivel III. |

Son **precios de juego**, no mediciones de daño. El módulo correspondiente atenúa **75 % de la exposición medida**: en un frente activo a cielo abierto puedes leer **100 % sin filtro, 25 % en el traje**. La ficha del módulo enseña ambas lecturas. Frío y calor sólo miden su frente; radiación no necesita tormenta. Una galería con techo corta la ventisca y la arena, pero no sella el traje. No hay daño climático ni radiactivo en esta edición, la lluvia común sigue siendo segura y **CT-01 no reduce la quemadura por contacto con lava**. La instalación no gasta combustible, no cura ni recarga el escudo.

[Lectura real en la tormenta de ARCYSS-644](capturas/equipo/tormenta.png). Para obtener créditos, ORBE **A-01** da 1 CR por 1 chatarra, 1 hierro, 2 cobres o 3 iolitas sin marcar. **A-01 no vende los módulos.**

## Las dos fichas de estado

- **EVA:** cinco ramas con los niveles montados en verde y los pendientes en gris, más frío, calor y radiación. Pulsa cualquier fila gris: indicará la sala, el siguiente coste real y el procedimiento. Una rama a 1/3 muestra la cotización de su nivel II, no la del I. Los filtros son permanentes y no necesitan activación.
- **Alondra:** identifica lo pendiente, lo entregado (en mochila, bodega o cofre personal) y lo ya instalado. **RI-01** cuesta **20 CR + 30 iolitas**; **AC-01 Alcaudón**, **20 CR + 6 hierros + 4 cobres**. Compra en el taller de Alondra, **M-01**, con materiales libres en EVA. El banco entrega la pieza: no la instala.
- **Para montar una pieza de nave:** sube a cabina; si está en la bodega, retírala a EVA. En la mochila de EVA selecciona la pieza, desmárcala si es favorita y pulsa **Instalar**. No hay segundo cobro. **Sistemas** sigue siendo el panel operativo desde la bodega en cabina; Estado es sólo consulta. A pie cerca de la rampa puedes abrir la ficha de Alondra sin obtener permiso para retirar o instalar.

[RI-01 comprado y todavía en la mochila](capturas/equipo/pieza.png) · [Alcaudón ya montado, interfaz táctil](capturas/equipo/alondra.png)

## Guardados y comprobaciones

La visita de muestra procede de la ruta histórica de M-01: se canjearon las 30 iolitas por 10 CR en ORBE A-01, que sumados al saldo de 20 CR permitieron montar Vida I por 3 y llegar a los 27 del banco. Es una expedición importable, **no** una bonificación para otras partidas. El equipo viaja con la expedición entre cuerpos y estrellas; las lecturas de las ruinas siguen perteneciendo a su planeta.

```sh
python3 make.py && npm run check && npm test
python3 test/equipo_expedicion_web.py --base /ruta/a/voyager-0.54.3.xdc
python3 test/rastros_web.py --base /ruta/a/voyager-0.54.2.xdc
python3 test/comparar_rastros.py --base /ruta/a/voyager-0.54.2.xdc
```

Las pruebas de navegador usan el XDC sin red: teclado/ratón en Chromium, tacto en WebKit y mando estándar virtual. Compran en los bancos, recorren y reabren las fichas, conservan ranuras al migrar y comprueban exportación e importación en un perfil vacío. Los frentes de ARCYSS-644 (calor) y ZYXIRA-903 (frío) transcurren en el reloj normal del juego. No se activan a mano. `test/visita_equipo.py ruta/de/salida.voyager.json` permite rehacer la visita opcional.
