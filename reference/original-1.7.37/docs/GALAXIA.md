# Cuatro sectores · Guía de vuelo de la 0.48.0

**Desde una partida normal empiezas en el sistema natal, no en la carta ni con un reactor regalado.** Al llegar a órbita, abre el Atlas y cambia **Sistema → Galaxia**. Las 32 estrellas pertenecen a tu semilla. En esta edición puedes visitar las 32; en la [0.46](CARTA.md) la carta era de consulta y en la [0.47](CRUCE.md) sólo se podía cruzar entre Sol y G01.

## Planear un salto

M abre el Atlas en órbita; G cambia de escala. En mando son Y y RB; en pantalla, toca el Atlas y después **Galaxia**. El círculo marca tu sistema y las esquinas marcan la selección. Con las flechas, la cruceta o un toque eliges una estrella; **Ficha** muestra su puerto (si lo hay), el coste de ida y el saldo al llegar. **Puertos** (R / LB) recorre las cuatro estaciones. Si eliges un destino fuera de radio, la ficha sugiere la primera escala de una ruta de bajo consumo. No inicia el vuelo ni garantiza dónde recargar.

| Distancia desde Alondra, en unidades de carta | Coste que debe estar ya cargado |
|---|---:|
| Mayor que 0 y hasta 18 | 20 |
| Mayor que 18 y hasta 36 | 40 |
| Mayor que 36 y hasta 54 | 60 |
| Más de 54 | Sin salto directo |

**Sólo pagas la ida.** Con 60 puedes tomar una ruta de 60, aunque llegues a cero y no haya termoxita natural en el destino. Con 59 no puedes pagarla, aunque lleves cristales en la mochila: vuelve a Sistemas y recarga. No hace falta reservar la vuelta, regresar a Sol ni atracar. El aviso de riesgo y la sugerencia de escala son información, no condiciones. Inspeccionar y cancelar no gastan nada.

La capacidad sigue siendo 100. Los cinco segmentos representan **20 unidades cada uno**, no cinco saltos de cualquier distancia. Con 37 tienes un tramo entero y 17 del siguiente. Los avisos «Carga insuficiente» y «Última carga» siguen en la ficha del reactor y en la entrada de Sistemas, sin interrumpir el embarque. El combustible de maniobra es independiente.

## Dos formas de obtener termoxita

- **Minería:** las vetas naturales sólo aparecen en planetas calientes. Cada veta rinde cinco cristales con la broca. La ficha distingue mineral contabilizado de **sin sondear**: no se atribuyen reservas a una superficie desconocida ni se revelan las posiciones de las vetas. Un sistema sin planetas calientes tiene cero termoxita natural.
- **Compra voluntaria:** hay un puerto por sector y ninguno en los otros 28 sistemas. En la estación, atraca, baja a pie y sigue **D0 → H0 → A → A-01**. En ORBE selecciona **Termoxita → Comprar lote**. Diez créditos de taller compran exactamente 20 cristales. Si falta saldo o no caben todos sin tocar pilas favoritas, no se cobra ni se entrega nada. **Canje** convierte los restos no favoritos de la mochila en créditos, uno por uno. El maletín N-01 sigue costando 20 esquirlas de **iolita**; es otra compra.

La entrega entra en **la mochila de EVA**, no en la bodega ni en el RI-01. Embarca por la rampa y abre **Mochila → Alondra → Sistemas → Recargar**. Sólo se transfieren cristales no favoritos y sólo los que caben en el reactor. Puedes guardar a pie antes de embarcar.

## Un rumbo no es una partida

Por ejemplo, `V1-21I3V9-G24` identifica MERID en la carta 1 de la semilla decimal 123456789. Abre **Código** (C / X) en una ficha para leerlo o copiarlo. En el menú, **Cargar → Rumbo**, pega el texto y confirma para empezar una expedición nueva **en Sol**, con el destino marcado. No importa equipo, no salta y no sustituye ranuras. Compartir al chat es explícito y sólo aparece si el cliente lo admite; la navegación no requiere red.

