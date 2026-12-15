# Horizontes · Mundos indómitos 0.54.1

**Tu partida sigue sirviendo.** En órbita busca **EXTENSO** en la línea de anchura del Atlas. Señala un planeta con más superficie que su equivalente histórico; el número son columnas de terreno, no kilómetros. Puedes consultar su ficha sin visitarlo ni gastar combustible. Un planeta al que ya viajaste conserva su relieve, sus excavaciones, sus líquidos y sus construcciones.

En la 0.54.2, algunos de estos yermos glaciales extensos **aún sin visitar** admiten [una baliza reparable](LA-BALIZA-CAIDA.md). No cambia la política de anchos de esta guía.

## Una excursión para probarlo

1. Guarda primero tu partida si está abierta. En **Jugar → Cargar partida → Rumbo** escribe **`V1-13-G00`**. El rumbo abre otra expedición, no modifica tus ranuras. Elige un hueco libre si luego quieres guardarla.
2. En **VELEDA-566 (P3)**, camina **31 bloques al este** —a la derecha— desde el pie de la rampa. En este tramo desértico verás un edificio metálico sobre patas. Cuando aparezca **Entrar al laboratorio**, pulsa **E** o **B** táctil.
3. Puedes abrir el primer cofre, llevarte sus créditos, guardar dentro y continuar. En esta semilla hay **dos laboratorios y dos cúpulas bajo roca** a lo largo de 1.024 columnas. El otro laboratorio tiene su propio inventario: vaciar uno no vacía el otro ni lo repone al volver.

![VELEDA-566: al pie de la puerta del laboratorio](capturas/horizontes/veleda.png)

## Cuáles cambian

Sólo se sortea la ampliación de planetas **sin visita previa**. La tirada es reproducible por semilla y no cambia lunas, órbitas, nombres, clases térmicas, Selene, el astillero ni el planeta inicial. «Mismo planeta inicial» no significa «mismo ancho»: una expedición completamente nueva también puede empezar en un mundo extenso.

| Clase | Ancho habitual | Probabilidad de ampliación al descubrir | Ancho si se amplía |
|---|---:|---:|---:|
| Luna | 128, 160 o 192 | Nunca | Sin cambios |
| Pequeño | 192 o 224 | Nunca | Sin cambios |
| Mediano | 288 o 320 | 34 % | 384 o 416 |
| Grande | 448 o 512 | 66 % | 640 o 704 |
| Enorme | 640 o 704 | 82 % | 960 o 1.024 |

El terreno adicional tiene relieve propio. Según el ancho, se buscan de uno a tres **emplazamientos visitables adicionales**: un módulo debe poder apoyar sus patas y una cúpula necesita una galería natural. La primera búsqueda se concentra a distancia de paseo en uno de los dos sentidos; las siguientes cubren otras longitudes. Si la roca no lo permite, se prueba la otra clase, sin allanar el planeta. No se duplican misiones, ni naves, ni el astillero.

También se buscan más cubetas cerradas y afloramientos, y pueden caber más territorios de pradera. **No son marcadores decorativos:** el líquido ocupa celdas, el mineral sale con la broca y los claros necesitan pasto transitable. Un mundo seco o sin pradera sigue siendo posible. No se han añadido especies, un nuevo tipo de mazmorra, módulos de protección ni daño meteorológico. La gravedad usa la misma curva que antes, con el mismo límite superior.

[Ejemplo de ficha táctil: ZYXIRA-903, 384 columnas](capturas/horizontes/ficha.png). Si el catálogo admite una patrulla de pradera pero aún no se conoce un claro real, la ficha indica **¿claro?**, no una ronda confirmada. No hace falta generar terreno para dibujarla.

## Cómo se protege lo que ya exploraste