**Continuar** elige el dato más reciente: ranura manual o punto automático de llegada. **Cargar** te deja elegir una de las tres ranuras. El cruce se registra antes de la animación; si no puede escribirse, no sales ni pierdes carga. Cerrar durante la maniobra no repite el cobro. Guarda manualmente los avances posteriores al último salto. El terreno se reconstruye por cuerpo y los cambios se aplican por **estrella y cuerpo**. Selene existe sólo en el sistema natal. Al abrir partidas antiguas bajo el mismo almacenamiento, cada una conserva su semilla y su sistema original; los clientes que aíslan dos adjuntos XDC no comparten ranuras por sí solos.

## Bitácora de una prueba jugada

Semilla `123456789`. Sus puertos son Sol / COBRE-29, ASTER / DRIZA-71, KAIR / ARGON-96 y MERID / VELA-15. No son cuatro lugares universales para todas las semillas.

| Trayecto | Saldo a la salida | Ida | Saldo al llegar | Qué ocurrió |
|---|---:|---:|---:|---|
| Sol → RIGEL | 100 | 20 | 80 | Recarga manual de los 20 que ya llevaba EVA. |
| RIGEL → SIRMA | 100 | 40 | 60 | Cinco vetas de iolita produjeron las 20 esquirlas del maletín. |
| SIRMA → ASTER | 60 | 60 | 0 | Sin cristales a bordo ni planetas calientes; la ficha permitió partir. |
| ASTER → ORIEL | 20 | 20 | 0 | Diez restos recogidos en ASTER se canjearon en A-01; compra de un lote, embarque, recarga de 20 y nuevo salto. |

[Ver carta](capturas/ruta/48-carta.png) · [Llegada prevista a cero](capturas/ruta/48-sin-regreso.png) · [Catálogo de DRIZA-71](capturas/ruta/48-comercio.png) · [Precio y saldo](capturas/ruta/48-mostrador.png) · [Justificante de entrega](capturas/ruta/48-entrega.png). La visita `ruta/48.json` empieza en Sol con la nave preparada. `ruta/48-mercado.json` empieza en A-01 con 10 créditos ganados y RI-01 vacío, justo antes de comprar. Son estados de prueba externos, no el inicio de una partida normal.

## Repetir la verificación

Desde la raíz del proyecto, `python3 make.py && npm run check && npm test`. Los navegadores de prueba requieren Python, Playwright, Chromium y WebKit. `npm run carta -- --base /ruta/voyager-0.45.0.xdc` comprueba la migración en el mismo origen; `npm run cruce` comprueba cuota, cierre y guardados; `npm run galaxia` recorre la ruta anterior y comparte un rumbo; `npm run mostrador` prueba cancelar, pagar, guardar y recuperar la entrega con teclado, mando y tacto.

`npm run escala` es un ensayo sintético, no una partida sin ayudas ni una medición de un teléfono físico. En el XDC de la 0.48 se recorrieron **32 sistemas en cada una de tres semillas** y se conservaron 4096 excavaciones por semilla. Las tres ranuras ocuparon en conjunto 174 017 bytes UTF-8 y el último punto de cruce 49 768 bytes. Son tamaños medidos, no límites máximos. En WebKit a 480 × 255, 99 transiciones dieron mediana 8 ms, percentil 95 de 27 ms y máximo 40 ms en la pasada final; se mide la operación de cruce, no la animación. Inspeccionar los 32 destinos generó **cero superficies**; cada cruce generó sólo la de llegada. La comparación con el XDC 0.45 encontró idénticos los 230 cuerpos de la muestra de 24 sistemas natales.

Para abrir la portada bilingüe con las dos visitas temporales: `python3 scripts/probar_galaxia.py --xdc voyager.xdc --port 8112`. El enlace **Juego completo** sirve el HTML original; las visitas usan almacenamiento efímero, incluido el punto de cruce.