- El ancho se resuelve **antes** de construir terreno, vetas, rampa, patrullas o ruinas. Cada registro pertenece a una estrella y a un cuerpo. Dos `P0` de estrellas distintas no comparten visitas.
- Una visita antigua sin sello mantiene el ancho del catálogo histórico. Esto incluye el cuerpo activo de un guardado sin diccionario de progreso y los cuerpos de sistemas que no estás visitando ahora. No se migra la ranura al abrir el juego ni al consultar la ficha. Siempre puedes exportar una copia desde **Jugar → Exportar** antes de actualizar.
- La primera visita nueva fija la versión de superficie y el ancho. En un salto entre estrellas, esos datos viajan en el diario de llegada, **antes** de mostrar la animación. Continuar durante el salto no vuelve a sortear terreno ni a cobrar energía. Un diario antiguo reproduce el destino que ya había comprometido su edición.
- Al volver se restauran las mismas anclas, cortes, marcas de exploración, cofres, líquidos y, cuando corresponda, el claro corto guardado en 0.53.9. Una cuenca drenada no es motivo para crear otra.

**Comprobación:** HELEDA-580, semilla 82. El [puesto FARO](capturas/horizontes/faro.png) y su mina siguieron en su sitio, en el anillo histórico de **512** columnas. En una expedición nueva del mismo rumbo son **704**. En otra partida 0.54.0, ARCYSS-644 visitado conservó 512; ZYXIRA-903 nunca visitado pasó de 288 a 384. Los cortes hechos en ambas orillas de la costura siguieron ahí después del viaje de ida y vuelta. El archivo exportado desde un laboratorio de VELEDA-566 volvió a abrirse en un perfil vacío, en la misma sala y con el mismo saldo y cofres.

## Censo de los dos XDC

96 sistemas idénticos por semilla y estrella (29 exteriores); 487 planetas y 410 lunas. **191 planetas ampliados:** 57 de 164 medianos, 78 de 120 grandes y 56 de 60 enormes. En los otros **706** cuerpos coincidieron las huellas de celdas, biomas, vegetación, rampa, patrullas, anclajes, cofres, agua, lava y claros. Se comparan primeras visitas sin guardar; las visitas antiguas están probadas aparte en navegador.

| Medida en esos mismos 191 planetas | 0.54.0 | 0.54.1 |
|---|---:|---:|
| Superficie total (columnas) | 92.352 | 130.720 |
| Laboratorios con puerta y cofres | 45 | 224 |
| Cúpulas con umbral y cofres | 84 | 288 |
| Cuencas conectadas de agua (incluida la que forma hielo) | 238 | 681 |
| Cuencas conectadas de lava | 102 | 311 |
| Claros ocupados por fauna | 55 | 90 |
| **Total de lugares; sin contar vetas ni enemigos** | **524** | **1.594** |
| Lugares por 100 columnas | 0,567 | 1,219 |
| Planetas con un lugar a 48 bloques o menos de la rampa | 77 | 152 |
| Mediana hasta el primer lugar, en bloques¹ | 60,1 | 31,1 |
| Mayor tramo entre lugares, mediana en bloques² | 288 | 204 |
| Vetas de iolita / termoxita realmente colocadas (aparte) | 2.588 / 1.560 | 3.694 / 2.222 |

¹ Sólo planetas con al menos un lugar: 183 antes y 191 después. Distancia horizontal más corta desde el pie de la rampa hasta una puerta, pista de galería, claro u orilla. No es el tiempo que tarda EVA en caminar y excavar. ² Por planeta, teniendo en cuenta la costura; si no tiene lugar se cuenta la vuelta completa. Una cuenca que cruza la costura cuenta **una** vez y una familia con cinco animales cuenta como **un** claro.

### Repetir

```sh
python3 make.py && npm run check && npm test
python3 test/comparar_horizontes.py --base /ruta/voyager-0.54.0.xdc
python3 test/horizontes_web.py --base /ruta/voyager-0.54.0.xdc
python3 test/partidas_mundo_web.py --base /ruta/voyager-0.54.0.xdc
python3 test/visita_orillas_web.py --base /ruta/voyager-0.53.9.xdc
```

El censo usa Node.js; las pruebas de navegador usan Playwright con Chromium y WebKit. `--shots DIRECTORIO` en `horizontes_web.py` guarda capturas reales del XDC. No se distribuye un HTML de juego separado.
